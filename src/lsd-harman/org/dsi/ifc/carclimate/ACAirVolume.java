/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.carclimate;

import java.io.StringWriter;

public class ACAirVolume {
    public int airVolume;
    public boolean airVolumeAuto;
    public int airVolumeRegulated;

    public ACAirVolume() {
        this.airVolume = 0;
        this.airVolumeAuto = false;
        this.airVolumeRegulated = 0;
    }

    public ACAirVolume(int n, boolean bl, int n2) {
        this.airVolume = n;
        this.airVolumeAuto = bl;
        this.airVolumeRegulated = n2;
    }

    public int getAirVolume() {
        return this.airVolume;
    }

    public boolean isAirVolumeAuto() {
        return this.airVolumeAuto;
    }

    public int getAirVolumeRegulated() {
        return this.airVolumeRegulated;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("ACAirVolume(");
        stringWriter.write(String.valueOf(this.airVolume));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.airVolumeAuto));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.airVolumeRegulated));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

