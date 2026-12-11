COMPONENTS += adblink
adblink.out := adblink
FW_EXTRA += efs+:bin/adblink=$O/adblink/adblink \
            efs+:etc/adbkey=$O/adblink/adbkey \
            efs+:etc/adbkey.pub=$O/adblink/adbkey.pub
$O/adblink/adbkey $O/adblink/adbkey.pub: $O/adblink/adblink ;
