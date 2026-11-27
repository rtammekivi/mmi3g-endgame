/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.sdarstuner;

import java.io.StringWriter;

public class StationInfo {
    public short StationNumber;
    public short SID;
    public String ShortLabel;
    public String FullLabel;
    public int Subsription;
    public short CategoryNumber;

    public StationInfo() {
        this.StationNumber = 0;
        this.SID = 0;
        this.ShortLabel = null;
        this.FullLabel = null;
        this.Subsription = 0;
        this.CategoryNumber = 0;
    }

    public StationInfo(short s, short s2, String string, String string2, int n, short s3) {
        this.StationNumber = s;
        this.SID = s2;
        this.ShortLabel = string;
        this.FullLabel = string2;
        this.Subsription = n;
        this.CategoryNumber = s3;
    }

    public short getStationNumber() {
        return this.StationNumber;
    }

    public short getSID() {
        return this.SID;
    }

    public String getShortLabel() {
        return this.ShortLabel;
    }

    public String getFullLabel() {
        return this.FullLabel;
    }

    public int getSubsription() {
        return this.Subsription;
    }

    public short getCategoryNumber() {
        return this.CategoryNumber;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("StationInfo(");
        stringWriter.write(String.valueOf(this.StationNumber));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.SID));
        stringWriter.write(",");
        stringWriter.write(this.ShortLabel);
        stringWriter.write(",");
        stringWriter.write(this.FullLabel);
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.Subsription));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.CategoryNumber));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

