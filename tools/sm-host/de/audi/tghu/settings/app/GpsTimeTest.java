package de.audi.tghu.settings.app;

import java.util.Calendar;
import java.util.Date;
import java.util.GregorianCalendar;
import java.util.TimeZone;

public class GpsTimeTest {
    private static int checks;

    private static void check(boolean ok, String what) {
        ++checks;
        if (!ok) {
            throw new RuntimeException(what);
        }
    }

    private static long utc(int year, int month, int day, int hour, int minute, int second) {
        GregorianCalendar c = new GregorianCalendar(TimeZone.getTimeZone("GMT"));
        c.clear();
        c.set(year, month - 1, day, hour, minute, second);
        return c.getTimeInMillis();
    }

    private static byte[] record(long t, int fix) {
        GregorianCalendar c = new GregorianCalendar(TimeZone.getTimeZone("GMT"));
        c.setTime(new Date(t));
        byte[] b = new byte[GpsTime.RECORD];
        b[26] = (byte)c.get(Calendar.YEAR);
        b[27] = (byte)(c.get(Calendar.YEAR) >> 8);
        b[28] = (byte)(c.get(Calendar.MONTH) + 1);
        b[29] = (byte)c.get(Calendar.DAY_OF_MONTH);
        b[30] = (byte)c.get(Calendar.HOUR_OF_DAY);
        b[31] = (byte)c.get(Calendar.MINUTE);
        b[32] = (byte)c.get(Calendar.SECOND);
        b[33] = (byte)fix;
        return b;
    }

    private static void zone(String name, int quarters, boolean auto) {
        TimeZone tz = TimeZone.getTimeZone(name);
        for (long t = utc(2026, 1, 1, 0, 0, 0); t < utc(2045, 1, 1, 0, 0, 0); t += 1800000L) {
            if (GpsTime.local(t, quarters, auto) != t + tz.getOffset(t)) {
                throw new RuntimeException(name + " " + new Date(t));
            }
            boolean steady = tz.getOffset(t - 3600000L) == tz.getOffset(t + 3600000L);
            if (steady && GpsTime.guessZone(t, t + tz.getOffset(t) + 600000L, auto) != quarters) {
                throw new RuntimeException("guess " + name + " " + new Date(t));
            }
        }
        ++checks;
    }

    public static void main(String[] args) {
        for (long t = utc(2026, 1, 1, 0, 0, 0); t < utc(2045, 1, 1, 0, 0, 0); t += 40000007L) {
            long s = t / 1000L * 1000L;
            check(GpsTime.received(record(s, 3), 56) == s, "received " + s);
            check(GpsTime.correct(GpsTime.received(record(s - GpsTime.ROLLOVER, 3), 56)) == s, "rollover " + s);
            check(GpsTime.correct(s) == s, "correct " + s);
        }
        long now = utc(2026, 12, 26, 17, 0, 0);
        check(GpsTime.received(record(now, 0), 56) == GpsTime.INVALID, "no fix");
        check(GpsTime.received(record(now, 1), 56) == GpsTime.INVALID, "time only");
        check(GpsTime.received(record(now, 3), 0) == GpsTime.INVALID, "no record");
        check(GpsTime.received(new byte[56], 56) == GpsTime.INVALID, "empty record");
        check(GpsTime.correct(utc(2000, 1, 1, 0, 0, 0)) == GpsTime.INVALID, "2000");
        check(GpsTime.correct(GpsTime.INVALID) == GpsTime.INVALID, "invalid");
        zone("Europe/Tallinn", 8, true);
        zone("Europe/Berlin", 4, true);
        zone("Europe/London", 0, true);
        zone("America/New_York", -20, true);
        zone("America/Los_Angeles", -32, true);
        zone("Asia/Dubai", 16, true);
        check("+05:45".equals(GpsTime.zoneName(GpsTime.zoneIndex(23))), "+05:45");
        check("-03:30".equals(GpsTime.zoneName(GpsTime.zoneIndex(-14))), "-03:30");
        check("+00:00".equals(GpsTime.zoneName(GpsTime.zoneIndex(0))), "+00:00");
        check("+02:00".equals(ClockTexts.get(ClockTexts.zones()[GpsTime.zoneIndex(8)])), "zone text");
        check("auto".equals(ClockTexts.get(ClockTexts.summer()[0])), "summer text");
        System.out.println("GpsTimeTest: " + checks + " checks passed");
    }
}
