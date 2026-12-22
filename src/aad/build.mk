COMPONENTS += aad
aad.out := aad
aad.fw := hnav
$O/aad/aaudio $O/aad/iomplay $O/aad/vidctl $O/aad/vcapctl $O/aad/tlsbench: $O/aad/aad ;
$O/aad/28209.png $O/aad/28210.png $O/aad/28211.png: $O/aad/aad ;
ifeq ($(FW),hnav)
FW_EXTRA += efs+:bin/aad=$O/aad/aad efs+:bin/vcapctl=$O/aad/vcapctl efs+:bin/aaudio=$O/aad/aaudio
FW_EXTRA += $(foreach n,28209 28210 28211,efs+:lsd/images/HMIMediaEvolution/$n.png=$O/aad/$n.png)
endif
aad.deps := src/dspwatch/tsapi.c src/dspwatch/nvts.h src/adblink/aoa.h
