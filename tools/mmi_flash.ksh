#!/bin/ksh
d=/mnt/persistence/endgame
img=$d/ifs-root.ifs
exec > $d/flash.log 2>&1
rm -f $d/ifs-root.cksum
set -- $(cksum < $img)
got="$1 $2"
want=$(cat $d/ifs-root.want)
if [ "$got" != "$want" ]; then
    echo "staged image is $got, expected $want"
    echo flash-failed
    exit 1
fi
if [ "$2" -gt 50855936 ]; then
    echo "image of $2 bytes runs past ifs-root"
    echo flash-failed
    exit 1
fi
n=1
while [ $n -le 3 ]; do
    echo "attempt $n"
    if /usr/bin/flashit -p /dev/fs0 -a 0x780000 -d -f $img; then
        echo "$want" > $d/ifs-root.cksum
        echo flash-done
        exit 0
    fi
    n=$((n + 1))
done
echo flash-failed
exit 1
