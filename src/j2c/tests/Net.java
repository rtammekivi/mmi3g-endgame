import java.io.InputStream;
import java.io.InterruptedIOException;
import java.io.OutputStream;
import java.net.ConnectException;
import java.net.DatagramPacket;
import java.net.DatagramSocket;
import java.net.InetAddress;
import java.net.ServerSocket;
import java.net.Socket;

public class Net {
    public static void main(String[] args) throws Exception {
        InetAddress lo = InetAddress.getByName("127.0.0.1");
        System.out.println(lo.getHostAddress() + " " + InetAddress.getByName("10.1.2.3").hashCode());
        final ServerSocket ss = new ServerSocket(0, 5, lo);
        int port = ss.getLocalPort();
        Thread srv = new Thread() {
            public void run() {
                try {
                    Socket c = ss.accept();
                    InputStream in = c.getInputStream();
                    OutputStream out = c.getOutputStream();
                    int b;
                    while ((b = in.read()) >= 0) out.write(Character.toUpperCase((char) b));
                    c.close();
                } catch (Exception e) {
                    System.out.println("server " + e);
                }
            }
        };
        srv.start();
        Socket s = new Socket(lo, port);
        s.setTcpNoDelay(true);
        System.out.println("nodelay " + s.getTcpNoDelay() + " " + (s.getLocalPort() > 0) + " " + (s.getPort() == port));
        s.getOutputStream().write("hello j2c".getBytes());
        s.shutdownOutput();
        InputStream in = s.getInputStream();
        StringBuffer sb = new StringBuffer();
        int b;
        while ((b = in.read()) >= 0) sb.append((char) b);
        System.out.println(sb);
        s.close();
        srv.join();
        ss.setSoTimeout(100);
        try {
            ss.accept();
            System.out.println("accepted?");
        } catch (InterruptedIOException e) {
            System.out.println("accept timeout");
        }
        ss.close();
        try {
            new Socket(lo, port);
            System.out.println("connected?");
        } catch (ConnectException e) {
            System.out.println("refused");
        }

        DatagramSocket a = new DatagramSocket(0, lo);
        DatagramSocket d = new DatagramSocket(0, lo);
        byte[] msg = "datagram".getBytes();
        a.send(new DatagramPacket(msg, msg.length, lo, d.getLocalPort()));
        byte[] buf = new byte[64];
        DatagramPacket p = new DatagramPacket(buf, buf.length);
        d.setSoTimeout(2000);
        d.receive(p);
        System.out.println(new String(p.getData(), 0, p.getLength()) + " " + (p.getPort() == a.getLocalPort()) + " "
                + p.getAddress().getHostAddress());
        try {
            d.setSoTimeout(50);
            d.receive(p);
        } catch (InterruptedIOException e) {
            System.out.println("receive timeout");
        }
        a.close();
        d.close();
    }
}
