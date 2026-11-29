iofs-mediabt.fw := firmware/3gp-k0942/MU9498_efs-system_41/pss/pssbss/usr/lib/iofs-mediabt.so
ifneq ($(wildcard $(iofs-mediabt.fw)),)
COMPONENTS += iofs-mediabt
iofs-mediabt.out := iofs-mediabt.so
$O/iofs-mediabt/iofs-mediabt.so: $(iofs-mediabt.fw)
else
.PHONY: iofs-mediabt
iofs-mediabt:
	@echo "iofs-mediabt: skipped, $(iofs-mediabt.fw) is not there"
endif
