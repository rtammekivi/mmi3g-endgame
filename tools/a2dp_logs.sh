#!/bin/ksh
sd=$1
export PATH=/bin:/usr/bin:/sbin:/usr/sbin:/proc/boot:$PATH
t=/fs/tmpfs/logcard.txt
{ date; echo "sd=$sd"; mount -u $sd; echo "mount -u rc=$?"; mount | grep $sd; ls -ld $sd; } >> $t 2>&1
if [ -f $sd/bin/showScreen ]; then
    $sd/bin/showScreen -t 3 $sd/lib/logs-run.png &
fi
n=1
while [ -d $sd/logs/$n ]; do
    n=$((n + 1))
done
d=$sd/logs/$n
mkdir $sd/logs >> $t 2>&1
mkdir $d >> $t 2>&1
echo "mkdir $d rc=$?" >> $t
cp /fs/tmpfs/*.txt $d/
cp /tmp/psslog* $d/
cp /tmp/mostlog.log $d/
cat /etc/version/ifs-root-version.txt > $d/version.txt
date > $d/date.txt
ls -l /HBpersistence > $d/hbpersistence.txt
sloginfo > $d/slog.txt 2>&1
pidin > $d/pidin.txt 2>&1
usb -vvv > $d/usb.txt 2>&1
pidin arg > $d/pidin_arg.txt 2>&1
{
    ls -l /dev/io-usb /dev/umass* /dev/hd* /dev/cam* /dev/usbPowerMonitor
    ls -l /fs /media /mnt
    mount
    df -k
} > $d/usb_mounts.txt 2>&1
echo done > $d/done.txt
if [ -f $sd/bin/showScreen ]; then
    wait
    if [ -f $d/done.txt ] && [ -f $d/slog.txt ]; then
        $sd/bin/showScreen -t 8 $sd/lib/logs-done.png
    else
        $sd/bin/showScreen -t 8 $sd/lib/logs-fail.png
    fi
fi
