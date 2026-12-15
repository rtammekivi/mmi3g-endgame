COMPONENTS += NvDspCodecs
NvDspCodecs.out := NvDspCodecs.elf
NvDspCodecs.orig := 3gh-k0257/0257_6---5th_3_MU9308_efs-system_41/etc/NvDspCodecs.elf
NvDspCodecs.differs := H.264 Baseline up to 800 wide with an 800-wide NTSC video port, src/NvDspCodecs/patches.txt and patches-800.txt
$O/NvDspCodecs/NvDspCodecs720.elf: $O/NvDspCodecs/NvDspCodecs.elf ;
FW_EXTRA += efs+:etc/NvDspCodecs720.elf=$O/NvDspCodecs/NvDspCodecs720.elf
