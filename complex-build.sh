#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT_DIR="$SCRIPT_DIR"
if [ -d "$PWD/src" ] && [ -d "$PWD/bsp" ]; then
    ROOT_DIR="$PWD"
fi
SIFIVE_DIR="/home/mzm/Applications/freedom/SiFive"
FREEDOM_E_SDK="$SIFIVE_DIR/freedom-e-sdk-v20.08.00.00"
RISCV_PATH="$SIFIVE_DIR/riscv64-unknown-elf-toolchain-10.2.0-2020.12.8"
RISCV_OPENOCD_PATH="$SIFIVE_DIR/riscv-openocd-0.10.0-2020.12.1"
QEMU_PATH="$SIFIVE_DIR/riscv-qemu-5.1.0-2020.08.1"
JLINK_PATH="$SIFIVE_DIR/jlink-6.80.1-2020.06.03"

export PATH="$RISCV_PATH/bin:$RISCV_OPENOCD_PATH/bin:$QEMU_PATH/bin:$JLINK_PATH:$PATH"
export LD_LIBRARY_PATH="$JLINK_PATH:${LD_LIBRARY_PATH:-}"

PROGRAM=""
TARGET=""
program_set=false
target_set=false

load_project_defaults() {
    local make_program=""
    local make_target=""

    if [ -f "$ROOT_DIR/Makefile" ]; then
        make_program="$(sed -n 's/^PROGRAM[[:space:]]*=[[:space:]]*//p' "$ROOT_DIR/Makefile" | head -n 1)"
        make_target="$(sed -n 's/^TARGET[[:space:]]*=[[:space:]]*//p' "$ROOT_DIR/Makefile" | head -n 1)"
    fi

    if ! "$program_set"; then
        PROGRAM="$(basename "$ROOT_DIR")"
        if [ -n "$make_program" ]; then
            PROGRAM="$make_program"
        fi
    fi

    if ! "$target_set"; then
        TARGET="sifive-hifive1-revb"
        if [ -n "$make_target" ]; then
            TARGET="$make_target"
        fi
    fi
}

load_project_defaults

action=software

usage() {
    cat <<EOF
Usage: $0 [options]

Options:
  -f, --flash          Build and flash using Freedom E SDK's upload target
  -d, --debug          Build and start Freedom E SDK's debug target
  -s, --simulate       Build and run Freedom E SDK's simulate target
  -C, --project-dir DIR
                       Project directory, default: current dir if it has src/ and bsp/,
                       otherwise the directory containing this script
  -p, --program NAME   Program name, default: $PROGRAM
  -t, --target NAME    Target BSP, default: $TARGET
  -h, --help           Show this help

Examples:
  $0
  $0 -C ~/Code/riscv-workshop/riscv-gpio --flash
  $0 --flash
  $0 --debug
  $0 --simulate --target qemu-sifive-e31
EOF
}

while [ "$#" -gt 0 ]; do
    case "$1" in
        -f|--flash)
            action=upload
            shift
            ;;
        -d|--debug)
            action=debug
            shift
            ;;
        -s|--simulate)
            action=simulate
            shift
            ;;
        -p|--program)
            if [ "$#" -lt 2 ]; then
                echo "$1 requires a program name" >&2
                usage >&2
                exit 1
            fi
            PROGRAM="$2"
            program_set=true
            shift 2
            ;;
        -C|--project-dir)
            if [ "$#" -lt 2 ]; then
                echo "$1 requires a project directory" >&2
                usage >&2
                exit 1
            fi
            ROOT_DIR="$(cd "$2" && pwd)"
            shift 2
            ;;
        --project-dir=*)
            ROOT_DIR="$(cd "${1#*=}" && pwd)"
            shift
            ;;
        --program=*)
            PROGRAM="${1#*=}"
            program_set=true
            shift
            ;;
        -t|--target)
            if [ "$#" -lt 2 ]; then
                echo "$1 requires a target name" >&2
                usage >&2
                exit 1
            fi
            TARGET="$2"
            target_set=true
            shift 2
            ;;
        --target=*)
            TARGET="${1#*=}"
            target_set=true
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

load_project_defaults

TARGET_ROOT="$ROOT_DIR"
BSP_DIR="$ROOT_DIR/bsp"
case "$TARGET" in
    qemu-*|spike)
        TARGET_ROOT="$FREEDOM_E_SDK"
        BSP_DIR="$FREEDOM_E_SDK/bsp/$TARGET"
        ;;
esac

make -C "$FREEDOM_E_SDK" \
    PROGRAM_ROOT="$ROOT_DIR" \
    TARGET_ROOT="$TARGET_ROOT" \
    BSP_DIR="$BSP_DIR" \
    SRC_DIR="$ROOT_DIR/src" \
    PROGRAM="$PROGRAM" \
    TARGET="$TARGET" \
    RISCV_PATH="$RISCV_PATH" \
    RISCV_OPENOCD_PATH="$RISCV_OPENOCD_PATH" \
    "$action"
