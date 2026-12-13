COMPONENTS += aad
aad.out := aad
$O/aad/iomplay $O/aad/vidctl $O/aad/aafeed $O/aad/vcapctl: $O/aad/aad ;
FW_EXTRA += efs+:bin/aad=$O/aad/aad efs+:bin/vcapctl=$O/aad/vcapctl
aad.deps := src/dspwatch/tsapi.c src/dspwatch/nvts.h
