/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.carkombi;

import java.io.StringWriter;

public class SClockDate {
    public short year;
    public short monath;
    public short day;

    public SClockDate() {
        this.year = 0;
        this.monath = 0;
        this.day = 0;
    }

    public SClockDate(short s, short s2, short s3) {
        this.year = s;
        this.monath = s2;
        this.day = s3;
    }

    public short getYear() {
        return this.year;
    }

    public short getMonath() {
        return this.monath;
    }

    public short getDay() {
        return this.day;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("SClockDate(");
        stringWriter.write(String.valueOf(this.year));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.monath));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.day));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

