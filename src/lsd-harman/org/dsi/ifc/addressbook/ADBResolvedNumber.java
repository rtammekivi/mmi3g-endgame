/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.addressbook;

import java.io.StringWriter;

public class ADBResolvedNumber {
    public long entryID;
    public long entryType;
    public String generalDescription;
    public int voiceTagID;
    public String number;
    public long type;

    public ADBResolvedNumber() {
        this.entryID = 0L;
        this.entryType = 0L;
        this.generalDescription = null;
        this.voiceTagID = 0;
        this.number = null;
        this.type = 0L;
    }

    public ADBResolvedNumber(long l, long l2, String string, int n, String string2, long l3) {
        this.entryID = l;
        this.entryType = l2;
        this.generalDescription = string;
        this.voiceTagID = n;
        this.number = string2;
        this.type = l3;
    }

    public long getEntryID() {
        return this.entryID;
    }

    public long getEntryType() {
        return this.entryType;
    }

    public String getGeneralDescription() {
        return this.generalDescription;
    }

    public int getVoiceTagID() {
        return this.voiceTagID;
    }

    public String getNumber() {
        return this.number;
    }

    public long getType() {
        return this.type;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("ADBResolvedNumber(");
        stringWriter.write(String.valueOf(this.entryID));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.entryType));
        stringWriter.write(",");
        stringWriter.write(this.generalDescription);
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.voiceTagID));
        stringWriter.write(",");
        stringWriter.write(this.number);
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.type));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

