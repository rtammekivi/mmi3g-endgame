COMPONENTS += aad
aad.out := aad
$O/aad/aaudio $O/aad/iomplay $O/aad/vidctl $O/aad/aafeed $O/aad/vcapctl $O/aad/tlsbench: $O/aad/aad ;
FW_EXTRA += efs+:bin/aad=$O/aad/aad efs+:bin/vcapctl=$O/aad/vcapctl efs+:bin/aaudio=$O/aad/aaudio
aad.deps := src/dspwatch/tsapi.c src/dspwatch/nvts.h
