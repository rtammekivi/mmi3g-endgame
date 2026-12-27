package de.audi.tghu.settings.app;

public class GpsTime {
    public static final int RECORD = 56;
    public static final long INVALID = -1L;
    public static final int DEFAULT_ZONE = 4;
    static final long HOUR = 3600000L;
    static final long DAY = 86400000L;
    static final long ROLLOVER = 7168L * DAY;
    static final long EARLIEST = GpsTime.days(2026, 1, 1) * DAY;
    private static final int[] ZONES = new int[]{48, 44, 40, 38, 36, 32, 28, 26, 24, 23, 22, 20, 18, 16, 14, 12, 8, 4, 0, -4, -8, -12, -14, -16, -18, -20, -24, -28, -32, -36, -38, -40, -44};

    public static long received(byte[] byArray, int n) {
        if (n < 34 || byArray[4] != 0 || byArray[33] < 2) {
            return INVALID;
        }
        int n2 = (byArray[27] & 0xFF) << 8 | byArray[26] & 0xFF;
        int n3 = byArray[28];
        int n4 = byArray[29];
        int n5 = byArray[30];
        int n6 = byArray[31];
        int n7 = byArray[32];
        if (n2 < 1980 || n2 > 2099 || n3 < 1 || n3 > 12 || n4 < 1 || n4 > 31 || n5 < 0 || n5 > 23 || n6 < 0 || n6 > 59 || n7 < 0 || n7 > 60) {
            return INVALID;
        }
        return GpsTime.days(n2, n3, n4) * DAY + (long)(n5 * 3600 + n6 * 60 + n7) * 1000L;
    }

    public static long correct(long l) {
        if (l == INVALID || l >= EARLIEST) {
            return l;
        }
        return l + ROLLOVER >= EARLIEST ? l + ROLLOVER : INVALID;
    }

    public static long local(long l, int n, boolean bl) {
        return l + (long)n * (HOUR / 4L) + (bl && GpsTime.summer(l, n) ? HOUR : 0L);
    }

    public static boolean hasSummer(int n) {
        return GpsTime.european(n) || GpsTime.american(n);
    }

    private static boolean european(int n) {
        return n >= 0 && n <= 8;
    }

    private static boolean american(int n) {
        return n >= -36 && n <= -16;
    }

    public static boolean summer(long l, int n) {
        int n3 = GpsTime.year(l + (long)n * (HOUR / 4L));
        long l2;
        long l3;
        if (GpsTime.european(n)) {
            l2 = GpsTime.sunday(GpsTime.days(n3, 3, 31) - 6L) * DAY + HOUR;
            l3 = GpsTime.sunday(GpsTime.days(n3, 10, 31) - 6L) * DAY + HOUR;
        } else if (GpsTime.american(n)) {
            long l4 = (long)n * (HOUR / 4L);
            l2 = GpsTime.sunday(GpsTime.days(n3, 3, 8)) * DAY + 2L * HOUR - l4;
            l3 = GpsTime.sunday(GpsTime.days(n3, 11, 1)) * DAY + HOUR - l4;
        } else {
            return false;
        }
        return l >= l2 && l < l3;
    }

    public static int guessZone(long l, long l2, boolean bl) {
        int n = (int)Math.floor((double)(l2 - l) / (double)HOUR + 0.5) * 4;
        if (bl && GpsTime.summer(l, n - 4)) {
            return n - 4;
        }
        return GpsTime.zoneIndex(n) >= 0 ? n : DEFAULT_ZONE;
    }

    public static int zoneCount() {
        return ZONES.length;
    }

    public static int zone(int n) {
        return ZONES[n];
    }

    public static int zoneIndex(int n) {
        for (int i = 0; i < ZONES.length; ++i) {
            if (ZONES[i] == n) {
                return i;
            }
        }
        return -1;
    }

    public static String zoneName(int n) {
        int n2 = Math.abs(ZONES[n]);
        int n3 = n2 % 4 * 15;
        return (ZONES[n] < 0 ? "-" : "+") + (n2 < 40 ? "0" : "") + n2 / 4 + ":" + (n3 == 0 ? "00" : "" + n3);
    }

    static long days(int n, int n2, int n3) {
        long l = n2 <= 2 ? n - 1 : n;
        long l2 = l / 400L;
        long l3 = l - l2 * 400L;
        long l4 = (153 * (n2 + (n2 > 2 ? -3 : 9)) + 2) / 5 + n3 - 1;
        return l2 * 146097L + l3 * 365L + l3 / 4L - l3 / 100L + l4 - 719468L;
    }

    private static long sunday(long l) {
        return l + (10L - l % 7L) % 7L;
    }

    private static int year(long l) {
        int n = (int)(l / DAY / 366L) + 1970;
        while (GpsTime.days(n + 1, 1, 1) * DAY <= l) {
            ++n;
        }
        return n;
    }
}
