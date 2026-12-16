COMPONENTS += adblink
adblink.out := adblink
ADBLINK_EFS_KEY ?= 1
FW_EXTRA += efs+:bin/adblink=$O/adblink/adblink
ifneq ($(ADBLINK_EFS_KEY),0)
FW_EXTRA += efs+:etc/adbkey=$O/adblink/adbkey \
            efs+:etc/adbkey.pub=$O/adblink/adbkey.pub
endif
$O/adblink/adbkey $O/adblink/adbkey.pub: $O/adblink/adblink ;
