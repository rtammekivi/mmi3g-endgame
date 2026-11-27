/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.metrics;

import de.audi.atip.metrics.Metrics;

public class Distance
extends Metrics {
    public static final int KM = 1;
    public static final int MILES = 2;
    public static final int FOOT = 3;
    public static final int YARDS = 4;
    public static final int MODE_DISTANCE2DESTINATION = 1;
    public static final int MODE_HEIGHT = 2;
    public static final int MODE_LENGTH = 3;
    public static final int MODE_SCALE = 4;
    public static final int MODE_DISTANCE2TURN = 5;
    private static final float KM_PER_MILE = 1.609344f;
    private static final float M_PER_YARD = 0.9144f;
    private static final float YARDS_PER_MILE = 1760.0f;
    public static final String TEXT_NO_DISTANCE_AVAILABLE = "---";
    private static int systemUnit = 1;
    private StringBuffer buffer;

    public Distance(float f, int n) {
        super(f, n);
        this.importValue();
    }

    protected float km2miles(float f) {
        return f / 1.609344f;
    }

    protected float miles2km(float f) {
        return f * 1.609344f;
    }

    protected float km2yards(float f) {
        return 1000.0f * f / 0.9144f;
    }

    protected float yards2km(float f) {
        return f * 0.9144f / 1000.0f;
    }

    protected void importValue() {
        switch (this.unit) {
            case 2: {
                this.value = this.miles2km(this.value);
                break;
            }
            default:
        }
    }

    public static boolean unitIsValid(int n) {
        if (n == 1 || n == 2 || n == 3 || n == 4) {
            return true;
        }
        return false;
    }

    protected static boolean modeIsValid(int n) {
        if (n == 4 || n == 1 || n == 3 || n == 2 || n == 5) {
            return true;
        }
        return false;
    }

    public static void setSystemUnit(int n) {
        if (!Distance.unitIsValid(n)) {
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
        if (!Distance.unitIsValid(n)) {
            throw new IllegalArgumentException();
        }
        return this.getValueInUnit(n);
    }

    protected float getValueInUnit(int n) {
        switch (n) {
            case 2: {
                return this.km2miles(this.value);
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

    public String format(int n) {
        if (!Distance.unitIsValid(n)) {
            throw new IllegalArgumentException();
        }
        if (this.buffer == null) {
            this.buffer = new StringBuffer();
        } else {
            this.buffer.setLength(0);
        }
        switch (n) {
            case 1: {
                int n2;
                float f = this.value;
                n2 = (int)f;
                this.buffer.append(n2).append(" km");
                break;
            }
            case 2: {
                int n3;
                float f = this.km2miles(this.value);
                n3 = (int)f;
                this.buffer.append(n3).append(" Miles");
                break;
            }
        }
        if (!Metrics.contentEquals(this.lastFormat, this.buffer)) {
            this.lastFormat = this.buffer.toString();
        }
        return this.lastFormat;
    }

    private int roundDistance(int n, int n2) {
        int n3 = (int)(Math.floor((float)n / (float)n2 + 0.5f) * (double)n2);
        if (n3 == 0) {
            return n2;
        }
        return n3;
    }

    private int roundHeight(int n, int n2) {
        if (n < 0) {
            return (int)((float)n / (float)n2 - 0.5f) * n2;
        }
        return (int)((float)n / (float)n2 + 0.5f) * n2;
    }

    public String formatByMode(int n) {
        return this.format(systemUnit, n);
    }

    public String format(int n, int n2) {
        float f;
        if (!Distance.unitIsValid(n)) {
            throw new IllegalArgumentException();
        }
        if (!Distance.modeIsValid(n2)) {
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
                f = this.value * 1000.0f;
                break;
            }
            case 2: {
                f = this.km2yards(this.value);
            }
        }
        int n3 = Math.round(f);
        block3 : switch (n2) {
            case 1: {
                switch (n) {
                    case 1: 
                    default: {
                        if (n3 == 0) {
                            this.buffer.append("0 m");
                            break block3;
                        }
                        if (n3 < 95) {
                            n3 = this.roundDistance(n3, 10);
                            this.buffer.append(n3).append(" m");
                            break block3;
                        }
                        if (n3 < 400) {
                            n3 = this.roundDistance(n3, 50);
                            this.buffer.append(n3).append(" m");
                            break block3;
                        }
                        if (n3 < 950) {
                            n3 = this.roundDistance(n3, 100);
                            this.buffer.append(n3).append(" m");
                            break block3;
                        }
                        if (n3 < 9950) {
                            n3 = (int)(Math.floor((double)n3 / 100.0 + 0.5) * 100.0);
                            this.buffer.append(n3 / 1000).append(',').append(n3 % 1000 / 100).append(" km");
                            break block3;
                        }
                        n3 = (int)(Math.floor((double)n3 / 1000.0 + 0.5) * 1000.0);
                        this.buffer.append(n3 / 1000).append(" km");
                        break block3;
                    }
                    case 2: 
                }
                if (n3 == 0) {
                    this.buffer.append("0 yd");
                    break;
                }
                if (n3 < 95) {
                    n3 = this.roundDistance(n3, 10);
                    this.buffer.append(n3).append(" yd");
                    break;
                }
                if (n3 < 350) {
                    n3 = this.roundDistance(n3, 50);
                    this.buffer.append(n3).append(" yd");
                    break;
                }
                if ((double)n3 < 17512.0) {
                    n3 = Math.round(this.km2miles(this.value) * 100.0f);
                    n3 = (int)(Math.floor((double)n3 / 10.0 + 0.5) * 10.0);
                    this.buffer.append(n3 / 100).append('.').append(n3 % 100 / 10).append(" mi");
                    break;
                }
                n3 = Math.round(this.km2miles(this.value) * 10.0f);
                n3 = (int)Math.floor((double)n3 / 10.0 + 0.5);
                this.buffer.append(n3).append(" mi");
                break;
            }
            case 2: {
                switch (n) {
                    case 1: 
                    default: {
                        if (n3 < 99950) {
                            n3 = this.roundHeight(n3, 5);
                            this.buffer.append(n3).append(" m");
                            break;
                        }
                        this.buffer.append(TEXT_NO_DISTANCE_AVAILABLE);
                        break;
                    }
                    case 2: 
                        int n4 = n3 * 3;
                        if (n4 < 99900) {
                            n4 = this.roundHeight(n4, 10);
                            this.buffer.append(n4).append(" ft");
                            break;
                        }
                        this.buffer.append(TEXT_NO_DISTANCE_AVAILABLE);
                }
                break;
            }
            case 3: {
                switch (n) {
                    case 1: 
                    default: {
                        if (n3 == 0) {
                            this.buffer.append("0 m");
                            break block3;
                        }
                        if (n3 < 1000) {
                            n3 = this.roundDistance(n3, 10);
                            this.buffer.append(n3).append(" m");
                            break block3;
                        }
                        if (n3 < 999950) {
                            n3 = (int)(Math.floor((double)n3 / 100.0 + 0.5) * 100.0);
                            this.buffer.append(n3 / 1000).append(',').append(n3 % 1000 / 100).append(" km");
                            break block3;
                        }
                        this.buffer.append(TEXT_NO_DISTANCE_AVAILABLE);
                        break block3;
                    }
                    case 2: 
                }
                if (n3 == 0) {
                    this.buffer.append("0 yd");
                    break;
                }
                if (n3 < 400) {
                    n3 = this.roundDistance(n3, 10);
                    this.buffer.append(n3).append(" yd");
                    break;
                }
                if ((double)n3 < 1759120.0) {
                    n3 = Math.round(this.km2miles(this.value) * 100.0f);
                    n3 = (int)(Math.floor((double)n3 / 10.0 + 0.5) * 10.0);
                    this.buffer.append(n3 / 100).append('.').append(n3 % 100 / 10).append(" mi");
                    break;
                }
                this.buffer.append(TEXT_NO_DISTANCE_AVAILABLE);
                break;
            }
            case 4: {
                switch (n) {
                    case 1: 
                    default: {
                        if (n3 < 995) {
                            n3 = this.roundDistance(n3, 5);
                            this.buffer.append(n3).append(" m");
                            break block3;
                        }
                        if (n3 < 9900) {
                            n3 = (int)(Math.floor((double)n3 / 100.0 + 0.5) * 100.0);
                            this.buffer.append(n3 / 1000).append(',').append(n3 % 1000 / 100).append(" km");
                            break block3;
                        }
                        n3 = (int)Math.floor((double)n3 / 1000.0 + 0.5);
                        this.buffer.append(n3).append(" km");
                        break block3;
                    }
                    case 2: 
                }
                if (n3 < 400) {
                    n3 = this.roundDistance(n3, 5);
                    this.buffer.append(n3).append(" yd");
                    break;
                }
                if ((double)n3 < 475.20000000000005) {
                    this.buffer.append('\u00bc').append(" mi");
                    break;
                }
                if ((double)n3 < 844.8) {
                    this.appendMilesRoundedOnOneDigit(n3);
                    break;
                }
                if ((double)n3 < 915.2) {
                    this.buffer.append('\u00bd').append(" mi");
                    break;
                }
                if ((double)n3 < 1284.8) {
                    this.appendMilesRoundedOnOneDigit(n3);
                    break;
                }
                if ((double)n3 < 1355.2) {
                    this.buffer.append('\u00be').append(" mi");
                    break;
                }
                if ((double)n3 < 2604.8) {
                    this.appendMilesRoundedOnOneDigit(n3);
                    break;
                }
                if ((double)n3 < 2675.2) {
                    this.buffer.append("1\u00bd mi");
                    break;
                }
                if ((double)n3 < 4364.8) {
                    this.appendMilesRoundedOnOneDigit(n3);
                    break;
                }
                if ((double)n3 < 4435.2) {
                    this.buffer.append("2\u00bd mi");
                    break;
                }
                if ((double)n3 < 6124.8) {
                    this.appendMilesRoundedOnOneDigit(n3);
                    break;
                }
                if ((double)n3 < 6195.2) {
                    this.buffer.append("3\u00bd mi");
                    break;
                }
                if ((double)n3 < 7884.800000000001) {
                    this.appendMilesRoundedOnOneDigit(n3);
                    break;
                }
                if ((double)n3 < 7955.199999999999) {
                    this.buffer.append("4\u00bd mi");
                    break;
                }
                if ((double)n3 < 17512.0) {
                    this.appendMilesRoundedOnOneDigit(n3);
                    break;
                }
                if ((float)n3 < 352000.0f) {
                    n3 = Math.round(this.km2miles(this.value) * 10.0f);
                    n3 = (int)Math.floor((double)n3 / 10.0 + 0.5);
                    this.buffer.append(n3).append(" mi");
                    break;
                }
                n3 = Math.round(this.km2miles(this.value) * 10.0f);
                n3 = (int)(Math.floor((double)n3 / 100.0 + 0.5) * 10.0);
                this.buffer.append(n3).append(" mi");
                break;
            }
            case 5: {
                switch (n) {
                    case 1: 
                    default: {
                        if (n3 == 0) {
                            this.buffer.append("0 m");
                            break block3;
                        }
                        if (n3 < 400) {
                            n3 = this.roundDistance(n3, 50);
                            this.buffer.append(n3).append(" m");
                            break block3;
                        }
                        if (n3 < 950) {
                            n3 = this.roundDistance(n3, 100);
                            this.buffer.append(n3).append(" m");
                            break block3;
                        }
                        if (n3 < 9950) {
                            n3 = (int)(Math.floor((double)n3 / 100.0 + 0.5) * 100.0);
                            this.buffer.append(n3 / 1000).append(',').append(n3 % 1000 / 100).append(" km");
                            break block3;
                        }
                        n3 = (int)(Math.floor((double)n3 / 1000.0 + 0.5) * 1000.0);
                        this.buffer.append(n3 / 1000).append(" km");
                        break block3;
                    }
                    case 2: 
                }
                if (n3 == 0) {
                    this.buffer.append("0 yd");
                    break;
                }
                if (n3 < 95) {
                    n3 = this.roundDistance(n3, 10);
                    this.buffer.append(n3).append(" yd");
                    break;
                }
                if (n3 < 528) {
                    n3 = this.roundDistance(n3, 50);
                    this.buffer.append(n3).append(" yd");
                    break;
                }
                if ((double)n3 < 17512.0) {
                    n3 = Math.round(this.km2miles(this.value) * 100.0f);
                    n3 = (int)(Math.floor((double)n3 / 10.0 + 0.5) * 10.0);
                    this.buffer.append(n3 / 100).append('.').append(n3 % 100 / 10).append(" mi");
                    break;
                }
                n3 = Math.round(this.km2miles(this.value) * 10.0f);
                n3 = (int)Math.floor((double)n3 / 10.0 + 0.5);
                this.buffer.append(n3).append(" mi");
                break;
            }
            default:
        }
        if (!Metrics.contentEquals(this.lastFormat, this.buffer)) {
            this.lastFormat = this.buffer.toString();
        }
        return this.lastFormat;
    }

    private void appendMilesRoundedOnOneDigit(int n) {
        n = Math.round(this.km2miles(this.value) * 100.0f);
        n = (int)(Math.floor((double)n / 10.0 + 0.5) * 10.0);
        this.buffer.append(n / 100).append('.').append(n % 100 / 10).append(" mi");
    }

    public String toString() {
        return "Distance(" + String.valueOf(this.getValue()) + "," + String.valueOf(this.unit) + "," + this.lastFormat + ")";
    }
}

