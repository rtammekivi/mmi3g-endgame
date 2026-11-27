/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.dabtuner;

import java.io.StringWriter;

public class DataServiceInfo {
    public int EnsID;
    public short EnsECC;
    public long SID;
    public int SCIDI;
    public int Type;
    public int ServiceAbbreviationMatrix;
    public String ServiceShortName;
    public String ServiceFullName;
    public int ComponentAbbreviationMatrix;
    public String ComponentShortName;
    public String ComponentFullName;
    public String URL;

    public DataServiceInfo() {
        this.EnsID = 0;
        this.EnsECC = 0;
        this.SID = 0L;
        this.SCIDI = 0;
        this.Type = 0;
        this.ServiceAbbreviationMatrix = 0;
        this.ServiceShortName = null;
        this.ServiceFullName = null;
        this.ComponentAbbreviationMatrix = 0;
        this.ComponentShortName = null;
        this.ComponentFullName = null;
        this.URL = null;
    }

    public DataServiceInfo(int n, short s, long l, int n2, int n3, int n4, String string, String string2, int n5, String string3, String string4, String string5) {
        this.EnsID = n;
        this.EnsECC = s;
        this.SID = l;
        this.SCIDI = n2;
        this.Type = n3;
        this.ServiceAbbreviationMatrix = n4;
        this.ServiceShortName = string;
        this.ServiceFullName = string2;
        this.ComponentAbbreviationMatrix = n5;
        this.ComponentShortName = string3;
        this.ComponentFullName = string4;
        this.URL = string5;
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

    public int getType() {
        return this.Type;
    }

    public int getServiceAbbreviationMatrix() {
        return this.ServiceAbbreviationMatrix;
    }

    public String getServiceShortName() {
        return this.ServiceShortName;
    }

    public String getServiceFullName() {
        return this.ServiceFullName;
    }

    public int getComponentAbbreviationMatrix() {
        return this.ComponentAbbreviationMatrix;
    }

    public String getComponentShortName() {
        return this.ComponentShortName;
    }

    public String getComponentFullName() {
        return this.ComponentFullName;
    }

    public String getURL() {
        return this.URL;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("DataServiceInfo(");
        stringWriter.write(String.valueOf(this.EnsID));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.EnsECC));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.SID));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.SCIDI));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.Type));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.ServiceAbbreviationMatrix));
        stringWriter.write(",");
        stringWriter.write(this.ServiceShortName);
        stringWriter.write(",");
        stringWriter.write(this.ServiceFullName);
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.ComponentAbbreviationMatrix));
        stringWriter.write(",");
        stringWriter.write(this.ComponentShortName);
        stringWriter.write(",");
        stringWriter.write(this.ComponentFullName);
        stringWriter.write(",");
        stringWriter.write(this.URL);
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

