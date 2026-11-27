/*
 * Decompiled with CFR 0.152.
 */
package java.util;

import java.io.Serializable;
import java.lang.reflect.Array;
import java.util.AbstractList;
import java.util.Comparator;
import java.util.List;

public class Arrays {
    private Arrays() {
    }

    public static List asList(Object[] objectArray) {
        return new ArrayList(objectArray);
    }

    public static int binarySearch(byte[] byArray, byte by) {
        int n = 0;
        int n2 = -1;
        int n3 = byArray.length - 1;
        while (n <= n3) {
            n2 = n + n3 >> 1;
            if (by > byArray[n2]) {
                n = n2 + 1;
                continue;
            }
            if (by == byArray[n2]) {
                return n2;
            }
            n3 = n2 - 1;
        }
        if (n2 < 0) {
            return -1;
        }
        return -n2 - (by < byArray[n2] ? 1 : 2);
    }

    public static int binarySearch(char[] cArray, char c) {
        int n = 0;
        int n2 = -1;
        int n3 = cArray.length - 1;
        while (n <= n3) {
            n2 = n + n3 >> 1;
            if (c > cArray[n2]) {
                n = n2 + 1;
                continue;
            }
            if (c == cArray[n2]) {
                return n2;
            }
            n3 = n2 - 1;
        }
        if (n2 < 0) {
            return -1;
        }
        return -n2 - (c < cArray[n2] ? 1 : 2);
    }

    public static int binarySearch(double[] dArray, double d) {
        long l = Double.doubleToLongBits(d);
        int n = 0;
        int n2 = -1;
        int n3 = dArray.length - 1;
        while (n <= n3) {
            n2 = n + n3 >> 1;
            if (Arrays.lessThan(dArray[n2], d)) {
                n = n2 + 1;
                continue;
            }
            if (l == Double.doubleToLongBits(dArray[n2])) {
                return n2;
            }
            n3 = n2 - 1;
        }
        if (n2 < 0) {
            return -1;
        }
        return -n2 - (Arrays.lessThan(d, dArray[n2]) ? 1 : 2);
    }

    public static int binarySearch(float[] fArray, float f) {
        int n = Float.floatToIntBits(f);
        int n2 = 0;
        int n3 = -1;
        int n4 = fArray.length - 1;
        while (n2 <= n4) {
            n3 = n2 + n4 >> 1;
            if (Arrays.lessThan(fArray[n3], f)) {
                n2 = n3 + 1;
                continue;
            }
            if (n == Float.floatToIntBits(fArray[n3])) {
                return n3;
            }
            n4 = n3 - 1;
        }
        if (n3 < 0) {
            return -1;
        }
        return -n3 - (Arrays.lessThan(f, fArray[n3]) ? 1 : 2);
    }

    public static int binarySearch(int[] nArray, int n) {
        int n2 = 0;
        int n3 = -1;
        int n4 = nArray.length - 1;
        while (n2 <= n4) {
            n3 = n2 + n4 >> 1;
            if (n > nArray[n3]) {
                n2 = n3 + 1;
                continue;
            }
            if (n == nArray[n3]) {
                return n3;
            }
            n4 = n3 - 1;
        }
        if (n3 < 0) {
            return -1;
        }
        return -n3 - (n < nArray[n3] ? 1 : 2);
    }

    public static int binarySearch(long[] lArray, long l) {
        int n = 0;
        int n2 = -1;
        int n3 = lArray.length - 1;
        while (n <= n3) {
            n2 = n + n3 >> 1;
            if (l > lArray[n2]) {
                n = n2 + 1;
                continue;
            }
            if (l == lArray[n2]) {
                return n2;
            }
            n3 = n2 - 1;
        }
        if (n2 < 0) {
            return -1;
        }
        return -n2 - (l < lArray[n2] ? 1 : 2);
    }

    public static int binarySearch(Object[] objectArray, Object object) {
        Comparable comparable = (Comparable)object;
        int n = 0;
        int n2 = 0;
        int n3 = objectArray.length - 1;
        int n4 = 0;
        while (n <= n3) {
            n2 = n + n3 >> 1;
            n4 = comparable.compareTo(objectArray[n2]);
            if (n4 > 0) {
                n = n2 + 1;
                continue;
            }
            if (n4 == 0) {
                return n2;
            }
            n3 = n2 - 1;
        }
        return -n2 - (n4 <= 0 ? 1 : 2);
    }

    public static int binarySearch(Object[] objectArray, Object object, Comparator comparator) {
        int n = 0;
        int n2 = 0;
        int n3 = objectArray.length - 1;
        int n4 = 0;
        while (n <= n3) {
            n2 = n + n3 >> 1;
            n4 = comparator.compare(object, objectArray[n2]);
            if (n4 > 0) {
                n = n2 + 1;
                continue;
            }
            if (n4 == 0) {
                return n2;
            }
            n3 = n2 - 1;
        }
        return -n2 - (n4 <= 0 ? 1 : 2);
    }

    public static int binarySearch(short[] sArray, short s) {
        int n = 0;
        int n2 = -1;
        int n3 = sArray.length - 1;
        while (n <= n3) {
            n2 = n + n3 >> 1;
            if (s > sArray[n2]) {
                n = n2 + 1;
                continue;
            }
            if (s == sArray[n2]) {
                return n2;
            }
            n3 = n2 - 1;
        }
        if (n2 < 0) {
            return -1;
        }
        return -n2 - (s < sArray[n2] ? 1 : 2);
    }

    public static void fill(byte[] byArray, byte by) {
        Arrays.fillImpl(byArray, 0, byArray.length, by);
    }

    public static void fill(byte[] byArray, int n, int n2, byte by) {
        Arrays.fillImpl(byArray, n, n2, by);
    }

    private static native void fillImpl(byte[] var0, int var1, int var2, byte var3);

    public static void fill(short[] sArray, short s) {
        Arrays.fillImpl(sArray, 0, sArray.length, s);
    }

    public static void fill(short[] sArray, int n, int n2, short s) {
        Arrays.fillImpl(sArray, n, n2, s);
    }

    private static native void fillImpl(short[] var0, int var1, int var2, short var3);

    public static void fill(char[] cArray, char c) {
        Arrays.fillImpl(cArray, 0, cArray.length, c);
    }

    public static void fill(char[] cArray, int n, int n2, char c) {
        Arrays.fillImpl(cArray, n, n2, c);
    }

    private static native void fillImpl(char[] var0, int var1, int var2, char var3);

    public static void fill(int[] nArray, int n) {
        Arrays.fillImpl(nArray, 0, nArray.length, n);
    }

    public static void fill(int[] nArray, int n, int n2, int n3) {
        Arrays.fillImpl(nArray, n, n2, n3);
    }

    private static native void fillImpl(int[] var0, int var1, int var2, int var3);

    public static void fill(long[] lArray, long l) {
        Arrays.fillImpl(lArray, 0, lArray.length, l);
    }

    public static void fill(long[] lArray, int n, int n2, long l) {
        Arrays.fillImpl(lArray, n, n2, l);
    }

    private static native void fillImpl(long[] var0, int var1, int var2, long var3);

    public static void fill(float[] fArray, float f) {
        Arrays.fillImpl(fArray, 0, fArray.length, f);
    }

    public static void fill(float[] fArray, int n, int n2, float f) {
        Arrays.fillImpl(fArray, n, n2, f);
    }

    private static native void fillImpl(float[] var0, int var1, int var2, float var3);

    public static void fill(double[] dArray, double d) {
        Arrays.fillImpl(dArray, 0, dArray.length, d);
    }

    public static void fill(double[] dArray, int n, int n2, double d) {
        Arrays.fillImpl(dArray, n, n2, d);
    }

    private static native void fillImpl(double[] var0, int var1, int var2, double var3);

    public static void fill(boolean[] blArray, boolean bl) {
        Arrays.fillImpl(blArray, 0, blArray.length, bl);
    }

    public static void fill(boolean[] blArray, int n, int n2, boolean bl) {
        Arrays.fillImpl(blArray, n, n2, bl);
    }

    private static native void fillImpl(boolean[] var0, int var1, int var2, boolean var3);

    public static void fill(Object[] objectArray, Object object) {
        Arrays.fillImpl(objectArray, 0, objectArray.length, object);
    }

    public static void fill(Object[] objectArray, int n, int n2, Object object) {
        Arrays.fillImpl(objectArray, n, n2, object);
    }

    private static native void fillImpl(Object[] var0, int var1, int var2, Object var3);

    public static boolean equals(byte[] byArray, byte[] byArray2) {
        return Arrays.equalsImpl(byArray, byArray2);
    }

    private static native boolean equalsImpl(byte[] var0, byte[] var1);

    public static boolean equals(short[] sArray, short[] sArray2) {
        return Arrays.equalsImpl(sArray, sArray2);
    }

    private static native boolean equalsImpl(short[] var0, short[] var1);

    public static boolean equals(char[] cArray, char[] cArray2) {
        return Arrays.equalsImpl(cArray, cArray2);
    }

    private static native boolean equalsImpl(char[] var0, char[] var1);

    public static boolean equals(int[] nArray, int[] nArray2) {
        return Arrays.equalsImpl(nArray, nArray2);
    }

    private static native boolean equalsImpl(int[] var0, int[] var1);

    public static boolean equals(long[] lArray, long[] lArray2) {
        return Arrays.equalsImpl(lArray, lArray2);
    }

    private static native boolean equalsImpl(long[] var0, long[] var1);

    public static boolean equals(float[] fArray, float[] fArray2) {
        if (fArray == fArray2) {
            return true;
        }
        if (fArray == null || fArray2 == null || fArray.length != fArray2.length) {
            return false;
        }
        int n = 0;
        while (n < fArray.length) {
            if (Float.floatToIntBits(fArray[n]) != Float.floatToIntBits(fArray2[n])) {
                return false;
            }
            ++n;
        }
        return true;
    }

    public static boolean equals(double[] dArray, double[] dArray2) {
        if (dArray == dArray2) {
            return true;
        }
        if (dArray == null || dArray2 == null || dArray.length != dArray2.length) {
            return false;
        }
        int n = 0;
        while (n < dArray.length) {
            if (Double.doubleToLongBits(dArray[n]) != Double.doubleToLongBits(dArray2[n])) {
                return false;
            }
            ++n;
        }
        return true;
    }

    public static boolean equals(boolean[] blArray, boolean[] blArray2) {
        return Arrays.equalsImpl(blArray, blArray2);
    }

    private static native boolean equalsImpl(boolean[] var0, boolean[] var1);

    public static boolean equals(Object[] objectArray, Object[] objectArray2) {
        if (objectArray == objectArray2) {
            return true;
        }
        if (objectArray == null || objectArray2 == null || objectArray.length != objectArray2.length) {
            return false;
        }
        int n = 0;
        while (n < objectArray.length) {
            Object object = objectArray[n];
            Object object2 = objectArray2[n];
            if (object == null ? object2 != null : !object.equals(object2)) {
                return false;
            }
            ++n;
        }
        return true;
    }

    private static int med3(byte[] byArray, int n, int n2, int n3) {
        byte by = byArray[n];
        byte by2 = byArray[n2];
        byte by3 = byArray[n3];
        return by < by2 ? (by2 < by3 ? n2 : (by < by3 ? n3 : n)) : (by2 > by3 ? n2 : (by > by3 ? n3 : n));
    }

    private static int med3(char[] cArray, int n, int n2, int n3) {
        char c = cArray[n];
        char c2 = cArray[n2];
        char c3 = cArray[n3];
        return c < c2 ? (c2 < c3 ? n2 : (c < c3 ? n3 : n)) : (c2 > c3 ? n2 : (c > c3 ? n3 : n));
    }

    private static boolean lessThan(double d, double d2) {
        long l = Double.doubleToLongBits(Double.NaN);
        long l2 = Double.doubleToLongBits(d);
        if (l2 == l) {
            return false;
        }
        long l3 = Double.doubleToLongBits(d2);
        if (l3 == l) {
            return true;
        }
        if (d == d2) {
            if (l2 == l3) {
                return false;
            }
            return l2 < l3;
        }
        return d < d2;
    }

    private static int med3(double[] dArray, int n, int n2, int n3) {
        double d = dArray[n];
        double d2 = dArray[n2];
        double d3 = dArray[n3];
        return Arrays.lessThan(d, d2) ? (Arrays.lessThan(d2, d3) ? n2 : (Arrays.lessThan(d, d3) ? n3 : n)) : (Arrays.lessThan(d3, d2) ? n2 : (Arrays.lessThan(d3, d) ? n3 : n));
    }

    private static boolean lessThan(float f, float f2) {
        int n = Float.floatToIntBits(Float.NaN);
        int n2 = Float.floatToIntBits(f);
        if (n2 == n) {
            return false;
        }
        int n3 = Float.floatToIntBits(f2);
        if (n3 == n) {
            return true;
        }
        if (f == f2) {
            if (n2 == n3) {
                return false;
            }
            return n2 < n3;
        }
        return f < f2;
    }

    private static int med3(float[] fArray, int n, int n2, int n3) {
        float f = fArray[n];
        float f2 = fArray[n2];
        float f3 = fArray[n3];
        return Arrays.lessThan(f, f2) ? (Arrays.lessThan(f2, f3) ? n2 : (Arrays.lessThan(f, f3) ? n3 : n)) : (Arrays.lessThan(f3, f2) ? n2 : (Arrays.lessThan(f3, f) ? n3 : n));
    }

    private static int med3(int[] nArray, int n, int n2, int n3) {
        int n4 = nArray[n];
        int n5 = nArray[n2];
        int n6 = nArray[n3];
        return n4 < n5 ? (n5 < n6 ? n2 : (n4 < n6 ? n3 : n)) : (n5 > n6 ? n2 : (n4 > n6 ? n3 : n));
    }

    private static int med3(long[] lArray, int n, int n2, int n3) {
        long l = lArray[n];
        long l2 = lArray[n2];
        long l3 = lArray[n3];
        return l < l2 ? (l2 < l3 ? n2 : (l < l3 ? n3 : n)) : (l2 > l3 ? n2 : (l > l3 ? n3 : n));
    }

    private static int med3(short[] sArray, int n, int n2, int n3) {
        short s = sArray[n];
        short s2 = sArray[n2];
        short s3 = sArray[n3];
        return s < s2 ? (s2 < s3 ? n2 : (s < s3 ? n3 : n)) : (s2 > s3 ? n2 : (s > s3 ? n3 : n));
    }

    public static void sort(byte[] byArray) {
        Arrays.sort(0, byArray.length, byArray);
    }

    public static void sort(byte[] byArray, int n, int n2) {
        if (n >= 0 && n2 <= byArray.length) {
            if (n > n2) {
                throw new IllegalArgumentException();
            }
        } else {
            throw new ArrayIndexOutOfBoundsException();
        }
        Arrays.sort(n, n2, byArray);
    }

    private static void sort(int n, int n2, byte[] byArray) {
        byte by;
        int n3;
        int n4;
        int n5;
        int n6 = n2 - n;
        if (n6 < 7) {
            int n7 = n + 1;
            while (n7 < n2) {
                int n8 = n7;
                while (n8 > n && byArray[n8 - 1] > byArray[n8]) {
                    byte by2 = byArray[n8];
                    byArray[n8] = byArray[n8 - 1];
                    byArray[n8 - 1] = by2;
                    --n8;
                }
                ++n7;
            }
            return;
        }
        int n9 = (n + n2) / 2;
        if (n6 > 7) {
            n5 = n;
            n4 = n2 - 1;
            if (n6 > 40) {
                n5 = Arrays.med3(byArray, n5, n5 + (n6 /= 8), n5 + 2 * n6);
                n9 = Arrays.med3(byArray, n9 - n6, n9, n9 + n6);
                n4 = Arrays.med3(byArray, n4 - 2 * n6, n4 - n6, n4);
            }
            n9 = Arrays.med3(byArray, n5, n9, n4);
        }
        n5 = byArray[n9];
        int n10 = n;
        n4 = n;
        int n11 = n3 = n2 - 1;
        while (true) {
            if (n10 <= n11 && byArray[n10] <= n5) {
                if (byArray[n10] == n5) {
                    by = byArray[n4];
                    byArray[n4++] = byArray[n10];
                    byArray[n10] = by;
                }
                ++n10;
                continue;
            }
            while (n11 >= n10 && byArray[n11] >= n5) {
                if (byArray[n11] == n5) {
                    by = byArray[n11];
                    byArray[n11] = byArray[n3];
                    byArray[n3--] = by;
                }
                --n11;
            }
            if (n10 > n11) break;
            by = byArray[n10];
            byArray[n10++] = byArray[n11];
            byArray[n11--] = by;
        }
        n6 = n4 - n < n10 - n4 ? n4 - n : n10 - n4;
        int n12 = n;
        int n13 = n10 - n6;
        while (n6-- > 0) {
            by = byArray[n12];
            byArray[n12++] = byArray[n13];
            byArray[n13++] = by;
        }
        n6 = n3 - n11 < n2 - 1 - n3 ? n3 - n11 : n2 - 1 - n3;
        n12 = n10;
        n13 = n2 - n6;
        while (n6-- > 0) {
            by = byArray[n12];
            byArray[n12++] = byArray[n13];
            byArray[n13++] = by;
        }
        n6 = n10 - n4;
        if (n6 > 0) {
            Arrays.sort(n, n + n6, byArray);
        }
        if ((n6 = n3 - n11) > 0) {
            Arrays.sort(n2 - n6, n2, byArray);
        }
    }

    public static void sort(char[] cArray) {
        Arrays.sort(0, cArray.length, cArray);
    }

    public static void sort(char[] cArray, int n, int n2) {
        if (n >= 0 && n2 <= cArray.length) {
            if (n > n2) {
                throw new IllegalArgumentException();
            }
        } else {
            throw new ArrayIndexOutOfBoundsException();
        }
        Arrays.sort(n, n2, cArray);
    }

    private static void sort(int n, int n2, char[] cArray) {
        char c;
        int n3;
        int n4;
        int n5;
        int n6 = n2 - n;
        if (n6 < 7) {
            int n7 = n + 1;
            while (n7 < n2) {
                int n8 = n7;
                while (n8 > n && cArray[n8 - 1] > cArray[n8]) {
                    char c2 = cArray[n8];
                    cArray[n8] = cArray[n8 - 1];
                    cArray[n8 - 1] = c2;
                    --n8;
                }
                ++n7;
            }
            return;
        }
        int n9 = (n + n2) / 2;
        if (n6 > 7) {
            n5 = n;
            n4 = n2 - 1;
            if (n6 > 40) {
                n5 = Arrays.med3(cArray, n5, n5 + (n6 /= 8), n5 + 2 * n6);
                n9 = Arrays.med3(cArray, n9 - n6, n9, n9 + n6);
                n4 = Arrays.med3(cArray, n4 - 2 * n6, n4 - n6, n4);
            }
            n9 = Arrays.med3(cArray, n5, n9, n4);
        }
        n5 = cArray[n9];
        int n10 = n;
        n4 = n;
        int n11 = n3 = n2 - 1;
        while (true) {
            if (n10 <= n11 && cArray[n10] <= n5) {
                if (cArray[n10] == n5) {
                    c = cArray[n4];
                    cArray[n4++] = cArray[n10];
                    cArray[n10] = c;
                }
                ++n10;
                continue;
            }
            while (n11 >= n10 && cArray[n11] >= n5) {
                if (cArray[n11] == n5) {
                    c = cArray[n11];
                    cArray[n11] = cArray[n3];
                    cArray[n3--] = c;
                }
                --n11;
            }
            if (n10 > n11) break;
            c = cArray[n10];
            cArray[n10++] = cArray[n11];
            cArray[n11--] = c;
        }
        n6 = n4 - n < n10 - n4 ? n4 - n : n10 - n4;
        int n12 = n;
        int n13 = n10 - n6;
        while (n6-- > 0) {
            c = cArray[n12];
            cArray[n12++] = cArray[n13];
            cArray[n13++] = c;
        }
        n6 = n3 - n11 < n2 - 1 - n3 ? n3 - n11 : n2 - 1 - n3;
        n12 = n10;
        n13 = n2 - n6;
        while (n6-- > 0) {
            c = cArray[n12];
            cArray[n12++] = cArray[n13];
            cArray[n13++] = c;
        }
        n6 = n10 - n4;
        if (n6 > 0) {
            Arrays.sort(n, n + n6, cArray);
        }
        if ((n6 = n3 - n11) > 0) {
            Arrays.sort(n2 - n6, n2, cArray);
        }
    }

    public static void sort(double[] dArray) {
        Arrays.sort(0, dArray.length, dArray);
    }

    public static void sort(double[] dArray, int n, int n2) {
        if (n >= 0 && n2 <= dArray.length) {
            if (n > n2) {
                throw new IllegalArgumentException();
            }
        } else {
            throw new ArrayIndexOutOfBoundsException();
        }
        Arrays.sort(n, n2, dArray);
    }

    private static void sort(int n, int n2, double[] dArray) {
        double d;
        int n3;
        int n4 = n2 - n;
        if (n4 < 7) {
            int n5 = n + 1;
            while (n5 < n2) {
                int n6 = n5;
                while (n6 > n && Arrays.lessThan(dArray[n6], dArray[n6 - 1])) {
                    double d2 = dArray[n6];
                    dArray[n6] = dArray[n6 - 1];
                    dArray[n6 - 1] = d2;
                    --n6;
                }
                ++n5;
            }
            return;
        }
        int n7 = (n + n2) / 2;
        if (n4 > 7) {
            int n8 = n;
            int n9 = n2 - 1;
            if (n4 > 40) {
                n8 = Arrays.med3(dArray, n8, n8 + (n4 /= 8), n8 + 2 * n4);
                n7 = Arrays.med3(dArray, n7 - n4, n7, n7 + n4);
                n9 = Arrays.med3(dArray, n9 - 2 * n4, n9 - n4, n9);
            }
            n7 = Arrays.med3(dArray, n8, n7, n9);
        }
        double d3 = dArray[n7];
        int n10 = n;
        int n11 = n;
        int n12 = n3 = n2 - 1;
        while (true) {
            if (n10 <= n12 && !Arrays.lessThan(d3, dArray[n10])) {
                if (dArray[n10] == d3) {
                    d = dArray[n11];
                    dArray[n11++] = dArray[n10];
                    dArray[n10] = d;
                }
                ++n10;
                continue;
            }
            while (n12 >= n10 && !Arrays.lessThan(dArray[n12], d3)) {
                if (dArray[n12] == d3) {
                    d = dArray[n12];
                    dArray[n12] = dArray[n3];
                    dArray[n3--] = d;
                }
                --n12;
            }
            if (n10 > n12) break;
            d = dArray[n10];
            dArray[n10++] = dArray[n12];
            dArray[n12--] = d;
        }
        n4 = n11 - n < n10 - n11 ? n11 - n : n10 - n11;
        int n13 = n;
        int n14 = n10 - n4;
        while (n4-- > 0) {
            d = dArray[n13];
            dArray[n13++] = dArray[n14];
            dArray[n14++] = d;
        }
        n4 = n3 - n12 < n2 - 1 - n3 ? n3 - n12 : n2 - 1 - n3;
        n13 = n10;
        n14 = n2 - n4;
        while (n4-- > 0) {
            d = dArray[n13];
            dArray[n13++] = dArray[n14];
            dArray[n14++] = d;
        }
        n4 = n10 - n11;
        if (n4 > 0) {
            Arrays.sort(n, n + n4, dArray);
        }
        if ((n4 = n3 - n12) > 0) {
            Arrays.sort(n2 - n4, n2, dArray);
        }
    }

    public static void sort(float[] fArray) {
        Arrays.sort(0, fArray.length, fArray);
    }

    public static void sort(float[] fArray, int n, int n2) {
        if (n >= 0 && n2 <= fArray.length) {
            if (n > n2) {
                throw new IllegalArgumentException();
            }
        } else {
            throw new ArrayIndexOutOfBoundsException();
        }
        Arrays.sort(n, n2, fArray);
    }

    private static void sort(int n, int n2, float[] fArray) {
        float f;
        int n3;
        int n4;
        int n5 = n2 - n;
        if (n5 < 7) {
            int n6 = n + 1;
            while (n6 < n2) {
                int n7 = n6;
                while (n7 > n && Arrays.lessThan(fArray[n7], fArray[n7 - 1])) {
                    float f2 = fArray[n7];
                    fArray[n7] = fArray[n7 - 1];
                    fArray[n7 - 1] = f2;
                    --n7;
                }
                ++n6;
            }
            return;
        }
        int n8 = (n + n2) / 2;
        if (n5 > 7) {
            int n9 = n;
            n4 = n2 - 1;
            if (n5 > 40) {
                n9 = Arrays.med3(fArray, n9, n9 + (n5 /= 8), n9 + 2 * n5);
                n8 = Arrays.med3(fArray, n8 - n5, n8, n8 + n5);
                n4 = Arrays.med3(fArray, n4 - 2 * n5, n4 - n5, n4);
            }
            n8 = Arrays.med3(fArray, n9, n8, n4);
        }
        float f3 = fArray[n8];
        int n10 = n;
        n4 = n;
        int n11 = n3 = n2 - 1;
        while (true) {
            if (n10 <= n11 && !Arrays.lessThan(f3, fArray[n10])) {
                if (fArray[n10] == f3) {
                    f = fArray[n4];
                    fArray[n4++] = fArray[n10];
                    fArray[n10] = f;
                }
                ++n10;
                continue;
            }
            while (n11 >= n10 && !Arrays.lessThan(fArray[n11], f3)) {
                if (fArray[n11] == f3) {
                    f = fArray[n11];
                    fArray[n11] = fArray[n3];
                    fArray[n3--] = f;
                }
                --n11;
            }
            if (n10 > n11) break;
            f = fArray[n10];
            fArray[n10++] = fArray[n11];
            fArray[n11--] = f;
        }
        n5 = n4 - n < n10 - n4 ? n4 - n : n10 - n4;
        int n12 = n;
        int n13 = n10 - n5;
        while (n5-- > 0) {
            f = fArray[n12];
            fArray[n12++] = fArray[n13];
            fArray[n13++] = f;
        }
        n5 = n3 - n11 < n2 - 1 - n3 ? n3 - n11 : n2 - 1 - n3;
        n12 = n10;
        n13 = n2 - n5;
        while (n5-- > 0) {
            f = fArray[n12];
            fArray[n12++] = fArray[n13];
            fArray[n13++] = f;
        }
        n5 = n10 - n4;
        if (n5 > 0) {
            Arrays.sort(n, n + n5, fArray);
        }
        if ((n5 = n3 - n11) > 0) {
            Arrays.sort(n2 - n5, n2, fArray);
        }
    }

    public static void sort(int[] nArray) {
        Arrays.sort(0, nArray.length, nArray);
    }

    public static void sort(int[] nArray, int n, int n2) {
        if (n >= 0 && n2 <= nArray.length) {
            if (n > n2) {
                throw new IllegalArgumentException();
            }
        } else {
            throw new ArrayIndexOutOfBoundsException();
        }
        Arrays.sort(n, n2, nArray);
    }

    private static void sort(int n, int n2, int[] nArray) {
        int n3;
        int n4;
        int n5;
        int n6;
        int n7 = n2 - n;
        if (n7 < 7) {
            int n8 = n + 1;
            while (n8 < n2) {
                int n9 = n8;
                while (n9 > n && nArray[n9 - 1] > nArray[n9]) {
                    int n10 = nArray[n9];
                    nArray[n9] = nArray[n9 - 1];
                    nArray[n9 - 1] = n10;
                    --n9;
                }
                ++n8;
            }
            return;
        }
        int n11 = (n + n2) / 2;
        if (n7 > 7) {
            n6 = n;
            n5 = n2 - 1;
            if (n7 > 40) {
                n6 = Arrays.med3(nArray, n6, n6 + (n7 /= 8), n6 + 2 * n7);
                n11 = Arrays.med3(nArray, n11 - n7, n11, n11 + n7);
                n5 = Arrays.med3(nArray, n5 - 2 * n7, n5 - n7, n5);
            }
            n11 = Arrays.med3(nArray, n6, n11, n5);
        }
        n6 = nArray[n11];
        int n12 = n;
        n5 = n;
        int n13 = n4 = n2 - 1;
        while (true) {
            if (n12 <= n13 && nArray[n12] <= n6) {
                if (nArray[n12] == n6) {
                    n3 = nArray[n5];
                    nArray[n5++] = nArray[n12];
                    nArray[n12] = n3;
                }
                ++n12;
                continue;
            }
            while (n13 >= n12 && nArray[n13] >= n6) {
                if (nArray[n13] == n6) {
                    n3 = nArray[n13];
                    nArray[n13] = nArray[n4];
                    nArray[n4--] = n3;
                }
                --n13;
            }
            if (n12 > n13) break;
            n3 = nArray[n12];
            nArray[n12++] = nArray[n13];
            nArray[n13--] = n3;
        }
        n7 = n5 - n < n12 - n5 ? n5 - n : n12 - n5;
        int n14 = n;
        int n15 = n12 - n7;
        while (n7-- > 0) {
            n3 = nArray[n14];
            nArray[n14++] = nArray[n15];
            nArray[n15++] = n3;
        }
        n7 = n4 - n13 < n2 - 1 - n4 ? n4 - n13 : n2 - 1 - n4;
        n14 = n12;
        n15 = n2 - n7;
        while (n7-- > 0) {
            n3 = nArray[n14];
            nArray[n14++] = nArray[n15];
            nArray[n15++] = n3;
        }
        n7 = n12 - n5;
        if (n7 > 0) {
            Arrays.sort(n, n + n7, nArray);
        }
        if ((n7 = n4 - n13) > 0) {
            Arrays.sort(n2 - n7, n2, nArray);
        }
    }

    public static void sort(long[] lArray) {
        Arrays.sort(0, lArray.length, lArray);
    }

    public static void sort(long[] lArray, int n, int n2) {
        if (n >= 0 && n2 <= lArray.length) {
            if (n > n2) {
                throw new IllegalArgumentException();
            }
        } else {
            throw new ArrayIndexOutOfBoundsException();
        }
        Arrays.sort(n, n2, lArray);
    }

    private static void sort(int n, int n2, long[] lArray) {
        long l;
        int n3;
        int n4 = n2 - n;
        if (n4 < 7) {
            int n5 = n + 1;
            while (n5 < n2) {
                int n6 = n5;
                while (n6 > n && lArray[n6 - 1] > lArray[n6]) {
                    long l2 = lArray[n6];
                    lArray[n6] = lArray[n6 - 1];
                    lArray[n6 - 1] = l2;
                    --n6;
                }
                ++n5;
            }
            return;
        }
        int n7 = (n + n2) / 2;
        if (n4 > 7) {
            int n8 = n;
            int n9 = n2 - 1;
            if (n4 > 40) {
                n8 = Arrays.med3(lArray, n8, n8 + (n4 /= 8), n8 + 2 * n4);
                n7 = Arrays.med3(lArray, n7 - n4, n7, n7 + n4);
                n9 = Arrays.med3(lArray, n9 - 2 * n4, n9 - n4, n9);
            }
            n7 = Arrays.med3(lArray, n8, n7, n9);
        }
        long l3 = lArray[n7];
        int n10 = n;
        int n11 = n;
        int n12 = n3 = n2 - 1;
        while (true) {
            if (n10 <= n12 && lArray[n10] <= l3) {
                if (lArray[n10] == l3) {
                    l = lArray[n11];
                    lArray[n11++] = lArray[n10];
                    lArray[n10] = l;
                }
                ++n10;
                continue;
            }
            while (n12 >= n10 && lArray[n12] >= l3) {
                if (lArray[n12] == l3) {
                    l = lArray[n12];
                    lArray[n12] = lArray[n3];
                    lArray[n3--] = l;
                }
                --n12;
            }
            if (n10 > n12) break;
            l = lArray[n10];
            lArray[n10++] = lArray[n12];
            lArray[n12--] = l;
        }
        n4 = n11 - n < n10 - n11 ? n11 - n : n10 - n11;
        int n13 = n;
        int n14 = n10 - n4;
        while (n4-- > 0) {
            l = lArray[n13];
            lArray[n13++] = lArray[n14];
            lArray[n14++] = l;
        }
        n4 = n3 - n12 < n2 - 1 - n3 ? n3 - n12 : n2 - 1 - n3;
        n13 = n10;
        n14 = n2 - n4;
        while (n4-- > 0) {
            l = lArray[n13];
            lArray[n13++] = lArray[n14];
            lArray[n14++] = l;
        }
        n4 = n10 - n11;
        if (n4 > 0) {
            Arrays.sort(n, n + n4, lArray);
        }
        if ((n4 = n3 - n12) > 0) {
            Arrays.sort(n2 - n4, n2, lArray);
        }
    }

    public static void sort(Object[] objectArray) {
        Arrays.sort(0, objectArray.length, objectArray);
    }

    public static void sort(Object[] objectArray, int n, int n2) {
        if (n >= 0 && n2 <= objectArray.length) {
            if (n > n2) {
                throw new IllegalArgumentException();
            }
        } else {
            throw new ArrayIndexOutOfBoundsException();
        }
        Arrays.sort(n, n2, objectArray);
    }

    private static void sort(int n, int n2, Object[] objectArray) {
        int n3 = (n + n2) / 2;
        if (n + 1 < n3) {
            Arrays.sort(n, n3, objectArray);
        }
        if (n3 + 1 < n2) {
            Arrays.sort(n3, n2, objectArray);
        }
        if (n + 1 >= n2) {
            return;
        }
        if (((Comparable)objectArray[n3 - 1]).compareTo(objectArray[n3]) <= 0) {
            return;
        }
        if (n + 2 == n2) {
            Object object = objectArray[n];
            objectArray[n] = objectArray[n3];
            objectArray[n3] = object;
            return;
        }
        int n4 = n;
        int n5 = n3;
        int n6 = 0;
        Object[] objectArray2 = new Object[n2 - n];
        while (n4 < n3 && n5 < n2) {
            Object object = objectArray2[n6++] = ((Comparable)objectArray[n4]).compareTo(objectArray[n5]) <= 0 ? objectArray[n4++] : objectArray[n5++];
        }
        if (n4 < n3) {
            System.arraycopy((Object)objectArray, n4, (Object)objectArray2, n6, n3 - n4);
        }
        System.arraycopy((Object)objectArray2, 0, (Object)objectArray, n, n5 - n);
    }

    public static void sort(Object[] objectArray, int n, int n2, Comparator comparator) {
        if (n >= 0 && n2 <= objectArray.length) {
            if (n > n2) {
                throw new IllegalArgumentException();
            }
        } else {
            throw new ArrayIndexOutOfBoundsException();
        }
        Arrays.sort(n, n2, objectArray, comparator);
    }

    private static void sort(int n, int n2, Object[] objectArray, Comparator comparator) {
        int n3 = (n + n2) / 2;
        if (n + 1 < n3) {
            Arrays.sort(n, n3, objectArray, comparator);
        }
        if (n3 + 1 < n2) {
            Arrays.sort(n3, n2, objectArray, comparator);
        }
        if (n + 1 >= n2) {
            return;
        }
        if (comparator.compare(objectArray[n3 - 1], objectArray[n3]) <= 0) {
            return;
        }
        if (n + 2 == n2) {
            Object object = objectArray[n];
            objectArray[n] = objectArray[n3];
            objectArray[n3] = object;
            return;
        }
        int n4 = n;
        int n5 = n3;
        int n6 = 0;
        Object[] objectArray2 = new Object[n2 - n];
        while (n4 < n3 && n5 < n2) {
            Object object = objectArray2[n6++] = comparator.compare(objectArray[n4], objectArray[n5]) <= 0 ? objectArray[n4++] : objectArray[n5++];
        }
        if (n4 < n3) {
            System.arraycopy((Object)objectArray, n4, (Object)objectArray2, n6, n3 - n4);
        }
        System.arraycopy((Object)objectArray2, 0, (Object)objectArray, n, n5 - n);
    }

    public static void sort(Object[] objectArray, Comparator comparator) {
        Arrays.sort(0, objectArray.length, objectArray, comparator);
    }

    public static void sort(short[] sArray) {
        Arrays.sort(0, sArray.length, sArray);
    }

    public static void sort(short[] sArray, int n, int n2) {
        if (n >= 0 && n2 <= sArray.length) {
            if (n > n2) {
                throw new IllegalArgumentException();
            }
        } else {
            throw new ArrayIndexOutOfBoundsException();
        }
        Arrays.sort(n, n2, sArray);
    }

    private static void sort(int n, int n2, short[] sArray) {
        short s;
        int n3;
        int n4;
        int n5;
        int n6 = n2 - n;
        if (n6 < 7) {
            int n7 = n + 1;
            while (n7 < n2) {
                int n8 = n7;
                while (n8 > n && sArray[n8 - 1] > sArray[n8]) {
                    short s2 = sArray[n8];
                    sArray[n8] = sArray[n8 - 1];
                    sArray[n8 - 1] = s2;
                    --n8;
                }
                ++n7;
            }
            return;
        }
        int n9 = (n + n2) / 2;
        if (n6 > 7) {
            n5 = n;
            n4 = n2 - 1;
            if (n6 > 40) {
                n5 = Arrays.med3(sArray, n5, n5 + (n6 /= 8), n5 + 2 * n6);
                n9 = Arrays.med3(sArray, n9 - n6, n9, n9 + n6);
                n4 = Arrays.med3(sArray, n4 - 2 * n6, n4 - n6, n4);
            }
            n9 = Arrays.med3(sArray, n5, n9, n4);
        }
        n5 = sArray[n9];
        int n10 = n;
        n4 = n;
        int n11 = n3 = n2 - 1;
        while (true) {
            if (n10 <= n11 && sArray[n10] <= n5) {
                if (sArray[n10] == n5) {
                    s = sArray[n4];
                    sArray[n4++] = sArray[n10];
                    sArray[n10] = s;
                }
                ++n10;
                continue;
            }
            while (n11 >= n10 && sArray[n11] >= n5) {
                if (sArray[n11] == n5) {
                    s = sArray[n11];
                    sArray[n11] = sArray[n3];
                    sArray[n3--] = s;
                }
                --n11;
            }
            if (n10 > n11) break;
            s = sArray[n10];
            sArray[n10++] = sArray[n11];
            sArray[n11--] = s;
        }
        n6 = n4 - n < n10 - n4 ? n4 - n : n10 - n4;
        int n12 = n;
        int n13 = n10 - n6;
        while (n6-- > 0) {
            s = sArray[n12];
            sArray[n12++] = sArray[n13];
            sArray[n13++] = s;
        }
        n6 = n3 - n11 < n2 - 1 - n3 ? n3 - n11 : n2 - 1 - n3;
        n12 = n10;
        n13 = n2 - n6;
        while (n6-- > 0) {
            s = sArray[n12];
            sArray[n12++] = sArray[n13];
            sArray[n13++] = s;
        }
        n6 = n10 - n4;
        if (n6 > 0) {
            Arrays.sort(n, n + n6, sArray);
        }
        if ((n6 = n3 - n11) > 0) {
            Arrays.sort(n2 - n6, n2, sArray);
        }
    }

    private static class ArrayList
    extends AbstractList
    implements List,
    Serializable {
        private static final long serialVersionUID = -2764017481108945198L;
        private final Object[] a;

        ArrayList(Object[] objectArray) {
            if (objectArray == null) {
                throw new NullPointerException();
            }
            this.a = objectArray;
        }

        public boolean contains(Object object) {
            if (object != null) {
                int n = 0;
                while (n < this.a.length) {
                    if (object.equals(this.a[n])) {
                        return true;
                    }
                    ++n;
                }
            } else {
                int n = 0;
                while (n < this.a.length) {
                    if (this.a[n] == null) {
                        return true;
                    }
                    ++n;
                }
            }
            return false;
        }

        public Object get(int n) {
            try {
                return this.a[n];
            }
            catch (ArrayIndexOutOfBoundsException arrayIndexOutOfBoundsException) {
                throw new IndexOutOfBoundsException();
            }
        }

        public int indexOf(Object object) {
            if (object != null) {
                int n = 0;
                while (n < this.a.length) {
                    if (object.equals(this.a[n])) {
                        return n;
                    }
                    ++n;
                }
            } else {
                int n = 0;
                while (n < this.a.length) {
                    if (this.a[n] == null) {
                        return n;
                    }
                    ++n;
                }
            }
            return -1;
        }

        public int lastIndexOf(Object object) {
            if (object != null) {
                int n = this.a.length - 1;
                while (n >= 0) {
                    if (object.equals(this.a[n])) {
                        return n;
                    }
                    --n;
                }
            } else {
                int n = this.a.length - 1;
                while (n >= 0) {
                    if (this.a[n] == null) {
                        return n;
                    }
                    --n;
                }
            }
            return -1;
        }

        public Object set(int n, Object object) {
            try {
                Object object2 = this.a[n];
                this.a[n] = object;
                return object2;
            }
            catch (ArrayIndexOutOfBoundsException arrayIndexOutOfBoundsException) {
                throw new IndexOutOfBoundsException();
            }
            catch (ArrayStoreException arrayStoreException) {
                throw new ClassCastException();
            }
        }

        public int size() {
            return this.a.length;
        }

        public Object[] toArray() {
            return (Object[])this.a.clone();
        }

        public Object[] toArray(Object[] objectArray) {
            int n = this.size();
            if (n > objectArray.length) {
                objectArray = (Object[])Array.newInstance(objectArray.getClass().getComponentType(), n);
            }
            System.arraycopy((Object)this.a, 0, (Object)objectArray, 0, n);
            if (n < objectArray.length) {
                objectArray[n] = null;
            }
            return objectArray;
        }
    }
}

