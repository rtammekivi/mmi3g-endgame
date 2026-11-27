/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.infotainmentrecorder;

import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.global.DSIGlobal;

public interface DSIInfotainmentRecorder
extends DSIGlobal {
    public static final int VERSION_MAJOR = 2;
    public static final int VERSION_MINOR = 0;
    public static final int VERSION_BUILD = 0;
    public static final int GENERATOR_MAJOR = 1;
    public static final int GENERATOR_MINOR = 138;
    public static final int GENERATOR_PATCH = 3;
    public static final int ATTR_ENABLEDTRIGGERS = 1;
    public static final int ATTR_AVAILABLEFIDS = 2;
    public static final int TTRIGGERTYPES_UNUSED = 0;
    public static final int TTRIGGERTYPES_TEMP_SYSTEM_TEMP = 1;
    public static final int TTRIGGERTYPES_TEMP_SYSTEM_DVD_DRIVE_TEMPHIGH = 2;
    public static final int TTRIGGERTYPES_TEMP_SYSTEM_CD_DRIVE_TEMPHIGH = 3;
    public static final int TTRIGGERTYPES_TEMP_SYSTEM_DVD_DRIVE_TEMPLOW = 4;
    public static final int TTRIGGERTYPES_TEMP_SYSTEM_CD_DRIVE_TEMPLOW = 5;
    public static final int TTRIGGERTYPES_TEMP_SYSTEM_DVD_DRIVE_DAMAGED = 6;
    public static final int TTRIGGERTYPES_TEMP_SYSTEM_CD_DRIVE_DAMAGED = 7;
    public static final int TTRIGGERTYPES_SYSTEM_DRIVE_READERROR = 8;
    public static final int TTRIGGERTYPES_SYSTEM_HDD_DEFECT = 9;
    public static final int TTRIGGERTYPES_SYSTEM_HDD_PRESURE = 10;
    public static final int TTRIGGERTYPES_SYSTEM_OVER_HEAT = 11;
    public static final int TTRIGGERTYPES_SYSTEM_DRIVE_ERROR = 12;
    public static final int TTRIGGERTYPES_TEL_PHONE_NOT_FUNCTIONAL = 13;
    public static final int TTRIGGERTYPES_TEL_PHONE_TEMPERATURE_OFF = 14;
    public static final int TTRIGGERTYPES_TEL_SECCO_BLOCKED = 15;
    public static final int TTRIGGERTYPES_IRC_EXCEPTION_TRIGGER = 61;
    public static final int TTRIGGERTYPES_IRC_RESET_TRIGGER = 62;
    public static final int TTRIGGERTYPES_IRC_HOTKEY_TRIGGER = 63;
    public static final short RT_MMIPANEL_LOGENTRY = 1000;
    public static final short RT_AUDIOMANAGMENT_LOGENTRY = 1001;
    public static final short RT_KEYBD_LOGENTRY = 1002;
    public static final short RT_TIMER_LOGENTRY = 1003;
    public static final short RT_MEMORY_LOGENTRY = 1004;
    public static final short RT_ONOFF_WAKE_UP_REASON_LOGENTRY = 1005;
    public static final short RT_ONOFF_LAST_CURRENT_MMI_STATE_LOGENTRY = 1006;
    public static final short RT_ONOFF_LAST_SELECTED_MMI_STATE_LOGENTRY = 1007;
    public static final short RT_ONOFF_CURRENT_MMI_STATE_LOGENTRY = 1008;
    public static final short RT_ONOFF_SELECTED_MMI_STATE_LOGENTRY = 1009;
    public static final short RT_ONOFF_TERMINAL_S15_STATE_LOGENTRY = 1010;
    public static final short RT_ONOFF_STATE_TRANSITION_LOGENTRY = 1011;
    public static final short RT_ONOFF_SHUTDOWN_REASON_LOGENTRY = 1012;
    public static final short RT_BACKUPTRIGGER = 1013;
    public static final short RT_ENABLETRIGGER = 1014;
    public static final short RT_LOGINIT = 1015;
    public static final short RT_LOGBACKUP = 1016;

    public void mMIPanel_LogEntry(String var1) throws DSINonFatalException, DSIFatalException;

    public void audioManagment_LogEntry(short var1, short var2, short var3, short var4, long var5) throws DSINonFatalException, DSIFatalException;

    public void keyBd_LogEntry(int var1, int var2, int var3) throws DSINonFatalException, DSIFatalException;

    public void timer_LogEntry(long var1, long var3, long var5, long var7, long var9, long var11, String var13) throws DSINonFatalException, DSIFatalException;

    public void memory_LogEntry(long var1, long var3) throws DSINonFatalException, DSIFatalException;

    public void onOff_wake_up_reason_LogEntry(short var1) throws DSINonFatalException, DSIFatalException;

    public void onOff_last_current_MMI_state_LogEntry(short var1) throws DSINonFatalException, DSIFatalException;

    public void onOff_last_selected_MMI_state_LogEntry(short var1) throws DSINonFatalException, DSIFatalException;

    public void onOff_current_MMI_state_LogEntry(short var1) throws DSINonFatalException, DSIFatalException;

    public void onOff_selected_MMI_state_LogEntry(short var1) throws DSINonFatalException, DSIFatalException;

    public void onOff_terminal_S15_state_LogEntry(short var1) throws DSINonFatalException, DSIFatalException;

    public void onOff_state_transition_LogEntry(short var1) throws DSINonFatalException, DSIFatalException;

    public void onOff_shutdown_reason_LogEntry(short var1) throws DSINonFatalException, DSIFatalException;

    public void backupTrigger(int var1) throws DSINonFatalException, DSIFatalException;

    public void enableTrigger(boolean var1, int var2) throws DSINonFatalException, DSIFatalException;

    public void logInit(int var1) throws DSINonFatalException, DSIFatalException;

    public void logBackup(int var1) throws DSINonFatalException, DSIFatalException;
}

