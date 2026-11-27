/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.tuner.app;

public final class TunerConfiguration {
    public static final int FM_LAST_STATION_LIST_SIZE = 5;
    public static final int MEMORY_LIST_SIZE = 50;
    public static final int FM_STATION_LIST_SIZE = 64;
    public static final int MW_STATION_LIST_SIZE = 64;
    public static final int SW_STATION_LIST_SIZE = 64;
    public static final int LW_STATION_LIST_SIZE = 64;
    private static final int TIME_TMP_SCREEN = 500;
    private static final int TIME_RADIO_TEXT_TIMER = 60000;
    private static final int TIME_SDARS_ADVISORY_TIMER = 4000;
    private static final int TIME_SCAN_MODE = 10000;
    public static final int TIME_LIST_LONG_PRESS = 1000;
    public static final long TIME_STORAGE_FLUSH = 5000L;
    public static int upperFreqRangeFM = 108000;
    public static int lowerFreqRangeFM = 87500;
    private static boolean isDABDoubleTuner = true;
    private static boolean isAMDoubleTuner = false;
    private static final int STEPS_FM = 1;
    private static final int STEPS_FM_FAST = 300;
    private static final int STEPS_LW = 1;
    private static final int STEPS_LW_FAST = 9;
    private static final int STEPS_MW = 1;
    private static final int STEPS_MW_FAST = 54;
    private static int[] defaultamfmSetup;
    private static int[] defaultdabSetup;
    public static int combiBandChoiceOffset;
    public static final boolean lookAroundPDTDisabled = false;

    public static void setDABDoubleTuner(boolean bl) {
        isDABDoubleTuner = bl;
    }

    public static boolean isDABDoubleTuner() {
        return isDABDoubleTuner;
    }

    public static void setDefaultamfmSetup(int[] nArray) {
        defaultamfmSetup = nArray;
    }

    public static int[] getDefaultSetup() {
        if (defaultamfmSetup == null) {
            defaultamfmSetup = new int[8];
            TunerConfiguration.defaultamfmSetup[1] = 0;
            TunerConfiguration.defaultamfmSetup[2] = 0;
            TunerConfiguration.defaultamfmSetup[3] = 0;
        }
        return defaultamfmSetup;
    }

    public static int[] getDefaultDABSetup() {
        if (defaultdabSetup == null) {
            defaultdabSetup = new int[8];
            TunerConfiguration.defaultdabSetup[0] = 0;
            TunerConfiguration.defaultdabSetup[1] = 0;
        }
        return defaultdabSetup;
    }

    public static void setLowerFreqRangeFM(int n) {
        lowerFreqRangeFM = n;
    }

    public static int getLowerFreqRangeFM() {
        return lowerFreqRangeFM;
    }

    public static int getTimeIntervallScanMode() {
        return 10000;
    }

    public static int getListLongPressTime() {
        return 1000;
    }

    public static int getTuningStepWidth(int n, boolean bl) {
        switch (n) {
            case 1: {
                if (bl) {
                    return 300;
                }
                return 1;
            }
            case 3: {
                if (bl) {
                    return 54;
                }
                return 1;
            }
            case 4: {
                if (bl) {
                    return 9;
                }
                return 1;
            }
        }
        return 1;
    }

    public static void setUpperFreqRangeFM(int n) {
        upperFreqRangeFM = n;
    }

    public static int getUpperFreqRangeFM() {
        return upperFreqRangeFM;
    }

    public static boolean isAMDoubleTuner() {
        return isAMDoubleTuner;
    }

    public static void setAMDoubleTuner(boolean bl) {
        isAMDoubleTuner = bl;
    }

    public static int getTimeIntervallRadioTextTimer() {
        return 60000;
    }

    public static int getTimeSDARAdvisoryTimer() {
        return 4000;
    }

    public static int getTimeTmpScreen() {
        return 500;
    }

    static {
        combiBandChoiceOffset = 0;
    }
}

