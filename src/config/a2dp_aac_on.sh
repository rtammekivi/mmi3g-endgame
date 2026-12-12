#!/bin/ksh
touch /HBpersistence/a2dp_aac
test -a /HBpersistence/a2dp_aac && echo "AAC on" || echo "failed"
echo "Restart the MMI to apply"
