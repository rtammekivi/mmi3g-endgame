/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.carcomfort;

import java.io.StringWriter;
import org.dsi.ifc.carcomfort.RDKTireMask;

public class RDKCapabilities {
    public int displayMode;
    public int displayPressure;
    public int savePressureValues;
    public int educateSensors;
    public int system;
    public RDKTireMask tireMask;

    public RDKCapabilities() {
        this.displayMode = 0;
        this.displayPressure = 0;
        this.savePressureValues = 0;
        this.educateSensors = 0;
        this.system = 0;
        this.tireMask = null;
    }

    public RDKCapabilities(int n, int n2, int n3, int n4, int n5, RDKTireMask rDKTireMask) {
        this.displayMode = n;
        this.displayPressure = n2;
        this.savePressureValues = n3;
        this.educateSensors = n4;
        this.system = n5;
        this.tireMask = rDKTireMask;
    }

    public int getDisplayMode() {
        return this.displayMode;
    }

    public int getDisplayPressure() {
        return this.displayPressure;
    }

    public int getSavePressureValues() {
        return this.savePressureValues;
    }

    public int getEducateSensors() {
        return this.educateSensors;
    }

    public int getSystem() {
        return this.system;
    }

    public RDKTireMask getTireMask() {
        return this.tireMask;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("RDKCapabilities(");
        stringWriter.write(String.valueOf(this.displayMode));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.displayPressure));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.savePressureValues));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.educateSensors));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.system));
        stringWriter.write(",");
        stringWriter.write(null != this.tireMask ? this.tireMask.toString() : "<null>");
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

