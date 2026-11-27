/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.keypanel;

import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.global.DSIGlobal;

public interface DSIKeyPanel
extends DSIGlobal {
    public static final int VERSION_MAJOR = 2;
    public static final int VERSION_MINOR = 4;
    public static final int VERSION_BUILD = 0;
    public static final int GENERATOR_MAJOR = 1;
    public static final int GENERATOR_MINOR = 138;
    public static final int GENERATOR_PATCH = 3;
    public static final int ATTR_KEY = 1;
    public static final int ATTR_ENCODER = 2;
    public static final int DEVICETYPE_KEYPANEL = 0;
    public static final int KEY_INVALID = 0;
    public static final int KEY_MED = 1;
    public static final int KEY_MAIL = 2;
    public static final int KEY_TEL = 3;
    public static final int KEY_NAV = 4;
    public static final int KEY_TRAFFIC = 5;
    public static final int KEY_CAR = 6;
    public static final int KEY_SET = 7;
    public static final int KEY_SK_NW = 8;
    public static final int KEY_SK_SW = 9;
    public static final int KEY_PREV = 10;
    public static final int KEY_SK_NE = 11;
    public static final int KEY_SK_SE = 12;
    public static final int KEY_BACK = 13;
    public static final int KEY_NEXT = 14;
    public static final int KEY_TUN = 15;
    public static final int KEY_MENU = 16;
    public static final int KEY_VOL = 17;
    public static final int KEY_MFW_MODE = 18;
    public static final int KEY_MFW_PTT = 19;
    public static final int KEY_MFW_RESET = 20;
    public static final int KEY_MFW_ROLLER_LEFT = 21;
    public static final int KEY_MFW_ROLLER_RIGHT = 22;
    public static final int KEY_MFW_INFO = 23;
    public static final int KEY_JOYSTICK_M = 24;
    public static final int KEY_JOYSTICK_N = 25;
    public static final int KEY_JOYSTICK_NE = 26;
    public static final int KEY_JOYSTICK_E = 27;
    public static final int KEY_JOYSTICK_SE = 28;
    public static final int KEY_JOYSTICK_S = 29;
    public static final int KEY_JOYSTICK_SW = 30;
    public static final int KEY_JOYSTICK_W = 31;
    public static final int KEY_JOYSTICK_NW = 32;
    public static final int KEY_EJECT = 33;
    public static final int KEY_DISPLAY_KEY = 34;
    public static final int KBD_INVALID = 0;
    public static final int KBD_FCC = 1;
    public static final int KBD_FLC = 2;
    public static final int KBD_FRC = 3;
    public static final int KBD_MFW = 4;
    public static final int KBD_JOY_STICK = 5;
    public static final int KST_RELEASED = 0;
    public static final int KST_PRESSED = 1;
    public static final int KST_DOUBLEPRESSED = 2;
    public static final int KST_LONGPRESSED = 3;
    public static final short RT_SETILLUMINATION = 1000;

    public void setIllumination(int var1, int var2, boolean var3) throws DSINonFatalException, DSIFatalException;
}

