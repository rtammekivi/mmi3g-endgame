public class Arith {
    static int[] ints = {0, 1, -1, 7, -7, 2147483647, -2147483648, 1000000, -123456789};
    static long[] longs = {0L, 1L, -1L, 7L, -7L, 9223372036854775807L, -9223372036854775808L, 4294967296L,
                           -98765432109L};
    static float[] floats = {0f, -0f, 1.5f, -1.5f, 1e10f, -1e10f, 3.4e38f, Float.NaN, Float.POSITIVE_INFINITY,
                             Float.NEGATIVE_INFINITY, 2.5e-40f};
    static double[] doubles = {0d, -0d, 1.5, -2.5, 1e19, -1e19, 1e300, Double.NaN, Double.POSITIVE_INFINITY,
                               Double.NEGATIVE_INFINITY, 2147483647.9, -2147483648.9};

    public static void main(String[] args) {
        for (int i = 0; i < ints.length; i++) {
            for (int j = 0; j < ints.length; j++) {
                int a = ints[i], b = ints[j];
                System.out.println(a + " " + b + ": " + (a + b) + " " + (a - b) + " " + (a * b) + " "
                    + (b != 0 ? (a / b) + " " + (a % b) : "-") + " " + (a << b) + " " + (a >> b) + " " + (a >>> b)
                    + " " + (a & b) + " " + (a | b) + " " + (a ^ b) + " " + (a < b) + " " + (a == b));
            }
        }
        for (int i = 0; i < longs.length; i++) {
            for (int j = 0; j < longs.length; j++) {
                long a = longs[i], b = longs[j];
                System.out.println(a + " " + b + ": " + (a + b) + " " + (a - b) + " " + (a * b) + " "
                    + (b != 0 ? (a / b) + " " + (a % b) : "-") + " " + (a << (int) b) + " " + (a >> (int) b) + " "
                    + (a >>> (int) b) + " " + (a & b) + " " + (a | b) + " " + (a ^ b) + " " + (a < b) + " "
                    + (a == b));
            }
        }
        for (int i = 0; i < floats.length; i++) {
            float f = floats[i];
            System.out.println("f " + Float.floatToIntBits(f) + " " + (int) f + " " + (long) f + " "
                + Double.doubleToLongBits((double) f) + " " + (f < 1) + " " + (f > 1) + " " + (f == f));
            for (int j = 0; j < floats.length; j++) {
                float g = floats[j];
                System.out.println(" " + Float.floatToIntBits(f + g) + " " + Float.floatToIntBits(f * g) + " "
                    + Float.floatToIntBits(f / g) + " " + Float.floatToIntBits(f % g) + " " + (f < g) + " "
                    + (f >= g));
            }
        }
        for (int i = 0; i < doubles.length; i++) {
            double d = doubles[i];
            System.out.println("d " + Double.doubleToLongBits(d) + " " + (int) d + " " + (long) d + " "
                + Float.floatToIntBits((float) d) + " " + (int) (char) d + " " + (short) d + " " + (byte) d);
            for (int j = 0; j < doubles.length; j++) {
                double e = doubles[j];
                System.out.println(" " + Double.doubleToLongBits(d - e) + " " + Double.doubleToLongBits(d * e) + " "
                    + Double.doubleToLongBits(d / e) + " " + Double.doubleToLongBits(d % e) + " " + (d <= e));
            }
        }
        int x = 0;
        for (int i = 0; i < 100000; i++) {
            x = x * 31 + i;
            x ^= x >>> 7;
        }
        System.out.println("hash " + x);
        byte b = (byte) 200;
        short s = (short) 70000;
        char c = (char) -1;
        System.out.println(b + " " + s + " " + (int) c + " " + (b + s + c));
        int k = 5;
        k += 3.7;
        System.out.println(k);
        long big = Long.MIN_VALUE;
        System.out.println(big / -1 + " " + big % -1 + " " + Integer.MIN_VALUE / -1 + " " + Integer.MIN_VALUE % -1);
        try {
            System.out.println(1 / (x - x));
        } catch (ArithmeticException e) {
            System.out.println("div0 " + e.getClass().getName());
        }
        try {
            System.out.println(1L % (long) (x - x));
        } catch (ArithmeticException e) {
            System.out.println("rem0 " + e.getClass().getName());
        }
    }
}
