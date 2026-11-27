/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.carcomfort;

import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.carcomfort.DoorLockingComfort;
import org.dsi.ifc.carcomfort.DoorLockingFunctionality;
import org.dsi.ifc.global.DSIGlobal;

public interface DSICarComfort
extends DSIGlobal {
    public static final int VERSION_MAJOR = 3;
    public static final int VERSION_MINOR = 0;
    public static final int VERSION_BUILD = 0;
    public static final int GENERATOR_MAJOR = 1;
    public static final int GENERATOR_MINOR = 138;
    public static final int GENERATOR_PATCH = 3;
    public static final int ATTR_SEATMEMORYCAPABILITIES = 1;
    public static final int ATTR_SEATMEMORYSPECIALPOSITION = 2;
    public static final int ATTR_SEATMEMORYFRONTLEFTSTOPBUTTON = 3;
    public static final int ATTR_SEATMEMORYFRONTRIGHTSTOPBUTTON = 4;
    public static final int ATTR_SEATMEMORYREARLEFTSTOPBUTTON = 5;
    public static final int ATTR_SEATMEMORYREARRIGHTSTOPBUTTON = 6;
    public static final int ATTR_SEATMEMORYCODRIVERDISPLACEMENT = 7;
    public static final int ATTR_SEATMEMORYEASYENTRYREARLEFT = 8;
    public static final int ATTR_SEATMEMORYEASYENTRYREARRIGHT = 9;
    public static final int ATTR_SEATMEMORYRADIOKEYMODE = 10;
    public static final int ATTR_SEATMEMORYRADIOKEYPOS = 11;
    public static final int ATTR_SEATMEMORYRADIOKEYAUTOMATIC = 12;
    public static final int ATTR_SEATMEMORYFPIAUTOMATIC = 13;
    public static final int ATTR_SEATMEMORY = 14;
    public static final int ATTR_RDKCAPABILITIES = 15;
    public static final int ATTR_RDKCURRENTPRESSURES = 16;
    public static final int ATTR_RDKTARGETPRESSURES = 17;
    public static final int ATTR_RDKCURRENTTEMPERATURES = 18;
    public static final int ATTR_RDKTIRESTATUS = 19;
    public static final int ATTR_RDKSENSORSTATUS = 20;
    public static final int ATTR_RDKSTATUS = 21;
    public static final int ATTR_DOORLOCKINGCAPABILITIES = 22;
    public static final int ATTR_DOORLOCKINGTHEFTWARNING = 23;
    public static final int ATTR_DOORLOCKINGMIRRORPROTECTION = 24;
    public static final int ATTR_DOORLOCKINGHECKLOCK = 25;
    public static final int ATTR_DOORLOCKINGAUTOLOCK = 26;
    public static final int ATTR_DOORLOCKINGFUNCTIONALITY = 27;
    public static final int ATTR_DOORLOCKINGHECKROLLO = 28;
    public static final int ATTR_DOORLOCKINGSUNROOF = 29;
    public static final int ATTR_DOORLOCKINGCOMFORT = 30;
    public static final int ATTR_WIPERCAPABILITIES = 31;
    public static final int ATTR_WIPERSERVICEPOSITION = 32;
    public static final int ATTR_WIPERWINTERPOSITION = 33;
    public static final int ATTR_WIPERTEARSWIPING = 34;
    public static final int ATTR_WIPERREARWIPING = 35;
    public static final int ATTR_WIPERRAINSENSOR = 36;
    public static final int ATTR_WIPERRAINSENSORCONFIG = 37;
    public static final int AVAILABILITY_AVAILABILITY_NOT_AVAILABLE = 0;
    public static final int AVAILABILITY_AVAILABILITY_TEMP_NOT_AVAILABLE = 1;
    public static final int AVAILABILITY_AVAILABILITY_AVAILABLE = 2;
    public static final int SEATPOSITIONS_SEATPOSITION_NONE = 0;
    public static final int SEATPOSITIONS_SEATPOSITION_COMFORTSIDEVIEW = 1;
    public static final int SEATPOSITIONS_SEATPOSITION_COUCHPOSITION = 2;
    public static final int SEATPOSITIONS_SEATPOSITION_SEATSYMMETRY = 3;
    public static final int RADIOKEYMODE_RADIOKEYMODE_MANUAL = 0;
    public static final int RADIOKEYMODE_RADIOKEYMODE_AUTO = 1;
    public static final int RADIOKEYMODE_RADIOKEYMODE_INACTIVE = 2;
    public static final int RADIOKEYPOS_RADIOKEYPOS_NONE = 0;
    public static final int RADIOKEYPOS_RADIOKEYPOS_PLACE1 = 1;
    public static final int RADIOKEYPOS_RADIOKEYPOS_PLACE2 = 2;
    public static final int RADIOKEYPOS_RADIOKEYPOS_PLACE3 = 3;
    public static final int RADIOKEYPOS_RADIOKEYPOS_PLACE4 = 4;
    public static final int TIRESTATUS_TIRESTATUS_UNKNOWN = 0;
    public static final int TIRESTATUS_TIRESTATUS_OK = 1;
    public static final int TIRESTATUS_TIRESTATUS_BREAKDOWN = 2;
    public static final int TIRESTATUS_TIRESTATUS_HIDE_TIRE = 3;
    public static final int TIRESTATUS_TIRESTATUS_LOW_WARNING = 4;
    public static final int TIRESTATUS_TIRESTATUS_HIGH_WARNING = 5;
    public static final int RAINSENSORCONFIG_SENSITVE = 0;
    public static final int RAINSENSORCONFIG_NORMAL = 1;
    public static final int RAINSENSORCONFIG_INSENSITIVE = 2;
    public static final int TEMPUNIT_TEMP_UNIT_CELSIUS = 0;
    public static final int TEMPUNIT_TEMP_UNIT_FAHRENHEIT = 1;
    public static final int PRESSUREUNIT_PRESSURE_UNIT_BAR = 0;
    public static final int PRESSUREUNIT_PRESSURE_UNIT_PSI = 1;
    public static final int PRESSUREUNIT_PRESSURE_UNIT_KPA = 2;
    public static final short RT_SETSEATMEMORYSPECIALPOSITION = 1000;
    public static final short RT_SETSEATMEMORYCODRIVERDISPLACEMENT = 1001;
    public static final short RT_SETSEATMEMORYEASYENTRYREARLEFT = 1002;
    public static final short RT_SETSEATMEMORYEASYENTRYREARRIGHT = 1003;
    public static final short RT_SETSEATMEMORYRADIOKEYMODE = 1004;
    public static final short RT_SETSEATMEMORYRADIOKEYPOS = 1005;
    public static final short RT_SETSEATMEMORYRADIOKEYAUTO = 1006;
    public static final short RT_SETSEATMEMORYFPIAUTO = 1007;
    public static final short RT_SETRDKSTATUS = 1008;
    public static final short RT_REQUESTRDKEDUCATESENSORS = 1009;
    public static final short RT_REQUESTRDKSAVEPRESSURES = 1010;
    public static final short RT_SETDOORLOCKINGTHEFTWARNING = 1011;
    public static final short RT_SETDOORLOCKINGMIRRORPROTECTION = 1012;
    public static final short RT_SETDOORLOCKINGHECKLOCK = 1013;
    public static final short RT_SETDOORLOCKINGAUTOLOCK = 1014;
    public static final short RT_SETDOORLOCKINGFUNCTIONALITY = 1015;
    public static final short RT_SETDOORLOCKINGHECKROLLO = 1016;
    public static final short RT_SETDOORLOCKINGSUNROOF = 1017;
    public static final short RT_SETDOORLOCKINGCOMFORT = 1018;
    public static final short RT_SETWIPERSERVICEPOSITION = 1019;
    public static final short RT_SETWIPERWINTERPOSITION = 1020;
    public static final short RT_SETWIPERTEARSWIPING = 1021;
    public static final short RT_SETWIPERREARWIPING = 1022;
    public static final short RT_SETWIPERRAINSENSOR = 1023;
    public static final short RT_SETWIPERRAINSENSORCONFIG = 1024;
    public static final short RP_ACKNOWLEDGERDKEDUCATESENSORS = 2000;
    public static final short RP_ACKNOWLEDGERDKSAVEPRESSURES = 2001;

    public void setSeatMemorySpecialPosition(int var1) throws DSINonFatalException, DSIFatalException;

    public void setSeatMemoryCoDriverDisplacement(boolean var1) throws DSINonFatalException, DSIFatalException;

    public void setSeatMemoryEasyEntryRearLeft(boolean var1) throws DSINonFatalException, DSIFatalException;

    public void setSeatMemoryEasyEntryRearRight(boolean var1) throws DSINonFatalException, DSIFatalException;

    public void setSeatMemoryRadioKeyMode(int var1) throws DSINonFatalException, DSIFatalException;

    public void setSeatMemoryRadioKeyPos(int var1) throws DSINonFatalException, DSIFatalException;

    public void setSeatMemoryRadioKeyAuto(boolean var1) throws DSINonFatalException, DSIFatalException;

    public void setSeatMemoryFPIAuto(boolean var1) throws DSINonFatalException, DSIFatalException;

    public void setRDKStatus(boolean var1) throws DSINonFatalException, DSIFatalException;

    public void requestRDKEducateSensors() throws DSINonFatalException, DSIFatalException;

    public void requestRDKSavePressures() throws DSINonFatalException, DSIFatalException;

    public void setDoorLockingTheftWarning(boolean var1) throws DSINonFatalException, DSIFatalException;

    public void setDoorLockingMirrorProtection(boolean var1) throws DSINonFatalException, DSIFatalException;

    public void setDoorLockingHeckLock(boolean var1) throws DSINonFatalException, DSIFatalException;

    public void setDoorLockingAutoLock(boolean var1) throws DSINonFatalException, DSIFatalException;

    public void setDoorLockingFunctionality(DoorLockingFunctionality var1) throws DSINonFatalException, DSIFatalException;

    public void setDoorLockingHeckrollo(boolean var1) throws DSINonFatalException, DSIFatalException;

    public void setDoorLockingSunRoof(boolean var1) throws DSINonFatalException, DSIFatalException;

    public void setDoorLockingComfort(DoorLockingComfort var1) throws DSINonFatalException, DSIFatalException;

    public void setWiperServicePosition(boolean var1) throws DSINonFatalException, DSIFatalException;

    public void setWiperWinterPosition(boolean var1) throws DSINonFatalException, DSIFatalException;

    public void setWiperTearsWiping(boolean var1) throws DSINonFatalException, DSIFatalException;

    public void setWiperRearWiping(boolean var1) throws DSINonFatalException, DSIFatalException;

    public void setWiperRainSensor(boolean var1) throws DSINonFatalException, DSIFatalException;

    public void setWiperRainSensorConfig(int var1) throws DSINonFatalException, DSIFatalException;
}

