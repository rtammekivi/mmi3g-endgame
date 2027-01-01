#!/bin/ksh

if test -a /HBpersistence/mme_early ; then
    /usr/bin/srv-starter-ClientQNX -p 7 -e > /tmp/mme_early.log 2>&1 &
fi

if test -a /HBpersistence/aa_bootlog ; then
    (
        sleep 5
        sloginfo > /tmp/boot-slog-1.txt 2>&1
        sleep 40
        sloginfo > /tmp/boot-slog-2.txt 2>&1
    ) &
fi

CFG=/mnt/efs-system/etc/pss_aac.cfg
if test -a /HBpersistence/a2dp_sbc || ! test -a $CFG ; then
    CFG=/mnt/efs-system/etc/pss.cfg
fi
if test -a /HBpersistence/pss_monitor && test -a ${CFG%.cfg}_mon.cfg ; then
    CFG=${CFG%.cfg}_mon.cfg
fi
if test -a $CFG ; then 
    /usr/bin/PSSBSSProcess -f $CFG &
else
    /usr/bin/PSSBSSProcess -f /mnt/sss/general/pss.cfg &
fi

if test -x /mnt/efs-system/bin/adblink ; then
    (
        test -a /dev/ptyp0 || /sbin/devc-pty &
        cd /tmp
        export PATH=/proc/boot:/bin:/usr/bin:/sbin:/usr/sbin:/mnt/efs-system/bin:/mnt/efs-system/usr/bin
        export TERM=vt100 HOME=/tmp
        while true ; do
            waitfor /dev/io-usb/io-usb 120
            /mnt/efs-system/bin/adblink -r 2323=pty -r 2324=sh -r 2325=23 -r 2326=xfer -f 37005=tcp:5277 >> /tmp/adblink.log 2>&1
            echo "adblink exited: $?" >> /tmp/adblink.log
            sleep 5
        done
    ) &
fi

if test -x /mnt/efs-system/bin/cpd ; then
    (
        cd /tmp
        waitfor /dev/io-usb/io-usb 120
        while true ; do
            if ! test -a /tmp/cpd.hold && ! test -a /HBpersistence/aa_off ; then
                /mnt/efs-system/bin/cpd > /tmp/cpd.log 2>&1
                echo "cpd exited: $?" >> /tmp/cpd.log
                cp /tmp/cpd.log /tmp/cpd.last.log
            fi
            sleep 2
        done
    ) &
fi

if test -x /mnt/efs-system/bin/aad ; then
    (
        cd /tmp
        while true ; do
            if ! test -a /tmp/aad.hold && ! test -a /HBpersistence/aa_off ; then
                /mnt/efs-system/bin/aad -v -C 2 -W 0 -n 6 > /tmp/aad.log 2>&1
                echo "aad exited: $?" >> /tmp/aad.log
            fi
            sleep 5
        done
    ) &
fi
