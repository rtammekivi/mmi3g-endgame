#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
out=${1:?usage: build.sh <outdir>}
rm -rf "$out"
mkdir -p "$out/classes"
java -cp "$SUN_JDK_1_4_2/lib/tools.jar" com.sun.tools.javac.Main -nowarn -source 1.3 -target 1.3 \
    -bootclasspath "$root/out/build/lsd/lsd.jar" -d "$out/classes" "$root"/src/aa-hmi/mmi3gaa/hmi/*.java
(cd "$out/classes" && zip -qr ../mmi3gaa-hmi.jar mmi3gaa)
