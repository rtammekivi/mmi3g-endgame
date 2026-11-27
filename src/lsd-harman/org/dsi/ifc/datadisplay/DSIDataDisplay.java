/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.datadisplay;

import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.global.DSIGlobal;

public interface DSIDataDisplay
extends DSIGlobal {
    public static final int VERSION_MAJOR = 5;
    public static final int VERSION_MINOR = 0;
    public static final int VERSION_BUILD = 0;
    public static final int GENERATOR_MAJOR = 1;
    public static final int GENERATOR_MINOR = 138;
    public static final int GENERATOR_PATCH = 3;
    public static final int ATTR_COMBISTATE = 1;
    public static final int ATTR_COMBIVERSION = 2;
    public static final int ATTR_NUMOFSTATELINES = 3;
    public static final int ATTR_NUMOFLISTLINES = 4;
    public static final int ATTR_STATELINEFRAME = 5;
    public static final int ATTR_LISTFRAME = 6;
    public static final int ATTR_ROUTEGUIDANCEFRAME = 7;
    public static final int FRAMEID_UNDEFINED = 0;
    public static final int FRAMEID_STATUSLINE = 1;
    public static final int FRAMEID_LIST = 2;
    public static final int FRAMEID_RGI = 3;
    public static final int FRAMEVISIBILITY_UNDEFINED = 0;
    public static final int FRAMEVISIBILITY_NOT_SHOWN = 1;
    public static final int FRAMEVISIBILITY_SHOWN = 2;
    public static final int REASONVISIBILITYCHANGE_UNDEFINED = 0;
    public static final int REASONVISIBILITYCHANGE_SHOW = 1;
    public static final int REASONVISIBILITYCHANGE_HIDE = 2;
    public static final int REASONVISIBILITYCHANGE_CLOSE = 3;
    public static final int REASONVISIBILITYCHANGE_STATE = 4;
    public static final int REASONVISIBILITYCHANGE_AUTONOMUOS = 5;
    public static final int COMBIPOWERSTATE_UNDEFINED = 0;
    public static final int COMBIPOWERSTATE_OFF = 1;
    public static final int COMBIPOWERSTATE_ON = 2;
    public static final int COMBIPOWERSTATE_FATAL_ERROR = 3;
    public static final int MANUFACTURER_UNDEFINED = 0;
    public static final int MANUFACTURER_BOSCH_AM = 1;
    public static final int MANUFACTURER_BOSCH_OEM = 2;
    public static final int MANUFACTURER_HARMAN_BECKER = 3;
    public static final int MANUFACTURER_SIEMENS_VDO = 4;
    public static final int MANUFACTURER_MOTO_METER = 5;
    public static final int MANUFACTURER_NOKIA = 6;
    public static final int MANUFACTURER_MAGNETI_MARELLI = 7;
    public static final int COUNTRY_UNDEFINED = 0;
    public static final int COUNTRY_NO_INFO = 1;
    public static final int COUNTRY_GERMANY = 2;
    public static final int COUNTRY_USA = 3;
    public static final int COUNTRY_CANADA = 4;
    public static final int COUNTRY_UK = 5;
    public static final int COUNTRY_AUSTRALIA = 6;
    public static final int COUNTRY_JAPAN = 7;
    public static final int COUNTRY_REST_OF_WORLD = 8;
    public static final int VARIANT_UNDEFINED = 0;
    public static final int VARIANT_NO_INFO = 1;
    public static final int VARIANT_LEFT_HAND_DRIVE_KILOMETER = 2;
    public static final int VARIANT_RIGHT_HAND_DRIVE_KILOMETER = 3;
    public static final int VARIANT_LEFT_HAND_DRIVE_MILES = 4;
    public static final int VARIANT_RIGHT_HAND_DRIVE_MILES = 5;
    public static final int LANGUAGE_UNDEFINED = 0;
    public static final int LANGUAGE_NO_INFO = 1;
    public static final int LANGUAGE_GERMAN = 2;
    public static final int LANGUAGE_ENGLISH = 3;
    public static final int LANGUAGE_FRENCH = 4;
    public static final int LANGUAGE_ITALIAN = 5;
    public static final int LANGUAGE_SPANISH = 6;
    public static final int LANGUAGE_PORTUGUESE = 7;
    public static final int COLORDEPTH_UNDEFINED = 0;
    public static final int COLORDEPTH_ONE = 1;
    public static final int COLORDEPTH_TWO = 2;
    public static final int COLORDEPTH_FOUR = 3;
    public static final int COLORDEPTH_EIGHT = 4;
    public static final int COLORDEPTH_SIXTEEN = 5;
    public static final int COLORDEPTH_TWENTY_FOUR = 6;
    public static final int STYLE_UNDEFINED = 0;
    public static final int STYLE_TELEPHONE = 1;
    public static final int STYLE_RADIO = 2;
    public static final int STYLE_ADRESSBOOK = 3;
    public static final int STYLE_CAR = 4;
    public static final int STYLE_NAVI = 5;
    public static final int STYLE_MEDIA = 6;
    public static final int LISTLINE_UNDEFINED = 0;
    public static final int LISTLINE_FIRST = 1;
    public static final int LISTLINE_SECOND = 2;
    public static final int LISTLINE_THIRD = 3;
    public static final int LISTLINE_FOURTH = 4;
    public static final int STATELINECELL_UNDEFINED = 0;
    public static final int STATELINECELL_CENTER = 1;
    public static final int STATELINECELL_COMPLETE = 2;
    public static final int RESPONSESTATE_UNDEFINED = 0;
    public static final int RESPONSESTATE_RUNNING = 1;
    public static final int RESPONSESTATE_DONE = 2;
    public static final int RESPONSESTATE_NOT_POSSIBLE = 3;
    public static final short RT_SHOWFRAME = 1000;
    public static final short RT_HIDEFRAME = 1001;
    public static final short RT_SETSTYLE = 1002;
    public static final short RT_SETMANEUVER = 1003;
    public static final short RT_SETDISTANCEBAR = 1004;
    public static final short RT_SETSTREETNAME = 1005;
    public static final short RT_SETDISTANCETOMANEUVER = 1006;
    public static final short RT_SETESTIMATEDTIMEOFARRIVE = 1007;
    public static final short RT_SETDISTANCETODESTINATION = 1008;
    public static final short RT_SETSTATELINE = 1009;
    public static final short RT_SETTITLELINE = 1010;
    public static final short RT_SETTEXTINLIST = 1011;
    public static final short RT_SETCURSOR = 1012;
    public static final short RT_SETPHONEFIELDSTRENGTH = 1013;
    public static final short RP_FRAMESTATE = 2000;

    public void showFrame(int var1) throws DSINonFatalException, DSIFatalException;

    public void hideFrame(int var1) throws DSINonFatalException, DSIFatalException;

    public void setStyle(int var1) throws DSINonFatalException, DSIFatalException;

    public void setManeuver(short[] var1) throws DSINonFatalException, DSIFatalException;

    public void setDistanceBar(byte var1) throws DSINonFatalException, DSIFatalException;

    public void setStreetName(String var1) throws DSINonFatalException, DSIFatalException;

    public void setDistanceToManeuver(String var1) throws DSINonFatalException, DSIFatalException;

    public void setEstimatedTimeOfArrive(String var1) throws DSINonFatalException, DSIFatalException;

    public void setDistanceToDestination(String var1) throws DSINonFatalException, DSIFatalException;

    public void setStateLine(String var1, int var2) throws DSINonFatalException, DSIFatalException;

    public void setTitleLine(String var1) throws DSINonFatalException, DSIFatalException;

    public void setTextInList(String var1, int var2, boolean var3) throws DSINonFatalException, DSIFatalException;

    public void setCursor(int var1, boolean var2, boolean var3, boolean var4) throws DSINonFatalException, DSIFatalException;

    public void setPhoneFieldStrength(String var1) throws DSINonFatalException, DSIFatalException;
}

