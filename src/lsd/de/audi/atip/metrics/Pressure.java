/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.metrics;

import de.audi.atip.metrics.Metrics;

public class Pressure
extends Metrics {
    public static final int BAR = 1;
    public static final int PSI = 2;
    private static final float PSI2BAR = 0.06893f;
    private static int systemUnit = 1;
    private StringBuffer buffer;

    public Pressure(float f, int n) {
        super(f, n);
        this.importValue();
    }

    protected float bar2psi(float f) {
        return f / 0.06893f;
    }

    protected float psi2bar(float f) {
        return f * 0.06893f;
    }

    void importValue() {
        switch (this.unit) {
            case 2: {
                this.value = this.psi2bar(this.value);
                break;
            }
            default:
        }
    }

    public static boolean unitIsValid(int n) {
        if (n == 1 || n == 2) {
            return true;
        }
        return false;
    }

    public static void setSystemUnit(int n) {
        if (!Pressure.unitIsValid(n)) {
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
        if (!Pressure.unitIsValid(n)) {
            throw new IllegalArgumentException();
        }
        return this.getValueInUnit(n);
    }

    protected float getValueInUnit(int n) {
        switch (n) {
            case 2: {
                return this.bar2psi(this.value);
            }
        }
        return this.value;
    }

    public String format() {
        if (this.unit != 0) {
            return this.format(this.unit);
        }
        return this.format(systemUnit);
    }

    public String format(int n) {
        if (!Pressure.unitIsValid(n)) {
            throw new IllegalArgumentException();
        }
        if (this.buffer == null) {
            this.buffer = new StringBuffer();
        } else {
            this.buffer.setLength(0);
        }
        switch (n) {
            case 1: 
            default: {
                int n2;
                int n3;
                float f = this.value;
                n2 = (int)f;
                n3 = (int)((double)(f * 10.0f) + 0.5) - n2 * 10;
                n2 += n3 / 10;
                n3 %= 10;
                this.buffer.append(n2).append(',').append(n3).append(" bar");
                break;
            }
            case 2: {
                int n4;
                int n5;
                float f = this.bar2psi(this.value);
                n4 = (int)f;
                n5 = (int)((double)(f * 10.0f) + 0.5) - n4 * 10;
                n4 += n5 / 10;
                n5 %= 10;
                this.buffer.append(n4).append('.').append(n5).append(" psi");
            }
        }
        if (!Metrics.contentEquals(this.lastFormat, this.buffer)) {
            this.lastFormat = this.buffer.toString();
        }
        return this.lastFormat;
    }
}

