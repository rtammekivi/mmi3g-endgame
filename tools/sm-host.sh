#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/.." && pwd)
classes=${SM_CLASSES:-$root/out/lsd/classes}
out=$root/out/sm-host
for d in ${classes//:/ }; do
    [ -d "$d" ] || { echo "sm-host: no $d, build lsd first" >&2; exit 1; }
done
rm -rf "$out"
mkdir -p "$out"
javac -nowarn -cp "$classes" -d "$out" $(find "$root/tools/sm-host" -name '*.java')
java -Xverify:none -cp "$out:$classes:$root/out/lsd/lib.jar" de.audi.tghu.smi.SmTest "$@"
java -Xverify:none -cp "$out:$classes:$root/out/lsd/lib.jar" de.audi.tghu.smi.CombiTest
java -Xverify:none -cp "$out:$classes:$root/out/lsd/lib.jar" de.audi.tghu.settings.app.GpsTimeTest
