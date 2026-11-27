/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.metrics;

import de.audi.atip.metrics.GeoConstants;
import de.audi.atip.metrics.Metrics;
import java.text.DecimalFormat;

public class GeoMetric
extends Metrics
implements GeoConstants {
    private int[][] geoValues;

    public GeoMetric() {
        this(new int[2][5]);
    }

    public GeoMetric(int n, int n2) {
        this();
        this.setGeoValues(n, n2);
    }

    public GeoMetric(String string) {
        this();
        int n = string.indexOf(", ");
        if (n < 0) {
            return;
        }
        String string2 = string.substring(0, n);
        String string3 = string.substring(n + 2);
        int[] nArray = GeoMetric.importFormattedWGS84(string2);
        int[] nArray2 = GeoMetric.importFormattedWGS84(string3);
        if (nArray2 == null || nArray == null) {
            return;
        }
        this.setGeoValues(new int[][]{nArray, nArray2});
    }

    private GeoMetric(int[][] nArray) {
        super(-1.0f, -1);
        if (this.checkValues(nArray)) {
            this.geoValues = nArray;
        } else {
            this.geoValues = new int[2][5];
        }
    }

    public int[][] getGeoValues() {
        return this.geoValues;
    }

    public int getLongitude() {
        return this.retrieveWGS84(1);
    }

    public int getLatitude() {
        return this.retrieveWGS84(0);
    }

    private int retrieveWGS84(int n) {
        int n2 = this.geoValues[n][0];
        int n3 = this.geoValues[n][1];
        int n4 = this.geoValues[n][2];
        int n5 = this.geoValues[n][3];
        int n6 = this.geoValues[n][4];
        double d = (double)n4 + (double)n5 / Math.pow(10.0, 1.0);
        int n7 = n2 * 0xB60B60 + n3 * 198841 + (int)(d * 3314.0);
        return n7 * n6;
    }

    public void setGeoValues(int n, int n2) {
        GeoMetric.wgs84ToDegree(n2, this.geoValues[1], 1);
        GeoMetric.wgs84ToDegree(n, this.geoValues[0], 1);
    }

    public void setGeoValues(int[][] nArray) {
        if (this.checkValues(nArray)) {
            this.geoValues = nArray;
        } else {
            this.geoValues = new int[2][5];
        }
    }

    private boolean checkValues(int[][] nArray) {
        if (nArray != null && nArray.length == 2 && nArray[0].length == 5) {
            return true;
        }
        return false;
    }

    public String toString() {
        return this.format();
    }

    public String format(int n) {
        return this.format();
    }

    public String format() {
        return this.formatLatitude() + ", " + this.formatLongitude();
    }

    public String formatLatitude() {
        return this.formatValue(0);
    }

    public String formatLongitude() {
        return this.formatValue(1);
    }

    private String formatValue(int n) {
        DecimalFormat decimalFormat = new DecimalFormat("000");
        decimalFormat.setMinimumIntegerDigits(1);
        DecimalFormat decimalFormat2 = new DecimalFormat("00");
        decimalFormat2.setMinimumIntegerDigits(2);
        DecimalFormat decimalFormat3 = new DecimalFormat("0");
        char c = this.getDirectionChar(n, this.geoValues[n][4]);
        StringBuffer stringBuffer = new StringBuffer();
        stringBuffer.append(decimalFormat.format(this.geoValues[n][0])).append('\u00b0');
        stringBuffer.append(decimalFormat2.format(this.geoValues[n][1])).append('\'');
        stringBuffer.append(decimalFormat2.format(this.geoValues[n][2])).append('.');
        stringBuffer.append(decimalFormat3.format(this.geoValues[n][3])).append('\"');
        stringBuffer.append(' ').append(c);
        return stringBuffer.toString();
    }

    private char getDirectionChar(int n, int n2) {
        if (n == 1) {
            return n2 == 1 ? (char)'E' : 'W';
        }
        return n2 == 1 ? (char)'N' : 'S';
    }

    public float getValue() {
        throw new UnsupportedOperationException("getValue() unsupported for GeoMetric! Use getGeoValues()");
    }

    public float getValue(int n) {
        throw new UnsupportedOperationException("getValue() unsupported for GeoMetric! Use getGeoValues()");
    }

    public void setValue(float f) {
        throw new UnsupportedOperationException("getValue() unsupported for GeoMetric! Use setGeoValues(..)");
    }

    public static boolean wgs84ToDegree(int abs, final int[] array, final int n) {
        if (n < 1) {
            return false;
        }
        if (array != null && array.length == 5) {
            final int n2 = (abs < 0) ? -1 : 1;
            abs = Math.abs(abs);
            array[0] = abs / 11930464;
            abs %= 11930464;
            array[1] = abs / 198841;
            abs %= 198841;
            double n3 = abs / 3314.0;
            final double pow = Math.pow(10.0, n);
            n3 = Math.round(n3 * pow) / pow;
            final int n5 = (int)n3;
            final int n6 = (int)Math.round((n3 - n5) * pow);
            array[2] = n5;
            array[3] = n6;
            array[4] = n2;
            return true;
        }
        return false;
    }

    public static int[] importFormattedWGS84(String string) {
        int[] nArray = new int[4];
        int[] nArray2 = new int[5];
        nArray[0] = string.indexOf("\u00b0");
        nArray[1] = string.indexOf("'");
        nArray[2] = string.indexOf(".");
        nArray[3] = string.indexOf("\" ");
        for (int i = 0; i < nArray.length; ++i) {
            if (!(nArray[i] >= 0)) {
                return null;
            }
        }
        nArray2[0] = Integer.parseInt(string.substring(0, nArray[0]));
        nArray2[1] = Integer.parseInt(string.substring(nArray[0] + 1, nArray[1]));
        nArray2[2] = Integer.parseInt(string.substring(nArray[1] + 1, nArray[2]));
        nArray2[3] = Integer.parseInt(string.substring(nArray[2] + 1, nArray[3]));
        switch (string.charAt(string.length() - 1)) {
            case 'N': {
                nArray2[4] = 1;
                break;
            }
            case 'S': {
                nArray2[4] = -1;
                break;
            }
            case 'W': {
                nArray2[4] = -1;
                break;
            }
            default: {
                nArray2[4] = 1;
            }
        }
        return nArray2;
    }
}

