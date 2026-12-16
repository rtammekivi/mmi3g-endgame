COMPONENTS += adblink
adblink.out := adblink
ADBLINK_EFS_KEY ?= 1
ADBLINK_BIN ?= $O/adblink/adblink
FW_EXTRA += efs+:bin/adblink=$(ADBLINK_BIN)
ifneq ($(ADBLINK_EFS_KEY),0)
FW_EXTRA += efs+:etc/adbkey=$O/adblink/adbkey \
            efs+:etc/adbkey.pub=$O/adblink/adbkey.pub
endif
$O/adblink/adbkey $O/adblink/adbkey.pub: $O/adblink/adblink ;
