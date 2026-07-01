export FREEDOM=/home/mzm/Applications/freedom

export SIFIVE_DIR="$FREEDOM/SiFive"
export FREEDOM_E_SDK="$SIFIVE_DIR/freedom-e-sdk-v20.08.00.00"
export FREEDOM_DEVICETREE_TOOLS="$FREEDOM_E_SDK/freedom-devicetree-tools/install"
export RISCV_PATH="$SIFIVE_DIR/riscv64-unknown-elf-toolchain-10.2.0-2020.12.8"
export OPENOCD_SCRIPTS="$SIFIVE_DIR/riscv-openocd-0.10.0-2020.12.1/share/openocd/scripts"
export UPLOAD="$SIFIVE_DIR/freedom-e-sdk-v20.08.00.00/scripts/upload"
export JLINK="$SIFIVE_DIR/jlink-6.80.1-2020.06.03/JLinkExe"

export PATH="$RISCV_PATH/bin:$SIFIVE_DIR/riscv-openocd-0.10.0-2020.12.1/bin:$SIFIVE_DIR/riscv-qemu-5.1.0-2020.08.1/bin:$SIFIVE_DIR/sdk-utilities-1.0.1-2020.12.1/bin:$FREEDOM_DEVICETREE_TOOLS/bin:$FREEDOM_E_SDK/scripts:$SIFIVE_DIR/jlink-6.80.1-2020.06.03:$PATH"
export LD_LIBRARY_PATH="/home/mzm/Applications/freedom/SiFive/jlink-6.80.1-2020.06.03:${LD_LIBRARY_PATH:-}"
