package de.audi.tghu.fwhmi;

import de.audi.atip.base.Framework;
import de.audi.atip.hmi.HMIService;
import de.audi.atip.hmi.view.IDisplayManager;
import java.io.FileOutputStream;
import java.io.InputStream;
import java.io.OutputStream;
import java.net.InetAddress;
import java.net.ServerSocket;
import java.net.Socket;

public class AndroidAutoLink implements Runnable {
    static final int PORT = 37001;
    static final int TERMINAL = 0;
    static final int NAV = 5;
    static final int VOLUME = 16;
    static final int COMBI = 20;
    private static AndroidAutoLink instance;
    private static int lat;
    private static int lon;
    private static boolean hasPos;
    private static int lights = -1;
    private static boolean driving;
    private static int speed = -1;
    private static int rpm = -1;
    private Socket client;
    private volatile boolean session;
    private volatile boolean shown;
    private int savedCtx = -1;
    private OutputStream log;

    public static synchronized void start() {
        if (instance != null) {
            return;
        }
        instance = new AndroidAutoLink();
        Thread thread = new Thread(instance, "AndroidAutoLink");
        thread.setDaemon(true);
        thread.start();
    }

    public static boolean turned(int n, int n2, int n3) {
        AndroidAutoLink link = instance;
        if (link == null || !link.shown || n == VOLUME || n == COMBI) {
            return false;
        }
        link.send("K T " + n + " " + n2 + " " + n3);
        return true;
    }

    public static boolean pressed(int n, boolean bl) {
        AndroidAutoLink link = instance;
        if (link == null || !link.session) {
            return false;
        }
        boolean taken = n == NAV || link.shown && AndroidAutoLink.ownsKey(n);
        link.send("K " + (bl ? "P " : "R ") + n);
        return taken;
    }

    public static boolean moved(int n) {
        AndroidAutoLink link = instance;
        if (link == null || !link.shown) {
            return false;
        }
        link.send("K M " + n);
        return true;
    }

    public static void position(int n, int n2) {
        if (n == 0 && n2 == 0) {
            return;
        }
        lat = n;
        lon = n2;
        hasPos = true;
        AndroidAutoLink.post("POS " + n + " " + n2);
    }

    public static void lights(boolean bl) {
        lights = bl ? 1 : 0;
        AndroidAutoLink.post("LIGHT " + lights);
    }

    public static void driving(boolean bl) {
        driving = bl;
        AndroidAutoLink.post("DRIVE " + (bl ? 1 : 0));
    }

    public static void velocity(int n) {
        if (n != speed) {
            speed = n;
            AndroidAutoLink.post("SPEED " + n);
        }
    }

    public static void revolution(int n) {
        if (n != rpm) {
            rpm = n;
            AndroidAutoLink.post("RPM " + n);
        }
    }

    private static void post(String string) {
        AndroidAutoLink link = instance;
        if (link != null) {
            link.send(string);
        }
    }

    private void sendState() {
        if (hasPos) {
            this.send("POS " + lat + " " + lon);
        }
        if (lights >= 0) {
            this.send("LIGHT " + lights);
        }
        this.send("DRIVE " + (driving ? 1 : 0));
        if (speed >= 0) {
            this.send("SPEED " + speed);
        }
        if (rpm >= 0) {
            this.send("RPM " + rpm);
        }
    }

    private static boolean ownsKey(int n) {
        return n == 17 || n == 15 || n == 9 || n == 10 || n == 11 || n == 12 || n == 13 || n == 14 || n == 22;
    }

    public void run() {
        ServerSocket serverSocket;
        try {
            serverSocket = new ServerSocket(PORT, 1, InetAddress.getByName("127.0.0.1"));
        }
        catch (Throwable throwable) {
            this.log("listen failed: " + throwable);
            return;
        }
        this.log("listening on " + PORT);
        while (true) {
            try {
                Socket socket = serverSocket.accept();
                this.serve(socket);
            }
            catch (Throwable throwable) {
                this.log("accept failed: " + throwable);
                AndroidAutoLink.sleep(1000L);
            }
        }
    }

    private void serve(Socket socket) {
        synchronized (this) {
            this.client = socket;
        }
        this.log("aad connected");
        this.sendState();
        try {
            InputStream inputStream = socket.getInputStream();
            StringBuffer stringBuffer = new StringBuffer();
            int n;
            while ((n = inputStream.read()) >= 0) {
                if (n != 10) {
                    stringBuffer.append((char)n);
                    continue;
                }
                this.command(stringBuffer.toString().trim());
                stringBuffer.setLength(0);
            }
        }
        catch (Throwable throwable) {
            this.log("read failed: " + throwable);
        }
        synchronized (this) {
            this.client = null;
        }
        this.session = false;
        this.restore();
        try {
            socket.close();
        }
        catch (Throwable throwable) {
        }
        this.log("aad disconnected");
    }

    private void command(String string) {
        this.log(string);
        if (string.equals("SESSION 1")) {
            this.session = true;
        } else if (string.equals("SESSION 0")) {
            this.session = false;
            this.restore();
        } else if (string.startsWith("CTX ")) {
            try {
                this.show(Integer.parseInt(string.substring(4).trim()));
            }
            catch (NumberFormatException numberFormatException) {
            }
        } else if (string.equals("RESTORE")) {
            this.restore();
        }
    }

    private static IDisplayManager displayManager() {
        HMIService hMIService = Framework.getHMIService();
        return hMIService == null ? null : hMIService.getDisplayManager();
    }

    private synchronized void show(int n) {
        IDisplayManager iDisplayManager = AndroidAutoLink.displayManager();
        if (iDisplayManager == null) {
            return;
        }
        if (this.savedCtx < 0) {
            this.savedCtx = iDisplayManager.getCurrentContextID(TERMINAL);
        }
        iDisplayManager.switchContext(n, TERMINAL);
        this.shown = true;
    }

    private synchronized void restore() {
        IDisplayManager iDisplayManager = AndroidAutoLink.displayManager();
        this.shown = false;
        if (iDisplayManager == null || this.savedCtx < 0) {
            return;
        }
        iDisplayManager.switchContext(this.savedCtx, TERMINAL);
        this.savedCtx = -1;
    }

    private void send(String string) {
        Socket socket;
        synchronized (this) {
            socket = this.client;
        }
        if (socket == null) {
            return;
        }
        try {
            synchronized (socket) {
                socket.getOutputStream().write((string + "\n").getBytes());
            }
        }
        catch (Throwable throwable) {
            this.log("write failed: " + throwable);
        }
    }

    private static void sleep(long l) {
        try {
            Thread.sleep(l);
        }
        catch (InterruptedException interruptedException) {
        }
    }

    private synchronized void log(String string) {
        try {
            if (this.log == null) {
                this.log = new FileOutputStream("/tmp/aa-hmi.log", true);
            }
            this.log.write((System.currentTimeMillis() + " " + string + "\n").getBytes());
            this.log.flush();
        }
        catch (Throwable throwable) {
        }
    }
}
