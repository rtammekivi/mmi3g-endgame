/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.metrics;

import de.audi.atip.metrics.Metrics;

public class Speed
extends Metrics {
    public static final int KM_PER_HOUR = 1;
    public static final int MILES_PER_HOUR = 2;
    private static final float MILES2KM = 1.609f;
    private static int systemUnit = 1;
    private StringBuffer buffer;

    public Speed(float f, int n) {
        super(f, n);
        this.importValue();
    }

    protected float kmph2mph(float f) {
        return f / 1.609f;
    }

    protected float mph2kmph(float f) {
        return f * 1.609f;
    }

    protected void importValue() {
        switch (this.unit) {
            case 2: {
                this.value = this.mph2kmph(this.value);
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
        if (!Speed.unitIsValid(n)) {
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
        if (!Speed.unitIsValid(n)) {
            throw new IllegalArgumentException();
        }
        return this.getValueInUnit(n);
    }

    protected float getValueInUnit(int n) {
        switch (n) {
            case 2: {
                return this.kmph2mph(this.value);
            }
        }
        return this.value;
    }

    public String format() {
        if (this.useInstanceUnit) {
            return this.format(this.unit);
        }
        return this.format(systemUnit);
    }

    public String format(int i) {
        if (!unitIsValid(i)) {
            throw new IllegalArgumentException();
        }
        if (this.buffer == null) {
            this.buffer = new StringBuffer();
        } else {
            this.buffer.setLength(0);
        }
        int i2;
        int i3;
        float f;
        switch (i) {
            case 1:
            default:
                f = this.value;
                i2 = (int) f;
                i3 = ((int) (((double) (f * 100.0f)) + 0.5d)) - (i2 * 100);
                i2 += i3 / 100;
                i3 %= 100;
                this.buffer.append(i2).append(" km/h");
                break;
            case 2:
                f = kmph2mph(this.value);
                i2 = (int) f;
                i3 = ((int) (((double) (f * 100.0f)) + 0.5d)) - (i2 * 100);
                i2 += i3 / 100;
                i3 %= 100;
                this.buffer.append(i2).append(" mph");
                break;
        }
        if (!Metrics.contentEquals(this.lastFormat, this.buffer)) {
            this.lastFormat = this.buffer.toString();
        }
        return this.lastFormat;
    }
}

