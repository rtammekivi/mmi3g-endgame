ifneq ($(wildcard $(iofs-mediabt.fw)),)
COMPONENTS += iofs-mediabt-3gh
iofs-mediabt-3gh.out := iofs-mediabt.so
iofs-mediabt-3gh.deps := src/iofs-mediabt layout/iofs-mediabt.link layout/iofs-mediabt.strings layout/iofs-mediabt.imports \
    layout/iofs-mediabt.bodies tools/socheck.sh
$O/iofs-mediabt-3gh/iofs-mediabt.so: $(iofs-mediabt.fw)
FW_EXTRA += efs+:usr/sbin/iofs-mediabt.so=$O/iofs-mediabt-3gh/iofs-mediabt.so
else
.PHONY: iofs-mediabt-3gh
iofs-mediabt-3gh:
	@echo "iofs-mediabt-3gh: skipped, $(iofs-mediabt.fw) is not there"
endif
