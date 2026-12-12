#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
original=$root/firmware/3gh-k0257/0257_6---5th_3_MU9308_ifs-root_41/mnt/ifs-root/usr/bin/vdev-flexgps
src=$root/src/vdev-flexgps
out=${1:?usage: build.sh <outdir>}
gen=$out/gen
image=$out/image
link=$root/layout/vdev-flexgps.link
bu=$BINUTILS_2_16_1
as=("$bu/gas/as-new" -little)
ld=$BINUTILS_2_17/ld/ld-new

rm -rf "$out"
mkdir -p "$out/units"
cd "$out"

cp "$link" link.txt
"$root/tools/fwasm.sh" "$original" vdev-flexgps link.txt "$out"
python3 "$root/tools/linkasm.py" "$image" "$gen" link.txt units
for u in units/unit*.s units/align.s; do
    "${as[@]}" --isa=sh4a --no-pad-sections -o "${u%.s}.o" "$u"
done

"$ld" -EL -m shlelf_nto -static -e 0x080400c0 -Map vdev-flexgps.map -o vdev-flexgps.ld units/align.o units/unit*.o
python3 "$root/tools/qnx_info.py" --paddr 0x0ce23000 --size 0x54000 --fill-bss --load-paddr \
    --usage "$src/vdev-flexgps.use" vdev-flexgps.ld vdev-flexgps NAME=vdev-flexgps \
    DATE=2010/07/02_08-41-27_UTC HOST=OEHHOBRUEGGMANN USER=OBrueggmann PLABEL=PL_qnx_vdev-flexgps_10265A \
    QNX_LABEL=RL_qnx_632_PSP3_09452A QNX_VERSION=632 GCC_VERSION=3.4.4
