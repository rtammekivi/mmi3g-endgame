/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.hmi.event;

import de.audi.atip.hmi.event.ATIPEvent;
import de.audi.atip.hmi.event.ATIPEventListener;

public class KeyEvent
extends ATIPEvent {
    public static final int KEYEVENT_FIRST = 10401;
    public static final int KEY_PRESSED = 10401;
    public static final int KEY_RELEASED = 10402;
    public static final int KEY_TURNED = 10403;
    public static final int KEY_MOVED = 10404;
    public static final int KEYEVENT_LAST = 10404;
    public static final int KEY_TUN = 1;
    public static final int KEY_MED = 2;
    public static final int KEY_MAIL = 3;
    public static final int KEY_TEL = 4;
    public static final int KEY_NAV = 5;
    public static final int KEY_TRAFFIC = 6;
    public static final int KEY_CAR = 7;
    public static final int KEY_SET = 8;
    public static final int KEY_SK_NW = 9;
    public static final int KEY_SK_SW = 10;
    public static final int KEY_SK_NE = 11;
    public static final int KEY_SK_SE = 12;
    public static final int KEY_PREV = 13;
    public static final int KEY_NEXT = 14;
    public static final int KEY_BACK = 15;
    public static final int INC_VOL_ENTER = 16;
    public static final int INC_MENU_ENTER = 17;
    public static final int KEY_PTT = 18;
    public static final int KEY_MODE = 19;
    public static final int INC_ROLLER_LEFT = 20;
    public static final int INC_ROLLER_RIGHT = 21;
    public static final int KEY_JOYSTICK = 22;
    public static final int KEY_PTT_LONGPRESSED = 23;
    public static final int KEY_SET_BACK = 24;
    public static final int KEY_SET_CAR = 25;
    public static final int KEY_SET_TRAFFIC = 26;
    public static final int KEY_CAR_TRAFFIC = 27;
    public static final int KEY_PTT_DOUBLEPRESSED = 28;
    public static final int KEY_RC_AC = 36;
    public static final int KEY_RC_SK_NW = 37;
    public static final int KEY_RC_SK_SW = 38;
    public static final int KEY_RC_SK_NE = 39;
    public static final int KEY_RC_SK_SE = 40;
    public static final int KEY_RC_BACK = 41;
    public static final int RC_INC_MENU_ENTER = 42;
    public static final int KEY_INFO = 43;
    public static final int VK_F1 = 1;
    public static final int VK_F2 = 2;
    public static final int VK_F3 = 3;
    public static final int VK_F4 = 4;
    public static final int VK_F5 = 5;
    public static final int VK_F6 = 6;
    public static final int VK_F7 = 7;
    public static final int VK_F8 = 8;
    public static final int VK_7 = 9;
    public static final int VK_1 = 10;
    public static final int VK_9 = 11;
    public static final int VK_3 = 12;
    public static final int VK_LEFT = 13;
    public static final int VK_RIGHT = 14;
    public static final int VK_SPACE = 15;
    public static final int VK_A = 16;
    public static final int VK_5 = 17;
    private int keyCode;
    private long when;

    public KeyEvent(ATIPEventListener aTIPEventListener, int n, int n2) {
        super(aTIPEventListener, n);
        this.keyCode = n2;
    }

    public KeyEvent(ATIPEventListener aTIPEventListener, int n, long l, int n2) {
        super(aTIPEventListener, n);
        this.keyCode = n2;
        this.when = l;
    }

    public int getKeyCode() {
        return this.keyCode;
    }

    public long getWhen() {
        return this.when;
    }

    String type2Text() {
        switch (this.getID()) {
            case 10401: {
                return "KEY_PRESSED";
            }
            case 10402: {
                return "KEY_RELEASED";
            }
            case 10403: {
                return "KEY_TYPED";
            }
            case 10404: {
                return "KEY_MOVED";
            }
        }
        return "<UNKNOWN>";
    }

    String keycode2Text() {
        switch (this.keyCode) {
            case 1: {
                return "KEY_TUN";
            }
            case 2: {
                return "KEY_MED";
            }
            case 3: {
                return "KEY_MAIL";
            }
            case 4: {
                return "KEY_TEL";
            }
            case 5: {
                return "KEY_NAV";
            }
            case 6: {
                return "KEY_TRAFFIC";
            }
            case 7: {
                return "KEY_CAR";
            }
            case 8: {
                return "KEY_SET";
            }
            case 9: {
                return "KEY_SK_NW";
            }
            case 10: {
                return "KEY_SK_SW";
            }
            case 11: {
                return "KEY_SK_NE";
            }
            case 12: {
                return "KEY_SK_SE";
            }
            case 13: {
                return "KEY_PREV";
            }
            case 14: {
                return "KEY_NEXT";
            }
            case 15: {
                return "KEY_BACK";
            }
            case 16: {
                return "INC_VOL_ENTER";
            }
            case 17: {
                return "INC_MENU_ENTER";
            }
            case 18: {
                return "KEY_PTT";
            }
            case 19: {
                return "KEY_MODE";
            }
            case 20: {
                return "INC_ROLLER_LEFT";
            }
            case 21: {
                return "INC_ROLLER_RIGHT";
            }
            case 22: {
                return "JOYSTICK";
            }
            case 23: {
                return "PTT_LONGPRESSED";
            }
            case 28: {
                return "PTT_DOUBLEPRESSED";
            }
            case 24: {
                return "KEY_SET_BACK";
            }
            case 25: {
                return "KEY_SET_CAR";
            }
            case 26: {
                return "KEY_SET_TRAFFIC";
            }
            case 27: {
                return "KEY_CAR_TRAFFIC";
            }
            case 36: {
                return "KEY_RC_AC";
            }
            case 37: {
                return "KEY_RC_SK_NW";
            }
            case 38: {
                return "KEY_RC_SK_SW";
            }
            case 39: {
                return "KEY_RC_SK_NE";
            }
            case 40: {
                return "KEY_RC_SK_SE";
            }
            case 41: {
                return "KEY_RC_BACK";
            }
            case 42: {
                return "RC_INC_MENU_ENTER";
            }
            case 43: {
                return "KEY_INFO";
            }
        }
        return "<UNKNOWN>";
    }

    public String toString() {
        return "de.audi.atip.hmi.event.KeyEvent: [" + this.getPosted() + "] type = " + this.type2Text() + " (" + this.getID() + "), keyCode = " + this.keycode2Text() + " (" + this.keyCode + ")";
    }
}

