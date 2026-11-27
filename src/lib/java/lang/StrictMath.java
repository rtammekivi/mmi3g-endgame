/*
 * Decompiled with CFR 0.152.
 */
package java.lang;

import java.security.AccessController;
import java.security.PrivilegedAction;
import java.util.Random;

public final class StrictMath {
    public static final double E = Math.E;
    public static final double PI = Math.PI;
    private static Random random;

    static {
        AccessController.doPrivileged(new PrivilegedAction(){

            public Object run() {
                System.loadLibrary("j9fdm" + System.getProperty("com.ibm.oti.vm.library.version", "23"));
                return null;
            }
        });
    }

    private StrictMath() {
    }

    public static double abs(double d) {
        long l = Double.doubleToLongBits(d);
        return Double.longBitsToDouble(l &= Long.MAX_VALUE);
    }

    public static float abs(float f) {
        int n = Float.floatToIntBits(f);
        return Float.intBitsToFloat(n &= Integer.MAX_VALUE);
    }

    public static int abs(int n) {
        return n >= 0 ? n : -n;
    }

    public static long abs(long l) {
        return l >= 0L ? l : -l;
    }

    public static native double acos(double var0);

    public static native double asin(double var0);

    public static native double atan(double var0);

    public static native double atan2(double var0, double var2);

    public static native double ceil(double var0);

    public static native double cos(double var0);

    public static native double exp(double var0);

    public static native double floor(double var0);

    public static native double IEEEremainder(double var0, double var2);

    public static native double log(double var0);

    public static double max(double d, double d2) {
        if (d > d2) {
            return d;
        }
        if (d < d2) {
            return d2;
        }
        if (d != d2) {
            return Double.NaN;
        }
        if (d == 0.0 && (Double.doubleToLongBits(d) & Double.doubleToLongBits(d2) & Long.MIN_VALUE) == 0L) {
            return 0.0;
        }
        return d;
    }

    public static float max(float f, float f2) {
        if (f > f2) {
            return f;
        }
        if (f < f2) {
            return f2;
        }
        if (f != f2) {
            return Float.NaN;
        }
        if (f == 0.0f && (Float.floatToIntBits(f) & Float.floatToIntBits(f2) & Integer.MIN_VALUE) == 0) {
            return 0.0f;
        }
        return f;
    }

    public static int max(int n, int n2) {
        return n > n2 ? n : n2;
    }

    public static long max(long l, long l2) {
        return l > l2 ? l : l2;
    }

    public static double min(double d, double d2) {
        if (d > d2) {
            return d2;
        }
        if (d < d2) {
            return d;
        }
        if (d != d2) {
            return Double.NaN;
        }
        if (d == 0.0 && ((Double.doubleToLongBits(d) | Double.doubleToLongBits(d2)) & Long.MIN_VALUE) != 0L) {
            return -0.0;
        }
        return d;
    }

    public static float min(float f, float f2) {
        if (f > f2) {
            return f2;
        }
        if (f < f2) {
            return f;
        }
        if (f != f2) {
            return Float.NaN;
        }
        if (f == 0.0f && ((Float.floatToIntBits(f) | Float.floatToIntBits(f2)) & Integer.MIN_VALUE) != 0) {
            return -0.0f;
        }
        return f;
    }

    public static int min(int n, int n2) {
        return n < n2 ? n : n2;
    }

    public static long min(long l, long l2) {
        return l < l2 ? l : l2;
    }

    public static native double pow(double var0, double var2);

    public static double random() {
        if (random == null) {
            random = new Random();
        }
        return random.nextDouble();
    }

    public static native double rint(double var0);

    public static long round(double d) {
        if (d != d) {
            return 0L;
        }
        return (long)Math.floor(d + 0.5);
    }

    public static int round(float f) {
        if (f != f) {
            return 0;
        }
        return (int)Math.floor(f + 0.5f);
    }

    public static native double sin(double var0);

    public static native double sqrt(double var0);

    public static native double tan(double var0);

   	public static double toDegrees(double angrad) {
   		return angrad * 180d / PI;
   	}

   	public static double toRadians(double angdeg) {
   		return angdeg / 180d * PI;
   	}
}

