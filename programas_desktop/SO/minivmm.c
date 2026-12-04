/*
 * minivmm.c - Hypervisor minimo sobre KVM (Linux / WSL2) com auto-preparacao
 *
 * Compilar:  gcc -O2 -Wall -o minivmm minivmm.c
 *
 * Uso:
 *   ./minivmm                     roda a VM (3 ticks); se o KVM nao estiver
 *                                 pronto, diagnostica e oferece corrigir
 *   ./minivmm guest.bin           roda um binario flat 16 bits em 0x1000 (1 tick)
 *   ./minivmm --ticks N           executa N ticks (cada HLT do guest = 1 tick)
 *   ./minivmm --save a.snap       salva o estado completo da VM ao final
 *   ./minivmm --restore a.snap    restaura o snapshot e continua dali
 *   ./minivmm --check             so diagnostica, sem alterar nada
 *   ./minivmm --setup             so prepara o ambiente (nao roda a VM)
 *   ./minivmm -y ...              responde "sim" a todas as perguntas
 *
 * Exemplo:
 *   ./minivmm --ticks 3 --save a.snap    # contador do guest: 1, 2, 3
 *   ./minivmm --restore a.snap --ticks 2 # continua: 4, 5
 *
 * O snapshot guarda registradores, segmentos, FPU e os 2 MiB de RAM.
 * Nao guarda estado de dispositivos, MSRs nem interrupcoes pendentes
 * (a VM nao tem nada disso).
 *
 * A preparacao pode:
 *   - ativar nestedVirtualization=true no .wslconfig do Windows (com backup)
 *   - criar/ajustar o grupo "kvm" e as permissoes de /dev/kvm (usa sudo)
 *   - reiniciar o WSL (wsl.exe --shutdown) para aplicar a configuracao
 * Nada disso e feito sem a sua confirmacao (exceto com -y).
 */
#define _GNU_SOURCE
#include <ctype.h>
#include <errno.h>
#include <fcntl.h>
#include <linux/kvm.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <unistd.h>

#define GUEST_MEM_SIZE (2 * 1024 * 1024)
#define GUEST_ENTRY    0x1000
#define MARKER_ADDR    0x2000
#define SERIAL_PORT    0x3F8

/* ======================================================================
 *  PREPARACAO DO AMBIENTE
 * ====================================================================== */

enum { MODE_ASK = 0, MODE_YES = 1, MODE_DRYRUN = 2 };
static int g_mode = MODE_ASK;

static int ask(const char *question) {
    if (g_mode == MODE_DRYRUN) {
        printf("  [simulacao] %s -> nao executado\n", question);
        return 0;
    }
    if (g_mode == MODE_YES) {
        printf("  %s -> sim (-y)\n", question);
        return 1;
    }
    printf("  %s [s/N] ", question);
    fflush(stdout);
    char buf[16];
    if (!fgets(buf, sizeof buf, stdin)) return 0;
    return buf[0] == 's' || buf[0] == 'S' || buf[0] == 'y' || buf[0] == 'Y';
}

static int run_capture(const char *cmd, char *out, size_t n) {
    out[0] = '\0';
    FILE *p = popen(cmd, "r");
    if (!p) return -1;
    if (fgets(out, (int)n, p)) out[strcspn(out, "\r\n")] = '\0';
    return pclose(p);
}

static int read_text_file(const char *path, char **out) {
    FILE *f = fopen(path, "rb");
    if (!f) return -1;
    fseek(f, 0, SEEK_END);
    long sz = ftell(f);
    fseek(f, 0, SEEK_SET);
    char *buf = malloc((size_t)sz + 1);
    if (!buf) { fclose(f); return -1; }
    size_t r = fread(buf, 1, (size_t)sz, f);
    buf[r] = '\0';
    fclose(f);
    *out = buf;
    return 0;
}

/* ---------- buffer dinamico simples ---------- */
typedef struct { char *d; size_t len, cap; } sbuf;

static void sb_add(sbuf *b, const char *s, size_t n) {
    if (b->len + n + 1 > b->cap) {
        b->cap = (b->len + n + 1) * 2;
        b->d = realloc(b->d, b->cap);
        if (!b->d) { perror("realloc"); exit(1); }
    }
    memcpy(b->d + b->len, s, n);
    b->len += n;
    b->d[b->len] = '\0';
}
static void sb_str(sbuf *b, const char *s) { sb_add(b, s, strlen(s)); }

static void sb_ensure_newline(sbuf *b) {
    if (b->len > 0 && b->d[b->len - 1] != '\n') sb_str(b, "\n");
}

/*
 * Garante "nestedVirtualization=true" na secao [wsl2] do conteudo de um
 * .wslconfig. Retorna o novo conteudo (malloc). *changed = 1 se houve mudanca.
 */
static char *patch_wslconfig(const char *in, int *changed) {
    static const char LINE[] = "nestedVirtualization=true\n";
    sbuf out = {0};
    int in_wsl2 = 0, has_wsl2 = 0, done = 0;
    *changed = 0;
    sb_str(&out, ""); /* garante buffer valido */

    const char *p = in;
    while (*p) {
        const char *eol = strchr(p, '\n');
        size_t len = eol ? (size_t)(eol - p) + 1 : strlen(p);

        /* versao normalizada da linha: minuscula e sem espacos */
        char norm[512];
        size_t n = 0;
        for (size_t i = 0; i < len && n < sizeof norm - 1; i++) {
            char c = p[i];
            if (c == ' ' || c == '\t' || c == '\r' || c == '\n') continue;
            norm[n++] = (char)tolower((unsigned char)c);
        }
        norm[n] = '\0';

        if (norm[0] == '[') {
            if (in_wsl2 && !done) { sb_str(&out, LINE); done = 1; *changed = 1; }
            in_wsl2 = (strcmp(norm, "[wsl2]") == 0);
            if (in_wsl2) has_wsl2 = 1;
            sb_add(&out, p, len);
            sb_ensure_newline(&out);
        } else if (in_wsl2 && strncmp(norm, "nestedvirtualization=", 21) == 0) {
            if (strcmp(norm, "nestedvirtualization=true") == 0) {
                sb_add(&out, p, len);
                sb_ensure_newline(&out);
            } else {
                sb_str(&out, LINE);
                *changed = 1;
            }
            done = 1;
        } else {
            sb_add(&out, p, len);
            sb_ensure_newline(&out);
        }
        p += len;
    }

    if (has_wsl2 && !done) {
        sb_ensure_newline(&out);
        sb_str(&out, LINE);
        *changed = 1;
    } else if (!has_wsl2) {
        sb_ensure_newline(&out);
        if (out.len > 0) sb_str(&out, "\n");
        sb_str(&out, "[wsl2]\n");
        sb_str(&out, LINE);
        *changed = 1;
    }
    return out.d;
}

static int is_wsl(int *is_v2) {
    char rel[256] = "";
    FILE *f = fopen("/proc/sys/kernel/osrelease", "r");
    if (f) { if (fgets(rel, sizeof rel, f)) {} fclose(f); }
    for (char *c = rel; *c; c++) *c = (char)tolower((unsigned char)*c);
    int wsl = strstr(rel, "microsoft") || strstr(rel, "wsl");
    *is_v2 = strstr(rel, "wsl2") || strstr(rel, "microsoft-standard");
    return wsl;
}

static int cpu_exposes_virt(void) {
    FILE *f = fopen("/proc/cpuinfo", "r");
    if (!f) return 0;
    char line[4096];
    int found = 0;
    while (fgets(line, sizeof line, f)) {
        if (strncmp(line, "flags", 5) == 0) {
            found = strstr(line, " vmx") || strstr(line, " svm");
            break;
        }
    }
    fclose(f);
    return found;
}

static int kvm_accessible(void) { return access("/dev/kvm", R_OK | W_OK) == 0; }
static int kvm_exists(void)     { return access("/dev/kvm", F_OK) == 0; }

/* Descobre o caminho (visto do WSL) do .wslconfig do usuario do Windows */
static int find_wslconfig(char *out, size_t n) {
    const char *over = getenv("WSLCONFIG_PATH"); /* util para testes */
    if (over) { snprintf(out, n, "%s", over); return 0; }

    char winprof[512], cmd[700], unixprof[512];
    if (run_capture("cd /mnt/c 2>/dev/null && cmd.exe /c 'echo %USERPROFILE%' 2>/dev/null",
                    winprof, sizeof winprof) != 0 || winprof[0] == '\0')
        return -1;
    if (strchr(winprof, '\'')) return -1;
    snprintf(cmd, sizeof cmd, "wslpath -u '%s' 2>/dev/null", winprof);
    if (run_capture(cmd, unixprof, sizeof unixprof) != 0 || unixprof[0] == '\0')
        return -1;
    snprintf(out, n, "%s/.wslconfig", unixprof);
    return 0;
}

/* Retorna 1 se o .wslconfig ja esta (ou ficou) correto, 0 se nao, -1 erro */
static int ensure_nested_virtualization(void) {
    char path[1024];
    if (find_wslconfig(path, sizeof path) != 0) {
        printf("  Nao consegui localizar o .wslconfig automaticamente.\n"
               "  Crie/edite C:\\Users\\SEU_USUARIO\\.wslconfig com:\n"
               "      [wsl2]\n      nestedVirtualization=true\n");
        return -1;
    }
    printf("  Arquivo de configuracao: %s\n", path);

    char *current = NULL;
    if (read_text_file(path, &current) != 0) current = strdup(""); /* nao existe ainda */

    int changed = 0;
    char *patched = patch_wslconfig(current, &changed);
    if (!changed) {
        printf("  .wslconfig ja tem nestedVirtualization=true.\n");
        free(current); free(patched);
        return 1;
    }

    printf("  O .wslconfig precisa de: [wsl2] nestedVirtualization=true\n");
    if (!ask("Aplicar essa alteracao (e salvar backup .bak-minivmm)?")) {
        free(current); free(patched);
        return 0;
    }

    if (current[0] != '\0') {
        char bak[1100];
        snprintf(bak, sizeof bak, "%s.bak-minivmm", path);
        FILE *b = fopen(bak, "wb");
        if (!b) { perror("backup"); free(current); free(patched); return -1; }
        fwrite(current, 1, strlen(current), b);
        fclose(b);
        printf("  Backup salvo em %s\n", bak);
    }
    FILE *f = fopen(path, "wb");
    if (!f) { perror("escrever .wslconfig"); free(current); free(patched); return -1; }
    fwrite(patched, 1, strlen(patched), f);
    fclose(f);
    printf("  .wslconfig atualizado.\n");
    free(current); free(patched);
    return 1;
}

static void fix_kvm_permissions(void) {
    printf("  /dev/kvm existe, mas seu usuario nao tem acesso.\n");
    if (ask("Criar o grupo kvm, adicionar seu usuario e ajustar /dev/kvm (usa sudo)?")) {
        int rc = system("sudo groupadd -f kvm && sudo usermod -aG kvm \"$USER\" "
                        "&& sudo chgrp kvm /dev/kvm && sudo chmod 660 /dev/kvm");
        if (rc != 0) {
            printf("  Os comandos falharam. Alternativa: rode com sudo (sudo ./minivmm).\n");
            return;
        }
        if (kvm_accessible())
            printf("  Acesso ao /dev/kvm OK.\n");
        else
            printf("  Grupo atualizado. Abra um novo terminal (ou rode 'newgrp kvm') "
                   "e execute ./minivmm de novo.\n");
    }
}

/* Retorna 1 se o KVM ja esta utilizavel agora, 0 caso contrario */
static int prepare_environment(void) {
    printf("[preparo] Diagnostico do ambiente\n");

    int v2 = 0;
    int wsl = is_wsl(&v2);

    if (!wsl) {
        printf("  Linux nativo (nao e WSL).\n");
        if (kvm_accessible()) { printf("  /dev/kvm OK.\n"); return 1; }
        if (kvm_exists()) { fix_kvm_permissions(); return kvm_accessible(); }
        printf("  /dev/kvm nao existe. Verifique:\n"
               "    - Virtualizacao (VT-x/AMD-V) ativada na BIOS/UEFI\n"
               "    - Modulo carregado: sudo modprobe kvm_intel   (ou kvm_amd)\n");
        return 0;
    }

    if (!v2) {
        printf("  Voce esta no WSL1, que nao suporta KVM. Converta para WSL2 no PowerShell:\n"
               "    wsl --set-version %s 2\n",
               getenv("WSL_DISTRO_NAME") ? getenv("WSL_DISTRO_NAME") : "<distro>");
        return 0;
    }
    printf("  WSL2 detectado.\n");

    if (kvm_accessible()) { printf("  /dev/kvm OK.\n"); return 1; }

    if (kvm_exists()) {
        fix_kvm_permissions();
        return kvm_accessible();
    }

    printf("  /dev/kvm nao existe. CPU expoe VT-x/AMD-V ao WSL: %s\n",
           cpu_exposes_virt() ? "sim" : "nao");

    int r = ensure_nested_virtualization();
    if (r == 1) {
        printf("\n  Para aplicar, o WSL precisa ser reiniciado (encerra este terminal e\n"
               "  todas as distros abertas).\n");
        if (ask("Reiniciar o WSL agora (wsl.exe --shutdown)?")) {
            fflush(stdout);
            int rc = system("cd /mnt/c 2>/dev/null && wsl.exe --shutdown");
            (void)rc; /* o proprio processo costuma ser encerrado aqui */
        } else {
            printf("  Depois, no PowerShell:  wsl --shutdown   e abra o WSL de novo.\n");
        }
    }

    printf("\n  Se continuar sem /dev/kvm depois de reiniciar, confira:\n"
           "    - Windows 11 (ou Windows 10 recente) e CPU com suporte a virtualizacao aninhada\n"
           "    - Virtualizacao ativada na BIOS/UEFI\n"
           "    - Kernel do WSL atualizado: wsl --update\n");
    return 0;
}

/* ======================================================================
 *  HYPERVISOR (KVM) + SNAPSHOT / RESTORE
 * ====================================================================== */

typedef struct {
    int ticks;                /* quantos HLT ("ticks") executar nesta rodada */
    const char *guest_path;   /* binario flat opcional (so em execucao nova) */
    const char *save_path;    /* salvar snapshot ao final */
    const char *restore_path; /* restaurar snapshot antes de rodar */
} vm_opts;

#define SNAP_MAGIC "MVMSNAP1"
typedef struct {
    char     magic[8];
    uint32_t version;
    uint32_t mem_size;
    uint32_t regs_size, sregs_size, fpu_size;
    uint32_t reserved;
} snap_hdr;

static void die(const char *msg) {
    fprintf(stderr, "erro: %s: %s\n", msg, strerror(errno));
    exit(1);
}

static void fail(const char *msg) {
    fprintf(stderr, "erro: %s\n", msg);
    exit(1);
}

/* Guest embutido (16 bits, modo real). A cada volta:
 *   incrementa o contador de 16 bits em [0x2000], imprime '.' na porta
 *   serial 0x3F8 e executa HLT (o hypervisor trata cada HLT como um "tick").
 *
 *   mov dx,0x3F8
 * loop:
 *   inc word [0x2000]
 *   mov al,'.'
 *   out dx,al
 *   hlt
 *   jmp loop
 */
static size_t build_default_guest(uint8_t *code) {
    static const uint8_t prog[] = {
        0xBA, 0xF8, 0x03,             /* mov dx,0x3F8        */
        0xFF, 0x06, 0x00, 0x20,       /* inc word [0x2000]   */
        0xB0, '.',                    /* mov al,'.'          */
        0xEE,                         /* out dx,al           */
        0xF4,                         /* hlt                 */
        0xEB, 0xF6,                   /* jmp loop (-10)      */
    };
    memcpy(code, prog, sizeof prog);
    return sizeof prog;
}

static uint16_t guest_counter(const uint8_t *mem) {
    uint16_t v;
    memcpy(&v, mem + MARKER_ADDR, sizeof v);
    return v;
}

/* Salva registradores, registradores de segmento, FPU e toda a RAM */
static void save_snapshot(const char *path, int vcpu, const uint8_t *mem) {
    struct kvm_regs regs;
    struct kvm_sregs sregs;
    struct kvm_fpu fpu;
    if (ioctl(vcpu, KVM_GET_REGS, &regs) < 0)   die("KVM_GET_REGS");
    if (ioctl(vcpu, KVM_GET_SREGS, &sregs) < 0) die("KVM_GET_SREGS");
    if (ioctl(vcpu, KVM_GET_FPU, &fpu) < 0)     die("KVM_GET_FPU");

    snap_hdr h;
    memset(&h, 0, sizeof h);
    memcpy(h.magic, SNAP_MAGIC, sizeof h.magic);
    h.version = 1;
    h.mem_size = GUEST_MEM_SIZE;
    h.regs_size = sizeof regs;
    h.sregs_size = sizeof sregs;
    h.fpu_size = sizeof fpu;

    FILE *f = fopen(path, "wb");
    if (!f) die("criar snapshot");
    int ok = fwrite(&h, sizeof h, 1, f) == 1 &&
             fwrite(&regs, sizeof regs, 1, f) == 1 &&
             fwrite(&sregs, sizeof sregs, 1, f) == 1 &&
             fwrite(&fpu, sizeof fpu, 1, f) == 1 &&
             fwrite(mem, 1, GUEST_MEM_SIZE, f) == GUEST_MEM_SIZE;
    if (fclose(f) != 0) ok = 0;
    if (!ok) die("escrever snapshot");
    printf("[vmm] snapshot salvo em %s (RIP=0x%llx, contador=%u)\n",
           path, (unsigned long long)regs.rip, guest_counter(mem));
}

/* Restaura o estado salvo por save_snapshot na vCPU e na RAM */
static void load_snapshot(const char *path, int vcpu, uint8_t *mem) {
    FILE *f = fopen(path, "rb");
    if (!f) die("abrir snapshot");

    snap_hdr h;
    if (fread(&h, sizeof h, 1, f) != 1) fail("snapshot truncado (cabecalho)");
    if (memcmp(h.magic, SNAP_MAGIC, sizeof h.magic) != 0)
        fail("arquivo nao e um snapshot do minivmm");
    if (h.version != 1) fail("versao de snapshot nao suportada");
    if (h.mem_size != GUEST_MEM_SIZE)
        fail("tamanho de RAM do snapshot difere do desta VM");

    struct kvm_regs regs;
    struct kvm_sregs sregs;
    struct kvm_fpu fpu;
    if (h.regs_size != sizeof regs || h.sregs_size != sizeof sregs ||
        h.fpu_size != sizeof fpu)
        fail("snapshot feito com outra versao do KVM/estruturas");

    if (fread(&regs, sizeof regs, 1, f) != 1 ||
        fread(&sregs, sizeof sregs, 1, f) != 1 ||
        fread(&fpu, sizeof fpu, 1, f) != 1 ||
        fread(mem, 1, GUEST_MEM_SIZE, f) != GUEST_MEM_SIZE)
        fail("snapshot truncado (dados)");
    fclose(f);

    if (ioctl(vcpu, KVM_SET_SREGS, &sregs) < 0) die("KVM_SET_SREGS");
    if (ioctl(vcpu, KVM_SET_REGS, &regs) < 0)   die("KVM_SET_REGS");
    if (ioctl(vcpu, KVM_SET_FPU, &fpu) < 0)     die("KVM_SET_FPU");
    printf("[vmm] snapshot restaurado de %s (RIP=0x%llx, contador=%u)\n",
           path, (unsigned long long)regs.rip, guest_counter(mem));
}

static int run_vm(int kvm, const vm_opts *opt) {
    if (ioctl(kvm, KVM_GET_API_VERSION, 0) != 12) die("versao da API KVM");

    int vm = ioctl(kvm, KVM_CREATE_VM, 0);
    if (vm < 0) die("KVM_CREATE_VM");

    uint8_t *mem = mmap(NULL, GUEST_MEM_SIZE, PROT_READ | PROT_WRITE,
                        MAP_SHARED | MAP_ANONYMOUS, -1, 0);
    if (mem == MAP_FAILED) die("mmap RAM");

    struct kvm_userspace_memory_region region = {
        .slot = 0,
        .guest_phys_addr = 0,
        .memory_size = GUEST_MEM_SIZE,
        .userspace_addr = (uintptr_t)mem,
    };
    if (ioctl(vm, KVM_SET_USER_MEMORY_REGION, &region) < 0)
        die("KVM_SET_USER_MEMORY_REGION");

    int vcpu = ioctl(vm, KVM_CREATE_VCPU, 0);
    if (vcpu < 0) die("KVM_CREATE_VCPU");

    int run_size = ioctl(kvm, KVM_GET_VCPU_MMAP_SIZE, 0);
    if (run_size < 0) die("KVM_GET_VCPU_MMAP_SIZE");
    struct kvm_run *run = mmap(NULL, run_size, PROT_READ | PROT_WRITE,
                               MAP_SHARED, vcpu, 0);
    if (run == MAP_FAILED) die("mmap kvm_run");

    if (opt->restore_path) {
        /* Continua exatamente de onde o snapshot parou */
        load_snapshot(opt->restore_path, vcpu, mem);
    } else {
        size_t code_len;
        if (opt->guest_path) {
            FILE *f = fopen(opt->guest_path, "rb");
            if (!f) die("abrir guest");
            code_len = fread(mem + GUEST_ENTRY, 1, GUEST_MEM_SIZE - GUEST_ENTRY, f);
            fclose(f);
        } else {
            code_len = build_default_guest(mem + GUEST_ENTRY);
        }
        printf("[vmm] guest carregado: %zu bytes em 0x%X\n", code_len, GUEST_ENTRY);

        struct kvm_sregs sregs;
        if (ioctl(vcpu, KVM_GET_SREGS, &sregs) < 0) die("KVM_GET_SREGS");
        sregs.cs.base = 0;
        sregs.cs.selector = 0;
        if (ioctl(vcpu, KVM_SET_SREGS, &sregs) < 0) die("KVM_SET_SREGS");

        struct kvm_regs regs;
        memset(&regs, 0, sizeof regs);
        regs.rip = GUEST_ENTRY;
        regs.rflags = 0x2;
        if (ioctl(vcpu, KVM_SET_REGS, &regs) < 0) die("KVM_SET_REGS");
    }

    printf("[vmm] executando %d tick(s)...\n--- saida do guest ---\n", opt->ticks);
    int running = 1, ticks_done = 0;
    while (running && ticks_done < opt->ticks) {
        if (ioctl(vcpu, KVM_RUN, 0) < 0) {
            if (errno == EINTR) continue;
            die("KVM_RUN");
        }
        switch (run->exit_reason) {
        case KVM_EXIT_HLT:
            ticks_done++;
            printf("\n[vmm] tick %d: contador do guest = %u\n",
                   ticks_done, guest_counter(mem));
            break;
        case KVM_EXIT_IO:
            if (run->io.direction == KVM_EXIT_IO_OUT && run->io.port == SERIAL_PORT) {
                const char *data = (const char *)run + run->io.data_offset;
                fwrite(data, 1, run->io.size * run->io.count, stdout);
                fflush(stdout);
            }
            break;
        case KVM_EXIT_SHUTDOWN:
            fprintf(stderr, "\n[vmm] guest desligou (triple fault)\n");
            running = 0;
            break;
        case KVM_EXIT_FAIL_ENTRY:
            fprintf(stderr, "\n[vmm] falha ao entrar no guest: 0x%llx\n",
                    (unsigned long long)run->fail_entry.hardware_entry_failure_reason);
            running = 0;
            break;
        case KVM_EXIT_INTERNAL_ERROR:
            fprintf(stderr, "\n[vmm] erro interno do KVM: %u\n", run->internal.suberror);
            running = 0;
            break;
        default:
            fprintf(stderr, "\n[vmm] saida nao tratada: %u\n", run->exit_reason);
            running = 0;
        }
    }
    printf("--- fim da rodada ---\n");

    /* A vCPU esta parada logo apos um HLT: estado consistente para snapshot */
    if (opt->save_path && running) save_snapshot(opt->save_path, vcpu, mem);

    FILE *out = fopen("guest_ram.bin", "wb");
    if (!out) die("criar guest_ram.bin");
    fwrite(mem, 1, GUEST_MEM_SIZE, out);
    fclose(out);
    printf("[vmm] RAM do guest salva em guest_ram.bin (%d bytes)\n", GUEST_MEM_SIZE);

    munmap(mem, GUEST_MEM_SIZE);
    close(vcpu); close(vm);
    return running ? 0 : 1;
}

/* ======================================================================
 *  MAIN
 * ====================================================================== */

static const char *need_arg(int argc, char **argv, int *i) {
    if (*i + 1 >= argc) {
        fprintf(stderr, "a opcao %s precisa de um valor\n", argv[*i]);
        exit(2);
    }
    return argv[++*i];
}

int main(int argc, char **argv) {
    int only_check = 0, only_setup = 0;
    vm_opts opt = { .ticks = -1 };

    for (int i = 1; i < argc; i++) {
        if (!strcmp(argv[i], "--check"))        only_check = 1;
        else if (!strcmp(argv[i], "--setup"))   only_setup = 1;
        else if (!strcmp(argv[i], "-y"))        g_mode = MODE_YES;
        else if (!strcmp(argv[i], "--save"))    opt.save_path = need_arg(argc, argv, &i);
        else if (!strcmp(argv[i], "--restore")) opt.restore_path = need_arg(argc, argv, &i);
        else if (!strcmp(argv[i], "--ticks")) {
            opt.ticks = atoi(need_arg(argc, argv, &i));
            if (opt.ticks < 1) { fprintf(stderr, "--ticks deve ser >= 1\n"); return 2; }
        } else if (argv[i][0] == '-') {
            fprintf(stderr, "opcao desconhecida: %s\n", argv[i]);
            return 2;
        } else opt.guest_path = argv[i];
    }

    if (opt.restore_path && opt.guest_path) {
        fprintf(stderr, "aviso: guest.bin ignorado, o codigo vem do snapshot\n");
        opt.guest_path = NULL;
    }
    if (opt.ticks < 0) opt.ticks = opt.guest_path ? 1 : 3;

    if (only_check) {
        g_mode = MODE_DRYRUN;
        return prepare_environment() ? 0 : 1;
    }
    if (only_setup)
        return prepare_environment() ? 0 : 1;

    int kvm = open("/dev/kvm", O_RDWR | O_CLOEXEC);
    if (kvm < 0) {
        fprintf(stderr, "Nao consegui abrir /dev/kvm (%s).\n\n", strerror(errno));
        if (!prepare_environment()) {
            fprintf(stderr, "\nAmbiente ainda nao esta pronto. Rode de novo depois dos "
                            "passos acima.\n");
            return 1;
        }
        kvm = open("/dev/kvm", O_RDWR | O_CLOEXEC);
        if (kvm < 0) die("abrir /dev/kvm");
        printf("\n");
    }
    int rc = run_vm(kvm, &opt);
    close(kvm);
    return rc;
}
