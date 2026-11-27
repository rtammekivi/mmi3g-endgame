/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.interapp;

import de.audi.atip.metrics.DateMetric;
import java.util.Date;
import java.util.GregorianCalendar;

public class CallListEntry {
    private static final int MONTH_JANUARY = 0;
    private static final int MONTH_DECEMBER = 11;
    private long entryID;
    private String number;
    private String name;
    private int storageType;
    private int numberType;
    private DateMetric dateMetric;
    private DateMetric timeMetric;

    public CallListEntry() {
        this.number = "";
        this.name = "";
        this.dateMetric = null;
        this.timeMetric = null;
    }

    public CallListEntry(long l, String string, String string2, int n, int n2, short s, short s2, short s3, short s4, short s5, short s6) {
        this.entryID = l;
        this.number = string;
        this.name = string2;
        this.storageType = n;
        this.numberType = n2;
        if (s == 0 && s2 == 0 && s3 == 0 && s4 == 0 && s5 == 0 && s6 == 0) {
            return;
        }
        int n3 = s2 - 1;
        if (n3 < 0 || n3 > 11) {
            throw new IllegalArgumentException("CallListEntry: gcMonth not in valid range: " + n3);
        }
        Date date = new GregorianCalendar(s, n3, s3, s4, s5, s6).getTime();
        this.dateMetric = new DateMetric(date, 0);
        this.timeMetric = new DateMetric(date, 6);
    }

    public String toString() {
        return "CallListEntry(" + String.valueOf(this.entryID) + ", " + this.number + ", " + this.name + ", " + String.valueOf(this.storageType) + ", " + String.valueOf(this.numberType) + ", Date: " + this.getDateStamp() + ", Time: " + this.getTimeStamp() + ")";
    }

    public boolean hasValidTimeStamp() {
        return this.dateMetric != null && this.timeMetric != null;
    }

    public String getDateStamp() {
        if (this.dateMetric == null) {
            return "";
        }
        return this.dateMetric.format();
    }

    public String getTimeStamp() {
        if (this.timeMetric == null) {
            return "";
        }
        return this.timeMetric.format();
    }

    public long getEntryID() {
        return this.entryID;
    }

    public String getNumber() {
        return this.number;
    }

    public String getName() {
        return this.name;
    }

    public void setName(String string) {
        this.name = string;
    }

    public int getStorageType() {
        return this.storageType;
    }

    public int getNumberType() {
        return this.numberType;
    }
}

