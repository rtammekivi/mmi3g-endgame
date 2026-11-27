/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.tuner.app;

public class TunerStatus {
    public static boolean bandChangeTriggeredByCombi = false;
    public static boolean combiMemListActive = false;
    public static boolean funcWheelActive = false;
    public static boolean memoryLongpressActive = false;
    public static boolean timReadOutActive = false;
    public static boolean hmiActive = false;
    public static boolean hasAudioFocus = false;
    public static boolean diagnosisActive = false;
    public static boolean memoryListInitialized;
    public static boolean scanModeIsActive;
    public static boolean scanTimerStarted;
    public static boolean tunerVisible;
    public static boolean bandChangeAllowed;
    public static int activeScreen;
    public static long startingScanFrequency;
    public static boolean startingScanFrequencyLeft;
    public static boolean taVolumeAdjustmentActive;
    public static boolean tmpScreenActive;
    public static boolean autostoreActive;
    public static boolean volumeLockFm;
    public static boolean memoryListCursorsJoined;
    public static boolean combiMemoryListCursorsJoined;
    public static boolean displayStationNames;
    public static boolean bandListVisible;
    public static boolean seekActive;
    public static boolean hdInfo;
    public static boolean hdModeOn;
    public static boolean sdarsTooltipDisabled;

    public static String dump() {
        StringBuffer stringBuffer = new StringBuffer();
        stringBuffer.append("bandChangeTriggeredByCombi: ");
        stringBuffer.append(bandChangeTriggeredByCombi);
        stringBuffer.append("\n");
        stringBuffer.append("combiMemListActive: ");
        stringBuffer.append(combiMemListActive);
        stringBuffer.append("\n");
        stringBuffer.append("hmiActive: ");
        stringBuffer.append(hmiActive);
        stringBuffer.append("\n");
        stringBuffer.append("hasAudioFocus: ");
        stringBuffer.append(hasAudioFocus);
        stringBuffer.append("\n");
        stringBuffer.append("memoryListInitialized: ");
        stringBuffer.append(memoryListInitialized);
        stringBuffer.append("\n");
        stringBuffer.append("scanModeActive: ");
        stringBuffer.append(scanModeIsActive);
        stringBuffer.append("\n");
        stringBuffer.append("scanTimerStarted: ");
        stringBuffer.append(scanTimerStarted);
        stringBuffer.append("\n");
        stringBuffer.append("tunerVisible: ");
        stringBuffer.append(tunerVisible);
        stringBuffer.append("\n");
        stringBuffer.append("bandChangeAllowed: ");
        stringBuffer.append(bandChangeAllowed);
        stringBuffer.append("\n");
        stringBuffer.append("activeScreen: ");
        stringBuffer.append(activeScreen);
        stringBuffer.append("\n");
        stringBuffer.append("startingScanFrequency: ");
        stringBuffer.append(startingScanFrequency);
        stringBuffer.append("\n");
        return stringBuffer.toString();
    }

    static {
        scanModeIsActive = false;
        scanTimerStarted = false;
        tunerVisible = true;
        bandChangeAllowed = true;
        startingScanFrequency = 0L;
        startingScanFrequencyLeft = true;
        taVolumeAdjustmentActive = false;
        tmpScreenActive = false;
        volumeLockFm = false;
        memoryListCursorsJoined = false;
        combiMemoryListCursorsJoined = true;
        displayStationNames = true;
        bandListVisible = false;
        seekActive = false;
        hdInfo = false;
        hdModeOn = false;
        sdarsTooltipDisabled = false;
    }
}

