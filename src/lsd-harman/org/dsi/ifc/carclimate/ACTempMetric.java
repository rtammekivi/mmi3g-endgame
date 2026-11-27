/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.carclimate;

import java.io.StringWriter;

public class ACTempMetric {
    public int tempUnit;
    public float min;
    public float max;
    public int steps;

    public ACTempMetric() {
        this.tempUnit = 0;
        this.min = 0.0f;
        this.max = 0.0f;
        this.steps = 0;
    }

    public ACTempMetric(int n, float f, float f2, int n2) {
        this.tempUnit = n;
        this.min = f;
        this.max = f2;
        this.steps = n2;
    }

    public int getTempUnit() {
        return this.tempUnit;
    }

    public float getMin() {
        return this.min;
    }

    public float getMax() {
        return this.max;
    }

    public int getSteps() {
        return this.steps;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("ACTempMetric(");
        stringWriter.write(String.valueOf(this.tempUnit));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.min));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.max));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.steps));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

