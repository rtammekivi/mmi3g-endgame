#!/usr/bin/env bash
set -euo pipefail

root=$(cd "$(dirname "$0")/.." && pwd)
host=${MMI_HOST:-}
shell_port=${MMI_SHELL_PORT:-2333}
sh_port=${MMI_SH_PORT:-2334}
dir=$root/out/mmi
usage="usage: mmi.sh shell | run '<command>' | log | pull <path>... | relay
MMI_HOST is the phone (found among the Wi-Fi neighbours by its open relay port when unset); MMI_SHELL_PORT/MMI_SH_PORT the relay ports ($shell_port/$sh_port).
With adb forward from the laptop: MMI_HOST=localhost MMI_SHELL_PORT=2323 MMI_SH_PORT=2324."

if ! command -v socat > /dev/null || ! nc -h 2>&1 | grep -q -- '-N'; then
    exec nix shell --inputs-from "$root" nixpkgs#socat nixpkgs#netcat-openbsd -c "$0" "$@"
fi

find_phone() {
    local a
    for a in $(ip neigh | awk '$1 ~ /^[0-9]+\./ && $NF != "FAILED" {print $1}' | sort -u); do
        if nc -z -w1 "$a" "$shell_port" 2> /dev/null; then
            echo "$a"
            return
        fi
    done
    echo "no phone relay on port $shell_port among the Wi-Fi neighbours: run 'mmi relay' in Termux or set MMI_HOST" >&2
    exit 1
}

if [ -z "$host" ] && [ "${1:-}" != relay ]; then
    host=$(find_phone)
    echo "phone at $host" >&2
fi

run() {
    printf '%s\nexit\n' "$1" | nc "$host" "$sh_port"
}

case ${1:-} in
    shell)
        while :; do
            socat -,raw,echo=0 "tcp:$host:$shell_port" || true
            echo "-- disconnected, reconnecting in 2 s (Ctrl-C to stop)" >&2
            sleep 2
        done
        ;;
    run)
        run "${2:?$usage}"
        ;;
    log)
        d=$dir/$(date +%Y%m%d-%H%M%S)
        mkdir -p "$d"
        run 'sloginfo' > "$d/slog.txt"
        run 'pidin' > "$d/pidin.txt"
        run 'pidin arg' > "$d/pidin_arg.txt"
        run 'cat /tmp/adblink.log' > "$d/adblink.log"
        run 'cat /fs/tmpfs/*.txt' > "$d/tmpfs.txt"
        run 'cat /etc/version/ifs-root-version.txt' > "$d/version.txt"
        run 'ls -l /tmp /HBpersistence' > "$d/ls.txt"
        wc -c "$d"/*
        ;;
    pull)
        shift
        [ $# -gt 0 ] || { echo "$usage" >&2; exit 1; }
        mkdir -p "$dir"
        for p in "$@"; do
            run "cat '$p'" > "$dir/$(basename "$p")"
            echo "$dir/$(basename "$p"): $(wc -c < "$dir/$(basename "$p")") bytes"
        done
        ;;
    relay)
        cat <<EOF
# in Termux on the phone (pkg install socat netcat-openbsd):
termux-wake-lock
socat tcp-listen:$shell_port,fork,reuseaddr tcp:localhost:2323 &
socat tcp-listen:$sh_port,fork,reuseaddr tcp:localhost:2324 &
EOF
        ;;
    *)
        echo "$usage" >&2
        exit 1
        ;;
esac
