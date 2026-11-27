/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.tvtuner;

import java.io.StringWriter;

public class Time {
    public short Hour;
    public short Minute;

    public Time() {
        this.Hour = 0;
        this.Minute = 0;
    }

    public Time(short s, short s2) {
        this.Hour = s;
        this.Minute = s2;
    }

    public short getHour() {
        return this.Hour;
    }

    public short getMinute() {
        return this.Minute;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("Time(");
        stringWriter.write(String.valueOf(this.Hour));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.Minute));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

