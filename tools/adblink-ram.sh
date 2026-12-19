#!/bin/sh
new=${1:-/fs/tmpfs/adblink}
test $# -gt 0 && shift
extra="$*"
old=/mnt/efs-system/bin/adblink
args="-r 2323=pty -r 2324=sh -r 2325=23 -r 2326=xfer -f 37005=tcp:5277"
log=/tmp/adblink.log

trap '' HUP PIPE
exec >> /tmp/adblink-ram.log 2>&1 < /dev/null
test -x $new || { echo "$new is not an executable" ; exit 1 ; }

pid= ; loop=
for w in $(pidin -p adblink -F "%a %e") ; do
    case $w in
    *[!0-9]*) ;;
    *) if test -z "$pid" ; then pid=$w ; elif test -z "$loop" ; then loop=$w ; fi ;;
    esac
done
echo "adblink is process $pid, started by $loop"
test -n "$pid" && test -n "$loop" || { echo "no running adblink found, nothing changed" ; exit 1 ; }
case "$(pidin -p $loop -F %N)" in
*sh*) ;;
*) echo "process $loop is not the start loop's shell, nothing changed" ; exit 1 ;;
esac

kill -9 $loop
kill -9 $pid
sleep 1
cd /tmp
export PATH=/proc/boot:/bin:/usr/bin:/sbin:/usr/sbin:/mnt/efs-system/bin:/mnt/efs-system/usr/bin
export TERM=vt100 HOME=/tmp
echo "adblink-ram: start loop $loop and adblink $pid stopped, starting $new $extra" >> $log
$new $args $extra >> $log 2>&1
echo "adblink-ram: $new exited: $?, back to $old" >> $log
while true ; do
    waitfor /dev/io-usb/io-usb 120
    $old $args >> $log 2>&1
    echo "adblink exited: $?" >> $log
    sleep 5
done
