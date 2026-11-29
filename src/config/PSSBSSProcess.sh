#!/bin/ksh

CFG=/mnt/efs-system/etc/pss.cfg
if test -a /HBpersistence/a2dp_pcm ; then
    CFG=/mnt/efs-system/etc/pss_pcm.cfg
fi
if test -a $CFG ; then 
    /usr/bin/PSSBSSProcess -f $CFG &
else
    /usr/bin/PSSBSSProcess -f /mnt/sss/general/pss.cfg &
fi

AVRCP=/mnt/efs-system/usr/sbin
if test -a /HBpersistence/a2dp_avrcp && test -a $AVRCP/iofs-mediabt.so ; then
    (
        cd /
        waitfor /dev/scp_pss 60
        LD_LIBRARY_PATH=$AVRCP:/usr/lib:/lib:/lib/dll:$LD_LIBRARY_PATH /sbin/io-fs-media -d mediabt,verbose=5
    ) &
fi
