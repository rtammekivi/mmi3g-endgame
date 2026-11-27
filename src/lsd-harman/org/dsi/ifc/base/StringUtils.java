/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.base;

public class StringUtils {
    private static final String NULL_STRING = "null";

    public static String arrayToString(Object[] objectArray) {
        if (objectArray == null) {
            return NULL_STRING;
        }
        StringBuffer stringBuffer = new StringBuffer();
        stringBuffer.append("[");
        for (int i = 0; i < objectArray.length; ++i) {
            if (i > 0) {
                stringBuffer.append(";");
            }
            stringBuffer.append(objectArray[i]);
        }
        stringBuffer.append("]");
        return stringBuffer.toString();
    }

    public static String arrayToString(int[] nArray) {
        if (nArray == null) {
            return NULL_STRING;
        }
        StringBuffer stringBuffer = new StringBuffer();
        stringBuffer.append("[");
        for (int i = 0; i < nArray.length; ++i) {
            if (i > 0) {
                stringBuffer.append(";");
            }
            stringBuffer.append(nArray[i]);
        }
        stringBuffer.append("]");
        return stringBuffer.toString();
    }

    public static String arrayToString(long[] lArray) {
        if (lArray == null) {
            return NULL_STRING;
        }
        StringBuffer stringBuffer = new StringBuffer();
        stringBuffer.append("[");
        for (int i = 0; i < lArray.length; ++i) {
            if (i > 0) {
                stringBuffer.append(";");
            }
            stringBuffer.append(lArray[i]);
        }
        stringBuffer.append("]");
        return stringBuffer.toString();
    }

    public static String arrayToString(short[] sArray) {
        if (sArray == null) {
            return NULL_STRING;
        }
        StringBuffer stringBuffer = new StringBuffer();
        stringBuffer.append("[");
        for (int i = 0; i < sArray.length; ++i) {
            if (i > 0) {
                stringBuffer.append(";");
            }
            stringBuffer.append(sArray[i]);
        }
        stringBuffer.append("]");
        return stringBuffer.toString();
    }

    public static String arrayToString(byte[] byArray) {
        if (byArray == null) {
            return NULL_STRING;
        }
        StringBuffer stringBuffer = new StringBuffer();
        stringBuffer.append("[");
        for (int i = 0; i < byArray.length; ++i) {
            if (i > 0) {
                stringBuffer.append(";");
            }
            stringBuffer.append(byArray[i]);
        }
        stringBuffer.append("]");
        return stringBuffer.toString();
    }

    public static String arrayToString(boolean[] blArray) {
        if (blArray == null) {
            return NULL_STRING;
        }
        StringBuffer stringBuffer = new StringBuffer();
        stringBuffer.append("[");
        for (int i = 0; i < blArray.length; ++i) {
            if (i > 0) {
                stringBuffer.append(";");
            }
            stringBuffer.append(blArray[i]);
        }
        stringBuffer.append("]");
        return stringBuffer.toString();
    }

    public static String arrayToString(float[] fArray) {
        if (fArray == null) {
            return NULL_STRING;
        }
        StringBuffer stringBuffer = new StringBuffer();
        stringBuffer.append("[");
        for (int i = 0; i < fArray.length; ++i) {
            if (i > 0) {
                stringBuffer.append(";");
            }
            stringBuffer.append(fArray[i]);
        }
        stringBuffer.append("]");
        return stringBuffer.toString();
    }

    public static String arrayToString(double[] dArray) {
        if (dArray == null) {
            return NULL_STRING;
        }
        StringBuffer stringBuffer = new StringBuffer();
        stringBuffer.append("[");
        for (int i = 0; i < dArray.length; ++i) {
            if (i > 0) {
                stringBuffer.append(";");
            }
            stringBuffer.append(dArray[i]);
        }
        stringBuffer.append("]");
        return stringBuffer.toString();
    }
}

