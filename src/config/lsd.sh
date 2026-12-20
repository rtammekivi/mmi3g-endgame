#!/bin/ksh

##
## Path setup:
##



## Java path setup:
export JAVA_HOME=/j9
export PATH=$JAVA_HOME/bin:$PATH

## TODO brauchen wir den TIMELOGGER ?
## Benchmark time logger:
TIMELOGGER=/usr/apps/bench/TimeLogger

##
## JVM general setup:
##

## Setup library paths for Java generally, J9 and system:
export LD_LIBRARY_PATH=.:/proc/boot:/lib:/lib/dll:/usr/lib:/usr/lib/dll:$JAVA_HOME/bin:/lsd
export EMP_PARAMS="xres=800,yres=480,disp=lvds,head=1,edid=/lsd/audi800x480_B2.edid"

VMOPTIONS="$VMOPTIONS -Djava.library.path=$LD_LIBRARY_PATH"
VMOPTIONS="$VMOPTIONS -Dcom.ibm.oti.vm.bootstrap.library.path=$LD_LIBRARY_PATH"

## JVM memory management parameters:
VMOPTIONS="$VMOPTIONS -Xmca8k -Xmco8k -Xmo16384k -Xmoi0 -Xmn512k -Xmx18432k"

##
## HMI framework setup:
##

(sleep 120 && route add default 10.0.96.1) &

## enable use of Iconextractor DSI
VMOPTIONS="$VMOPTIONS -DUseIconExtractor"

## configure Benchmark logging to slog
SLOG=Ext.Benchmark=3
if [ -e /HBpersistence/hmi_trace ]; then
    SLOG="$SLOG,App.Media.Main=6,App.Media.DSI=6,App.Media.HMI=5,App.Media.Audio=5,App.Bluetooth.Main=4,App.Tone.Main=6,App.Tone.HMI=6,App.Tone.DSISound=6,App.Tone.DSIAudio=6"
fi
VMOPTIONS="$VMOPTIONS -DSLOG=$SLOG"

## disable trace client connection
#
# depending on trace scope setting the trace client connection can have a severe performance impact
# for all profiling activities, the trace client connection should be disabled
#
VMOPTIONS="$VMOPTIONS -DNoTraceClient=true"

## TMC specific settings
VMOPTIONS="$VMOPTIONS -DNoTmcReadOut"
VMOPTIONS="$VMOPTIONS -DTmcWindowSize=15"

##
## JDSI specific settings:
##

VMOPTIONS="$VMOPTIONS -Djdsi.3SoftOSGi=true"
VMOPTIONS="$VMOPTIONS -Ddsi.debuglevel=2"
VMOPTIONS="$VMOPTIONS -Djdsi.noDispatcher"
VMOPTIONS="$VMOPTIONS -Ddsi.channel.priority=+1"
VMOPTIONS="$VMOPTIONS -Ddsi.decoder.priority=+1"
VMOPTIONS="$VMOPTIONS -Ddsi.maxPacketLength=16384"
VMOPTIONS="$VMOPTIONS -Ddsi.channel=msgpassing"

##
## Graphic adapter specific setup:
##
VMOPTIONS="$VMOPTIONS -Dshowcombi=true"

##
## Green engineering screens setup:
##

## definition directory for green engineering screens:
VMOPTIONS="$VMOPTIONS -Dde.audi.tghu.engineering.base_dir=/HBpersistence/engdefs"

VMOPTIONS="$VMOPTIONS -Dmedia.config.bt=installed"
## images reside in file-system
VMOPTIONS="$VMOPTIONS -DImageRoot=/lsd/images"

##
## Launch J9
##

## TODO brauchen wir den TIMELOGGER ?
$TIMELOGGER "Before J9 start"
if [ -x /lsd/lsd-j2c ]; then
    /lsd/lsd-j2c $VMOPTIONS -jxe:/lsd/lsd.jxe
    exit
fi
if [ -e /HBpersistence/j2c-once -o -e /HBpersistence/j2c-on ] && [ ! -e /HBpersistence/j2c-failed ]; then
    rm -f /HBpersistence/j2c-once
    J2C=
    i=0
    while [ -z "$J2C" -a $i -lt 60 ]; do
        for d in /mnt/persistence/j2c /fs/sd0/j2c /fs/sd1/j2c; do
            [ -z "$J2C" -a -x $d/lsd-j2c ] && J2C=$d
        done
        [ -z "$J2C" ] && sleep 1
        i=$((i + 1))
    done
    if [ -n "$J2C" ]; then
        $J2C/lsd-j2c $VMOPTIONS -jxe:/lsd/lsd.jxe > $J2C/lsd-j2c.log 2>&1
        echo "lsd-j2c exit $? $(date)" > /HBpersistence/j2c-failed
    fi
fi
j9 $VMOPTIONS -jxe:/lsd/lsd.jxe
