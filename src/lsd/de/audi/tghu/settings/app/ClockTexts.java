package de.audi.tghu.settings.app;

public class ClockTexts {
    public static final int GPS = 117900;
    public static final int TIME_ZONE = 117901;
    public static final int SUMMER_TIME = 117902;
    private static final int SUMMER = 117903;
    private static final int ZONES = 117910;
    private static final String[] TEXTS = new String[]{"GPS", "Time zone", "Summer time", "auto", "off"};

    public static String get(int n) {
        if (n >= GPS && n < GPS + TEXTS.length) {
            return TEXTS[n - GPS];
        }
        if (n >= ZONES && n < ZONES + GpsTime.zoneCount()) {
            return GpsTime.zoneName(n - ZONES);
        }
        return null;
    }

    public static int[] zones() {
        int[] nArray = new int[GpsTime.zoneCount()];
        for (int i = 0; i < nArray.length; ++i) {
            nArray[i] = ZONES + i;
        }
        return nArray;
    }

    public static int[] summer() {
        return new int[]{SUMMER, SUMMER + 1};
    }
}
