COMPONENTS += aad
aad.out := aad
$O/aad/iomplay $O/aad/vidctl $O/aad/aafeed: $O/aad/aad ;
FW_EXTRA += efs+:bin/aad=$O/aad/aad
