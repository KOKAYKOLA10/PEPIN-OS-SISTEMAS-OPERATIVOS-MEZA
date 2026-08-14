#!/usr/bin/env bash
# CAPITULO_25/demo.sh

set -u
DIR="$(cd "$(dirname "$0")" && pwd)"
KERN="$DIR/kern/kernel"
DISK="$DIR/disk.img"
OUT="$DIR/demo_log.txt"

if [ ! -f "$KERN" ] || [ ! -f "$DISK" ]; then
  echo "FALLO: no encuentro kern/kernel o disk.img en $DIR"
  exit 1
fi

FIFO="$(mktemp -u /tmp/pepin_demo.XXXXXX)"
mkfifo "$FIFO"

(
  sleep 5
  printf 'cat /foo.txt\n'
  sleep 2
  printf 'ls /bin\n'
  sleep 2
) >"$FIFO" &


timeout 20 script -q -c "qemu-system-i386 -display curses -kernel \"$KERN\" -drive format=raw,file=\"$DISK\",if=ide < \"$FIFO\"" "$OUT" >/dev/null 2>&1
rm -f "$FIFO"
pkill -f "qemu-system-i386 -display" 2>/dev/null


tr -d '\0' < "$OUT" | sed 's/\x1b\[[0-9;]*m//g; s/\x1b\[[0-9;?]*[a-zA-Z]//g' > "${OUT}.txt"

check() {
  if grep -qi "$2" "${OUT}.txt"; then
    echo "  [ CORRECTO ] $1"
  else
    echo "  [  FALLO   ] $1  (no encontrado: \"$2\")"
  fi
}

echo
echo "==== VEREDICTO CAPITULO XXV (Pepin OS) ===="
check "Arranque del kernel (boot + montar ext2)"   "Mount root partition (ext2fs)"
check "Sistema de señales activo"                   "sys_sigaction"
check "Shell funcional (prompt minishell)"          "minishell>"
check "cat lee /foo.txt"                            "Hola desde Pepin OS - Capitulo XXV"
echo
echo "Revisa en el log que 'ls /bin' liste: sh cat kill task1 task2"
echo "Log completo en: ${OUT}.txt"
echo "==============================================================="
