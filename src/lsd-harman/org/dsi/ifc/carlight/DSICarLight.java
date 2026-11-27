/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.carlight;

import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.global.DSIGlobal;

public interface DSICarLight
extends DSIGlobal {
    public static final int VERSION_MAJOR = 2;
    public static final int VERSION_MINOR = 0;
    public static final int VERSION_BUILD = 0;
    public static final int GENERATOR_MAJOR = 1;
    public static final int GENERATOR_MINOR = 138;
    public static final int GENERATOR_PATCH = 3;
    public static final int ATTR_INTLIGHTCAPABILITIES = 1;
    public static final int ATTR_INTLIGHTACTIVEPROFILE = 2;
    public static final int ATTR_INTLIGHTSTANDARD = 3;
    public static final int ATTR_INTLIGHTHIGHWAY = 4;
    public static final int ATTR_INTLIGHTCITY = 5;
    public static final int ATTR_INTLIGHTCOCKPIT = 6;
    public static final int ATTR_INTLIGHTFOND = 7;
    public static final int ATTR_INTLIGHTADDON1 = 8;
    public static final int ATTR_INTLIGHTADDON2 = 9;
    public static final int ATTR_EXTLIGHTCAPABILITIES = 10;
    public static final int ATTR_EXTLIGHTCOMINGHOME = 11;
    public static final int ATTR_EXTLIGHTLEAVINGHOME = 12;
    public static final int ATTR_EXTLIGHTSWITCHONSENSITIVITY = 13;
    public static final int ATTR_EXTLIGHTFULLBEAM = 14;
    public static final int ATTR_EXTLIGHTDAYLIGHT = 15;
    public static final int ATTR_EXTLIGHTTOURISTLIGHT = 16;
    public static final int AVAILABILITY_NOT_AVAILABLE = 0;
    public static final int AVAILABILITY_TEMP_NOT_AVAIABLE = 1;
    public static final int AVAILABILITY_AVAILABLE = 2;
    public static final int EXTLIGHTSWITCHONTIME_SWITCH_ON_TIME_SOON = 0;
    public static final int EXTLIGHTSWITCHONTIME_SWITCH_ON_TIME_MEDIUM = 1;
    public static final int EXTLIGHTSWITCHONTIME_SWITCH_ON_TIME_LATE = 2;
    public static final int INTLIGHTPROFILES_NONE = 0;
    public static final int INTLIGHTPROFILES_STANDARD = 1;
    public static final int INTLIGHTPROFILES_HIGHWAY = 2;
    public static final int INTLIGHTPROFILES_CITY = 3;
    public static final int INTLIGHTPROFILES_COCKPIT = 4;
    public static final int INTLIGHTPROFILES_FOND = 5;
    public static final int INTLIGHTPROFILES_ADDON1 = 6;
    public static final int INTLIGHTPROFILES_ADDON2 = 7;
    public static final short RT_SETEXTLIGHTCOMINGHOME = 1000;
    public static final short RT_SWITCHEXTLIGHTLEAVINGHOME = 1001;
    public static final short RT_SETEXTLIGHTSWITCHONSENSITIVITY = 1002;
    public static final short RT_SWITCHEXTLIGHTFULLBEAM = 1003;
    public static final short RT_SWITCHEXTLIGHTDAYLIGHT = 1004;
    public static final short RT_SWITCHEXTLIGHTTOURISTLIGHT = 1005;
    public static final short RT_SETINTLIGHTACTIVEPROFILE = 1006;
    public static final short RT_SETINTLIGHTSTANDARD = 1007;
    public static final short RT_SETINTLIGHTHIGHWAY = 1008;
    public static final short RT_SETINTLIGHTCITY = 1009;
    public static final short RT_SETINTLIGHTCOCKPIT = 1010;
    public static final short RT_SETINTLIGHTFOND = 1011;
    public static final short RT_SETINTLIGHTADDON1 = 1012;
    public static final short RT_SETINTLIGHTADDON2 = 1013;

    public void setExtLightComingHome(int var1) throws DSINonFatalException, DSIFatalException;

    public void switchExtLightLeavingHome(boolean var1) throws DSINonFatalException, DSIFatalException;

    public void setExtLightSwitchOnSensitivity(int var1) throws DSINonFatalException, DSIFatalException;

    public void switchExtLightFullBeam(boolean var1) throws DSINonFatalException, DSIFatalException;

    public void switchExtLightDayLight(boolean var1) throws DSINonFatalException, DSIFatalException;

    public void switchExtLightTouristLight(boolean var1) throws DSINonFatalException, DSIFatalException;

    public void setIntLightActiveProfile(int var1) throws DSINonFatalException, DSIFatalException;

    public void setIntLightStandard(int var1) throws DSINonFatalException, DSIFatalException;

    public void setIntLightHighway(int var1) throws DSINonFatalException, DSIFatalException;

    public void setIntLightCity(int var1) throws DSINonFatalException, DSIFatalException;

    public void setIntLightCockpit(int var1) throws DSINonFatalException, DSIFatalException;

    public void setIntLightFond(int var1) throws DSINonFatalException, DSIFatalException;

    public void setIntLightAddon1(int var1) throws DSINonFatalException, DSIFatalException;

    public void setIntLightAddon2(int var1) throws DSINonFatalException, DSIFatalException;
}

