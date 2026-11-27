/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.dabtuner;

import java.io.StringWriter;

public class RadioText {
    public int EnsID;
    public short EnsECC;
    public int SID;
    public int SCIDI;
    public String Text;

    public RadioText() {
        this.EnsID = 0;
        this.EnsECC = 0;
        this.SID = 0;
        this.SCIDI = 0;
        this.Text = null;
    }

    public RadioText(int n, short s, int n2, int n3, String string) {
        this.EnsID = n;
        this.EnsECC = s;
        this.SID = n2;
        this.SCIDI = n3;
        this.Text = string;
    }

    public int getEnsID() {
        return this.EnsID;
    }

    public short getEnsECC() {
        return this.EnsECC;
    }

    public int getSID() {
        return this.SID;
    }

    public int getSCIDI() {
        return this.SCIDI;
    }

    public String getText() {
        return this.Text;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("RadioText(");
        stringWriter.write(String.valueOf(this.EnsID));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.EnsECC));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.SID));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.SCIDI));
        stringWriter.write(",");
        stringWriter.write(this.Text);
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

