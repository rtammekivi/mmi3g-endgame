#!/bin/ksh
sd=$1
export PATH=/bin:/usr/bin:/sbin:/usr/sbin:/proc/boot:$PATH
d=/HBpersistence/carplay
log=/tmp/carplay_identity.log
show() {
    if [ -f $sd/bin/showScreen ]; then
        $sd/bin/showScreen -t 8 $sd/lib/identity-$1.png
    fi
}
cpd=/mnt/efs-system/bin/cpd
put() {
    rm -f $d/$1.new
    cp $sd/$1 $d/$1.new && [ "$(cksum < $sd/$1)" = "$(cksum < $d/$1.new)" ] && chmod $2 $d/$1.new
}
{
    date
    [ -d $d ] || mkdir $d
    if ! [ -s $sd/certificate.p7b ] || ! [ -s $sd/identity.pk8 ]; then
        rc=missing
    elif ! [ -x $cpd ]; then
        rc=firmware
    elif ! $cpd -t $sd; then
        rc=invalid
    elif put certificate.p7b 644 && put identity.pk8 600 &&
        mv -f $d/certificate.p7b.new $d/certificate.p7b && mv -f $d/identity.pk8.new $d/identity.pk8; then
        rc=done
    else
        rc=fail
        rm -f $d/certificate.p7b.new $d/identity.pk8.new
    fi
    echo "identity: $rc"
    ls -l $d
} > $log 2>&1
show $rc
