/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.dsitrace;

import de.audi.tghu.dsitrace.Base64;
import de.audi.tghu.dsitrace.Buffer;
import java.io.UnsupportedEncodingException;

public class TransportUtils {
    public static final String SEPARATOR = "|";
    static final String PARAM_SEPARATOR = ":";
    static final String ARRAY_MARKER = "[]";
    static final String METHOD_SEPARATOR = "#";
    static final String BLOCK_START = "{";
    static final String BLOCK_END = "}";
    static final String BLOCK_DELIMS = "{}|";
    static final String PARAM_DELIMS = "{}:";
    static final char NULL_MARKER_CHAR = '$';
    static final String NULL_MARKER = "$";
    static final String STRING_EMPTY_MARKER = "%";
    static final String STRING_ENCODING = "UTF-8";

    public static void packInt(Buffer buffer, int n) {
        buffer.append(Integer.TYPE.getName());
        buffer.append(PARAM_SEPARATOR);
        buffer.append(Integer.toString(n));
    }

    public static void packIntArray(Buffer buffer, int[] nArray) {
        if (nArray == null) {
            buffer.append(NULL_MARKER);
        }
        buffer.append(BLOCK_START);
        buffer.append(Integer.TYPE.getName());
        buffer.append(ARRAY_MARKER);
        for (int i = 0; i < nArray.length; ++i) {
            buffer.append(PARAM_SEPARATOR);
            buffer.append(Integer.toString(nArray[i]));
        }
        buffer.append(BLOCK_END);
    }

    public static void packLong(Buffer buffer, long l) {
        buffer.append(Long.TYPE.getName());
        buffer.append(PARAM_SEPARATOR);
        buffer.append(Long.toString(l));
    }

    public static void packLongArray(Buffer buffer, long[] lArray) {
        if (lArray == null) {
            buffer.append(NULL_MARKER);
        }
        buffer.append(BLOCK_START);
        buffer.append(Long.TYPE.getName());
        buffer.append(ARRAY_MARKER);
        for (int i = 0; i < lArray.length; ++i) {
            buffer.append(PARAM_SEPARATOR);
            buffer.append(Long.toString(lArray[i]));
        }
        buffer.append(BLOCK_END);
    }

    public static String encodeDouble(double d) {
        return Long.toString(Double.doubleToLongBits(d));
    }

    public static String encodeFloat(float f) {
        return Integer.toString(Float.floatToIntBits(f));
    }

    public static void packDouble(Buffer buffer, double d) {
        buffer.append(Double.TYPE.getName());
        buffer.append(PARAM_SEPARATOR);
        buffer.append(TransportUtils.encodeDouble(d));
    }

    public static void packDoubleArray(Buffer buffer, double[] dArray) {
        if (dArray == null) {
            buffer.append(NULL_MARKER);
        }
        buffer.append(BLOCK_START);
        buffer.append(Double.TYPE.getName());
        buffer.append(ARRAY_MARKER);
        for (int i = 0; i < dArray.length; ++i) {
            buffer.append(PARAM_SEPARATOR);
            buffer.append(TransportUtils.encodeDouble(dArray[i]));
        }
        buffer.append(BLOCK_END);
    }

    public static void packFloat(Buffer buffer, float f) {
        buffer.append(Float.TYPE.getName());
        buffer.append(PARAM_SEPARATOR);
        buffer.append(TransportUtils.encodeFloat(f));
    }

    public static void packFloatArray(Buffer buffer, float[] fArray) {
        if (fArray == null) {
            buffer.append(NULL_MARKER);
        }
        buffer.append(BLOCK_START);
        buffer.append(Float.TYPE.getName());
        buffer.append(ARRAY_MARKER);
        for (int i = 0; i < fArray.length; ++i) {
            buffer.append(PARAM_SEPARATOR);
            buffer.append(TransportUtils.encodeFloat(fArray[i]));
        }
        buffer.append(BLOCK_END);
    }

    public static void packByte(Buffer buffer, byte by) {
        buffer.append(Byte.TYPE.getName());
        buffer.append(PARAM_SEPARATOR);
        buffer.append(Integer.toString(by));
    }

    public static void packByteArray(Buffer buffer, byte[] byArray) {
        if (byArray == null) {
            buffer.append(NULL_MARKER);
        }
        buffer.append(BLOCK_START);
        buffer.append(Byte.TYPE.getName());
        buffer.append(ARRAY_MARKER);
        for (int i = 0; i < byArray.length; ++i) {
            buffer.append(PARAM_SEPARATOR);
            buffer.append(Integer.toString(byArray[i]));
        }
        buffer.append(BLOCK_END);
    }

    public static void packBoolean(Buffer buffer, boolean bl) {
        buffer.append(Boolean.TYPE.getName());
        buffer.append(PARAM_SEPARATOR);
        buffer.append(TransportUtils.encodeBoolean(bl));
    }

    public static void packBooleanArray(Buffer buffer, boolean[] blArray) {
        if (blArray == null) {
            buffer.append(NULL_MARKER);
        }
        buffer.append(BLOCK_START);
        buffer.append(Boolean.TYPE.getName());
        buffer.append(ARRAY_MARKER);
        for (int i = 0; i < blArray.length; ++i) {
            buffer.append(PARAM_SEPARATOR);
            buffer.append(TransportUtils.encodeBoolean(blArray[i]));
        }
        buffer.append(BLOCK_END);
    }

    public static String encodeBoolean(boolean bl) {
        return bl ? "1" : "0";
    }

    public static void packString(Buffer buffer, String string) {
        buffer.append(java.lang.String.class.getName());
        buffer.append(PARAM_SEPARATOR);
        buffer.append(TransportUtils.encodeBase64(string));
    }

    public static void packStringArray(Buffer buffer, String[] stringArray) {
        if (stringArray == null) {
            buffer.append(NULL_MARKER);
        }
        buffer.append(BLOCK_START);
        buffer.append(java.lang.String.class.getName());
        buffer.append(ARRAY_MARKER);
        for (int i = 0; i < stringArray.length; ++i) {
            buffer.append(PARAM_SEPARATOR);
            buffer.append(TransportUtils.encodeBase64(stringArray[i]));
        }
        buffer.append(BLOCK_END);
    }

    static String encodeBase64(String string) {
        if (string == null) {
            return NULL_MARKER;
        }
        if (string.length() == 0) {
            return STRING_EMPTY_MARKER;
        }
        try {
            String string2 = new String(Base64.encodeBase64(string.getBytes(STRING_ENCODING)), STRING_ENCODING);
            return string2;
        }
        catch (UnsupportedEncodingException unsupportedEncodingException) {
            throw new IllegalArgumentException(unsupportedEncodingException.getLocalizedMessage());
        }
    }

    static String decodeBase64(String string) throws Throwable {
        if (string.length() == 1) {
            if (string.equals(NULL_MARKER)) {
                return null;
            }
            if (string.equals(STRING_EMPTY_MARKER)) {
                return "";
            }
            throw new UnsupportedEncodingException();
        }
        String string2 = new String(Base64.decodeBase64(string.getBytes(STRING_ENCODING)), STRING_ENCODING);
        return string2;
    }

    public static void packShort(Buffer buffer, short s) {
        buffer.append(Short.TYPE.getName());
        buffer.append(PARAM_SEPARATOR);
        buffer.append(Short.toString(s));
    }

    public static void packShortArray(Buffer buffer, short[] sArray) {
        if (sArray == null) {
            buffer.append(NULL_MARKER);
        }
        buffer.append(BLOCK_START);
        buffer.append(Short.TYPE.getName());
        buffer.append(ARRAY_MARKER);
        for (int i = 0; i < sArray.length; ++i) {
            buffer.append(PARAM_SEPARATOR);
            buffer.append(Short.toString(sArray[i]));
        }
        buffer.append(BLOCK_END);
    }

    public static String arrayToString(Object[] objectArray) {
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

}

