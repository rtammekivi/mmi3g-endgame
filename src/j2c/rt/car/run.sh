#!/bin/ksh
cd "$(dirname "$0")" || exit 1
here=$PWD
export JAVA_HOME=/j9
export LD_LIBRARY_PATH=/proc/boot:/lib:/lib/dll:/usr/lib:/usr/lib/dll:/j9/bin
boot=${J9BOOT:-$here/boot.jar}
nice=${NICE:-nice -n 5}
j9="/j9/bin/j9 -jcl:foun10 -Xmx${J9MX:-8m} -Xbootclasspath:$boot -cp $here/tests.jar"
rm -rf results
mkdir results
uname -a > results/uname.txt
showmem > results/showmem.txt 2>&1
if [ $# -eq 0 ]; then
    for f in *.expected; do
        set -- "$@" "${f%.expected}"
    done
fi
crc() {
    set -- $(cksum < "$1")
    echo "$1"
}
pass=0
fail=0
for t in "$@"; do
    chmod +x $t
    J2C_STATS=1 $nice ./$t > results/$t.native 2> results/$t.native.err
    echo $? > results/$t.native.rc
    $nice $j9 $t > results/$t.j9 2> results/$t.j9.err
    echo $? > results/$t.j9.rc
    n=$(crc results/$t.native)
    j=$(crc results/$t.j9)
    e=$(crc $t.expected)
    nrc=$(cat results/$t.native.rc)
    jrc=$(cat results/$t.j9.rc)
    if [ "$n" = "$j" ] && [ "$nrc" = "$jrc" ]; then
        v=SAME
        pass=$((pass + 1))
    else
        v=DIFFERENT
        fail=$((fail + 1))
    fi
    [ "$n" = "$e" ] && x="matches JDK" || x="differs from JDK"
    echo "$v $t: native rc $nrc, j9 rc $jrc, native $x"
done
for t in "$@"; do
    if [ -s results/$t.native.err ] || [ -s results/$t.j9.err ]; then
        echo "--- $t native stderr"
        cat results/$t.native.err
        echo "--- $t j9 stderr"
        cat results/$t.j9.err
    fi
done
echo "$pass same, $fail different; outputs in $here/results"
