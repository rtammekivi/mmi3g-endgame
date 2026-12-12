package de.audi.tghu.fwhmi;

import de.audi.atip.base.Framework;
import de.audi.atip.hmi.HMIService;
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
    static final int PREV = 13;
    static final int NEXT = 14;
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
    private int savedScreen = -1;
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

    public static boolean pressed(int n, boolean bl) {
        AndroidAutoLink link = instance;
        if (link == null || !link.session) {
            return false;
        }
        boolean on = AndroidAutoLink.onScreen();
        if (n == NAV) {
            if (bl) {
                if (on) {
                    link.hide();
                } else {
                    link.show();
                }
            }
            return true;
        }
        if (on && (n == PREV || n == NEXT)) {
            link.send("K " + (bl ? "P " : "R ") + n);
            return true;
        }
        if (on && bl && AndroidAutoLink.isAppKey(n)) {
            link.hide();
        }
        return false;
    }

    static void screenKey(String string) {
        AndroidAutoLink link = instance;
        if (link != null && link.session) {
            link.send(string);
        }
    }

    static void screenShown(boolean bl) {
        AndroidAutoLink link = instance;
        if (link != null) {
            link.send("SHOWN " + (bl ? 1 : 0));
        }
    }

    private static boolean isAppKey(int n) {
        return n >= 1 && n <= 8;
    }

    private static int currentScreen() {
        HMIService hMIService = Framework.getHMIService();
        return hMIService instanceof FwHMI ? ((FwHMI)hMIService).getCurrentScreenID(TERMINAL) : -1;
    }

    private static boolean onScreen() {
        return AndroidAutoLink.currentScreen() == AndroidAutoScreen.ID;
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
        this.hide();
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
            this.hide();
        } else if (string.equals("SHOW")) {
            this.show();
        } else if (string.equals("HIDE")) {
            this.hide();
        }
    }

    private static HMIService hmiService() {
        return Framework.getHMIService();
    }

    private synchronized void show() {
        HMIService hMIService = AndroidAutoLink.hmiService();
        if (hMIService == null || !this.session || AndroidAutoLink.onScreen()) {
            return;
        }
        this.savedScreen = AndroidAutoLink.currentScreen();
        hMIService.showScreen(TERMINAL, AndroidAutoScreen.ID, false, false, new int[0]);
    }

    private synchronized void hide() {
        HMIService hMIService = AndroidAutoLink.hmiService();
        int n = this.savedScreen;
        this.savedScreen = -1;
        if (hMIService == null || !AndroidAutoLink.onScreen() || n <= 0) {
            return;
        }
        hMIService.showScreen(TERMINAL, n, false, false, new int[0]);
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
