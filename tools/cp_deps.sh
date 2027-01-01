#!/usr/bin/env bash
set -euo pipefail

root=$(cd "$(dirname "$0")/.." && pwd)
cache=$root/.cache

fetch() {
    local dir=$cache/$1 repo=$2 rev=$3
    if [ "$(git -C "$dir" rev-parse HEAD 2>/dev/null)" != "$rev" ]; then
        rm -rf "$dir"
        git init -q "$dir"
        git -C "$dir" fetch -q --depth 1 "$repo" "$rev"
        git -C "$dir" checkout -q FETCH_HEAD
    fi
}

fetch bmw-cic-mmi https://github.com/wdijahah/bmw-cic-mmi.git bc395d9ae39124113efd65e2b0f1524db728eba4
fetch lwip https://github.com/lwip-tcpip/lwip.git 77dcd25a72509eb83f72b033d219b1d40cd8eb95
fetch monocypher https://github.com/LoupVaillant/Monocypher.git 0d85f98c9d9b0227e42cf795cb527dff372b40a4
