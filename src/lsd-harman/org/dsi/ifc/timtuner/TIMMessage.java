/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.timtuner;

import java.io.StringWriter;

public class TIMMessage {
    public String name;
    public short messageID;
    public short lengthSeconds;
    public short lengthMinutes;
    public short recordTimeSeconds;
    public short recordTimeMinutes;
    public short recordTimeHour;
    public short recordTimeDay;
    public short recordTimeMonth;
    public int recordTimeYear;

    public TIMMessage() {
        this.name = null;
        this.messageID = 0;
        this.lengthSeconds = 0;
        this.lengthMinutes = 0;
        this.recordTimeSeconds = 0;
        this.recordTimeMinutes = 0;
        this.recordTimeHour = 0;
        this.recordTimeDay = 0;
        this.recordTimeMonth = 0;
        this.recordTimeYear = 0;
    }

    public TIMMessage(String string, short s, short s2, short s3, short s4, short s5, short s6, short s7, short s8, int n) {
        this.name = string;
        this.messageID = s;
        this.lengthSeconds = s2;
        this.lengthMinutes = s3;
        this.recordTimeSeconds = s4;
        this.recordTimeMinutes = s5;
        this.recordTimeHour = s6;
        this.recordTimeDay = s7;
        this.recordTimeMonth = s8;
        this.recordTimeYear = n;
    }

    public String getName() {
        return this.name;
    }

    public short getMessageID() {
        return this.messageID;
    }

    public short getLengthSeconds() {
        return this.lengthSeconds;
    }

    public short getLengthMinutes() {
        return this.lengthMinutes;
    }

    public short getRecordTimeSeconds() {
        return this.recordTimeSeconds;
    }

    public short getRecordTimeMinutes() {
        return this.recordTimeMinutes;
    }

    public short getRecordTimeHour() {
        return this.recordTimeHour;
    }

    public short getRecordTimeDay() {
        return this.recordTimeDay;
    }

    public short getRecordTimeMonth() {
        return this.recordTimeMonth;
    }

    public int getRecordTimeYear() {
        return this.recordTimeYear;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("TIMMessage(");
        stringWriter.write(this.name);
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.messageID));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.lengthSeconds));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.lengthMinutes));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.recordTimeSeconds));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.recordTimeMinutes));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.recordTimeHour));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.recordTimeDay));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.recordTimeMonth));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.recordTimeYear));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

