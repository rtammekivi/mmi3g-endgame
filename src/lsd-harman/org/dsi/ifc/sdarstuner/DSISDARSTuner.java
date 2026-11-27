/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.sdarstuner;

import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.global.DSIGlobal;

public interface DSISDARSTuner
extends DSIGlobal {
    public static final int VERSION_MAJOR = 2;
    public static final int VERSION_MINOR = 2;
    public static final int VERSION_BUILD = 0;
    public static final int GENERATOR_MAJOR = 1;
    public static final int GENERATOR_MINOR = 138;
    public static final int GENERATOR_PATCH = 3;
    public static final int ATTR_SERVICEPROVIDER = 1;
    public static final int ATTR_ELECTRONICSERIALCODE = 2;
    public static final int ATTR_ELECTRONICSERIALCODEDATAMODULE = 3;
    public static final int ATTR_SERVICESTATUS = 4;
    public static final int ATTR_SERVICESTATUS2 = 5;
    public static final int ATTR_SERVICESTATUS3 = 6;
    public static final int ATTR_SIGNALQUALITY = 7;
    public static final int ATTR_SELECTEDSTATION = 8;
    public static final int ATTR_STATIONLIST = 9;
    public static final int ATTR_CATEGORYLIST = 10;
    public static final int ATTR_RADIOTEXT = 11;
    public static final int ATTR_DETECTEDDEVICE = 12;
    public static final int UNDEFINEDVALUES_SID = 255;
    public static final int UNDEFINEDVALUES_STATION_NUMBER = 255;
    public static final int UNDEFINEDVALUES_CATEGORY_NUMBER = 255;
    public static final int UNDEFINEDVALUES_SIGNAL = 0;
    public static final int STATIONSELECTIONMODE_UNDEFINED = 0;
    public static final int STATIONSELECTIONMODE_NEXT = 1;
    public static final int STATIONSELECTIONMODE_PREVIOUS = 2;
    public static final int STATIONSELECTIONMODE_NUMBER = 3;
    public static final int STATIONSELECTIONMODE_SID = 4;
    public static final int STATIONSELECTIONMODE_ABORT = 5;
    public static final int SERVICEPROVIDER_UNDEFINED = 0;
    public static final int SERVICEPROVIDER_XM = 1;
    public static final int SERVICEPROVIDER_SIRIUS = 2;
    public static final int STATIONSTATUS_UNDEFINED = 0;
    public static final int STATIONSTATUS_SELECT_STATION_RUNNING = 1;
    public static final int STATIONSTATUS_SELECTION_ABORTED = 2;
    public static final int STATIONSTATUS_SELECTION_DONE = 3;
    public static final int STATIONSTATUS_STATION_INVALID = 4;
    public static final int STATIONSTATUS_STATION_NOT_SUBSCRIBED = 5;
    public static final int STATIONSTATUS_GCI_UPDATE_RUNNING = 6;
    public static final int SUBSCRIPTION_UNDEFINED = 0;
    public static final int SUBSCRIPTION_UNSUBSCRIBED = 1;
    public static final int SUBSCRIPTION_SUBSCRIBED = 2;
    public static final int AUDIOSTATUS_UNDEFINED = 0;
    public static final int AUDIOSTATUS_MUTE_ON = 1;
    public static final int AUDIOSTATUS_MUTE_OFF = 2;
    public static final int LISTUPDATESTATUS_UNDEFINED = 0;
    public static final int LISTUPDATESTATUS_RUNNING = 1;
    public static final int LISTUPDATESTATUS_LIST_STABLE = 2;
    public static final int UPDATESTATUS_UNDEFINED = 0;
    public static final int UPDATESTATUS_RUNNING = 1;
    public static final int UPDATESTATUS_STABLE = 2;
    public static final int SIGNALQUALITY_UNDEFINED = 0;
    public static final int SIGNALQUALITY_NO_SIGNAL = 1;
    public static final int SIGNALQUALITY_WEAK = 2;
    public static final int SIGNALQUALITY_GOOD = 3;
    public static final int SIGNALQUALITY_EXCELLENT = 4;
    public static final int SIGNALSTATUS_UNDEFINED = 0;
    public static final int SIGNALSTATUS_NOT_PRESENT = 1;
    public static final int SIGNALSTATUS_PRESENT = 2;
    public static final int ANTENNASTATUS_UNDEFINED = 0;
    public static final int ANTENNASTATUS_NOT_CONNECTED = 1;
    public static final int ANTENNASTATUS_CONNECTED = 2;
    public static final int DEVICETYPE_UNDEFINED = 0;
    public static final int DEVICETYPE_NONE = 1;
    public static final int DEVICETYPE_UNKNOWN = 2;
    public static final int DEVICETYPE_RU = 3;
    public static final int RESETTYPE_UNDEFINED = 0;
    public static final int RESETTYPE_TO_DEFAULT = 1;
    public static final int RESETTYPE_ANONYMIZE = 2;
    public static final short RT_SELECTSTATION = 1000;
    public static final short RT_RESET = 1001;
    public static final short RP_RESPONSESELECTSTATION = 2000;

    public void selectStation(int var1, short var2) throws DSINonFatalException, DSIFatalException;

    public void reset(int var1) throws DSINonFatalException, DSIFatalException;
}

