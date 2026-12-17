import java.util.Hashtable;
import java.util.Vector;

public class Strings {
    static String kind(char c) {
        switch (c) {
        case 'a': case 'e': case 'i': case 'o': case 'u': return "vowel";
        case ' ': return "space";
        default:
            if (c >= '0' && c <= '9') return "digit";
            return "other";
        }
    }

    static int sparse(int k) {
        switch (k) {
        case -1000000: return 1;
        case 5: return 2;
        case 77777: return 3;
        case Integer.MAX_VALUE: return 4;
        default: return 0;
        }
    }

    public static void main(String[] args) {
        String s = "Hello, World 42";
        System.out.println(s.length() + " " + s.charAt(4) + " " + s.indexOf('o') + " " + s.lastIndexOf('o') + " "
            + s.indexOf("World") + " " + s.substring(7) + " " + s.substring(0, 5) + " " + s.toUpperCase() + " "
            + s.toLowerCase() + " " + s.replace('l', 'L') + " " + s.trim() + " " + "  pad  ".trim() + "|");
        System.out.println(s.hashCode() + " " + "".hashCode() + " " + s.equals("Hello, World 42") + " "
            + s.equalsIgnoreCase("hello, world 42") + " " + s.compareTo("Hello") + " " + "a".compareTo("b") + " "
            + s.startsWith("Hell") + " " + s.endsWith("42") + " " + s.regionMatches(7, "xWorld", 1, 5));
        String a = "lit";
        String b = new StringBuffer("li").append('t').toString();
        System.out.println((a == "lit") + " " + (a == b) + " " + (a == b.intern()) + " " + a.equals(b));
        for (int i = 0; i < s.length(); i++) System.out.print(kind(Character.toLowerCase(s.charAt(i))).charAt(0));
        System.out.println();
        int[] ks = { -1000000, 5, 77777, Integer.MAX_VALUE, 3, 0 };
        for (int i = 0; i < ks.length; i++) System.out.print(sparse(ks[i]));
        System.out.println();
        System.out.println(Integer.toString(255, 16) + " " + Integer.toHexString(-1) + " " + Long.toString(-123456789012L)
            + " " + Integer.parseInt("-1234") + " " + Long.parseLong("9999999999") + " " + Integer.valueOf("77") + " "
            + String.valueOf(true) + " " + String.valueOf('c') + " " + Integer.MIN_VALUE + " " + Long.MIN_VALUE);
        char[] cs = s.toCharArray();
        System.out.println(new String(cs, 7, 5) + " " + String.valueOf(cs).length() + " " + new String(s.getBytes()));
        Vector v = new Vector();
        for (int i = 0; i < 50; i++) v.addElement("e" + i);
        v.removeElementAt(3);
        v.insertElementAt("x", 0);
        System.out.println(v.size() + " " + v.elementAt(0) + " " + v.elementAt(4) + " " + v.indexOf("e10") + " "
            + v.contains("e3"));
        Hashtable h = new Hashtable();
        for (int i = 0; i < 200; i++) h.put("k" + i, new Integer(i * i));
        h.remove("k5");
        int sum = 0;
        for (int i = 0; i < 200; i++) {
            Integer x = (Integer) h.get("k" + i);
            if (x != null) sum += x.intValue();
        }
        System.out.println(h.size() + " " + sum + " " + h.containsKey("k5") + " " + h.get("k199"));
        StringBuffer sb = new StringBuffer("abcdef");
        sb.reverse();
        sb.insert(2, "XY").setCharAt(0, 'Z');
        sb.setLength(5);
        System.out.println(sb + " " + sb.length());
        String uni = "äöü€😀";
        System.out.println(uni.length() + " " + (int) uni.charAt(3) + " " + uni.hashCode());
    }
}
