/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.power;

public interface PowerEventListener {
    public static final int POWERSTATE_OFF = 0;
    public static final int POWERSTATE_ON = 1;
    public static final int POWERSTATE_ON_NODISPLAY = 2;
    public static final int POWERSTATE_STANDBY = 3;
    public static final int POWERSTATE_STANDBY_SHUTDOWN = 4;
    public static final int POWERSTATE_ON_SLEEPSCREEN = 5;
    public static final int POWERSTATE_ON_REARVIEW = 6;
    public static final int EXTENDED_POWERSTATE_REARVIEW_ACTIVE = 100;
    public static final int EXTENDED_POWERSTATE_REARVIEW_INACTIVE = 101;
    public static final int EXTENDED_POWERSTATE_CLIMATE_ACTIVE = 102;
    public static final int EXTENDED_POWERSTATE_CLIMATE_INACTIVE = 103;
    public static final int EXTENDED_POWERSTATE_CALL_ACTIVE = 104;
    public static final int EXTENDED_POWERSTATE_CALL_INACTIVE = 105;
    public static final int EXTENDED_POWERSTATE_Q21_ACTIVE = 106;
    public static final int EXTENDED_POWERSTATE_Q21_INACTIVE = 107;
    public static final int EXTENDED_POWERSTATE_DOWNLOAD_ACTIVE = 108;
    public static final int EXTENDED_POWERSTATE_DOWNLOAD_INACTIVE = 109;
    public static final int EXTENDED_POWERSTATE_Q4_ACTIVE = 110;
    public static final int EXTENDED_POWERSTATE_Q4_INACTIVE = 111;

    public void processPowerEvent(int var1);
}

