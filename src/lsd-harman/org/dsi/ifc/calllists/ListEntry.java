/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.calllists;

import java.io.StringWriter;

public class ListEntry {
    public long clEntryID;
    public String clNumber;
    public String clName;
    public long clEntryType;
    public short clYear;
    public short clMonth;
    public short clDay;
    public short clHour;
    public short clMinute;
    public short clSecond;

    public ListEntry() {
        this.clEntryID = 0L;
        this.clNumber = null;
        this.clName = null;
        this.clEntryType = 0L;
        this.clYear = 0;
        this.clMonth = 0;
        this.clDay = 0;
        this.clHour = 0;
        this.clMinute = 0;
        this.clSecond = 0;
    }

    public ListEntry(long l, String string, String string2, long l2, short s, short s2, short s3, short s4, short s5, short s6) {
        this.clEntryID = l;
        this.clNumber = string;
        this.clName = string2;
        this.clEntryType = l2;
        this.clYear = s;
        this.clMonth = s2;
        this.clDay = s3;
        this.clHour = s4;
        this.clMinute = s5;
        this.clSecond = s6;
    }

    public long getClEntryID() {
        return this.clEntryID;
    }

    public String getClNumber() {
        return this.clNumber;
    }

    public String getClName() {
        return this.clName;
    }

    public long getClEntryType() {
        return this.clEntryType;
    }

    public short getClYear() {
        return this.clYear;
    }

    public short getClMonth() {
        return this.clMonth;
    }

    public short getClDay() {
        return this.clDay;
    }

    public short getClHour() {
        return this.clHour;
    }

    public short getClMinute() {
        return this.clMinute;
    }

    public short getClSecond() {
        return this.clSecond;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("ListEntry(");
        stringWriter.write(String.valueOf(this.clEntryID));
        stringWriter.write(",");
        stringWriter.write(this.clNumber);
        stringWriter.write(",");
        stringWriter.write(this.clName);
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.clEntryType));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.clYear));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.clMonth));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.clDay));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.clHour));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.clMinute));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.clSecond));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

