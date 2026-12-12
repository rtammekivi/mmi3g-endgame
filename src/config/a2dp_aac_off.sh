#!/bin/ksh
touch /HBpersistence/a2dp_sbc
test -a /HBpersistence/a2dp_sbc && echo "AAC off" || echo "failed"
echo "Restart the MMI to apply"
