#!/bin/ksh
rm -f /HBpersistence/navmaps_off
test -a /HBpersistence/navmaps_off && echo "failed" || echo "Maps on"
echo "Restart the MMI to apply"
