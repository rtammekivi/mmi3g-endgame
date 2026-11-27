/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.cardriverassistance;

import java.io.StringWriter;

public class SWACapabilities {
    public int brightness;
    public int warningtime;
    public int frequence;
    public int system;

    public SWACapabilities() {
        this.brightness = 0;
        this.warningtime = 0;
        this.frequence = 0;
        this.system = 0;
    }

    public SWACapabilities(int n, int n2, int n3, int n4) {
        this.brightness = n;
        this.warningtime = n2;
        this.frequence = n3;
        this.system = n4;
    }

    public int getBrightness() {
        return this.brightness;
    }

    public int getWarningtime() {
        return this.warningtime;
    }

    public int getFrequence() {
        return this.frequence;
    }

    public int getSystem() {
        return this.system;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("SWACapabilities(");
        stringWriter.write(String.valueOf(this.brightness));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.warningtime));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.frequence));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.system));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

