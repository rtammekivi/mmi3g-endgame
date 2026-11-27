/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.interapp;

public interface ToneService {
    public static final int ROTARY_ASIA_NAV_VOLUME = 0;
    public static final int ROTARY_ASIA_NAV_ATTENUATION = 1;
    public static final int VOLUME_MENU_NONE = -1;
    public static final int VOLUME_MENU_TA = 0;
    public static final int VOLUME_MENU_SDS = 1;
    public static final int VOLUME_MENU_RINGTONE = 2;
    public static final int VOLUME_MENU_NAVI = 3;
    public static final int VOLUME_MENU_LOWERED_ENTERTAINMENT = 4;
    public static final int VOLUME_MENU_PHONE_CALL = 5;

    public void activeVolumeSetting(int var1);

    public void naviInUse(boolean var1);

    public void setRangeLimits(int var1, int var2, int var3);

    public void setRangeValue(int var1, int var2);
}

