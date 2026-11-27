/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.diag;

public interface DiagnosisApplication {
    public static final int FALSE = 0;
    public static final int TRUE = 1;
    public static final int DIAG_APP_ID_TUNER = 1;
    public static final int DIAG_APP_ID_MEDIA = 2;
    public static final int DIAG_APP_ID_ADDRESSBOOK = 3;
    public static final int DIAG_APP_ID_PHONE = 4;
    public static final int DIAG_APP_ID_NAV = 5;
    public static final int DIAG_APP_ID_INFO = 6;
    public static final int DIAG_APP_ID_CAR = 7;
    public static final int DIAG_APP_ID_SDS = 8;
    public static final int DIAG_APP_ID_SETTINGS = 9;
    public static final int DIAG_ACTION_DEL_MEM = 1;
    public static final int DIAG_ACTION_BAND_CHANGE = 2;
    public static final int DIAG_ACTION_TUNE_STATION = 3;
    public static final int DIAG_ACTION_TUNE_FREQ = 4;
    public static final int DIAG_ACTION_SWITCH_SOURCE = 5;
    public static final int DIAG_ACTION_SWITCH_USER = 6;
    public static final int DIAG_ACTION_SET_TP_STATE = 7;
    public static final int DIAG_ACTION_UNIT_SETTINGS = 8;
    public static final int DIAG_ACTION_RESET_DVD_PM_PASSWORD = 9;
    public static final int DIAG_ACTION_RESET_DVD_PM_LEVEL = 10;

    public void performAction(int var1, Object var2);

    public void performAction(int var1, int var2);
}

