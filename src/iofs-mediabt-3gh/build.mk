iofs-mediabt-3gh.fw := firmware/3gp-k0942/MU9498_efs-system_41/pss/pssbss/usr/lib/iofs-mediabt.so
ifneq ($(wildcard $(iofs-mediabt-3gh.fw)),)
COMPONENTS += iofs-mediabt-3gh
iofs-mediabt-3gh.out := iofs-mediabt.so
iofs-mediabt-3gh.deps := src/iofs-mediabt layout/iofs-mediabt.link layout/iofs-mediabt.strings layout/iofs-mediabt.imports \
    layout/iofs-mediabt.bodies tools/socheck.sh
$O/iofs-mediabt-3gh/iofs-mediabt.so: $(iofs-mediabt-3gh.fw)
FW_EXTRA += efs+:usr/sbin/iofs-mediabt.so=$O/iofs-mediabt-3gh/iofs-mediabt.so
else
.PHONY: iofs-mediabt-3gh
iofs-mediabt-3gh:
	@echo "iofs-mediabt-3gh: skipped, $(iofs-mediabt-3gh.fw) is not there"
endif
