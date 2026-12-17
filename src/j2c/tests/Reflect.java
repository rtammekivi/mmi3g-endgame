import java.io.ByteArrayInputStream;
import java.io.ByteArrayOutputStream;
import java.io.ObjectInputStream;
import java.io.ObjectOutputStream;
import java.io.Serializable;
import java.lang.reflect.Constructor;
import java.lang.reflect.Field;
import java.lang.reflect.Method;
import java.util.Hashtable;
import java.util.Vector;

public class Reflect {
    public static class Target {
        public int count = 3;
        public static final int VERSION_MAJOR = 7;
        private String label = "t";

        public Target() {
        }

        public Target(String label, int count) {
            this.label = label;
            this.count = count;
        }

        public int add(int a, long b) {
            return (int) (a + b + count);
        }

        public String label() {
            return label;
        }

        public void fail() {
            throw new IllegalStateException("fail");
        }

        public static double twice(double d) {
            return d * 2;
        }
    }

    static class Settings implements Serializable {
        int volume = 5;
        boolean mute;
        String name = "front";
        long stamp = 1234567890123L;
        double ratio = 0.5;
        int[] levels = {1, 2, 3};
        Hashtable map = new Hashtable();
        transient int scratch = 9;
        Vector list = new Vector();
    }

    static int hash(byte[] b) {
        int h = 0;
        for (int i = 0; i < b.length; i++) h = h * 31 + (b[i] & 0xff);
        return h;
    }

    public static void main(String[] args) throws Exception {
        Class c = Class.forName("Reflect$Target");
        Object o = c.newInstance();
        Method add = c.getMethod("add", new Class[] {Integer.TYPE, Long.TYPE});
        System.out.println(add.getName() + " " + add.getReturnType() + " " + add.getParameterTypes().length);
        System.out.println(add.invoke(o, new Object[] {new Integer(4), new Long(5)}));
        Method label = c.getMethod("label", null);
        System.out.println(label.invoke(o, null));
        Constructor k = c.getConstructor(new Class[] {String.class, Integer.TYPE});
        Object o2 = k.newInstance(new Object[] {"two", new Integer(10)});
        System.out.println(label.invoke(o2, new Object[0]) + " " + add.invoke(o2, new Object[] {new Integer(1), new Long(1)}));
        System.out.println(c.getMethod("twice", new Class[] {Double.TYPE}).invoke(null, new Object[] {new Double(1.25)}));
        try {
            c.getMethod("fail", null).invoke(o, null);
        } catch (java.lang.reflect.InvocationTargetException e) {
            System.out.println("ite " + e.getTargetException().getClass().getName());
        }
        try {
            c.getMethod("nothere", null);
        } catch (NoSuchMethodException e) {
            System.out.println("nsme");
        }
        Method[] ms = c.getMethods();
        StringBuffer own = new StringBuffer();
        for (int i = 0; i < ms.length; i++) if (ms[i].getDeclaringClass() == c) own.append(ms[i].getName().length());
        System.out.println("methods " + own.length());
        Field f = c.getField("count");
        System.out.println(f.getName() + " " + f.getType() + " " + f.getInt(o2));
        System.out.println(c.getField("VERSION_MAJOR").getInt(null));
        Field[] fs = c.getDeclaredFields();
        String[] names = new String[fs.length];
        for (int i = 0; i < fs.length; i++) names[i] = fs[i].getName();
        java.util.Arrays.sort(names);
        for (int i = 0; i < names.length; i++) System.out.print(names[i] + " ");
        System.out.println();
        System.out.println(Void.TYPE + " " + Integer.TYPE);

        Settings s = new Settings();
        s.volume = 11;
        s.map.put("a", new Integer(1));
        s.list.addElement("x");
        ByteArrayOutputStream bo = new ByteArrayOutputStream();
        ObjectOutputStream out = new ObjectOutputStream(bo);
        out.writeObject(s);
        out.close();
        byte[] bytes = bo.toByteArray();
        System.out.println("serialized " + bytes.length + " " + hash(bytes));
        Settings r = (Settings) new ObjectInputStream(new ByteArrayInputStream(bytes)).readObject();
        System.out.println(r.volume + " " + r.mute + " " + r.name + " " + r.stamp + " " + r.ratio + " " + r.levels[2] + " "
                + r.map.get("a") + " " + r.scratch + " " + r.list.elementAt(0));
    }
}
