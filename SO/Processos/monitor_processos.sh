#!/bin/bash
#
# monitor_processos.sh
#
# Automatiza duas formas de ver processos que nascem/morrem rápido demais
# para o "ps aux" capturar.
#
# USO:
#   ./monitor_processos.sh strace   <caminho_do_programa>
#   ./monitor_processos.sh sistema  <caminho_do_programa>
#
# Modo "strace"  -> rastreia SÓ o programa informado e seus filhos (fork/clone/exit)
# Modo "sistema" -> ativa o process accounting do Linux, roda o programa,
#                   e mostra TODOS os processos que rodaram no sistema (lastcomm)

set -e

MODO="$1"
PROGRAMA="$2"

if [[ -z "$MODO" || -z "$PROGRAMA" ]]; then
    echo "Uso: $0 [strace|sistema] <caminho_do_programa>"
    echo ""
    echo "Exemplos:"
    echo "  $0 strace ./processos_portaveis"
    echo "  $0 sistema ./processos_portaveis"
    exit 1
fi

if [[ ! -x "$PROGRAMA" ]]; then
    echo "Erro: '$PROGRAMA' não existe ou não é executável."
    exit 1
fi

case "$MODO" in

  strace)
    if ! command -v strace &> /dev/null; then
        echo "strace não encontrado. Instalando..."
        sudo apt install -y strace
    fi

    LOG="log_processos_$(date +%Y%m%d_%H%M%S).txt"
    echo "Rastreando '$PROGRAMA' com strace (fork/clone/execve/exit)..."
    echo ""

    strace -f -tt -e trace=clone,fork,vfork,execve,exit_group -o "$LOG" "$PROGRAMA"

    echo ""
    echo "=== Log salvo em: $LOG ==="
    echo ""
    cat "$LOG"
    ;;

  sistema)
    if ! command -v lastcomm &> /dev/null; then
        echo "Pacote 'acct' não encontrado. Instalando..."
        sudo apt install -y acct
    fi

    echo "Ativando process accounting do sistema..."
    sudo accton on

    echo "Executando '$PROGRAMA'..."
    echo ""
    "$PROGRAMA"

    # pequena pausa para o kernel terminar de gravar os registros de accounting
    sleep 1

    echo ""
    echo "=== Processos registrados no sistema (mais recentes primeiro) ==="
    echo ""
    lastcomm | head -30

    echo ""
    read -r -p "Desativar accounting agora? (s/n) " RESP
    if [[ "$RESP" == "s" || "$RESP" == "S" ]]; then
        sudo accton off
        echo "Accounting desativado."
    else
        echo "Accounting continua ativo. Para desligar depois: sudo accton off"
    fi
    ;;

  *)
    echo "Modo inválido: '$MODO'. Use 'strace' ou 'sistema'."
    exit 1
    ;;

esac
