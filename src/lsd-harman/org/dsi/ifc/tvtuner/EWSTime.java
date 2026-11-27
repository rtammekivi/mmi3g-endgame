/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.tvtuner;

import java.io.StringWriter;

public class EWSTime {
    public short Hour;
    public short Minute;
    public short Second;

    public EWSTime() {
        this.Hour = 0;
        this.Minute = 0;
        this.Second = 0;
    }

    public EWSTime(short s, short s2, short s3) {
        this.Hour = s;
        this.Minute = s2;
        this.Second = s3;
    }

    public short getHour() {
        return this.Hour;
    }

    public short getMinute() {
        return this.Minute;
    }

    public short getSecond() {
        return this.Second;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("EWSTime(");
        stringWriter.write(String.valueOf(this.Hour));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.Minute));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.Second));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

