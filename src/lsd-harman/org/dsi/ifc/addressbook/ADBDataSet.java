/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.addressbook;

import java.io.StringWriter;

public class ADBDataSet {
    public long entryID;
    public int entryPosition;
    public long entryType;
    public String generalDescription;
    public int voiceTagID;
    public int phoneCount;
    public int navigable;
    public int topDestination;

    public ADBDataSet() {
        this.entryID = 0L;
        this.entryPosition = 0;
        this.entryType = 0L;
        this.generalDescription = null;
        this.voiceTagID = 0;
        this.phoneCount = 0;
        this.navigable = 0;
        this.topDestination = 0;
    }

    public ADBDataSet(long l, int n, long l2, String string, int n2, int n3, int n4, int n5) {
        this.entryID = l;
        this.entryPosition = n;
        this.entryType = l2;
        this.generalDescription = string;
        this.voiceTagID = n2;
        this.phoneCount = n3;
        this.navigable = n4;
        this.topDestination = n5;
    }

    public long getEntryID() {
        return this.entryID;
    }

    public int getEntryPosition() {
        return this.entryPosition;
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

    public int getPhoneCount() {
        return this.phoneCount;
    }

    public int getNavigable() {
        return this.navigable;
    }

    public int getTopDestination() {
        return this.topDestination;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("ADBDataSet(");
        stringWriter.write(String.valueOf(this.entryID));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.entryPosition));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.entryType));
        stringWriter.write(",");
        stringWriter.write(this.generalDescription);
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.voiceTagID));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.phoneCount));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.navigable));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.topDestination));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

