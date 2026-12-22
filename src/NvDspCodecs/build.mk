COMPONENTS += NvDspCodecs
NvDspCodecs.out := NvDspCodecs.elf
NvDspCodecs.orig := efs-system_41/etc/NvDspCodecs.elf
NvDspCodecs.differs := H.264 Baseline up to 800 wide with an 800-wide NTSC video port, src/NvDspCodecs/patches.txt and patches-800.txt
NvDspCodecs.fw := hnav
$O/NvDspCodecs/NvDspCodecs720.elf: $O/NvDspCodecs/NvDspCodecs.elf ;
ifeq ($(FW),hnav)
FW_EXTRA += efs+:etc/NvDspCodecs720.elf=$O/NvDspCodecs/NvDspCodecs720.elf
endif
