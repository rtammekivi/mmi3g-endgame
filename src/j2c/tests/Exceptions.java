public class Exceptions {
    static class MyEx extends Exception {
        int code;
        MyEx(String m, int code) { super(m); this.code = code; }
    }
    static class Boom {
        static int v;
        static { if (true) throw new RuntimeException("boom"); }
    }
    static int depth;

    static int f(int n) throws MyEx {
        if (n == 3) throw new MyEx("three", n);
        return n * 2;
    }

    static int fin(int n) {
        try {
            if (n == 0) return 10;
            if (n == 1) throw new IllegalStateException("x");
            return 20;
        } catch (IllegalStateException e) {
            return 30;
        } finally {
            System.out.println("finally " + n);
            if (n == 2) return 40;
        }
    }

    static String nested(int n) {
        StringBuffer sb = new StringBuffer();
        try {
            try {
                sb.append('a');
                if (n > 0) throw new MyEx("m", n);
                sb.append('b');
            } finally {
                sb.append('c');
            }
        } catch (MyEx e) {
            sb.append('d').append(e.code);
            try {
                Object o = null;
                o.hashCode();
            } catch (NullPointerException npe) {
                sb.append('e');
            } finally {
                sb.append('f');
            }
        } finally {
            sb.append('g');
        }
        return sb.toString();
    }

    static synchronized void sync(int n) {
        if (n > 1) throw new IllegalArgumentException("sync");
    }

    static void recurse() {
        depth++;
        if (depth < 1000) recurse();
    }

    public static void main(String[] args) {
        for (int i = 0; i < 5; i++) {
            try {
                System.out.println(f(i));
            } catch (MyEx e) {
                System.out.println("caught " + e.getMessage() + " " + e.code);
            }
        }
        for (int i = 0; i < 3; i++) System.out.println(fin(i));
        System.out.println(nested(0) + " " + nested(5));
        int[] a = new int[3];
        for (int i = -1; i <= 3; i++) {
            try {
                a[i] = i;
                System.out.println("ok " + i);
            } catch (ArrayIndexOutOfBoundsException e) {
                System.out.println("aioobe " + i);
            }
        }
        try {
            String s = null;
            System.out.println(s.length());
        } catch (NullPointerException e) {
            System.out.println("npe");
        }
        try {
            System.out.println(Boom.v);
        } catch (ExceptionInInitializerError e) {
            System.out.println("eiie " + e.getException().getMessage());
        }
        try {
            System.out.println(Boom.v);
        } catch (NoClassDefFoundError e) {
            System.out.println("ncdfe");
        } catch (Throwable e) {
            System.out.println("other " + e.getClass().getName());
        }
        for (int i = 0; i < 3; i++) {
            try {
                sync(i);
                System.out.println("sync ok " + i);
            } catch (IllegalArgumentException e) {
                System.out.println("sync threw " + i);
            }
        }
        Object lock = new Object();
        int n = 0;
        for (int i = 0; i < 10; i++) {
            synchronized (lock) {
                n += i;
                if (i == 7) continue;
            }
        }
        System.out.println("n " + n);
        recurse();
        System.out.println("depth " + depth);
        try {
            throw new Error("err");
        } catch (RuntimeException e) {
            System.out.println("wrong");
        } catch (Throwable t) {
            System.out.println("throwable " + t.getMessage());
        }
        try {
            Object o = "s";
            Integer i = (Integer) o;
            System.out.println(i);
        } catch (ClassCastException e) {
            System.out.println("cce");
        }
        throw new IllegalStateException("uncaught");
    }
}
