/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.sms;

import java.io.StringWriter;

public class SMDateTime {
    public short year;
    public short month;
    public short day;
    public short hour;
    public short minute;
    public short second;

    public SMDateTime() {
        this.year = 0;
        this.month = 0;
        this.day = 0;
        this.hour = 0;
        this.minute = 0;
        this.second = 0;
    }

    public SMDateTime(short s, short s2, short s3, short s4, short s5, short s6) {
        this.year = s;
        this.month = s2;
        this.day = s3;
        this.hour = s4;
        this.minute = s5;
        this.second = s6;
    }

    public short getYear() {
        return this.year;
    }

    public short getMonth() {
        return this.month;
    }

    public short getDay() {
        return this.day;
    }

    public short getHour() {
        return this.hour;
    }

    public short getMinute() {
        return this.minute;
    }

    public short getSecond() {
        return this.second;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("SMDateTime(");
        stringWriter.write(String.valueOf(this.year));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.month));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.day));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.hour));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.minute));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.second));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

