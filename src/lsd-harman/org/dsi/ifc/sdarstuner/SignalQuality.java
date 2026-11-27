/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.sdarstuner;

import java.io.StringWriter;

public class SignalQuality {
    public int CompositeQuality;
    public int SatelliteQuality;
    public int TerrestrialQuality;

    public SignalQuality() {
        this.CompositeQuality = 0;
        this.SatelliteQuality = 0;
        this.TerrestrialQuality = 0;
    }

    public SignalQuality(int n, int n2, int n3) {
        this.CompositeQuality = n;
        this.SatelliteQuality = n2;
        this.TerrestrialQuality = n3;
    }

    public int getCompositeQuality() {
        return this.CompositeQuality;
    }

    public int getSatelliteQuality() {
        return this.SatelliteQuality;
    }

    public int getTerrestrialQuality() {
        return this.TerrestrialQuality;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("SignalQuality(");
        stringWriter.write(String.valueOf(this.CompositeQuality));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.SatelliteQuality));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.TerrestrialQuality));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

