/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.metrics;

import de.audi.atip.metrics.Metrics;

public class Temperature
extends Metrics {
    public static final int CELSIUS = 1;
    public static final int FAHRENHEIT = 2;
    public static final int KELVIN = 3;
    public static final int MODE_DEFAULT = 1;
    public static final int MODE_RDK = 2;
    public static final int MODE_WITHOUT_UNIT = 3;
    private static final float CELSIUS2KELVIN = 273.15f;
    private static int systemUnit = 1;
    private StringBuffer buffer;

    public Temperature(float f, int n) {
        super(f, n);
        this.importValue();
    }

    protected float celsius2kelvin(float f) {
        return f + 273.15f;
    }

    protected float kelvin2celsius(float f) {
        return f - 273.15f;
    }

    protected float celsius2fahrenheit(float f) {
        return (float)((double)f * 1.8) + 32.0f;
    }

    protected float fahrenheit2celsius(float f) {
        return (f - 32.0f) / 1.8f;
    }

    protected void importValue() {
        switch (this.unit) {
            case 2: {
                this.value = this.fahrenheit2celsius(this.value);
                break;
            }
            case 3: {
                this.value = this.kelvin2celsius(this.value);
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

    protected static boolean modeIsValid(int n) {
        if (n == 1 || n == 2 || n == 3) {
            return true;
        }
        return false;
    }

    public static void setSystemUnit(int n) {
        if (!Temperature.unitIsValid(n)) {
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

    public void setValue(float f, int n) {
        switch (n) {
            case 2: {
                this.value = this.fahrenheit2celsius(f);
                break;
            }
            case 3: {
                this.value = this.kelvin2celsius(f);
                break;
            }
            default:
        }
    }

    public float getValue() {
        return this.getValueInUnit(systemUnit);
    }

    public float getValue(int n) {
        if (!Temperature.unitIsValid(n)) {
            throw new IllegalArgumentException();
        }
        return this.getValueInUnit(n);
    }

    protected float getValueInUnit(int n) {
        switch (n) {
            case 2: {
                return this.celsius2fahrenheit(this.value);
            }
            case 3: {
                return this.celsius2kelvin(this.value);
            }
        }
        return this.value;
    }

    public String format() {
        if (this.useInstanceUnit) {
            return this.format(this.unit);
        }
        if (this.unit != 0) {
            return this.format(this.unit);
        }
        return this.format(systemUnit);
    }

    public String format(int n) {
        if (!Temperature.unitIsValid(n)) {
            throw new IllegalArgumentException();
        }
        if (this.buffer == null) {
            this.buffer = new StringBuffer();
        } else {
            this.buffer.setLength(0);
        }
        int n3;
        int n4;
        float f;
        int n2 = 1;
        switch (n) {
            case 1: 
            default: {
                if (this.value >= 0.0f) {
                    f = this.value;
                } else {
                    f = -1.0f * this.value;
                    n2 = -1;
                }
                n3 = (int)f;
                n4 = (int)((double)(f * 10.0f) + 0.5) - n3 * 10;
                n3 += n4 / 10;
                n4 %= 10;
                this.buffer.append(n2 * n3).append(',').append(n4).append(" \u00b0C");
                break;
            }
            case 3: {
                f = this.celsius2kelvin(this.value);
                n3 = (int)f;
                this.buffer.append(n3).append(" K");
                break;
            }
            case 2: {
                f = this.celsius2fahrenheit(this.value);
                if (f < 0.0f) {
                    f = -1.0f * f;
                    n2 = -1;
                }
                n3 = Math.round(f);
                this.buffer.append(n2 * n3).append(" \u00b0F");
            }
        }
        if (!Metrics.contentEquals(this.lastFormat, this.buffer)) {
            this.lastFormat = this.buffer.toString();
        }
        return this.lastFormat;
    }

    public String format(int n, int n2) {
        if (!Temperature.unitIsValid(n)) {
            throw new IllegalArgumentException();
        }
        if (!Temperature.modeIsValid(n2)) {
            throw new IllegalArgumentException();
        }
        if (this.buffer == null) {
            this.buffer = new StringBuffer();
        } else {
            this.buffer.setLength(0);
        }
        int n4;
        int n5;
        float f;
        int n3 = 1;
        switch (n) {
            case 1: 
            default: {
                if (this.value >= 0.0f) {
                    f = this.value;
                } else {
                    f = -1.0f * this.value;
                    n3 = -1;
                }
                n4 = (int)f;
                n5 = (int)((double)(f * 10.0f) + 0.5) - n4 * 10;
                n4 += n5 / 10;
                n5 %= 10;
                if (n2 == 2) {
                    this.buffer.append(n3 * n4).append(" \u00b0C");
                    break;
                }
                if (n2 == 3) {
                    this.buffer.append(n3 * n4).append(',').append(n5);
                    break;
                }
                this.buffer.append(n3 * n4).append(',').append(n5).append(" \u00b0C");
                break;
            }
            case 3: {
                f = this.celsius2kelvin(this.value);
                n4 = (int)f;
                this.buffer.append(n4).append(" K");
                break;
            }
            case 2: {
                f = this.celsius2fahrenheit(this.value);
                if (f < 0.0f) {
                    f = -1.0f * f;
                    n3 = -1;
                }
                n4 = Math.round(f);
                if (n2 == 2) {
                    this.buffer.append(n3 * n4).append(" \u00b0F");
                    break;
                }
                if (n2 == 3) {
                    this.buffer.append(n3 * n4);
                    break;
                }
                this.buffer.append(n3 * n4).append(" \u00b0F");
            }
        }
        if (!Metrics.contentEquals(this.lastFormat, this.buffer)) {
            this.lastFormat = this.buffer.toString();
        }
        return this.lastFormat;
    }
}

