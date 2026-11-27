/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.storage;

import java.io.UnsupportedEncodingException;
import java.util.Arrays;
import java.util.zip.Adler32;

public class StorageUtils {
    private static final Adler32 ADLER = new Adler32();
    private static final String ENCODING = "UTF-8";

    public static synchronized int getNamespaceHash(String string) {
        try {
            ADLER.reset();
            ADLER.update(string.getBytes(ENCODING));
            int n = (int)(ADLER.getValue() & Integer.MAX_VALUE);
            if (n < 16) {
                n += 16;
            }
            return n;
        }
        catch (UnsupportedEncodingException unsupportedEncodingException) {
            return 0;
        }
    }

    public static int[] appendAddresses(int[] nArray, int[] nArray2) {
        int[] nArray3 = new int[nArray.length + nArray2.length];
        System.arraycopy((Object)nArray, 0, (Object)nArray3, 0, nArray.length);
        System.arraycopy((Object)nArray2, 0, (Object)nArray3, nArray.length, nArray2.length);
        return nArray3;
    }

    public static final int[] append(int[] nArray, int n) {
        int[] nArray2 = new int[nArray.length + 1];
        System.arraycopy((Object)nArray, 0, (Object)nArray2, 0, nArray.length);
        nArray2[nArray.length] = n;
        return nArray2;
    }

    public static final int[] append(int[] nArray, int n, int n2) {
        int[] nArray2 = new int[nArray.length + 2];
        System.arraycopy((Object)nArray, 0, (Object)nArray2, 0, nArray.length);
        nArray2[nArray.length] = n;
        nArray2[nArray.length + 1] = n2;
        return nArray2;
    }

    public static int[] idOffset(final int[] array, final int n) {
        final int[] array2 = new int[array.length];
        System.arraycopy(array, 0, array2, 0, array.length);
        array2[array.length - 1] += n;
        return array2;
    }

    public static int[] subAddress(int[] nArray, int n) {
        int[] nArray2 = new int[nArray.length - n];
        System.arraycopy((Object)nArray, n, (Object)nArray2, 0, nArray.length - n);
        return nArray2;
    }

    public static int[] subAddress(int[] nArray, int n, int n2) {
        if (n2 > nArray.length - n) {
            n2 = nArray.length - n;
        }
        int[] nArray2 = new int[n2];
        System.arraycopy((Object)nArray, n, (Object)nArray2, 0, n2);
        return nArray2;
    }

    public static boolean startsWith(int[] nArray, int[] nArray2) {
        if (nArray2.length == 0) {
            return true;
        }
        if (nArray2.length > nArray.length) {
            return false;
        }
        if (nArray2.length == nArray.length) {
            return Arrays.equals(nArray2, nArray);
        }
        for (int i = 0; i < nArray2.length; ++i) {
            if (nArray[i] != nArray2[i]) {
                return false;
            }
        }
        return true;
    }

    public static String addressToString(int[] nArray) {
        if (nArray.length == 0) {
            return "[]";
        }
        StringBuffer stringBuffer = new StringBuffer();
        String string = "[ ";
        for (int i = 0; i < nArray.length; ++i) {
            stringBuffer.append(string).append(nArray[i]);
            string = ", ";
        }
        stringBuffer.append(" ]");
        return stringBuffer.toString();
    }
}

