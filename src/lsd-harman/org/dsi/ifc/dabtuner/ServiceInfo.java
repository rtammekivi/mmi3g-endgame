/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.dabtuner;

import java.io.StringWriter;

public class ServiceInfo {
    public int EnsID;
    public short EnsECC;
    public long SID;
    public int AbbreviationMatrix;
    public String ShortName;
    public String FullName;
    public byte[] PTYCodes;

    public ServiceInfo() {
        this.EnsID = 0;
        this.EnsECC = 0;
        this.SID = 0L;
        this.AbbreviationMatrix = 0;
        this.ShortName = null;
        this.FullName = null;
        this.PTYCodes = null;
    }

    public ServiceInfo(int n, short s, long l, int n2, String string, String string2, byte[] byArray) {
        this.EnsID = n;
        this.EnsECC = s;
        this.SID = l;
        this.AbbreviationMatrix = n2;
        this.ShortName = string;
        this.FullName = string2;
        this.PTYCodes = byArray;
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

    public int getAbbreviationMatrix() {
        return this.AbbreviationMatrix;
    }

    public String getShortName() {
        return this.ShortName;
    }

    public String getFullName() {
        return this.FullName;
    }

    public byte[] getPTYCodes() {
        return this.PTYCodes;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("ServiceInfo(");
        stringWriter.write(String.valueOf(this.EnsID));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.EnsECC));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.SID));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.AbbreviationMatrix));
        stringWriter.write(",");
        stringWriter.write(this.ShortName);
        stringWriter.write(",");
        stringWriter.write(this.FullName);
        stringWriter.write(",");
        if (null == this.PTYCodes) {
            stringWriter.write("<null>");
        } else {
            for (int i = 0; i < this.PTYCodes.length; ++i) {
                stringWriter.write(String.valueOf(this.PTYCodes[i]));
            }
        }
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

