/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.carservice;

import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.global.DSIGlobal;

public interface DSICarService
extends DSIGlobal {
    public static final int VERSION_MAJOR = 3;
    public static final int VERSION_MINOR = 2;
    public static final int VERSION_BUILD = 0;
    public static final int GENERATOR_MAJOR = 1;
    public static final int GENERATOR_MINOR = 138;
    public static final int GENERATOR_PATCH = 3;
    public static final int ATTR_SWITCHOFFSTATE = 1;
    public static final int ATTR_BATTERYCHARGESTATE = 2;
    public static final int ATTR_VIN = 3;
    public static final int ATTR_OILLEVELLARGE = 4;
    public static final int ATTR_OILLEVELSMALL = 5;
    public static final int ATTR_OILLEVELSOURCE = 6;
    public static final int ATTR_CLAMPSIGNAL = 7;
    public static final int ATTR_BRIGHTNESS = 8;
    public static final int ATTR_FUELWARNING = 9;
    public static final int ATTR_MOTORDATASTOPFLAG = 10;
    public static final int ATTR_VELOCITY = 11;
    public static final int ATTR_REVOLUTION = 12;
    public static final int ATTR_AUDIOPARKINGSYSTEMACTIVE = 13;
    public static final int ATTR_SERVICECAPABILITIES = 14;
    public static final int ATTR_DISPLAYTURNMECHSTATUS = 15;
    public static final int ATTR_TVVELOCITYTHRESHOLD = 16;
    public static final int ATTR_CARVELOCITYTHRESHOLD = 17;
    public static final int ATTR_EXTERNLIGHTACTIVE = 18;
    public static final int ATTR_DISPLAYTURNMECHDIAGSTATE = 19;
    public static final int ATTR_MOVINGISACTIVE = 20;
    public static final int ATTR_HDDVELOCITYTHRESHOLD = 21;
    public static final int ATTR_BROWSERSLIDESSHOWVELOCITYTHRESHOLD = 22;
    public static final int ATTR_BROWSERBORDBOOKSHOWVELOCITYTHRESHOLD = 23;
    public static final int ATTR_BROWSERTRAVELAGENTVELOCITYTHRESHOLD = 24;
    public static final int ATTR_BROWSEWEBVELOCITYTHRESHOLD = 25;
    public static final int BATTERYSWITCHOFFSTATES_MOD_STUFE_0 = 0;
    public static final int BATTERYSWITCHOFFSTATES_MOD_STUFE_1 = 1;
    public static final int BATTERYSWITCHOFFSTATES_MOD_STUFE_2 = 2;
    public static final int BATTERYSWITCHOFFSTATES_MOD_STUFE_3 = 3;
    public static final int BATTERYSWITCHOFFSTATES_MOD_STUFE_4 = 4;
    public static final int BATTERYSWITCHOFFSTATES_MOD_STUFE_21 = 5;
    public static final int BATTERYSWITCHOFFSTATES_MOD_STUFE_5 = 6;
    public static final int BATTERYSWITCHOFFSTATES_MOD_STUFE_6 = 7;
    public static final int SERVICEDISTANCE_SIA_UNDEFINED = 0;
    public static final int SERVICEDISTANCE_SIA_NOTCALCULETED = 1;
    public static final int SERVICEDISTANCE_SIA_VALID_OVER_SERVICE_EVENT = 2;
    public static final int SERVICEDISTANCE_SIA_VALID_UNDER_SERVICE_EVENT = 3;
    public static final int OILLEVELSTATE_UNKNOWN_FUNCTION = 0;
    public static final int OILLEVELSTATE_OIL_LEVEL_WILL_BE_MEASURED = 1;
    public static final int OILLEVELSTATE_OIL_LEVEL_UNDER_MIN = 2;
    public static final int OILLEVELSTATE_OIL_LEVEL_BY_MIN = 3;
    public static final int OILLEVELSTATE_OIL_12_5_PERCENT = 4;
    public static final int OILLEVELSTATE_OIL_25_PERCENT = 5;
    public static final int OILLEVELSTATE_OIL_37_5_PERCENT = 6;
    public static final int OILLEVELSTATE_OIL_50_PERCENT = 7;
    public static final int OILLEVELSTATE_OIL_62_5_PERCENT = 8;
    public static final int OILLEVELSTATE_OIL_75_PERCENT = 9;
    public static final int OILLEVELSTATE_OIL_87_5_PERCENT = 10;
    public static final int OILLEVELSTATE_OIL_BY_MAX_PERCENT = 11;
    public static final int OILLEVELSTATE_OIL_OVER_MAX_PERCENT = 12;
    public static final int OILLEVELSTATE_DATA_INVALID = 13;
    public static final int AVAILABILITY_NOT_AVAILABLE = 0;
    public static final int AVAILABILITY_TEMP_NOT_AVAILABLE = 1;
    public static final int AVAILABILITY_AVAILABLE = 2;
    public static final int DISPLAYMECHSTATE_DISPLAY_IS_CLOSED = 0;
    public static final int DISPLAYMECHSTATE_DISPLAY_IS_OPEN = 1;
    public static final int DISPLAYMECHSTATE_DISPLAY_IS_NOT_IN_THE_END_POSITION_AND_NO_MOVING = 2;
    public static final int DISPLAYMECHSTATE_DISPLAY_WILL_BE_CLOSE = 3;
    public static final int DISPLAYMECHSTATE_DISPLAY_WILL_BE_OPEN = 4;
    public static final short RT_SETTMDISPLAYSTATE = 1000;

    public void setTMDisplayState(boolean var1) throws DSINonFatalException, DSIFatalException;
}

