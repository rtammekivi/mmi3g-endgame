COMPONENTS += adblink
adblink.out := adblink
ADBLINK_BIN ?= $O/adblink/adblink
FW_EXTRA += efs+:bin/adblink=$(ADBLINK_BIN)
