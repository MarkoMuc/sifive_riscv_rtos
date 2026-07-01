#!/bin/bash
set -euo pipefail

if [ "$#" -eq 0 ]; then
	echo "nothing was passed"
	exit 1
fi

newpath=$(realpath -m "$1")
mkdir -p "$newpath"
program_name=$(basename "$newpath")
sdk_path=/home/mzm/Applications/freedom/SiFive/freedom-e-sdk-v20.08.00.00

cd "$sdk_path"

make PROGRAM=empty \
	TARGET=sifive-hifive1-revb \
	STANDALONE_DEST="$newpath" \
	standalone

sed -i "s/^PROGRAM = .*/PROGRAM = $program_name/" "$newpath/Makefile"

if [ -f "$newpath/src/Makefile" ]; then
	sed -i "s/^PROGRAM ?= .*/PROGRAM ?= $program_name/" "$newpath/src/Makefile"
fi

if [ -f "$newpath/build.sh" ]; then
	sed -i "s|^HEX=.*|HEX=\"\$ROOT_DIR/src/debug/$program_name.hex\"|" "$newpath/build.sh"
fi
