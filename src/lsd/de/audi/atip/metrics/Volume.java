/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.metrics;

import de.audi.atip.metrics.Metrics;

public class Volume
extends Metrics {
    public static final int LITER = 1;
    public static final int GAL_US = 2;
    public static final int GAL_UK = 3;
    private static int systemUnit = 1;
    private StringBuffer buffer;

    public Volume(float f, int n) {
        super(f, n);
        this.importValue();
    }

    void importValue() {
        switch (this.unit) {
            case 2: {
                break;
            }
            case 3: {
                break;
            }
            default:
        }
    }

    public static boolean unitIsValid(int n) {
        if (n == 1 || n == 2 || n == 3) {
            return true;
        }
        return false;
    }

    public static void setSystemUnit(int n) {
        if (!Volume.unitIsValid(n)) {
            throw new IllegalArgumentException();
        }
        systemUnit = n;
    }

    public static int getSystemUnit() {
        return systemUnit;
    }

    public void setValue(float f) {
        this.value = f;
        this.importValue();
    }

    public float getValue() {
        return this.getValueInUnit(systemUnit);
    }

    public float getValue(int n) {
        if (!Volume.unitIsValid(n)) {
            throw new IllegalArgumentException();
        }
        return this.getValueInUnit(n);
    }

    protected float getValueInUnit(int n) {
        switch (n) {
            case 2: 
            case 3: 
            default: 
        }
        return this.value;
    }

    public String format() {
        if (this.useInstanceUnit) {
            return this.format(this.unit);
        }
        return this.format(systemUnit);
    }

    public String format(int n) {
        if (!Volume.unitIsValid(n)) {
            throw new IllegalArgumentException();
        }
        if (this.buffer == null) {
            this.buffer = new StringBuffer();
        } else {
            this.buffer.setLength(0);
        }
        switch (n) {
            case 1: 
            case 3: 
            default: {
                int n2;
                int n3;
                float f = this.value;
                n2 = (int)f;
                n3 = (int)((double)(f * 10.0f) + 0.5) - n2 * 10;
                n2 += n3 / 10;
                n3 %= 10;
                this.buffer.append(n2).append(',').append(n3).append(" l");
                break;
            }
            case 2: {
                int n4;
                int n5;
                float f = this.value;
                n4 = (int)f;
                n5 = (int)((double)(f * 10.0f) + 0.5) - n4 * 10;
                n4 += n5 / 10;
                n5 %= 10;
                this.buffer.append(n4).append('.').append(n5).append(" qt");
            }
        }
        if (!Metrics.contentEquals(this.lastFormat, this.buffer)) {
            this.lastFormat = this.buffer.toString();
        }
        return this.lastFormat;
    }
}

