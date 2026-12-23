#!/usr/bin/env bash
set -euo pipefail

root=$(cd "$(dirname "$0")/.." && pwd)
host=${MMI_HOST:-}
shell_port=${MMI_SHELL_PORT:-2333}
xfer_port=${MMI_XFER_PORT:-2336}
dir=$root/out/mmi
usage="usage: mmi.sh shell | run '<command>' | mark <text> | log | pull <path>... | push <local>... <remote> | bench [MB] [remote dir] | flash [--no-reboot] [fw dir] | relay | serve [port] | adb
MMI_HOST is the phone (found among the Wi-Fi neighbours by its open relay port when unset); MMI_SHELL_PORT/MMI_XFER_PORT the relay ports ($shell_port/$xfer_port).
With adb forward from the laptop: MMI_HOST=localhost MMI_SHELL_PORT=2323 MMI_XFER_PORT=2326."

if ! command -v socat > /dev/null || [[ $(nc -h 2>&1) != *-N* ]]; then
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

if [ -z "$host" ] && [ "${1:-}" != relay ] && [ "${1:-}" != serve ] && [ "${1:-}" != adb ]; then
    host=$(find_phone)
    echo "phone at $host" >&2
fi

now() {
    date +%s.%N
}

rate() {
    awk -v n="$1" -v t0="$2" -v t1="$(now)" 'BEGIN {t = t1 - t0; printf "%.1f s, %.0f KB/s", t, (t > 0 ? n / t / 1024 : 0)}'
}

unframe() {
    local reply=$1 out=$2 last tag status crc size msg total got
    last=$(tail -n 1 "$reply")
    read -r tag status crc size msg <<< "$last" || true
    total=$(stat -c %s "$reply")
    if [ "$tag" != adblink-end ] || [ $((size + ${#last} + 2)) -ne "$total" ]; then
        echo "truncated reply, $total bytes: $(head -c 200 "$reply")" >&2
        return 255
    fi
    got=$(head -c "$size" "$reply" | cksum)
    if [ "$got" != "$crc $size" ]; then
        echo "checksum mismatch: received $got, adblink sent $crc $size" >&2
        return 255
    fi
    if [ "$out" = - ]; then
        head -c "$size" "$reply"
    else
        head -c "$size" "$reply" > "$out"
    fi
    [ -z "$msg" ] || echo "$msg" >&2
    return "$status"
}

request() {
    local line=$1 out=$2 tmp rc=0
    tmp=$(mktemp)
    printf '%s\n' "$line" | nc "$host" "$xfer_port" > "$tmp" || true
    unframe "$tmp" "$out" || rc=$?
    rm -f "$tmp"
    return $rc
}

run() {
    request "exec $1" -
}

pull() {
    local p=$1 f=$2 t0 rc=0
    t0=$(now)
    request "pull $p" "$f" || rc=$?
    if [ $rc -eq 0 ]; then
        echo "$f: $(stat -c %s "$f") bytes, cksum ok, $(rate "$(stat -c %s "$f")" "$t0")"
    else
        echo "$p: pull failed ($rc)" >&2
    fi
    return $rc
}

push() {
    local src=$1 dst=$2 mode=${3:-} crc size reply t0 snap
    if [ ! -f "$src" ]; then
        echo "$src: not a file" >&2
        return 1
    fi
    snap=$(mktemp)
    cp "$src" "$snap"
    read -r crc size < <(cksum < "$snap")
    [ -n "$mode" ] || mode=$(stat -c %a "$src")
    t0=$(now)
    reply=$({ printf 'push %s %s %s %s\n' "$size" "$crc" "$mode" "$dst"; cat "$snap"; } | nc "$host" "$xfer_port") || true
    rm -f "$snap"
    if [ "$reply" = "ok $crc $size" ]; then
        echo "$dst: $size bytes, cksum $crc ok, $(rate "$size" "$t0")"
    else
        echo "$dst: push failed: ${reply:-no reply}" >&2
        return 1
    fi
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
    mark)
        shift
        text=$(printf '%s ' "$@" | tr -cd 'A-Za-z0-9 ._-')
        [ -n "${text// }" ] || { echo "$usage" >&2; exit 1; }
        run "echo 'mark ${text% }' >> /tmp/mostlog.log"
        ;;
    log)
        d=$dir/$(date +%Y%m%d-%H%M%S)
        mkdir -p "$d"
        run 'sloginfo' > "$d/slog.txt" || true
        run 'pidin' > "$d/pidin.txt" || true
        run 'pidin arg' > "$d/pidin_arg.txt" || true
        request 'pull /tmp/adblink.log' "$d/adblink.log" || true
        run 'cat /fs/tmpfs/*.txt' > "$d/tmpfs.txt" || true
        request 'pull /etc/version/ifs-root-version.txt' "$d/version.txt" || true
        run 'ls -l /tmp /HBpersistence' > "$d/ls.txt" || true
        wc -c "$d"/*
        ;;
    pull)
        shift
        [ $# -gt 0 ] || { echo "$usage" >&2; exit 1; }
        mkdir -p "$dir"
        rc=0
        for p in "$@"; do
            pull "$p" "$dir/$(basename "$p")" || rc=1
        done
        exit $rc
        ;;
    push)
        shift
        [ $# -ge 2 ] || { echo "$usage" >&2; exit 1; }
        dst=${*: -1}
        set -- "${@:1:$#-1}"
        if [ $# -gt 1 ] && [ "${dst%/}" = "$dst" ]; then
            echo "several files need a remote directory ending in /" >&2
            exit 1
        fi
        rc=0
        for src in "$@"; do
            if [ "${dst%/}" != "$dst" ]; then
                push "$src" "$dst$(basename "$src")" || rc=1
            else
                push "$src" "$dst" || rc=1
            fi
        done
        exit $rc
        ;;
    bench)
        mb=${2:-8}
        rdir=${3:-/tmp}
        tmp=$(mktemp -d)
        trap 'rm -rf "$tmp"' EXIT
        head -c $((mb * 1048576)) /dev/urandom > "$tmp/mmi-bench"
        echo "$mb MB laptop -> MMI /dev/null (link only):"
        push "$tmp/mmi-bench" /dev/null
        echo "$mb MB laptop -> MMI $rdir (write, fsync, read back):"
        push "$tmp/mmi-bench" "$rdir/mmi-bench"
        echo "$mb MB MMI $rdir -> laptop:"
        pull "$rdir/mmi-bench" "$tmp/back"
        cmp "$tmp/mmi-bench" "$tmp/back" && echo "round trip identical"
        run "rm $rdir/mmi-bench"
        ;;
    flash)
        shift
        reboot=1
        if [ "${1:-}" = --no-reboot ]; then
            reboot=0
            shift
        fi
        fw=${1:-$root/out/build-hnav/fw}
        ifs=$fw/card/MU9308/ifs-root/41/default/ifs-root.ifs
        build=$fw/efs/efs.build
        stage=/mnt/persistence/endgame
        [ -f "$ifs" ] && [ -f "$build" ] || { echo "$fw: no make fw output" >&2; exit 1; }
        [ "$(head -c 4 "$ifs" | od -An -tx1 | tr -d ' \n')" = eb7eff00 ] || { echo "$ifs: not an IFS image" >&2; exit 1; }
        [ "$(stat -c %s "$ifs")" -le 50855936 ] || { echo "$ifs: larger than ifs-root" >&2; exit 1; }
        tmp=$(mktemp -d)
        trap 'rm -rf "$tmp"' EXIT
        changed=0

        cksum < "$ifs" > "$tmp/want"
        if [ "$(run "cat $stage/ifs-root.cksum" 2> /dev/null)" = "$(cat "$tmp/want")" ]; then
            echo "ifs-root: already flashed"
        else
            run "mkdir $stage" > /dev/null 2>&1 || true
            push "$ifs" "$stage/ifs-root.ifs"
            push "$tmp/want" "$stage/ifs-root.want"
            push "$root/tools/mmi_flash.ksh" "$stage/flash.ksh"
            run "ksh $stage/flash.ksh < /dev/null > /dev/null 2>&1 &"
            echo "ifs-root: flashing, keep the ignition on"
            t0=$(now)
            while :; do
                sleep 5
                log=$(run "cat $stage/flash.log" 2> /dev/null) || true
                case $log in
                    *flash-done*)
                        echo "ifs-root: flashed and verified, $(rate "$(stat -c %s "$ifs")" "$t0")"
                        break
                        ;;
                    *flash-failed*)
                        echo "$log" >&2
                        echo "ifs-root: flash failed; not restarted, the unit runs from RAM until the next restart" >&2
                        exit 1
                        ;;
                esac
                if [ "$(awk -v t0="$t0" -v t1="$(now)" 'BEGIN {print int(t1 - t0)}')" -gt 1200 ]; then
                    echo "ifs-root: no result after 20 min, see $stage/flash.log" >&2
                    exit 1
                fi
            done
            changed=1
        fi

        sed -n 's/^\[type=file [^]]*perms=\([0-7]*\)[^]]*\] \([^=]*\)=\(.*\)$/\1 \2 \3/p' "$build" > "$tmp/files"
        cut -d' ' -f2 "$tmp/files" | split -l 20 - "$tmp/chunk."
        for c in "$tmp"/chunk.*; do
            run "cd /mnt/efs-system && cksum $(tr '\n' ' ' < "$c")" 2> /dev/null || true
        done | awk 'NF == 3 && $1 ~ /^[0-9]+$/ {print $3, $1, $2}' > "$tmp/car"
        declare -A car
        while read -r p c n; do
            car[$p]="$c $n"
        done < "$tmp/car"
        n=0
        while read -r mode p src; do
            [ "$(cksum < "$src")" != "${car[$p]:-}" ] || continue
            if [ $n -eq 0 ]; then
                run 'mount -uw /mnt/efs-system'
            fi
            [ -n "${car[$p]:-}" ] || run "mkdir /mnt/efs-system/$(dirname "$p")" > /dev/null 2>&1 || true
            push "$src" "/mnt/efs-system/$p" "$mode"
            [ "$p" != mme/db/mme_data.sql ] || run ': > /HBpersistence/rm_qdb_backup_flag'
            n=$((n + 1))
        done < "$tmp/files"
        echo "efs-system: $n of $(wc -l < "$tmp/files") files replaced"
        [ $n -eq 0 ] || changed=1

        if [ $changed -eq 0 ]; then
            echo "nothing to do"
        elif [ $reboot -eq 1 ]; then
            run '(sleep 2; shutdown) < /dev/null > /dev/null 2>&1 &'
            echo "restarting"
        fi
        ;;
    relay)
        cat <<EOF
# in Termux on the phone (pkg install socat netcat-openbsd):
termux-wake-lock
socat tcp-listen:$shell_port,fork,reuseaddr tcp:localhost:2323 &
socat tcp-listen:2334,fork,reuseaddr tcp:localhost:2324 &
socat tcp-listen:$xfer_port,fork,reuseaddr tcp:localhost:2326 &
EOF
        ;;
    serve)
        port=${2:-8337}
        for ip in $(ip -4 -o addr show scope global | awk '{sub(/\/.*/, "", $4); print $4}'); do
            echo "phone: mmi update $ip:$port"
        done
        exec python3 -m http.server --directory "$root/tools/termux" "$port"
        ;;
    adb)
        adb=adb
        command -v adb > /dev/null || adb="nix shell --inputs-from $root nixpkgs#android-tools -c adb"
        $adb push "$root/tools/termux/mmi" "$root/tools/termux/install.sh" /sdcard/Download/mmi/
        echo "phone, in Termux: sh /sdcard/Download/mmi/install.sh"
        ;;
    *)
        echo "$usage" >&2
        exit 1
        ;;
esac
