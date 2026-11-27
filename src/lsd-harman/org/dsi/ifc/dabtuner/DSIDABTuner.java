/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.dabtuner;

import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.global.DSIGlobal;

public interface DSIDABTuner
extends DSIGlobal {
    public static final int VERSION_MAJOR = 5;
    public static final int VERSION_MINOR = 3;
    public static final int VERSION_BUILD = 0;
    public static final int GENERATOR_MAJOR = 1;
    public static final int GENERATOR_MINOR = 138;
    public static final int GENERATOR_PATCH = 3;
    public static final int ATTR_SELECTEDENSEMBLE = 1;
    public static final int ATTR_SELECTEDSERVICE = 2;
    public static final int ATTR_SELECTEDCOMPONENT = 3;
    public static final int ATTR_SELECTEDFREQUENCY = 4;
    public static final int ATTR_ENSEMBLELIST = 5;
    public static final int ATTR_SERVICELIST = 6;
    public static final int ATTR_COMPONENTLIST = 7;
    public static final int ATTR_DATASERVICELIST = 8;
    public static final int ATTR_FREQUENCYLIST = 9;
    public static final int ATTR_RADIOTEXT = 10;
    public static final int ATTR_SYNCSTATUS = 11;
    public static final int ATTR_QUALITY = 12;
    public static final int ATTR_DRCSWITCHSTATUS = 13;
    public static final int ATTR_LINKINGSWITCHSTATUS = 14;
    public static final int ATTR_FREQUENCYTABLESWITCHSTATUS = 15;
    public static final int ATTR_ANNOUNCEMENTFILTERSWITCHSTATUS = 16;
    public static final int ATTR_ANNOUNCEMENTSTATUS = 17;
    public static final int ATTR_LINKINGSTATUS = 18;
    public static final int ATTR_LINKINGUSAGESTATUS = 19;
    public static final int ATTR_AUDIOSTATUS = 20;
    public static final int ATTR_DETECTEDDEVICE = 21;
    public static final int ATTR_QUALITYINFO = 22;
    public static final int SELECTSERVICEMODE_UNDEFINED = 0;
    public static final int SELECTSERVICEMODE_SID = 1;
    public static final int SELECTSERVICEMODE_SID_AND_ENSID = 2;
    public static final int SELECTSERVICEMODE_SCIDI = 3;
    public static final int SELECTSERVICEMODE_INDEX = 4;
    public static final int SELECTSERVICEMODE_ABORT = 5;
    public static final int SEEKSERVICEMODE_UNDEFINED = 0;
    public static final int SEEKSERVICEMODE_AUTO_UP = 1;
    public static final int SEEKSERVICEMODE_AUTO_DOWN = 2;
    public static final int SEEKSERVICEMODE_SCAN_UP = 3;
    public static final int SEEKSERVICEMODE_ABORT = 4;
    public static final int TUNEENSEMBLEMODE_UNDEFINED = 0;
    public static final int TUNEENSEMBLEMODE_ENSID = 1;
    public static final int TUNEENSEMBLEMODE_FREQUENCY = 2;
    public static final int TUNEENSEMBLEMODE_FREQUENCYLABEL = 3;
    public static final int TUNEENSEMBLEMODE_ABORT = 4;
    public static final int SELECTSERVICESTATUS_UNDEFINED = 0;
    public static final int SELECTSERVICESTATUS_RUNNING = 1;
    public static final int SELECTSERVICESTATUS_ABORTED = 2;
    public static final int SELECTSERVICESTATUS_DONE = 3;
    public static final int SELECTSERVICESTATUS_SERVICE_INVALID = 4;
    public static final int SELECTSERVICESTATUS_NO_SERVICE = 5;
    public static final int SELECTSERVICESTATUS_NO_ENSEMBLE_TUNED = 6;
    public static final int SELECTSERVICESTATUS_INDEX_INVALID = 7;
    public static final int SEEKSERVICESTATUS_UNDEFINED = 0;
    public static final int SEEKSERVICESTATUS_RUNNING = 1;
    public static final int SEEKSERVICESTATUS_ABORTED = 2;
    public static final int SEEKSERVICESTATUS_FINISHED = 3;
    public static final int SEEKSERVICESTATUS_FAILURE = 4;
    public static final int TUNEENSEMBLESTATUS_UNDEFINED = 0;
    public static final int TUNEENSEMBLESTATUS_RUNNING = 1;
    public static final int TUNEENSEMBLESTATUS_ABORTED = 2;
    public static final int TUNEENSEMBLESTATUS_FINISHED = 3;
    public static final int TUNEENSEMBLESTATUS_WRONG_FREQUENCY = 4;
    public static final int TUNEENSEMBLESTATUS_WRONG_FREQUENCYLABEL = 5;
    public static final int TUNEENSEMBLESTATUS_FAILURE = 6;
    public static final int SELECTDATASERVICESTATUS_UNDEFINED = 0;
    public static final int SELECTDATASERVICESTATUS_RUNNING = 1;
    public static final int SELECTDATASERVICESTATUS_ABORTED = 2;
    public static final int SELECTDATASERVICESTATUS_DONE = 3;
    public static final int SELECTDATASERVICESTATUS_SERVICE_INVALID = 4;
    public static final int SELECTDATASERVICESTATUS_NO_SERVICE = 5;
    public static final int SYNC_UNDEFINED = 0;
    public static final int SYNC_SYNC_LOST = 1;
    public static final int SYNC_MUTE_ENSEMBLE = 2;
    public static final int SYNC_MUTE_SERVICE = 3;
    public static final int SYNC_MUTE_OFF = 4;
    public static final int FREQURNCYTABLE_UNDEFINED = 0;
    public static final int FREQURNCYTABLE_AUTO = 1;
    public static final int FREQURNCYTABLE_EUROPE = 2;
    public static final int FREQURNCYTABLE_EUROPE_LBAND = 3;
    public static final int FREQURNCYTABLE_EUROPE_VHFBAND = 4;
    public static final int FREQURNCYTABLE_CANADA = 5;
    public static final int FREQURNCYTABLE_KOREA = 6;
    public static final int FREQURNCYTABLE_CHINA = 7;
    public static final int LINKINGSTATUS_UNDEFINED = 0;
    public static final int LINKINGSTATUS_OFF = 1;
    public static final int LINKINGSTATUS_RDS = 2;
    public static final int LINKINGSTATUS_DRM = 3;
    public static final int LINKINGMODE_UNDEFINED = 0;
    public static final int LINKINGMODE_OFF = 1;
    public static final int LINKINGMODE_DAB_ONLY = 2;
    public static final int LINKINGMODE_ON = 3;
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
    public static final int DRCSTATUS_UNDEFINED = 0;
    public static final int DRCSTATUS_NOT_AVAILABLE = 1;
    public static final int DRCSTATUS_AVAILABLE = 2;
    public static final int MS_UNDEFINED = 0;
    public static final int MS_MUSIC = 1;
    public static final int MS_SPEECH = 2;
    public static final int AUDIOMODE_UNDEFINED = 0;
    public static final int AUDIOMODE_STEREO = 1;
    public static final int AUDIOMODE_JOINED_STEREO = 2;
    public static final int AUDIOMODE_DUAL_CHANNEL = 3;
    public static final int AUDIOMODE_MONO = 4;
    public static final int AUDIOMODE_TOGGLING_STEREO = 5;
    public static final int DA_UNDEFINED = 0;
    public static final int DA_MPEG1 = 1;
    public static final int DA_MPEG2 = 2;
    public static final int ORIGINALSTATUS_UNDEFINED = 0;
    public static final int ORIGINALSTATUS_FLAG_NOT_SET = 1;
    public static final int ORIGINALSTATUS_FLAG_SET = 2;
    public static final int COPYRIGHTSTATUS_UNDEFINED = 0;
    public static final int COPYRIGHTSTATUS_FLAG_NOT_SET = 1;
    public static final int COPYRIGHTSTATUS_FLAG_SET = 2;
    public static final int SR_UNDEFINED = 0;
    public static final int SR_24KHZ = 1;
    public static final int SR_48KHZ = 2;
    public static final int DEVICETYPE_UNDEFINED = 0;
    public static final int DEVICETYPE_NONE = 1;
    public static final int DEVICETYPE_UNKNOWN = 2;
    public static final int DEVICETYPE_RU = 3;
    public static final int DEVICETYPE_KENWOOD = 4;
    public static final int DATASERVICETYPE_UNDEFINED = 0;
    public static final int DATASERVICETYPE_UNKNOWN = 1;
    public static final int DATASERVICETYPE_SLIDE_SHOW = 2;
    public static final int DATASERVICETYPE_BWS = 3;
    public static final int RESETTYPE_UNDEFINED = 0;
    public static final int RESETTYPE_TO_DEFAULT = 1;
    public static final int RESETTYPE_ANONYMIZE = 2;
    public static final int ANNOUNCEMENTTYPE_UNDEFINED = 0;
    public static final int ANNOUNCEMENTTYPE_NONE = 1;
    public static final int ANNOUNCEMENTTYPE_ALARM = 2;
    public static final int ANNOUNCEMENTTYPE_ROAD_TRAFFIC = 3;
    public static final int ANNOUNCEMENTTYPE_TRANSPORT = 4;
    public static final int ANNOUNCEMENTTYPE_WARNING = 5;
    public static final int ANNOUNCEMENTTYPE_NEWS = 6;
    public static final int ANNOUNCEMENTTYPE_AREA_WEATHER = 7;
    public static final int ANNOUNCEMENTTYPE_EVENT_ANNOUNCEMENT = 8;
    public static final int ANNOUNCEMENTTYPE_SPECIAL_EVENT = 9;
    public static final int ANNOUNCEMENTTYPE_PROGRAM_INFORMATION = 10;
    public static final int ANNOUNCEMENTTYPE_SPORT_REPORT = 11;
    public static final int ANNOUNCEMENTTYPE_FINANCIAL_REPORT = 12;
    public static final int ANNOUNCEMENTTYPE_RESERVED_1 = 13;
    public static final int ANNOUNCEMENTTYPE_RESERVED_2 = 14;
    public static final int ANNOUNCEMENTTYPE_RESERVED_3 = 15;
    public static final int ANNOUNCEMENTTYPE_RESERVED_4 = 16;
    public static final int ANNOUNCEMENTTYPE_RESERVED_5 = 17;
    public static final short RT_SELECTSERVICE = 1000;
    public static final short RT_SEEKSERVICE = 1001;
    public static final short RT_TUNEENSEMBLE = 1002;
    public static final short RT_SELECTDATASERVICE = 1003;
    public static final short RT_ABORTANNOUNCEMENT = 1004;
    public static final short RT_SWITCHDRC = 1005;
    public static final short RT_SWITCHLINKING = 1006;
    public static final short RT_SWITCHLINKINGDEVICEUSAGE = 1007;
    public static final short RT_SWITCHFREQUENCYTABLE = 1008;
    public static final short RT_SWITCHANNOUNCEMENTFILTER = 1009;
    public static final short RT_RESET = 1010;
    public static final short RP_SELECTSERVICESTATUS = 2000;
    public static final short RP_SEEKSERVICESTATUS = 2001;
    public static final short RP_TUNEENSEMBLESTATUS = 2002;
    public static final short RP_SELECTDATASERVICESTATUS = 2003;

    public void selectService(int var1, long var2, int var4, short var5, int var6, short var7) throws DSINonFatalException, DSIFatalException;

    public void seekService(int var1) throws DSINonFatalException, DSIFatalException;

    public void tuneEnsemble(int var1, int var2, short var3, long var4, String var6) throws DSINonFatalException, DSIFatalException;

    public void selectDataService(int var1, short var2, long var3, int var5) throws DSINonFatalException, DSIFatalException;

    public void abortAnnouncement(int var1) throws DSINonFatalException, DSIFatalException;

    public void switchDRC(boolean var1) throws DSINonFatalException, DSIFatalException;

    public void switchLinking(int var1) throws DSINonFatalException, DSIFatalException;

    public void switchLinkingDeviceUsage(int var1) throws DSINonFatalException, DSIFatalException;

    public void switchFrequencyTable(int var1) throws DSINonFatalException, DSIFatalException;

    public void switchAnnouncementFilter(int var1) throws DSINonFatalException, DSIFatalException;

    public void reset(int var1) throws DSINonFatalException, DSIFatalException;
}

