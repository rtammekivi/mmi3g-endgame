/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.diaghmiattribs;

import org.dsi.ifc.global.DSIGlobal;

public interface DSIDiagHMIAttribs
extends DSIGlobal {
    public static final int VERSION_MAJOR = 4;
    public static final int VERSION_MINOR = 0;
    public static final int VERSION_BUILD = 0;
    public static final int GENERATOR_MAJOR = 1;
    public static final int GENERATOR_MINOR = 138;
    public static final int GENERATOR_PATCH = 3;
    public static final int ATTR_SWITCHUSER = 1;
    public static final int ATTR_DELETEMEMORY = 2;
    public static final int ATTR_HMISTATE = 3;
    public static final int ATTR_TRAFFICPROGRAMSTATE = 4;
    public static final int ATTR_ENGINEERINGMENUSTATE = 5;
    public static final int ATTR_POPUPFLAG = 6;
    public static final int ATTR_MENUTIMEOUT = 7;
    public static final int ATTR_DIAGNOSTICMODE = 8;
    public static final int ATTR_UNITSETTINGS = 9;
    public static final int ATTR_TESTPICTUREDISPLAY = 10;
    public static final int ATTR_SOURCESWITCH = 11;
    public static final int ATTR_PMLPASSWORD = 12;
    public static final int ATTR_PMLLEVEL = 13;
    public static final int MEMORYAREA_INITIAL_VALUE = 0;
    public static final int MEMORYAREA_MEM_RADIO = 1;
    public static final int MEMORYAREA_MEM_ADDRESSBOOK_PHONE = 2;
    public static final int MEMORYAREA_MEM_NAVIGATION = 3;
    public static final int MEMORYAREA_MEM_SDS = 4;
    public static final int MEMORYAREA_MEM_MME = 5;
    public static final int MEMORYAREA_DELETE_ALL = 6;
    public static final int DIAGNOSTICMODE_START = 0;
    public static final int DIAGNOSTICMODE_STOP = 1;
    public static final int TEMPERATURE_CELCIUS = 0;
    public static final int TEMPERATURE_FAHRENHEIT = 1;
    public static final int DISTANCESPEED_KM = 0;
    public static final int DISTANCESPEED_MILES = 1;
    public static final int PRESSURE_BAR = 0;
    public static final int PRESSURE_PSI = 1;
    public static final int PRESSURE_KPA = 2;
    public static final int VOLUME_LITER = 0;
    public static final int VOLUME_GALLONE_UK = 1;
    public static final int VOLUME_GALLONE_US = 2;
    public static final int CLOCKFORMAT_24H = 0;
    public static final int CLOCKFORMAT_12H = 1;
    public static final int DATEFORMAT_DAYMONTHYEAR = 0;
    public static final int DATEFORMAT_MONTHDAYYEAR = 1;
    public static final int DATEFORMAT_YEARMONTHDAY = 2;
    public static final int CONSUMPTION_MILESPERGALLONE_UK = 0;
    public static final int CONSUMPTION_MILESPERGALLONE_US = 1;
    public static final int CONSUMPTION_LITERPER100KM = 2;
    public static final int CONSUMPTION_KMPERLITER = 3;
    public static final int POPUP_INVALID = 0;
    public static final int POPUP_SHOWPOPUP = 1;
    public static final int POPUP_NOPOPUP = 2;
    public static final int POPUP_LANGUAGECHANGED = 3;
    public static final int SOURCESWITCH_INIT = 0;
    public static final int SOURCESWITCH_RADIO_AM = 1;
    public static final int SOURCESWITCH_RADIO_FM = 2;
    public static final int SOURCESWITCH_DAB = 3;
    public static final int SOURCESWITCH_SDARS = 4;
    public static final int SOURCESWITCH_TV = 5;
    public static final int SOURCESWITCH_INTERNALDRIVE = 6;
    public static final int TRAFFICSTATE_ACTIVE = 0;
    public static final int TRAFFICSTATE_INACTIVE = 1;
    public static final int HMISTATE_DEFAULT = 0;
    public static final int HMISTATE_ON = 1;
    public static final int ENGINEERINGMENUSTATE_DISABLED = 0;
    public static final int ENGINEERINGMENUSTATE_ENABLED = 1;
}

