#!/bin/ksh
if test -a /HBpersistence/navmaps_off ; then
    echo "skipped: $*" >> /tmp/navmaps.log
    exit 0
fi
exec /mnt/efs-system/bin/vdev-logvolmgr "$@"
