#!/bin/ksh
rm -f /HBpersistence/a2dp_sbc /HBpersistence/a2dp_aac
test -a /HBpersistence/a2dp_sbc && echo "failed" || echo "AAC on"
echo "Restart the MMI to apply"
