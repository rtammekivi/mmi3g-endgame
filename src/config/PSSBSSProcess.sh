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
