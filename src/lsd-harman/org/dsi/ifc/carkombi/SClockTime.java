/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.carkombi;

import java.io.StringWriter;

public class SClockTime {
    public short hours;
    public short minutes;
    public short secunds;
    public short timeZone;
    public boolean summerTime;

    public SClockTime() {
        this.hours = 0;
        this.minutes = 0;
        this.secunds = 0;
        this.timeZone = 0;
        this.summerTime = false;
    }

    public SClockTime(short s, short s2, short s3, short s4, boolean bl) {
        this.hours = s;
        this.minutes = s2;
        this.secunds = s3;
        this.timeZone = s4;
        this.summerTime = bl;
    }

    public short getHours() {
        return this.hours;
    }

    public short getMinutes() {
        return this.minutes;
    }

    public short getSecunds() {
        return this.secunds;
    }

    public short getTimeZone() {
        return this.timeZone;
    }

    public boolean isSummerTime() {
        return this.summerTime;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("SClockTime(");
        stringWriter.write(String.valueOf(this.hours));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.minutes));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.secunds));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.timeZone));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.summerTime));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

