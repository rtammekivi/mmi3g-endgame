import java.lang.ref.ReferenceQueue;
import java.lang.ref.WeakReference;
import java.util.Hashtable;
import java.util.Vector;

public class Gc {
    static class Node {
        Node next;
        int[] data;
        String name;

        Node(Node next, int n) {
            this.next = next;
            this.data = new int[n % 37];
            this.name = "n" + n;
            for (int i = 0; i < data.length; i++) data[i] = n + i;
        }
    }

    static Vector keep = new Vector();

    static WeakReference[] makeRefs(ReferenceQueue q) {
        WeakReference[] r = new WeakReference[100];
        for (int i = 0; i < r.length; i++) r[i] = new WeakReference(new Node(null, i), q);
        return r;
    }

    static void weak() throws InterruptedException {
        ReferenceQueue q = new ReferenceQueue();
        WeakReference[] r = makeRefs(q);
        Node strong = (Node) r[5].get();
        for (int i = 0; i < 3; i++) {
            System.gc();
            Thread.sleep(50);
        }
        int cleared = 0, queued = 0;
        for (int i = 0; i < r.length; i++) if (r[i].get() == null) cleared++;
        while (q.poll() != null) queued++;
        System.out.println("weak " + (cleared >= 90) + " " + (queued >= 90) + " " + (r[5].get() == strong));
    }

    public static void main(String[] args) throws InterruptedException {
        weak();
        Hashtable h = new Hashtable();
        long check = 0;
        for (int round = 0; round < 40; round++) {
            Node list = null;
            for (int i = 0; i < 20000; i++) list = new Node(list, i);
            int n = 0;
            for (Node p = list; p != null; p = p.next) {
                n++;
                for (int i = 0; i < p.data.length; i++) check += p.data[i];
            }
            check += n;
            h.put("k" + (round % 7), list.name);
            if (round % 10 == 0) keep.addElement(new byte[100000 + round]);
            byte[] big = new byte[300000];
            big[big.length - 1] = (byte) round;
            check += big[big.length - 1];
        }
        int total = 0;
        for (int i = 0; i < keep.size(); i++) total += ((byte[]) keep.elementAt(i)).length;
        System.out.println("check " + check);
        System.out.println("kept " + total + " " + h.size() + " " + h.get("k3"));
        StringBuffer sb = new StringBuffer();
        for (int i = 0; i < 200000; i++) {
            sb.append((char) ('a' + i % 26));
            if (sb.length() > 1000) sb = new StringBuffer();
        }
        System.out.println("sb " + sb.length());
        String s = "";
        for (int i = 0; i < 2000; i++) s = (s + i).substring(s.length() > 50 ? 10 : 0);
        System.out.println(s.length() + " " + s.hashCode());
        System.out.println(Runtime.getRuntime().totalMemory() > 0);
    }
}
