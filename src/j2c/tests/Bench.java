import java.util.Hashtable;
import java.util.Vector;

public class Bench {
    interface Shape {
        int area();
    }

    static class Rect implements Shape {
        int w, h;

        Rect(int w, int h) {
            this.w = w;
            this.h = h;
        }

        public int area() {
            return w * h;
        }
    }

    static class Square extends Rect {
        Square(int s) {
            super(s, s);
        }

        public int area() {
            return w * w + 1;
        }
    }

    static class Tri implements Shape {
        int b, h;

        Tri(int b, int h) {
            this.b = b;
            this.h = h;
        }

        public int area() {
            return (b * h) >> 1;
        }
    }

    static int sieve(int n) {
        boolean[] c = new boolean[n + 1];
        int count = 0;
        for (int i = 2; i <= n; i++) {
            if (!c[i]) {
                count++;
                for (int j = i + i; j <= n; j += i) c[j] = true;
            }
        }
        return count;
    }

    static void sort(int[] a, int lo, int hi) {
        while (lo < hi) {
            int p = a[(lo + hi) >>> 1], i = lo, j = hi;
            while (i <= j) {
                while (a[i] < p) i++;
                while (a[j] > p) j--;
                if (i <= j) {
                    int t = a[i];
                    a[i] = a[j];
                    a[j] = t;
                    i++;
                    j--;
                }
            }
            if (j - lo < hi - i) {
                sort(a, lo, j);
                lo = i;
            } else {
                sort(a, i, hi);
                hi = j;
            }
        }
    }

    static int sortBench(int n, int seed) {
        int[] a = new int[n];
        for (int i = 0; i < n; i++) {
            seed = seed * 1103515245 + 12345;
            a[i] = seed >> 8;
        }
        sort(a, 0, n - 1);
        int h = 0;
        for (int i = 0; i < n; i += 7) h = h * 31 + a[i];
        return h;
    }

    static int calls(Shape[] s, int rounds) {
        int sum = 0;
        for (int r = 0; r < rounds; r++)
            for (int i = 0; i < s.length; i++) sum += s[i].area();
        return sum;
    }

    static int strings(int n) {
        Hashtable t = new Hashtable();
        Vector keys = new Vector();
        for (int i = 0; i < n; i++) {
            StringBuffer b = new StringBuffer();
            b.append("key").append(i * 7919 % 1000).append('/').append(i);
            String k = b.toString();
            keys.addElement(k);
            t.put(k, new Integer(i));
        }
        int h = 0;
        for (int i = 0; i < keys.size(); i++) {
            String k = (String) keys.elementAt(i);
            h = h * 31 + ((Integer) t.get(k)).intValue() + k.hashCode() + k.indexOf('/');
        }
        return h + t.size();
    }

    static long longs(int n) {
        long x = 0x123456789abcdefL, s = 0;
        for (int i = 0; i < n; i++) {
            x ^= x << 13;
            x ^= x >>> 7;
            x ^= x << 17;
            s += x % 1000003 + (x / 977);
        }
        return s;
    }

    static double doubles(int n) {
        double s = 0, x = 0.5;
        for (int i = 1; i <= n; i++) {
            x = x * 3.7 * (1 - x);
            s += x / i + Math.sqrt(i);
        }
        return s;
    }

    public static void main(String[] args) {
        Shape[] shapes = new Shape[64];
        for (int i = 0; i < shapes.length; i++)
            shapes[i] = i % 3 == 0 ? (Shape) new Rect(i, i + 1) : i % 3 == 1 ? (Shape) new Square(i) : new Tri(i, 3);
        int rounds = args.length > 0 ? Integer.parseInt(args[0]) : 5;
        long total = 0;
        for (int r = 0; r < rounds; r++) {
            long t0 = System.currentTimeMillis();
            int a = sieve(200000);
            long t1 = System.currentTimeMillis();
            int b = sortBench(50000, r);
            long t2 = System.currentTimeMillis();
            int c = calls(shapes, 20000);
            long t3 = System.currentTimeMillis();
            int d = strings(5000);
            long t4 = System.currentTimeMillis();
            long e = longs(200000);
            long t5 = System.currentTimeMillis();
            double f = doubles(200000);
            long t6 = System.currentTimeMillis();
            System.out.println("round " + r + ": " + a + " " + b + " " + c + " " + d + " " + e + " " + (long) (f * 1000));
            System.err.println("round " + r + " ms: sieve " + (t1 - t0) + " sort " + (t2 - t1) + " calls " + (t3 - t2)
                    + " strings " + (t4 - t3) + " longs " + (t5 - t4) + " doubles " + (t6 - t5) + " total " + (t6 - t0));
            total += t6 - t0;
        }
        System.err.println("all rounds ms: " + total);
    }
}
