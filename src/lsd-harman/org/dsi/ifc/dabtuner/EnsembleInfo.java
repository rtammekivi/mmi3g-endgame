/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.dabtuner;

import java.io.StringWriter;

public class EnsembleInfo {
    public int EnsID;
    public short EnsECC;
    public int AbbreviationMatrix;
    public String ShortName;
    public String FullName;

    public EnsembleInfo() {
        this.EnsID = 0;
        this.EnsECC = 0;
        this.AbbreviationMatrix = 0;
        this.ShortName = null;
        this.FullName = null;
    }

    public EnsembleInfo(int n, short s, int n2, String string, String string2) {
        this.EnsID = n;
        this.EnsECC = s;
        this.AbbreviationMatrix = n2;
        this.ShortName = string;
        this.FullName = string2;
    }

    public int getEnsID() {
        return this.EnsID;
    }

    public short getEnsECC() {
        return this.EnsECC;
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

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("EnsembleInfo(");
        stringWriter.write(String.valueOf(this.EnsID));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.EnsECC));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.AbbreviationMatrix));
        stringWriter.write(",");
        stringWriter.write(this.ShortName);
        stringWriter.write(",");
        stringWriter.write(this.FullName);
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

