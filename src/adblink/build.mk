COMPONENTS += adblink
adblink.out := adblink
adblink.fw := hnav
ADBLINK_BIN ?= $O/adblink/adblink
ifeq ($(FW),hnav)
FW_EXTRA += efs+:bin/adblink=$(ADBLINK_BIN)
endif
