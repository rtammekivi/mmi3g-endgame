/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.amfmtuner;

import java.io.StringWriter;

public class WavebandInfo {
    public int waveband;
    public long lowerLimit;
    public long upperLimit;
    public long stepWidth;
    public long multiplier;

    public WavebandInfo() {
        this.waveband = 0;
        this.lowerLimit = 0L;
        this.upperLimit = 0L;
        this.stepWidth = 0L;
        this.multiplier = 0L;
    }

    public WavebandInfo(int n, long l, long l2, long l3, long l4) {
        this.waveband = n;
        this.lowerLimit = l;
        this.upperLimit = l2;
        this.stepWidth = l3;
        this.multiplier = l4;
    }

    public int getWaveband() {
        return this.waveband;
    }

    public long getLowerLimit() {
        return this.lowerLimit;
    }

    public long getUpperLimit() {
        return this.upperLimit;
    }

    public long getStepWidth() {
        return this.stepWidth;
    }

    public long getMultiplier() {
        return this.multiplier;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("WavebandInfo(");
        stringWriter.write(String.valueOf(this.waveband));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.lowerLimit));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.upperLimit));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.stepWidth));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.multiplier));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

