/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.info.app.tmc;

import de.audi.atip.metrics.Distance;
import de.audi.atip.metrics.Speed;

public abstract class TMCCalculationHelper {
    private static Distance distanceMetric = new Distance(0.0f, 1);
    private static Speed speedMetric = new Speed(0.0f, 1);
    private static final int MSEC_MINUTES = 60000;
    private static final int MSEC_HOURS = 3600000;

    public static String calculateDistance(long l) {
        if (l > 0L) {
            distanceMetric.setValue((float)l / 1000.0f);
            return distanceMetric.formatByMode(1);
        }
        return "";
    }

    public static String calculateTime(long l) {
        long l2 = l / 3600000L;
        long l3 = (l -= l2 * 3600000L) / 60000L;
        l -= l3 * 60000L;
        StringBuffer stringBuffer = new StringBuffer(30);
        if (l2 > 0L) {
            stringBuffer.append(l2);
            stringBuffer.append(" h ");
        }
        if (l3 > 0L) {
            stringBuffer.append(l3);
            stringBuffer.append(" min");
        }
        return stringBuffer.toString();
    }

    static String calculateSpeed(long l) {
        speedMetric.setValue(l);
        return speedMetric.format();
    }
}

