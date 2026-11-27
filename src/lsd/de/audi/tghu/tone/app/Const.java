/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.tone.app;

import de.audi.atip.sysapp.SysConst;

final class Const {
    private static final boolean REGION_JAPAN = SysConst.getSysConst(29) == 3;
    private static final boolean REGION_CHINA = SysConst.getSysConst(29) == 2;
    public static final boolean REGION_ASIA = REGION_JAPAN || REGION_CHINA;
    static final int DYN_SOUND_CONTROL_ACTIVE = 0;
    static final int DYN_SOUND_CONTROL_INACTIVE = 1;
    static final int TITLE_TUNER = 1;
    static final int TITLE_MEDIA = 2;
    static final int MODULE_SYSTEM = 0;
    static final int MODULE_TUNER = 1;
    static final int MODULE_MEDIA = 2;
    static final int MODULE_PHONE = 3;
    static final int MODULE_NAVI = 4;
    static final int SOFTKEYS_SETUP = 0;
    static final int SOFTKEYS_TUNER = 1;
    static final int SOFTKEYS_CD_DVD_MP3_MD = 2;
    static final int SOFTKEYS_TV = 3;
    static final int SOFTKEYS_EXT_AV_AUDIO = 4;
    static final int DSP_MENU_BASIC = 0;
    static final int DSP_MENU_STANDARD = 1;
    static final int DSP_MENU_PREMIUM = 2;
    static final int DSP_MENU_ADVANCED = 3;

    Const() {
    }
}

