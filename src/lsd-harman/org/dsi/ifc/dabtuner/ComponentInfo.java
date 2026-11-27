/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.dabtuner;

import java.io.StringWriter;

public class ComponentInfo {
    public int EnsID;
    public short EnsECC;
    public long SID;
    public int SCIDI;
    public int AbbreviationMatrix;
    public String ShortName;
    public String FullName;
    public boolean IsPrimaryService;

    public ComponentInfo() {
        this.EnsID = 0;
        this.EnsECC = 0;
        this.SID = 0L;
        this.SCIDI = 0;
        this.AbbreviationMatrix = 0;
        this.ShortName = null;
        this.FullName = null;
        this.IsPrimaryService = false;
    }

    public ComponentInfo(int n, short s, long l, int n2, int n3, String string, String string2, boolean bl) {
        this.EnsID = n;
        this.EnsECC = s;
        this.SID = l;
        this.SCIDI = n2;
        this.AbbreviationMatrix = n3;
        this.ShortName = string;
        this.FullName = string2;
        this.IsPrimaryService = bl;
    }

    public int getEnsID() {
        return this.EnsID;
    }

    public short getEnsECC() {
        return this.EnsECC;
    }

    public long getSID() {
        return this.SID;
    }

    public int getSCIDI() {
        return this.SCIDI;
    }

    public int getAbbreviationMatrix() {
        return this.AbbreviationMatrix;
    }

    public String getShortName() {
        return this.ShortName;
    }

    public String getFullName() {
        return this.FullName;
    }

    public boolean isIsPrimaryService() {
        return this.IsPrimaryService;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("ComponentInfo(");
        stringWriter.write(String.valueOf(this.EnsID));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.EnsECC));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.SID));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.SCIDI));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.AbbreviationMatrix));
        stringWriter.write(",");
        stringWriter.write(this.ShortName);
        stringWriter.write(",");
        stringWriter.write(this.FullName);
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.IsPrimaryService));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

