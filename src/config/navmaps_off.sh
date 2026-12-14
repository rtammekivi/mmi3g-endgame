#!/bin/ksh
touch /HBpersistence/navmaps_off
test -a /HBpersistence/navmaps_off && echo "Maps off" || echo "failed"
echo "Restart the MMI to apply"
