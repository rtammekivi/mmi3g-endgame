COMPONENTS += NvDspCodecs
NvDspCodecs.out := NvDspCodecs.elf
NvDspCodecs.orig := 3gh-k0257/0257_6---5th_3_MU9308_efs-system_41/etc/NvDspCodecs.elf
NvDspCodecs.differs := H.264 Baseline up to 800 wide, src/NvDspCodecs/patches.txt
FW_EXTRA += efs+:etc/NvDspCodecs800.elf=$O/NvDspCodecs/NvDspCodecs800.elf
