/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.interapp;

public interface HMIAudioManagementListener {
    public static final String CLIENT_ID = "CLIENT_ID";
    public static final int CLIENT_TUNER = 0;
    public static final int CLIENT_MEDIA = 1;
    public static final int CLIENT_POWER = 2;
    public static final int CLIENT_TIM = 3;
    public static final int CLIENT_SWDL = 4;
    public static final int CLIENT_PHONE = 5;

    public void updateAMAvailable(boolean var1);
}

