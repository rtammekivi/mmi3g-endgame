/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.msg;

public interface MessageDistributor {
    public static final int STARTLEVEL_CHANGED = 0;
    public static final int LOGGING_STATE_CHANGED = 1;
    public static final int LANGUAGE_CHANGED = 2;
    public static final int FULL_SYSTEM_START_DONE = 4;
    public static final int SWDL_STARTING = 5;
    public static final int SWDL_RUNNING = 6;
    public static final int SWDL_FINISHED = 7;
    public static final int CMD_TUNER_FULL_INIT = 10;
    public static final int UPDATE_FSC = 20;
    public static final int START_EXTENDED_KEY_COMBINATIONS = 21;
    public static final int STOP_EXTENDED_KEY_COMBINATIONS = 22;
    public static final int RESET_BLUETOOTH_SETTINGS = 23;
    public static final int RESET_CD_SETTINGS = 24;
    public static final int RESET_MMI_SETTINGS = 25;
    public static final int RESET_NAV_MEMORY_SETTINGS = 26;
    public static final int RESET_NAV_SETTINGS = 27;
    public static final int RESET_SDS_SETTINGS = 28;
    public static final int RESET_SOUND_SETTINGS = 29;
    public static final int RESET_TVAV_SETTINGS = 30;
    public static final int RESET_PHONE_SETTINGS = 31;
    public static final int RESET_TUNER_SETTINGS = 32;
    public static final int RESET_ADDRESSBOOK_SETTINGS = 33;
    public static final int RESET_ADDRESSBOOK_DELETE_ALL = 36;
    public static final int RESET_MEDIA_ALL = 39;
    public static final int RESET_MEDIA_SETTINGS = 40;
    public static final int UNITS_CHANGED = 34;
    public static final int PHONE_LOCKSTATE_CHANGED = 35;
    public static final int TIME_CHANGED = 37;
    public static final int DATE_CHANGED = 38;
    public static final int IRC_HOTKEY_PRESSED = 41;
    public static final int COMBI_TIME_AVAILABLE = 42;
    public static final int DIAGNOSIS_ACTIVE = 43;
    public static final int DIAGNOSIS_INACTIVE = 44;
    public static final int MOST_STATE_CHANGED = 45;
    public static final int MENU_EXTENSIONS = 46;
    public static final int LANGUAGE_CHANGED_HMI_ONLY = 47;

    public void sendMessage(int var1);
}

