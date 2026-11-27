/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.cardriverassistance;

import java.io.StringWriter;

public class MKECapabilities {
    public int systemOnOff;

    public MKECapabilities() {
        this.systemOnOff = 0;
    }

    public MKECapabilities(int n) {
        this.systemOnOff = n;
    }

    public int getSystemOnOff() {
        return this.systemOnOff;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("MKECapabilities(");
        stringWriter.write(String.valueOf(this.systemOnOff));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

