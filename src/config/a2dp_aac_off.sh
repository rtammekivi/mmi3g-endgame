#!/bin/ksh
rm -f /HBpersistence/a2dp_aac
test -a /HBpersistence/a2dp_aac && echo "failed" || echo "AAC off"
echo "Restart the MMI to apply"
