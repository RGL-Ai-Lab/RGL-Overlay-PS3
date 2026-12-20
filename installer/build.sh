#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
export PS3DEV=/home/rgl/rgl-devlab/ps3/ps3dev PSL1GHT=/home/rgl/rgl-devlab/ps3/ps3dev
export PATH="$PS3DEV/ppu/bin:$PS3DEV/bin:$PATH"
gfx=../backup-0.3.1/vendor/ps3gfx
mkdir -p dist build
ppu-objcopy --weaken-symbol=read_pad "$gfx/libps3gfx.a" build/libps3gfx-pad.a
ppu-ranlib build/libps3gfx-pad.a
ppu-g++ -std=gnu++20 -O2 -Wall -Wextra -mcpu=cell -mhard-float -I"$gfx" -I"$PS3DEV/ppu/include" installer.cpp build/libps3gfx-pad.a -L"$PS3DEV/ppu/lib" -lrsx -lgcm_sys -lio -lsysutil -lrt -llv2 -lm -o build/installer.elf
ppu-strip build/installer.elf -o build/installer-stripped.elf
sprxlinker build/installer-stripped.elf
make_self_npdrm build/installer-stripped.elf stage/USRDIR/EBOOT.BIN UP0001-RGLPO0001_00-0000000000000000
sfo --title 'RGL Overlay 1.0.8 Final' --appid RGLPO0001 -f "$PS3DEV/bin/sfo.xml" stage/PARAM.SFO
pkg --contentid UP0001-RGLPO0001_00-0000000000000000 stage/ "$PWD/dist/RGL-Overlay-1.0.8-Final.pkg"
sha256sum dist/*.pkg > dist/SHA256SUMS
