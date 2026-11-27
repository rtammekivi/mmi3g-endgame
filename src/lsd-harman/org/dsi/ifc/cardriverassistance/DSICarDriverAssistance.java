/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.cardriverassistance;

import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.global.DSIGlobal;

public interface DSICarDriverAssistance
extends DSIGlobal {
    public static final int VERSION_MAJOR = 3;
    public static final int VERSION_MINOR = 0;
    public static final int VERSION_BUILD = 0;
    public static final int GENERATOR_MAJOR = 1;
    public static final int GENERATOR_MINOR = 138;
    public static final int GENERATOR_PATCH = 3;
    public static final int ATTR_ATTR_LDW_CAPABILITIES = 1;
    public static final int ATTR_ATTR_LDW_WARNING_TIME = 2;
    public static final int ATTR_ATTR_LDW_STEERING_WHEEL_VIBRATION = 3;
    public static final int ATTR_ATTR_LDW_SYSTEM = 4;
    public static final int ATTR_ATTR_SWA_CAPABILITIES = 5;
    public static final int ATTR_ATTR_SWA_SYSTEM = 6;
    public static final int ATTR_ATTR_SWA_WARNING_TIME = 7;
    public static final int ATTR_ATTR_SWA_BRIGHTNESS = 8;
    public static final int ATTR_ATTR_SWA_FREQUENCE = 9;
    public static final int ATTR_ATTR_ACC_CAPABILITIES = 10;
    public static final int ATTR_ATTR_ACC_GONG_VOLUME = 11;
    public static final int ATTR_ATTR_ACC_TIME_GAP = 12;
    public static final int ATTR_ATTR_ACC_DRIVING_PROGRAM = 13;
    public static final int ATTR_ATTR_AWV_CAPABILITIES = 14;
    public static final int ATTR_ATTR_AWV_SYSTEM = 15;
    public static final int ATTR_ATTR_AWV_WARNING = 16;
    public static final int ATTR_ATTR_HCA_STEERING_WHEEL_VIBRATION = 17;
    public static final int ATTR_ATTR_HCA_STEERING_WHEEL_INTERVENTION = 18;
    public static final int ATTR_ATTR_MKE_CAPABILITIES = 19;
    public static final int ATTR_ATTR_MKE_SYSTEM_ONOFF = 20;
    public static final int AVAILABILITY_NOT_AVAILABLE = 0;
    public static final int AVAILABILITY_TEMP_NOT_AVAILABLE = 1;
    public static final int AVAILABILITY_AVAILABLE = 2;
    public static final int SYSTEMSTATE_SYSTEM_OFF = 0;
    public static final int SYSTEMSTATE_SYSTEM_ON = 1;
    public static final int ACCGONGVOLUME_GONG_VOLUME_OFF = 0;
    public static final int ACCGONGVOLUME_GONG_VOLUME_SILENT = 1;
    public static final int ACCGONGVOLUME_GONG_VOLUME_MEDIUM = 2;
    public static final int ACCGONGVOLUME_GONG_VOLUME_LOUD = 3;
    public static final int ACCTIMEGAP_TIME_GAP_SMALL = 0;
    public static final int ACCTIMEGAP_TIME_GAP_MEDIUM = 1;
    public static final int ACCTIMEGAP_TIME_GAP_LARGE = 2;
    public static final int ACCTIMEGAP_TIME_GAP_MAX = 3;
    public static final int ACCDRIVINGPROGRAM_DRIVING_PROGRAM_COMFORT = 0;
    public static final int ACCDRIVINGPROGRAM_DRIVING_PROGRAM_STANDARD = 1;
    public static final int ACCDRIVINGPROGRAM_DRIVING_PROGRAM_DYNAMIC = 2;
    public static final int AWVWARNING_OFF = 0;
    public static final int AWVWARNING_ON = 1;
    public static final int LDWWARNINGTIME_LDW_WARNING_TIME_SOON = 0;
    public static final int LDWWARNINGTIME_LDW_WARNING_TIME_ADAPTIVE = 1;
    public static final int LDWWARNINGTIME_LDW_WARNING_TIME_LATE = 2;
    public static final int LDWSTEERINGWHEELVIBRATION_VIBRATE_WEAK = 0;
    public static final int LDWSTEERINGWHEELVIBRATION_VIBRATE_MEDIUM = 1;
    public static final int LDWSTEERINGWHEELVIBRATION_VIBRATE_STRONG = 2;
    public static final int SWABRIGHTNESS_VERY_DARK = 0;
    public static final int SWABRIGHTNESS_DARK = 1;
    public static final int SWABRIGHTNESS_MEDIUM = 2;
    public static final int SWABRIGHTNESS_BRIGHT = 3;
    public static final int SWABRIGHTNESS_VERY_BRIGHT = 4;
    public static final int SWAWARNINGTIME_WARNING_TIME_SOON = 0;
    public static final int SWAWARNINGTIME_WARNING_TIME_MEDIUM = 1;
    public static final int SWAWARNINGTIME_WARNING_TIME_LATE = 2;
    public static final int SWAFREQUENCE_FREQUENCE_EU = 0;
    public static final int SWAFREQUENCE_FREQUENCE_GB = 1;
    public static final int HCAINTERVENTION_HCA_EARLY = 0;
    public static final int HCAINTERVENTION_HCA_LATE = 1;
    public static final int LDWDEVICE_LDW_UNKNOWN = 0;
    public static final int LDWDEVICE_LDW_LDW = 1;
    public static final int LDWDEVICE_LDW_HCA = 2;
    public static final short RT_SETLDWSYSTEM = 1000;
    public static final short RT_SETLDWWARNINGTIME = 1001;
    public static final short RT_SETLDWSTEERINGWHEELVIBRATION = 1002;
    public static final short RT_SETHCASTEERINGWHEELVIBRATION = 1003;
    public static final short RT_SETHCASTEERINGWHEELINTERVENTION = 1004;
    public static final short RT_SETSWASYSTEM = 1005;
    public static final short RT_SETSWABRIGHTNESS = 1006;
    public static final short RT_SETSWAWARNINGTIME = 1007;
    public static final short RT_SETSWAFREQUENCE = 1008;
    public static final short RT_SETACCGONGVOLUME = 1009;
    public static final short RT_SETACCTIMEGAP = 1010;
    public static final short RT_SETACCDRIVINGPROGRAM = 1011;
    public static final short RT_SETAWVSYSTEM = 1012;
    public static final short RT_SETAWVWARNING = 1013;
    public static final short RT_SETMKESYSTEMONOFF = 1014;

    public void setLDWSystem(int var1) throws DSINonFatalException, DSIFatalException;

    public void setLDWWarningTime(int var1) throws DSINonFatalException, DSIFatalException;

    public void setLDWSteeringWheelVibration(int var1) throws DSINonFatalException, DSIFatalException;

    public void setHCASteeringWheelVibration(boolean var1) throws DSINonFatalException, DSIFatalException;

    public void setHCASteeringWheelIntervention(int var1) throws DSINonFatalException, DSIFatalException;

    public void setSWASystem(int var1) throws DSINonFatalException, DSIFatalException;

    public void setSWABrightness(int var1) throws DSINonFatalException, DSIFatalException;

    public void setSWAWarningTime(int var1) throws DSINonFatalException, DSIFatalException;

    public void setSWAFrequence(int var1) throws DSINonFatalException, DSIFatalException;

    public void setACCGongVolume(int var1) throws DSINonFatalException, DSIFatalException;

    public void setACCTimeGap(int var1) throws DSINonFatalException, DSIFatalException;

    public void setACCDrivingProgram(int var1) throws DSINonFatalException, DSIFatalException;

    public void setAWVSystem(int var1) throws DSINonFatalException, DSIFatalException;

    public void setAWVWarning(int var1) throws DSINonFatalException, DSIFatalException;

    public void setMKESystemOnOff(boolean var1) throws DSINonFatalException, DSIFatalException;
}

