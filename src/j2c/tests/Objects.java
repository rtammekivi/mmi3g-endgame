public class Objects {
    interface Shape { int area(); String name(); }
    interface Named { String name(); }
    static abstract class Base implements Shape, Named {
        int id;
        static int count;
        Base() { id = ++count; init(); }
        void init() { System.out.println("Base.init " + id); }
        public String name() { return "base" + id; }
        public String toString() { return name() + ":" + area(); }
    }
    static class Rect extends Base {
        int w = 2, h = 3;
        Rect() { super(); }
        Rect(int w, int h) { this.w = w; this.h = h; }
        void init() { System.out.println("Rect.init w=" + w); }
        public int area() { return w * h; }
    }
    static class Square extends Rect {
        int w = 99;
        Square(int s) { super(s, s); }
        public String name() { return "square" + super.name(); }
        public int area() { return super.area() + w - 99; }
    }
    static class Circle extends Base {
        int r;
        Circle(int r) { this.r = r; }
        public int area() { return 3 * r * r; }
        public String name() { return "circle"; }
    }
    static class Init {
        static { System.out.println("Init.<clinit>"); }
        static int v = compute();
        static int compute() { System.out.println("compute"); return 42; }
    }
    static class Init2 extends Init {
        static { System.out.println("Init2.<clinit>"); }
        static int w = 7;
    }

    public static void main(String[] args) {
        Shape[] shapes = { new Rect(), new Rect(4, 5), new Square(3), new Circle(2) };
        int total = 0;
        for (int i = 0; i < shapes.length; i++) {
            Shape s = shapes[i];
            total += s.area();
            System.out.println(s + " " + s.name() + " " + ((Named) s).name() + " " + (s instanceof Rect) + " "
                + (s instanceof Square) + " " + (s instanceof Named));
        }
        System.out.println("total " + total);
        Object o = shapes[3];
        try {
            Rect r = (Rect) o;
            System.out.println("no cce " + r);
        } catch (ClassCastException e) {
            System.out.println("cce " + e.getClass().getName());
        }
        System.out.println("before init");
        System.out.println(Init2.w);
        System.out.println(Init.v);
        Object[] objs = new String[2];
        try {
            objs[0] = "ok";
            objs[1] = new Integer(1);
        } catch (ArrayStoreException e) {
            System.out.println("ase " + e.getClass().getName() + " " + objs[0]);
        }
        int[][] grid = new int[3][4];
        for (int i = 0; i < 3; i++) for (int j = 0; j < 4; j++) grid[i][j] = i * j;
        long[][][] cube = new long[2][3][];
        System.out.println(grid[2][3] + " " + grid.length + " " + grid[0].length + " " + cube[1].length + " "
            + (cube[1][2] == null));
        Object g = grid;
        System.out.println((g instanceof int[][]) + " " + (g instanceof Object[]) + " " + (g instanceof long[][]) + " "
            + (objs instanceof Object[]) + " " + (objs instanceof String[]) + " " + (g instanceof Cloneable));
        int[] a = { 1, 2, 3 };
        int[] b = (int[]) a.clone();
        b[0] = 9;
        System.out.println(a[0] + " " + b[0] + " " + b.length);
        String[] names = { "x", "y" };
        Object[] c = (Object[]) names.clone();
        System.out.println(c.getClass().getName() + " " + c[1] + " " + new int[0].getClass().getName() + " "
            + new Rect[0][0].getClass().getName());
        System.out.println(shapes[2].getClass().getName() + " " + (shapes[0].getClass() == shapes[1].getClass()));
        StringBuffer sb = new StringBuffer();
        for (int i = 0; i < 20; i++) sb.append(i).append(',');
        System.out.println(sb.toString());
        try {
            int[] neg = new int[-1];
            System.out.println(neg.length);
        } catch (NegativeArraySizeException e) {
            System.out.println("nase");
        }
    }
}
