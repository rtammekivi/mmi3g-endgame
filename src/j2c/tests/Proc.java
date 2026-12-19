import java.io.InputStream;
import java.io.OutputStream;

public class Proc {
    static String drain(InputStream in) throws Exception {
        StringBuffer sb = new StringBuffer();
        int c;
        while ((c = in.read()) != -1) sb.append((char) c);
        return sb.toString();
    }

    public static void main(String[] args) throws Exception {
        Process p = Runtime.getRuntime().exec(new String[] {"sh", "-c", "echo out; echo err 1>&2; exit 3"});
        String out = drain(p.getInputStream());
        String err = drain(p.getErrorStream());
        System.out.println("exit " + p.waitFor() + " out " + out.trim() + " err " + err.trim());
        p = Runtime.getRuntime().exec(new String[] {"cat"});
        OutputStream o = p.getOutputStream();
        o.write("piped\n".getBytes());
        o.close();
        System.out.println("cat " + drain(p.getInputStream()).trim() + " " + p.waitFor());
        try {
            Runtime.getRuntime().exec(new String[] {"/nonexistent/j2c-no-such-program"});
            System.out.println("no exception");
        } catch (java.io.IOException e) {
            System.out.println("IOException");
        }
    }
}
