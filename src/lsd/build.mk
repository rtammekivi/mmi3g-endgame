COMPONENTS += lsd
lsd.out := lsd.jxe
lsd.deps := src/lsd-harman src/lsd-stubs
lsd.orig := ifs-root_41/mnt/ifs-root/lsd/lsd.jxe
lsd.differs := jar2jxe leaves bytes it never writes
VOLUME_POPUP := $(addsuffix .png,8604 8605 8606 8607 8608 8609 8610 8611 8612 8614 8615 8616 8617 8618 8619 9127 9128)
ifeq ($(FW),hnav)
FW_EXTRA += $(foreach f,$(VOLUME_POPUP),efs+:lsd/images/HMISystemEvolution/$f=src/lsd/images/HMISystemEvolution/$f)
else
VOLUME_POPUP += $(addsuffix .png,8620 8621 8622 8623 8624 8625 8626 8627 8628 8630 8631 8632 8633 8634 8635 8636 8637 8638)
FW_EXTRA += $(foreach f,$(VOLUME_POPUP),efs+:lsd/images/HMISystemBasic/$f=src/lsd/images/HMISystemBasic/$f)
endif
