/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.tmc;

import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.global.DSIGlobal;

public interface DSITmc
extends DSIGlobal {
    public static final int VERSION_MAJOR = 9;
    public static final int VERSION_MINOR = 2;
    public static final int VERSION_BUILD = 0;
    public static final int GENERATOR_MAJOR = 1;
    public static final int GENERATOR_MINOR = 138;
    public static final int GENERATOR_PATCH = 3;
    public static final int ATTR_EVENTSONROUTE = 1;
    public static final int ATTR_EVENTSTOTAL = 2;
    public static final int ATTR_LOCATIONTABLEAVAILABLE = 3;
    public static final int ATTR_ETCLANGUAGE = 4;
    public static final int ATTR_TMCSTATE = 5;
    public static final int ATTR_ISENGINEERINGMODE = 6;
    public static final int ATTR_CURRENTLANGUAGE = 7;
    public static final int ATTR_ISTMCPROAVAILABLE = 8;
    public static final int NAVLANGUAGE_NL_UNDEF = 0;
    public static final int NAVLANGUAGE_NL_DANSK = 1;
    public static final int NAVLANGUAGE_NL_GERMAN = 2;
    public static final int NAVLANGUAGE_NL_ENGGB = 3;
    public static final int NAVLANGUAGE_NL_ENGUS = 4;
    public static final int NAVLANGUAGE_NL_SPANISH = 5;
    public static final int NAVLANGUAGE_NL_SPANISHUS = 6;
    public static final int NAVLANGUAGE_NL_FRENCH = 7;
    public static final int NAVLANGUAGE_NL_ITALIAN = 8;
    public static final int NAVLANGUAGE_NL_NETHERLANDS = 9;
    public static final int NAVLANGUAGE_NL_PORTUGUESE = 10;
    public static final int NAVLANGUAGE_NL_SWEDISH = 11;
    public static final int NAVLANGUAGE_NL_TURKISH = 12;
    public static final int NAVLANGUAGE_NL_FLEMISH = 13;
    public static final int NAVLANGUAGE_NL_ARABIC = 14;
    public static final int NAVLANGUAGE_NL_CHINESETRADITIONAL = 15;
    public static final int NAVLANGUAGE_NL_CHINESESIMPLE = 16;
    public static final int NAVLANGUAGE_NL_KOREAN = 17;
    public static final int NAVLANGUAGE_NL_JAPANESE = 18;
    public static final int TMC_NOT_AVAILABLE = 0;
    public static final int TMC_AVAILABLE_NOT_VALID = 1;
    public static final int TMC_AVAILABLE_AND_VALID = 2;
    public static final int NAR_AVAILABLE_AND_UNLOCKED = 3;
    public static final int NAR_NOT_AVAILABLE_AND_UNLOCKED = 4;
    public static final int NAR_LOCKED = 5;
    public static final int TMC_DEACTIVATED = 6;
    public static final short RT_SETTMCWINDOWONE = 1000;
    public static final short RT_SETTMCWINDOWTWO = 1001;
    public static final short RT_SETTMCWINDOWTHREE = 1002;
    public static final short RT_PHONEMESFORTMCMSG = 1003;
    public static final short RP_PHONEMESFORTMCMSG = 2000;
    public static final short RP_WINDOWCHANGE = 2001;
    public static final short RP_TMCWINDOWONE = 2002;
    public static final short RP_TMCWINDOWTWO = 2003;
    public static final short RP_TMCWINDOWTHREE = 2004;

    public void setTmcWindowOne(long var1, int var3, int[] var4) throws DSINonFatalException, DSIFatalException;

    public void setTmcWindowTwo(long var1, int var3, int[] var4) throws DSINonFatalException, DSIFatalException;

    public void setTmcWindowThree(long var1, int var3, int[] var4) throws DSINonFatalException, DSIFatalException;

    public void phonemesForTmcMsg(int var1) throws DSINonFatalException, DSIFatalException;
}

