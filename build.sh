#!/bin/bash
set -euo pipefail

ROOT_DIR="$(cd "$(dirname "$0")" && pwd)"
PROGRAM="$(basename "$ROOT_DIR")"
SIFIVE_DIR="/home/mzm/Applications/freedom/SiFive"
FREEDOM_E_SDK="$SIFIVE_DIR/freedom-e-sdk-v20.08.00.00"
FREEDOM_DEVICETREE_TOOLS="$FREEDOM_E_SDK/freedom-devicetree-tools/install"
RISCV_PATH="$SIFIVE_DIR/riscv64-unknown-elf-toolchain-10.2.0-2020.12.8"
UPLOAD="$FREEDOM_E_SDK/scripts/upload"
JLINK="$SIFIVE_DIR/jlink-6.80.1-2020.06.03/JLinkExe"
export PATH="$FREEDOM_DEVICETREE_TOOLS/bin:$PATH"
export LD_LIBRARY_PATH="$SIFIVE_DIR/jlink-6.80.1-2020.06.03:${LD_LIBRARY_PATH:-}"
HEX="$ROOT_DIR/src/debug/$PROGRAM.hex"
UART_BAUD=115200
UART_PORT="/dev/ttyACM0"

flash=0
uart=0

usage() {
    printf 'Usage: %s [options]\n\n' "$0"
    printf 'Options:\n'
    printf '  -f, --flash          Flash after a successful build\n'
    printf '  -u, --uart           Read UART output after build/flash\n'
    printf '  -p, --port PORT      UART device path (default: %s)\n' "$UART_PORT"
    printf '  -b, --baud BAUD      UART baud rate (default: %s)\n' "$UART_BAUD"
    printf '  -h, --help           Show this help\n\n'
    printf 'Examples:\n'
    printf '  %s -f -u --port /dev/ttyACM1\n' "$0"
    printf '  %s --uart --port /dev/ttyACM1 --baud 115200\n' "$0"
}

read_uart() {
    if [ ! -e "$UART_PORT" ]; then
        echo "UART device does not exist: $UART_PORT" >&2
        exit 1
    fi

    echo "Reading UART output from $UART_PORT at $UART_BAUD baud. Press Ctrl-C to stop."
    stty -F "$UART_PORT" "$UART_BAUD" cs8 -cstopb -parenb -ixon -ixoff -crtscts raw -echo clocal
    cat "$UART_PORT"
}

while [ "$#" -gt 0 ]; do
    case "$1" in
        -f|--flash)
            flash=1
            shift
            ;;
        -u|--uart)
            uart=1
            shift
            ;;
        -p|--port)
            if [ "$#" -lt 2 ]; then
                echo "$1 requires a port path" >&2
                usage >&2
                exit 1
            fi
            UART_PORT="$2"
            shift 2
            ;;
        --port=*)
            UART_PORT="${1#*=}"
            shift
            ;;
        -b|--baud)
            if [ "$#" -lt 2 ]; then
                echo "$1 requires a baud rate" >&2
                usage >&2
                exit 1
            fi
            UART_BAUD="$2"
            shift 2
            ;;
        --baud=*)
            UART_BAUD="${1#*=}"
            shift
            ;;
        -h|--help)
            usage
            exit 0
            ;;
        *)
            echo "Unknown option: $1" >&2
            usage >&2
            exit 1
            ;;
    esac
done

cd "$ROOT_DIR"
make RISCV_PATH="$RISCV_PATH" software

if [ "$flash" -eq 1 ]; then
    if [ ! -f "$HEX" ]; then
        echo "HEX file not found: $HEX" >&2
        exit 1
    fi

    "$UPLOAD" --hex "$HEX" --jlink "$JLINK"
fi

if [ "$uart" -eq 1 ]; then
    read_uart
fi
