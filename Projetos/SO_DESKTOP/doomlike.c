/*
 * doomlike.c - Renderizador 3D estilo Doom/Wolfenstein (raycasting) em C + SDL2
 *
 * Compilar (Linux / WSL2):
 *   sudo apt install build-essential libsdl2-dev
 *   gcc -O2 -Wall -Wextra -o doomlike doomlike.c $(sdl2-config --cflags --libs) -lm
 *
 * Compilar (Windows, MinGW-w64 com SDL2 instalado):
 *   gcc -O2 -o doomlike.exe doomlike.c -lmingw32 -lSDL2main -lSDL2 -lm
 *
 * Controles:
 *   W/S ou Cima/Baixo ... andar          A/D ......... andar de lado (strafe)
 *   Mouse ou Esq/Dir .... girar          Shift ....... correr
 *   Espaco / botao esq .. atirar         M ........... minimapa
 *   Tab ................. liberar/capturar o mouse      Esc ......... sair
 *
 * Opcoes:
 *   --shot arq.bmp [--pos X Y GRAUS]   renderiza um quadro, salva em BMP e sai
 *                                      (nao abre janela)
 *
 * Tecnicas: DDA para as paredes, texturas procedurais 64x64, "floor casting"
 * para piso e teto, sprites com z-buffer, escurecimento por distancia
 * (neblina), resolucao interna 320x200 ampliada sem suavizacao.
 */
#include <SDL2/SDL.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

#define W        320          /* resolucao interna */
#define H        200
#define SCALE    3            /* tamanho inicial da janela */
#define TEX      64
#define MAP_W    24
#define MAP_H    24
#define HUD_H    24
#define FOV_PLANE 0.8         /* ~77 graus horizontais */

/* ----------------------------------------------------------------------
 *  Estado global
 * ---------------------------------------------------------------------- */
static uint32_t fb[W * H];
static double   zbuf[W];
static uint8_t  map[MAP_H][MAP_W];

static uint32_t wall_tex[5][TEX * TEX];   /* 1..4 */
static uint32_t floor_tex[TEX * TEX];
static uint32_t ceil_tex[TEX * TEX];
static uint32_t spr_tex[3][TEX * TEX];    /* 0 = transparente */

typedef struct {
    double x, y, ang;
    double bob;          /* fase do balanco da arma */
    double moving;       /* 0..1 */
    double flash;        /* tempo restante do clarao do tiro */
    double cooldown;
    int health, ammo;
} Player;

typedef struct { int tex; double hw, elev, radius; int solid, fullbright; } SpriteType;
static const SpriteType stypes[3] = {
    /* tex  altura elev  raio  solido fullbright */
    {  0,   0.55,  0.00, 0.30, 1,     0 },   /* barril  */
    {  1,   1.00,  0.00, 0.30, 1,     0 },   /* pilar   */
    {  2,   0.45,  0.55, 0.00, 0,     1 },   /* lampada */
};
typedef struct { double x, y; int type; } Sprite;
static Sprite sprites[32];
static int nsprites = 0;

/* ----------------------------------------------------------------------
 *  Utilidades de cor
 * ---------------------------------------------------------------------- */
static inline int clamp255(int v) { return v < 0 ? 0 : (v > 255 ? 255 : v); }
static inline uint32_t pack(int r, int g, int b) {
    return 0xFF000000u | ((uint32_t)clamp255(r) << 16) |
           ((uint32_t)clamp255(g) << 8) | (uint32_t)clamp255(b);
}
/* s: 0..256 (256 = cor original) */
static inline uint32_t shade_px(uint32_t c, int s) {
    uint32_t r = (((c >> 16) & 255) * (uint32_t)s) >> 8;
    uint32_t g = (((c >> 8) & 255) * (uint32_t)s) >> 8;
    uint32_t b = ((c & 255) * (uint32_t)s) >> 8;
    return 0xFF000000u | (r << 16) | (g << 8) | b;
}
static int shade_for(double d) {
    int s = (int)(256.0 / (1.0 + d * d * 0.05));
    return s < 28 ? 28 : s;
}

static uint32_t hash32(uint32_t x) {
    x ^= x >> 16; x *= 0x7feb352dU; x ^= x >> 15; x *= 0x846ca68bU; x ^= x >> 16;
    return x;
}
static int noise(int x, int y, int seed, int amp) {
    uint32_t h = hash32((uint32_t)x * 73856093u ^ (uint32_t)y * 19349663u ^
                        (uint32_t)seed * 83492791u);
    return (int)(h % (uint32_t)(2 * amp + 1)) - amp;
}

/* ----------------------------------------------------------------------
 *  Texturas procedurais
 * ---------------------------------------------------------------------- */
static void gen_textures(void) {
    for (int y = 0; y < TEX; y++) for (int x = 0; x < TEX; x++) {
        int i = y * TEX + x;

        /* 1: tijolo */
        {
            int row = y / 16, off = (row & 1) * 16, bx = (x + off) & 31;
            if ((y & 15) < 2 || bx < 2) {
                wall_tex[1][i] = pack(120 + noise(x, y, 1, 8), 115 + noise(x, y, 11, 8),
                                      108 + noise(x, y, 12, 8));
            } else {
                int id = (x + off) / 32 + row * 5;
                int tint = (int)(hash32((uint32_t)id) % 30) - 15;
                wall_tex[1][i] = pack(155 + tint + noise(x, y, 2, 10),
                                      62 + tint / 2 + noise(x, y, 13, 6),
                                      46 + tint / 2 + noise(x, y, 14, 6));
            }
        }
        /* 2: pedra */
        {
            int bx = x & 31, by = y & 31, blk = (x / 32) + (y / 32) * 2;
            int tint = (int)(hash32((uint32_t)blk + 100) % 24) - 12;
            int base = 118 + tint + noise(x, y, 3, 9);
            if (bx == 0 || by == 0)            base = 52;
            else if (bx == 1 || by == 1)       base += 30;
            else if (bx == 31 || by == 31)     base -= 30;
            wall_tex[2][i] = pack(base, base - 2, base + 4);
        }
        /* 3: painel tecnologico com luzes */
        {
            int bx = x & 31, by = y & 31, base = 62 + noise(x, y, 4, 5);
            uint32_t c = pack(base - 4, base + 4, base + 16);
            if (bx == 0 || by == 0 || bx == 31) c = pack(25, 28, 34);
            if (y >= 28 && y <= 35) {
                if (y == 28 || y == 35) c = pack(20, 22, 26);
                else c = ((x / 8) & 1) ? pack(40, 230, 120) : pack(40, 140, 240);
            }
            if ((bx == 4 || bx == 5) && (by == 4 || by == 5)) c = pack(150, 155, 165);
            wall_tex[3][i] = c;
        }
        /* 4: caixa de madeira */
        {
            int edge = (x < 5 || x > 58 || y < 5 || y > 58);
            int d1 = abs(x - y), d2 = abs(x + y - 63);
            int grain = noise(x / 2, 0, 5, 14);
            uint32_t c = pack(150 + grain + noise(x, y, 6, 6),
                              100 + grain * 7 / 10 + noise(x, y, 15, 4), 55 + noise(x, y, 16, 4));
            if (edge)                    c = pack(100 + grain / 2, 64 + grain / 3, 32);
            else if (d1 < 3 || d2 < 3)   c = pack(112, 74, 38);
            wall_tex[4][i] = c;
        }
        /* piso: lajotas */
        {
            int bx = x & 31, by = y & 31, chk = ((x >> 5) + (y >> 5)) & 1;
            int base = (chk ? 96 : 74) + noise(x, y, 7, 5);
            if (bx == 0 || by == 0) base = 40;
            floor_tex[i] = pack(base, base - 4, base - 10);
        }
        /* teto: paineis com luminarias */
        {
            int bx = x & 31, by = y & 31, base = 58 + noise(x, y, 8, 4);
            uint32_t c = pack(base, base, base + 10);
            if (bx == 0 || by == 0) c = pack(30, 30, 36);
            if (bx >= 12 && bx < 20 && by >= 12 && by < 20) c = pack(210, 210, 175);
            ceil_tex[i] = c;
        }
    }

    /* sprites */
    memset(spr_tex, 0, sizeof spr_tex);
    for (int y = 4; y < 64; y++) {           /* barril */
        double t = (y - 4) / 59.0;
        int hw = (int)(20 + 5 * sin(t * M_PI));
        for (int x = 32 - hw; x < 32 + hw; x++) {
            double u = (x - 32) / (double)hw;
            int sh = (int)(60 * (1 - u * u)) - 25 + noise(x, y, 20, 5);
            int band = (y >= 14 && y <= 17) || (y >= 44 && y <= 47);
            uint32_t c = band ? pack(70 + sh, 75 + sh, 72 + sh)
                              : pack(45 + sh / 2, 140 + sh, 60 + sh / 2);
            if (y < 9) c = pack(110 + sh / 2, 180 + sh / 2, 120 + sh / 2);
            spr_tex[0][y * TEX + x] = c;
        }
    }
    for (int y = 0; y < 64; y++) {           /* pilar */
        int cap = (y < 6 || y > 57);
        int x0 = cap ? 19 : 25, x1 = cap ? 44 : 39;
        for (int x = x0; x <= x1; x++) {
            double u = (x - 32) / ((x1 - x0) / 2.0 + 1);
            int sh = (int)(50 * (1 - u * u)) - 20 + noise(x, y, 21, 6);
            uint32_t c = pack(130 + sh, 125 + sh, 120 + sh);
            if (y % 16 == 0) c = pack(70, 68, 66);
            spr_tex[1][y * TEX + x] = c;
        }
    }
    for (int y = 0; y < 14; y++)              /* lampada: cabo */
        for (int x = 31; x <= 32; x++) spr_tex[2][y * TEX + x] = pack(40, 40, 40);
    for (int y = 14; y < 46; y++) for (int x = 17; x < 48; x++) {   /* bulbo */
        double d = sqrt((x - 32.0) * (x - 32.0) + (y - 30.0) * (y - 30.0));
        if (d <= 15) {
            double t = 1 - d / 15;
            spr_tex[2][y * TEX + x] = pack(255, (int)(200 + 55 * t), (int)(80 + 150 * t));
        }
    }
}

/* ----------------------------------------------------------------------
 *  Mapa
 * ---------------------------------------------------------------------- */
static void box(int x0, int y0, int x1, int y1, int t) {
    for (int x = x0; x <= x1; x++) { map[y0][x] = (uint8_t)t; map[y1][x] = (uint8_t)t; }
    for (int y = y0; y <= y1; y++) { map[y][x0] = (uint8_t)t; map[y][x1] = (uint8_t)t; }
}
static void gap(int x0, int y0, int x1, int y1) {
    for (int y = y0; y <= y1; y++) for (int x = x0; x <= x1; x++) map[y][x] = 0;
}
static void add_sprite(double x, double y, int type) {
    if (nsprites < (int)(sizeof sprites / sizeof sprites[0]))
        sprites[nsprites++] = (Sprite){ x, y, type };
}

static void build_level(void) {
    memset(map, 0, sizeof map);
    box(0, 0, 23, 23, 1);                                  /* muralha externa */
    box(0, 0, 9, 8, 2);    gap(9, 4, 9, 5);   gap(4, 8, 5, 8);     /* sala A */
    box(14, 0, 23, 8, 3);  gap(14, 3, 14, 4); gap(18, 8, 19, 8);   /* sala B */
    box(0, 13, 10, 23, 2); gap(4, 13, 5, 13); gap(10, 18, 10, 19); /* sala C */
    box(13, 13, 23, 23, 1);gap(13, 18, 13, 19); gap(18, 13, 19, 13); /* sala D */
    map[10][18] = map[11][18] = map[10][19] = 4;           /* caixas no salao */
    for (int x = 3; x <= 6; x++)  map[17][x] = 4;          /* divisoria sala C */
    for (int y = 16; y <= 20; y++) map[y][17] = 3;         /* divisoria sala D */

    nsprites = 0;
    double barrels[][2] = {{3.5,10.5},{3.5,11.5},{21.5,11.5},{5.5,5.5},{17.5,5.5},{7.5,16.5},{19.5,16.5}};
    double pillars[][2] = {{8.5,10.5},{14.5,10.5},{11.5,5.5},{11.5,16.5}};
    double lamps[][2]   = {{2.5,2.5},{21.5,2.5},{2.5,20.5},{21.5,20.5},{12.5,12.5},{6.5,10.5}};
    for (size_t i = 0; i < sizeof barrels / sizeof barrels[0]; i++) add_sprite(barrels[i][0], barrels[i][1], 0);
    for (size_t i = 0; i < sizeof pillars / sizeof pillars[0]; i++) add_sprite(pillars[i][0], pillars[i][1], 1);
    for (size_t i = 0; i < sizeof lamps   / sizeof lamps[0];   i++) add_sprite(lamps[i][0],   lamps[i][1],   2);
}

static inline int map_at(int x, int y) {
    if (x < 0 || y < 0 || x >= MAP_W || y >= MAP_H) return 1;
    return map[y][x];
}

/* ----------------------------------------------------------------------
 *  Desenho 2D auxiliar
 * ---------------------------------------------------------------------- */
static void fill_rect(int x, int y, int w, int h, uint32_t c) {
    for (int j = y; j < y + h; j++) {
        if (j < 0 || j >= H) continue;
        for (int i = x; i < x + w; i++)
            if (i >= 0 && i < W) fb[j * W + i] = c;
    }
}

static const char *digits[10] = {
    "111101101101111", "010110010010111", "111001111100111", "111001111001111",
    "101101111001001", "111100111001111", "111100111101111", "111001001001001",
    "111101111101111", "111101111001111"
};
static void draw_number(int x, int y, int n, int sc, uint32_t c) {
    char buf[16];
    snprintf(buf, sizeof buf, "%d", n);
    for (const char *p = buf; *p; p++, x += 4 * sc) {
        const char *g = digits[*p - '0'];
        for (int r = 0; r < 5; r++) for (int q = 0; q < 3; q++)
            if (g[r * 3 + q] == '1') fill_rect(x + q * sc, y + r * sc, sc, sc, c);
    }
}

/* ----------------------------------------------------------------------
 *  Renderizacao 3D
 * ---------------------------------------------------------------------- */
static void render_floor_ceiling(const Player *p, double dx, double dy, double px, double py) {
    for (int y = H / 2 + 1; y < H; y++) {
        double rx0 = dx - px, ry0 = dy - py, rx1 = dx + px, ry1 = dy + py;
        double rowDist = (0.5 * H) / (y - H / 2);
        double fx = p->x + rowDist * rx0, fy = p->y + rowDist * ry0;
        double sx = rowDist * (rx1 - rx0) / W, sy = rowDist * (ry1 - ry0) / W;
        int s = shade_for(rowDist);
        uint32_t *frow = &fb[y * W];
        uint32_t *crow = &fb[(H - y - 1) * W];
        for (int x = 0; x < W; x++) {
            int tx = (int)(TEX * (fx - floor(fx))) & (TEX - 1);
            int ty = (int)(TEX * (fy - floor(fy))) & (TEX - 1);
            frow[x] = shade_px(floor_tex[ty * TEX + tx], s);
            crow[x] = shade_px(ceil_tex[ty * TEX + tx], s);
            fx += sx; fy += sy;
        }
    }
    for (int x = 0; x < W; x++) fb[(H / 2) * W + x] = pack(20, 20, 24);
}

static void render_walls(const Player *p, double dx, double dy, double px, double py) {
    for (int x = 0; x < W; x++) {
        double camX = 2.0 * x / W - 1.0;
        double rdx = dx + px * camX, rdy = dy + py * camX;
        int mx = (int)p->x, my = (int)p->y;
        double ddx = rdx == 0 ? 1e30 : fabs(1.0 / rdx);
        double ddy = rdy == 0 ? 1e30 : fabs(1.0 / rdy);
        int stepX, stepY, side = 0, hit = 0;
        double sdx, sdy;
        if (rdx < 0) { stepX = -1; sdx = (p->x - mx) * ddx; }
        else         { stepX = 1;  sdx = (mx + 1.0 - p->x) * ddx; }
        if (rdy < 0) { stepY = -1; sdy = (p->y - my) * ddy; }
        else         { stepY = 1;  sdy = (my + 1.0 - p->y) * ddy; }

        while (!hit) {
            if (sdx < sdy) { sdx += ddx; mx += stepX; side = 0; }
            else           { sdy += ddy; my += stepY; side = 1; }
            if (map_at(mx, my) > 0) hit = 1;
        }
        double perp = side == 0 ? sdx - ddx : sdy - ddy;
        if (perp < 0.01) perp = 0.01;
        zbuf[x] = perp;

        int lh = (int)(H / perp);
        int y0 = -lh / 2 + H / 2, y1 = lh / 2 + H / 2;
        double wallX = side == 0 ? p->y + perp * rdy : p->x + perp * rdx;
        wallX -= floor(wallX);
        int texX = (int)(wallX * TEX);
        if ((side == 0 && rdx > 0) || (side == 1 && rdy < 0)) texX = TEX - 1 - texX;

        const uint32_t *tex = wall_tex[map_at(mx, my)];
        int s = shade_for(perp);
        if (side == 1) s = s * 3 / 4;

        double step = (double)TEX / lh;
        int ys = y0 < 0 ? 0 : y0, ye = y1 >= H ? H - 1 : y1;
        double texPos = (ys - y0) * step;
        for (int y = ys; y <= ye; y++) {
            int texY = (int)texPos & (TEX - 1);
            texPos += step;
            fb[y * W + x] = shade_px(tex[texY * TEX + texX], s);
        }
    }
}

typedef struct { double dist; int idx; } SpriteOrder;
static int cmp_far_first(const void *a, const void *b) {
    double d = ((const SpriteOrder *)b)->dist - ((const SpriteOrder *)a)->dist;
    return (d > 0) - (d < 0);
}

static void render_sprites(const Player *p, double dx, double dy, double px, double py) {
    SpriteOrder ord[32];
    for (int i = 0; i < nsprites; i++) {
        double ex = sprites[i].x - p->x, ey = sprites[i].y - p->y;
        ord[i] = (SpriteOrder){ ex * ex + ey * ey, i };
    }
    qsort(ord, (size_t)nsprites, sizeof ord[0], cmp_far_first);

    double invDet = 1.0 / (px * dy - dx * py);
    for (int k = 0; k < nsprites; k++) {
        const Sprite *sp = &sprites[ord[k].idx];
        const SpriteType *st = &stypes[sp->type];
        double sx = sp->x - p->x, sy = sp->y - p->y;
        double tx = invDet * (dy * sx - dx * sy);
        double ty = invDet * (-py * sx + px * sy);
        if (ty <= 0.1) continue;

        int screenX = (int)((W / 2) * (1 + tx / ty));
        double unit = H / ty;                         /* altura de uma parede em px */
        int sh = (int)(unit * st->hw);
        if (sh < 1) continue;
        int bottom = (int)(H / 2 + unit / 2 - st->elev * unit);
        int top = bottom - sh;
        int left = screenX - sh / 2;
        int s = st->fullbright ? 256 : shade_for(sqrt(ord[k].dist));
        const uint32_t *tex = spr_tex[st->tex];

        for (int x = left; x < left + sh; x++) {
            if (x < 0 || x >= W || ty >= zbuf[x]) continue;
            int texX = (x - left) * TEX / sh;
            int ys = top < 0 ? 0 : top, ye = bottom > H ? H : bottom;
            for (int y = ys; y < ye; y++) {
                int texY = (y - top) * TEX / sh;
                uint32_t c = tex[texY * TEX + texX];
                if (c >> 24) fb[y * W + x] = shade_px(c, s);
            }
        }
    }
}

static void draw_weapon(const Player *p) {
    int by = H - HUD_H + 14 + (int)(sin(p->bob) * 3.0 * p->moving) +
             (int)(p->flash > 0 ? 4 : 0);
    int bx = W / 2 + (int)(cos(p->bob * 0.5) * 5.0 * p->moving);
    fill_rect(bx - 6, by - 58, 12, 34, pack(66, 66, 74));       /* cano */
    fill_rect(bx - 6, by - 58, 12, 3, pack(24, 24, 28));
    fill_rect(bx - 2, by - 55, 3, 31, pack(110, 110, 122));
    fill_rect(bx - 12, by - 28, 24, 22, pack(92, 92, 104));     /* ferrolho */
    fill_rect(bx - 12, by - 28, 24, 3, pack(155, 155, 168));
    fill_rect(bx + 8, by - 25, 4, 19, pack(60, 60, 68));
    fill_rect(bx - 10, by - 8, 20, 30, pack(190, 140, 110));    /* mao */
    fill_rect(bx - 10, by - 8, 20, 3, pack(150, 105, 80));
    fill_rect(bx + 6, by - 8, 4, 30, pack(160, 115, 88));
    if (p->flash > 0) {
        fill_rect(bx - 14, by - 82, 28, 24, pack(255, 180, 30));
        fill_rect(bx - 8, by - 77, 16, 16, pack(255, 245, 190));
    }
}

static void draw_hud(const Player *p) {
    int y = H - HUD_H;
    fill_rect(0, y, W, HUD_H, pack(52, 52, 58));
    fill_rect(0, y, W, 1, pack(120, 120, 130));
    fill_rect(0, y + 1, W, 1, pack(20, 20, 24));
    /* saude */
    fill_rect(10, y + 6, 12, 12, pack(190, 30, 30));
    fill_rect(14, y + 8, 4, 8, pack(240, 240, 240));
    fill_rect(12, y + 10, 8, 4, pack(240, 240, 240));
    draw_number(28, y + 7, p->health, 3, pack(235, 70, 60));
    /* municao */
    fill_rect(W - 92, y + 6, 6, 12, pack(230, 190, 40));
    fill_rect(W - 92, y + 4, 6, 3, pack(200, 120, 40));
    draw_number(W - 80, y + 7, p->ammo, 3, pack(240, 200, 60));
}

static void draw_minimap(const Player *p, double dx, double dy) {
    const int cs = 3, ox = 4, oy = 4;
    for (int y = 0; y < MAP_H; y++) for (int x = 0; x < MAP_W; x++) {
        uint32_t c = map[y][x] ? shade_px(wall_tex[map[y][x]][8 * TEX + 8], 200)
                               : pack(14, 14, 18);
        fill_rect(ox + x * cs, oy + y * cs, cs, cs, c);
    }
    for (int i = 0; i < nsprites; i++)
        fill_rect(ox + (int)(sprites[i].x * cs), oy + (int)(sprites[i].y * cs), 1, 1,
                  pack(240, 200, 60));
    for (int t = 0; t < 8; t++)
        fill_rect(ox + (int)((p->x + dx * t * 0.25) * cs),
                  oy + (int)((p->y + dy * t * 0.25) * cs), 1, 1, pack(255, 255, 255));
    fill_rect(ox + (int)(p->x * cs) - 1, oy + (int)(p->y * cs) - 1, 3, 3, pack(255, 40, 40));
}

static void render_frame(const Player *p, int show_map) {
    double dx = cos(p->ang), dy = sin(p->ang);
    double px = -dy * FOV_PLANE, py = dx * FOV_PLANE;   /* plano da camera (direita) */
    render_floor_ceiling(p, dx, dy, px, py);
    render_walls(p, dx, dy, px, py);
    render_sprites(p, dx, dy, px, py);
    draw_weapon(p);
    draw_hud(p);
    if (show_map) draw_minimap(p, dx, dy);
}

/* ----------------------------------------------------------------------
 *  Colisao e movimento
 * ---------------------------------------------------------------------- */
static int blocked(double x, double y) {
    const double r = 0.22;
    if (map_at((int)floor(x - r), (int)floor(y - r)) || map_at((int)floor(x + r), (int)floor(y - r)) ||
        map_at((int)floor(x - r), (int)floor(y + r)) || map_at((int)floor(x + r), (int)floor(y + r)))
        return 1;
    for (int i = 0; i < nsprites; i++) {
        const SpriteType *st = &stypes[sprites[i].type];
        if (!st->solid) continue;
        double ex = x - sprites[i].x, ey = y - sprites[i].y, rr = st->radius + 0.15;
        if (ex * ex + ey * ey < rr * rr) return 1;
    }
    return 0;
}
static void try_move(Player *p, double mx, double my) {
    if (!blocked(p->x + mx, p->y)) p->x += mx;      /* desliza nas paredes */
    if (!blocked(p->x, p->y + my)) p->y += my;
}

/* ----------------------------------------------------------------------
 *  Main
 * ---------------------------------------------------------------------- */
static int save_shot(const char *path) {
    SDL_Surface *s = SDL_CreateRGBSurfaceFrom(fb, W, H, 32, W * 4,
                                              0x00FF0000, 0x0000FF00, 0x000000FF, 0xFF000000);
    if (!s) { fprintf(stderr, "SDL: %s\n", SDL_GetError()); return 1; }
    int rc = SDL_SaveBMP(s, path);
    SDL_FreeSurface(s);
    if (rc) fprintf(stderr, "SDL: %s\n", SDL_GetError());
    return rc != 0;
}

int main(int argc, char **argv) {
    Player pl = { .x = 11.5, .y = 10.5, .ang = 0, .health = 100, .ammo = 50 };
    const char *shot = NULL;

    for (int i = 1; i < argc; i++) {
        if (!strcmp(argv[i], "--shot") && i + 1 < argc) shot = argv[++i];
        else if (!strcmp(argv[i], "--pos") && i + 3 < argc) {
            pl.x = atof(argv[++i]); pl.y = atof(argv[++i]);
            pl.ang = atof(argv[++i]) * M_PI / 180.0;
        } else {
            fprintf(stderr, "uso: %s [--shot arq.bmp] [--pos X Y GRAUS]\n", argv[0]);
            return 2;
        }
    }

    gen_textures();
    build_level();

    if (shot) {                       /* modo sem janela: salva um quadro */
        render_frame(&pl, 1);
        return save_shot(shot);
    }

    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        fprintf(stderr, "SDL_Init: %s\n", SDL_GetError());
        return 1;
    }
    SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "nearest");
    SDL_Window *win = SDL_CreateWindow("DoomLike", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                                       W * SCALE, H * SCALE, SDL_WINDOW_RESIZABLE);
    if (!win) { fprintf(stderr, "SDL_CreateWindow: %s\n", SDL_GetError()); return 1; }
    SDL_Renderer *ren = SDL_CreateRenderer(win, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (!ren) ren = SDL_CreateRenderer(win, -1, SDL_RENDERER_SOFTWARE);
    if (!ren) { fprintf(stderr, "SDL_CreateRenderer: %s\n", SDL_GetError()); return 1; }
    SDL_RenderSetLogicalSize(ren, W, H);
    SDL_Texture *tex = SDL_CreateTexture(ren, SDL_PIXELFORMAT_ARGB8888,
                                         SDL_TEXTUREACCESS_STREAMING, W, H);
    if (!tex) { fprintf(stderr, "SDL_CreateTexture: %s\n", SDL_GetError()); return 1; }
    SDL_SetRelativeMouseMode(SDL_TRUE);

    int running = 1, show_map = 1, frames = 0;
    double fps_timer = 0;
    Uint64 last = SDL_GetPerformanceCounter();
    const double freq = (double)SDL_GetPerformanceFrequency();

    while (running) {
        Uint64 now = SDL_GetPerformanceCounter();
        double dt = (now - last) / freq;
        last = now;
        if (dt > 0.1) dt = 0.1;

        SDL_Event e;
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT) running = 0;
            else if (e.type == SDL_KEYDOWN && !e.key.repeat) {
                if (e.key.keysym.sym == SDLK_ESCAPE) running = 0;
                else if (e.key.keysym.sym == SDLK_m) show_map = !show_map;
                else if (e.key.keysym.sym == SDLK_TAB)
                    SDL_SetRelativeMouseMode(SDL_GetRelativeMouseMode() ? SDL_FALSE : SDL_TRUE);
            } else if (e.type == SDL_MOUSEMOTION && SDL_GetRelativeMouseMode())
                pl.ang += e.motion.xrel * 0.0025;
        }

        const Uint8 *k = SDL_GetKeyboardState(NULL);
        if (k[SDL_SCANCODE_LEFT])  pl.ang -= 2.2 * dt;
        if (k[SDL_SCANCODE_RIGHT]) pl.ang += 2.2 * dt;

        double fwd = (k[SDL_SCANCODE_W] || k[SDL_SCANCODE_UP]) - (k[SDL_SCANCODE_S] || k[SDL_SCANCODE_DOWN]);
        double str = k[SDL_SCANCODE_D] - k[SDL_SCANCODE_A];
        double sp = (k[SDL_SCANCODE_LSHIFT] ? 4.5 : 2.6) * dt;
        double dx = cos(pl.ang), dy = sin(pl.ang);
        double len = sqrt(fwd * fwd + str * str);
        if (len > 0) { fwd /= len; str /= len; }
        try_move(&pl, (dx * fwd - dy * str) * sp, (dy * fwd + dx * str) * sp);

        pl.moving += ((len > 0 ? 1.0 : 0.0) - pl.moving) * fmin(1.0, dt * 8);
        if (len > 0) pl.bob += sp * 3.2;

        pl.cooldown -= dt;
        if (pl.flash > 0) pl.flash -= dt;
        int fire = k[SDL_SCANCODE_SPACE] || (SDL_GetMouseState(NULL, NULL) & SDL_BUTTON(1));
        if (fire && pl.cooldown <= 0 && pl.ammo > 0) {
            pl.ammo--; pl.flash = 0.08; pl.cooldown = 0.25;
        }

        render_frame(&pl, show_map);
        SDL_UpdateTexture(tex, NULL, fb, W * 4);
        SDL_RenderClear(ren);
        SDL_RenderCopy(ren, tex, NULL, NULL);
        SDL_RenderPresent(ren);

        frames++; fps_timer += dt;
        if (fps_timer >= 0.5) {
            char title[96];
            snprintf(title, sizeof title, "DoomLike - %.0f FPS - pos (%.1f, %.1f)",
                     frames / fps_timer, pl.x, pl.y);
            SDL_SetWindowTitle(win, title);
            frames = 0; fps_timer = 0;
        }
    }

    SDL_DestroyTexture(tex);
    SDL_DestroyRenderer(ren);
    SDL_DestroyWindow(win);
    SDL_Quit();
    return 0;
}
