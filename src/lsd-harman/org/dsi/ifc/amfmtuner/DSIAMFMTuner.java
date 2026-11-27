/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.amfmtuner;

import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.global.DSIGlobal;

public interface DSIAMFMTuner
extends DSIGlobal {
    public static final int VERSION_MAJOR = 8;
    public static final int VERSION_MINOR = 0;
    public static final int VERSION_BUILD = 0;
    public static final int GENERATOR_MAJOR = 1;
    public static final int GENERATOR_MINOR = 138;
    public static final int GENERATOR_PATCH = 3;
    public static final int ATTR_SELECTEDSTATION = 1;
    public static final int ATTR_STATIONLIST = 2;
    public static final int ATTR_STATIONLISTMW = 3;
    public static final int ATTR_STATIONLISTLW = 4;
    public static final int ATTR_WAVEBANDINFOLIST = 5;
    public static final int ATTR_RADIOTEXT = 6;
    public static final int ATTR_AFSWITCHSTATUS = 7;
    public static final int ATTR_REGSWITCHSTATUS = 8;
    public static final int ATTR_LINKINGUSAGESTATUS = 9;
    public static final int ATTR_DETECTEDDEVICE = 10;
    public static final int ATTR_ADDITIONALSTATIONINFO = 11;
    public static final int ATTR_HDMODE = 12;
    public static final int ATTR_HDPSDINFO = 13;
    public static final int WAVEBAND_UNDEFINED = 0;
    public static final int WAVEBAND_FM = 1;
    public static final int WAVEBAND_SW = 2;
    public static final int WAVEBAND_MW = 3;
    public static final int WAVEBAND_LW = 4;
    public static final int SEEKSTATIONMODE_UNDEFINED = 0;
    public static final int SEEKSTATIONMODE_UP = 1;
    public static final int SEEKSTATIONMODE_DOWN = 2;
    public static final int SEEKSTATIONMODE_ABORT = 3;
    public static final int AUTOSTOREMODE_UNDEFINED = 0;
    public static final int AUTOSTOREMODE_START = 1;
    public static final int AUTOSTOREMODE_ABORT = 2;
    public static final int DEVICESTATUS_UNDEFINED = 0;
    public static final int DEVICESTATUS_NOT_READY = 1;
    public static final int DEVICESTATUS_READY = 2;
    public static final int REGSTATUS_UNDEFINED = 0;
    public static final int REGSTATUS_ON = 1;
    public static final int REGSTATUS_OFF = 2;
    public static final int REGSTATUS_AUTO = 3;
    public static final int TUNEWAVEBANDSTATUS_UNDEFINED = 0;
    public static final int TUNEWAVEBANDSTATUS_RUNNING = 1;
    public static final int TUNEWAVEBANDSTATUS_DONE = 2;
    public static final int TUNEWAVEBANDSTATUS_ABORTED = 3;
    public static final int TUNEWAVEBANDSTATUS_FAILURE = 4;
    public static final int TUNEFREQUENCYSTEPSSTATUS_UNDEFINED = 0;
    public static final int TUNEFREQUENCYSTEPSSTATUS_RUNNING = 1;
    public static final int TUNEFREQUENCYSTEPSSTATUS_DONE = 2;
    public static final int TUNEFREQUENCYSTEPSSTATUS_ABORTED = 3;
    public static final int TUNEFREQUENCYSTEPSSTATUS_FAILURE = 4;
    public static final int SELECTSTATIONSTATUS_UNDEFINED = 0;
    public static final int SELECTSTATIONSTATUS_RUNNING = 1;
    public static final int SELECTSTATIONSTATUS_DONE = 2;
    public static final int SELECTSTATIONSTATUS_ABORTED = 3;
    public static final int SELECTSTATIONSTATUS_FAILURE = 4;
    public static final int SEEKSTATIONSTATUS_UNDEFINED = 0;
    public static final int SEEKSTATIONSTATUS_RUNNING = 1;
    public static final int SEEKSTATIONSTATUS_DONE = 2;
    public static final int SEEKSTATIONSTATUS_ABORTED = 3;
    public static final int SEEKSTATIONSTATUS_FAILURE = 4;
    public static final int AUTOSTORESTATUS_UNDEFINED = 0;
    public static final int AUTOSTORESTATUS_RUNNING = 1;
    public static final int AUTOSTORESTATUS_DONE = 2;
    public static final int AUTOSTORESTATUS_ABORTED = 3;
    public static final int AUTOSTORESTATUS_FAILURE = 4;
    public static final int LINKINGDEVICEUSAGE_UNDEFINED = 0;
    public static final int LINKINGDEVICEUSAGE_DEVICE_AVAILABLE = 1;
    public static final int LINKINGDEVICEUSAGE_DEVICE_USED = 2;
    public static final int LINKINGUSEDTYPE_UNDEFINED = 0;
    public static final int LINKINGUSEDTYPE_FOLLOWING_MASTER = 1;
    public static final int LINKINGUSEDTYPE_EXTERNAL_REQUEST = 2;
    public static final int LINKINGUSEDTYPE_PTY31 = 3;
    public static final int LINKINGUSEDTYPE_TA = 4;
    public static final int LINKINGUSEDTYPE_OTHER_ANNOUNCEMENT = 5;
    public static final int LINKINGUSEDTYPE_TIM = 6;
    public static final int DEVICETYPE_UNDEFINED = 0;
    public static final int DEVICETYPE_NONE = 1;
    public static final int DEVICETYPE_UNKNOWN = 2;
    public static final int DEVICETYPE_RU = 3;
    public static final int DEVICETYPE_RU_HD = 4;
    public static final int RESETTYPE_UNDEFINED = 0;
    public static final int RESETTYPE_TO_DEFAULT = 1;
    public static final int RESETTYPE_ANONYMIZE = 2;
    public static final int MODE_UNDEF = 0;
    public static final int MODE_AUTOMATIC = 1;
    public static final int MODE_ANALOG = 2;
    public static final int MODE_DIGITAL = 3;
    public static final int SERVICE_NONE = 0;
    public static final int SERVICE_MPS = 1;
    public static final int SERVICE_SPS2 = 2;
    public static final int SERVICE_SPS3 = 4;
    public static final int SERVICE_SPS4 = 8;
    public static final int SERVICE_SPS5 = 16;
    public static final int SERVICE_SPS6 = 32;
    public static final int SERVICE_SPS7 = 64;
    public static final int SERVICE_SPS8 = 128;
    public static final int OTHER = 0;
    public static final int STANDARD_CD = 1;
    public static final int COMPRESSED_AUDIO = 2;
    public static final int FILE_INTERNET = 3;
    public static final int STREAM_INTERNET = 4;
    public static final int NOTE_SHEETS = 5;
    public static final int NOTE_SHEETS_WITH_OTHER = 6;
    public static final int OTHER_MEDIA = 7;
    public static final int NON_MUSICAL_MERCHANDISE = 8;
    public static final short RT_TUNEWAVEBAND = 1000;
    public static final short RT_TUNEFREQUENCYSTEPS = 1001;
    public static final short RT_SELECTSTATION = 1002;
    public static final short RT_SEEKSTATION = 1003;
    public static final short RT_AUTOSTORE = 1004;
    public static final short RT_SWITCHAF = 1005;
    public static final short RT_SWITCHREG = 1006;
    public static final short RT_SWITCHLINKINGDEVICEUSAGE = 1007;
    public static final short RT_RESET = 1008;
    public static final short RT_SELECTSTATIONHD = 1009;
    public static final short RT_SETMODEHD = 1010;
    public static final short RP_TUNEWAVEBANDSTATUS = 2000;
    public static final short RP_TUNEFREQUENCYSTEPSSTATUS = 2001;
    public static final short RP_SELECTSTATIONSTATUS = 2002;
    public static final short RP_SEEKSTATIONSTATUS = 2003;
    public static final short RP_AUTOSTORESTATUS = 2004;

    public void tuneWaveband(int var1) throws DSINonFatalException, DSIFatalException;

    public void tuneFrequencySteps(int var1) throws DSINonFatalException, DSIFatalException;

    public void selectStation(long var1, int var3) throws DSINonFatalException, DSIFatalException;

    public void seekStation(int var1) throws DSINonFatalException, DSIFatalException;

    public void autostore(int var1) throws DSINonFatalException, DSIFatalException;

    public void switchAF(boolean var1) throws DSINonFatalException, DSIFatalException;

    public void switchREG(int var1) throws DSINonFatalException, DSIFatalException;

    public void switchLinkingDeviceUsage(int var1) throws DSINonFatalException, DSIFatalException;

    public void reset(int var1) throws DSINonFatalException, DSIFatalException;

    public void selectStationHD(long var1, int var3, int var4) throws DSINonFatalException, DSIFatalException;

    public void setModeHD(int var1) throws DSINonFatalException, DSIFatalException;
}

