/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.telephone;

import java.io.StringWriter;

public class ActivationStateStruct {
    public int telActivationState;
    public int telMode;
    public short telFeat;
    public String telHFPVersion;

    public ActivationStateStruct() {
        this.telActivationState = 0;
        this.telMode = 0;
        this.telFeat = 0;
        this.telHFPVersion = null;
    }

    public ActivationStateStruct(int n, int n2, short s, String string) {
        this.telActivationState = n;
        this.telMode = n2;
        this.telFeat = s;
        this.telHFPVersion = string;
    }

    public int getTelActivationState() {
        return this.telActivationState;
    }

    public int getTelMode() {
        return this.telMode;
    }

    public short getTelFeat() {
        return this.telFeat;
    }

    public String getTelHFPVersion() {
        return this.telHFPVersion;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("ActivationStateStruct(");
        stringWriter.write(String.valueOf(this.telActivationState));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.telMode));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.telFeat));
        stringWriter.write(",");
        stringWriter.write(this.telHFPVersion);
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

