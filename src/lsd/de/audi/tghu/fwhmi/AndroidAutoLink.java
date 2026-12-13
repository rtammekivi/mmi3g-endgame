package de.audi.tghu.fwhmi;

import de.audi.atip.base.Framework;
import de.audi.atip.hmi.HMIService;
import de.audi.atip.hmi.KbdService;
import de.audi.atip.sysapp.SysApp;
import de.audi.tghu.fwkbd.FwKbdDSI;
import de.audi.tghu.navi.app.HMIListenerManager;
import de.audi.tghu.navi.app.command.DSIResponseContainer;
import de.audi.tghu.navi.app.guidance.ClusterService;
import java.io.ByteArrayOutputStream;
import java.io.FileOutputStream;
import java.io.InputStream;
import java.io.OutputStream;
import java.net.InetAddress;
import java.net.ServerSocket;
import java.net.Socket;
import java.util.Hashtable;
import java.util.Vector;
import org.dsi.ifc.audiomanagement.DSIAudioManagement;
import org.dsi.ifc.audiomanagement.DSIAudioManagementListener;
import org.dsi.ifc.base.DSIListener;
import org.osgi.framework.BundleContext;
import org.osgi.framework.ServiceReference;

public class AndroidAutoLink implements Runnable, DSIAudioManagementListener {
    static final int PORT = 37001;
    static final int TERMINAL = 0;
    static final int NAV = 5;
    static final int PREV = 13;
    static final int NEXT = 14;
    static final int BARGRAPH_METERS = 300;
    private static AndroidAutoLink instance;
    private static int lat;
    private static int lon;
    private static boolean hasPos;
    private static int height;
    private static boolean hasHeight;
    private static int lights = -1;
    private static int lowFuel = -1;
    private static boolean driving;
    private static int speed = -1;
    private static int rpm = -1;
    private Socket client;
    private volatile boolean session;
    private int savedScreen = -1;
    private OutputStream log;
    private boolean amListening;
    private DSIAudioManagement am;
    private Vector held = new Vector();
    private KbdService savedKeys;
    private int savedKey;
    private int swallow;
    private int lightSeq;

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
                link.show();
            }
            return true;
        }
        if (on && (n == PREV || n == NEXT)) {
            link.send("K " + (bl ? "P " : "R ") + n);
            return true;
        }
        if (!bl && n == link.swallow) {
            link.swallow = 0;
            return true;
        }
        if (on && bl && AndroidAutoLink.isAppKey(n)) {
            int n2 = link.savedKey;
            link.log("app key " + n + ", active before Android Auto " + n2);
            link.hide();
            if (n == n2) {
                link.swallow = n;
                return true;
            }
        }
        return false;
    }

    private void lightNav(KbdService kbdService) {
        kbdService.setHKIllumination(NAV, false);
        kbdService.setHKIlluminationExclusive(NAV, true);
        this.log("NAV lit (active before: " + this.savedKey + "), lit " + FwKbdDSI.litHardkey());
    }

    private synchronized void relight(int n) {
        if (n != this.lightSeq || this.savedKeys == null || !AndroidAutoLink.onScreen()) {
            return;
        }
        try {
            if (FwKbdDSI.litHardkey() != NAV) {
                this.log("key light changed to " + FwKbdDSI.litHardkey() + ", lighting NAV again");
                this.lightNav(Framework.getKeyboardService());
            }
        }
        catch (Throwable throwable) {
            this.log("key light failed: " + throwable);
        }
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
            link.keyLight(bl);
            link.send("SHOWN " + (bl ? 1 : 0));
        }
    }

    private synchronized void keyLight(boolean bl) {
        try {
            KbdService kbdService = Framework.getKeyboardService();
            if (kbdService == null) {
                return;
            }
            final int n = ++this.lightSeq;
            if (bl) {
                if (this.savedKeys == null) {
                    this.savedKey = FwKbdDSI.litHardkey();
                    this.savedKeys = kbdService.getKbdServiceHandler();
                }
                this.lightNav(kbdService);
                Thread thread = new Thread(){

                    public void run() {
                        AndroidAutoLink.sleep(300L);
                        AndroidAutoLink.this.relight(n);
                        AndroidAutoLink.sleep(1200L);
                        AndroidAutoLink.this.relight(n);
                    }
                };
                thread.setDaemon(true);
                thread.start();
            } else if (this.savedKeys != null) {
                kbdService.setKbdServiceHandler(this.savedKeys);
                this.savedKeys = null;
                this.log("key lights restored, lit " + FwKbdDSI.litHardkey());
            }
        }
        catch (Throwable throwable) {
            this.log("key light failed: " + throwable);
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

    public static void height(int n) {
        height = n;
        hasHeight = true;
        AndroidAutoLink.post("ALT " + n);
    }

    public static void lights(boolean bl) {
        lights = bl ? 1 : 0;
        AndroidAutoLink.post("LIGHT " + lights);
    }

    public static void fuelWarning(boolean bl) {
        lowFuel = bl ? 1 : 0;
        AndroidAutoLink.post("FUEL " + lowFuel);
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
        if (hasHeight) {
            this.send("ALT " + height);
        }
        if (hasPos) {
            this.send("POS " + lat + " " + lon);
        }
        if (lights >= 0) {
            this.send("LIGHT " + lights);
        }
        if (lowFuel >= 0) {
            this.send("FUEL " + lowFuel);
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
        try {
            socket.setTcpNoDelay(true);
        }
        catch (Throwable throwable) {
            this.log("no TCP_NODELAY: " + throwable);
        }
        this.amListen();
        this.sendState();
        try {
            InputStream inputStream = socket.getInputStream();
            ByteArrayOutputStream byteArrayOutputStream = new ByteArrayOutputStream();
            int n;
            while ((n = inputStream.read()) >= 0) {
                if (n != 10) {
                    byteArrayOutputStream.write(n);
                    continue;
                }
                this.command(new String(byteArrayOutputStream.toByteArray(), "UTF-8").trim());
                byteArrayOutputStream.reset();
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
        this.navEnd();
        this.amReleaseAll();
        try {
            socket.close();
        }
        catch (Throwable throwable) {
        }
        this.log("aad disconnected");
    }

    private void command(String string) {
        if (string.startsWith("NAV")) {
            this.navCommand(string);
            return;
        }
        this.log(string);
        if (string.equals("SESSION 1")) {
            this.session = true;
        } else if (string.equals("SESSION 0")) {
            this.session = false;
            this.hide();
            this.navEnd();
        } else if (string.equals("SHOW")) {
            this.show();
        } else if (string.equals("HIDE")) {
            this.hide();
        } else if (string.startsWith("AM ")) {
            this.amCommand(string);
        }
    }

    private void navEnd() {
        try {
            ClusterService.getInstance().setExternalGuidance(false);
        }
        catch (Throwable throwable) {
            this.log("nav end failed: " + throwable);
        }
    }

    private void navCommand(String string) {
        int n = string.indexOf(32);
        String string2 = n < 0 ? string : string.substring(0, n);
        String string3 = n < 0 ? "" : string.substring(n + 1);
        if (!string2.equals("NAVDIST")) {
            this.log(string);
        }
        try {
            ClusterService clusterService = ClusterService.getInstance();
            if (DSIResponseContainer.getInstance().isRgActive()) {
                clusterService.setExternalGuidance(false);
                return;
            }
            if (string2.equals("NAVSTATUS")) {
                int n2 = Integer.parseInt(string3.trim());
                clusterService.setExternalGuidance(n2 == 1 || n2 == 3);
                return;
            }
            if (!clusterService.isExternalGuidance()) {
                return;
            }
            if (string2.equals("NAVTURN")) {
                int n3 = string3.indexOf(32);
                String string4 = n3 < 0 ? string3 : string3.substring(0, n3);
                clusterService.updateTurnToStreet(n3 < 0 ? "" : string3.substring(n3 + 1));
                Vector vector = new Vector();
                int n4 = 0;
                while (n4 <= string4.length()) {
                    int n5 = string4.indexOf(44, n4);
                    if (n5 < 0) {
                        n5 = string4.length();
                    }
                    if (n5 > n4) {
                        vector.addElement(string4.substring(n4, n5));
                    }
                    n4 = n5 + 1;
                }
                short[] sArray = new short[vector.size()];
                for (int i = 0; i < sArray.length; ++i) {
                    sArray[i] = (short)Integer.parseInt((String)vector.elementAt(i));
                }
                clusterService.updateRGIString(sArray);
            } else if (string2.equals("NAVDIST")) {
                int n6 = Integer.parseInt(string3.trim());
                boolean bl = n6 > 0 && n6 <= BARGRAPH_METERS;
                clusterService.updateDistanceToNextManeuver(n6 > 0, n6, bl, bl ? n6 * 255 / BARGRAPH_METERS : 0);
            } else if (string2.equals("NAVDEST")) {
                int n7 = string3.indexOf(32);
                int n8 = Integer.parseInt((n7 < 0 ? string3 : string3.substring(0, n7)).trim());
                int n9 = n7 < 0 ? 0 : Integer.parseInt(string3.substring(n7 + 1).trim());
                clusterService.updateTravelParameters(n9 > 0, SysApp.getCurrentTime() + 1000L * (long)n9, n8);
            } else if (string2.equals("NAVROAD")) {
                clusterService.updateCurrentStreet(string3);
            }
        }
        catch (Throwable throwable) {
            this.log("nav failed: " + string + ": " + throwable);
        }
    }

    private void amListen() {
        if (this.amListening) {
            return;
        }
        try {
            BundleContext bundleContext = Framework.getBundleContext();
            Hashtable hashtable = new Hashtable();
            hashtable.put("DEVICE_NAME", DSIAudioManagementListener.class.getName());
            hashtable.put("DEVICE_INSTANCE", new Integer(0));
            bundleContext.registerService(DSIListener.class.getName(), this, hashtable);
            Framework.getJDSIAdmin().startDSIService(DSIAudioManagement.class.getName(), 0);
            this.amListening = true;
            this.log("audio management listener registered");
        }
        catch (Throwable throwable) {
            this.log("audio management listener failed: " + throwable);
        }
    }

    private DSIAudioManagement am() {
        if (this.am == null) {
            try {
                BundleContext bundleContext = Framework.getBundleContext();
                ServiceReference serviceReference = bundleContext.getServiceReference(DSIAudioManagement.class.getName());
                if (serviceReference != null) {
                    this.am = (DSIAudioManagement)bundleContext.getService(serviceReference);
                }
            }
            catch (Throwable throwable) {
                this.log("audio management lookup failed: " + throwable);
            }
        }
        return this.am;
    }

    private void amCommand(String string) {
        char c = string.length() > 3 ? string.charAt(3) : ' ';
        int n;
        try {
            n = Integer.parseInt(string.substring(5).trim());
        }
        catch (Throwable throwable) {
            return;
        }
        if (c == 'E') {
            int n2 = -1;
            try {
                n2 = SysApp.getInstance().getModelBank().activeEntertainmentConnectionChoice.getValue();
            }
            catch (Throwable throwable) {
            }
            this.send("AM ENT " + n2);
            return;
        }
        if (c == 'N') {
            int n3 = 117;
            try {
                if (HMIListenerManager.getInstance().getSetupListener().announcementOnCall()) {
                    n3 = 116;
                }
            }
            catch (Throwable throwable) {
            }
            this.send("AM NAV " + n3);
            return;
        }
        DSIAudioManagement dSIAudioManagement = this.am();
        if (dSIAudioManagement == null) {
            this.log("no audio management for " + string);
            return;
        }
        try {
            Integer integer = new Integer(n);
            switch (c) {
                case 'R': {
                    if (!this.held.contains(integer)) {
                        this.held.addElement(integer);
                    }
                    dSIAudioManagement.requestConnection(n);
                    break;
                }
                case 'F': {
                    dSIAudioManagement.fadeToConnection(n);
                    break;
                }
                case 'X': {
                    this.held.removeElement(integer);
                    dSIAudioManagement.releaseConnection(n);
                    break;
                }
                case 'D': {
                    dSIAudioManagement.stopAudioDone(n);
                    break;
                }
                case 'Q': {
                    dSIAudioManagement.requestActiveConnection(n);
                    break;
                }
                case 'A': {
                    dSIAudioManagement.requestActiveEntertainmentConnection(n);
                    break;
                }
            }
        }
        catch (Throwable throwable) {
            this.log(string + " failed: " + throwable);
        }
    }

    private void amReleaseAll() {
        DSIAudioManagement dSIAudioManagement = this.am();
        while (!this.held.isEmpty()) {
            Integer integer = (Integer)this.held.elementAt(0);
            this.held.removeElementAt(0);
            this.log("releasing " + integer);
            try {
                if (dSIAudioManagement != null) {
                    dSIAudioManagement.releaseConnection(integer.intValue());
                }
            }
            catch (Throwable throwable) {
                this.log("release failed: " + throwable);
            }
        }
    }

    private void amEvent(String string) {
        this.log(string);
        this.send(string);
    }

    public void updateAMAvailable(boolean bl, int n) {
        this.amEvent("AM AVAIL " + (bl ? 1 : 0) + " " + n);
    }

    public void stopConnection(int n) {
        this.amEvent("AM STOP " + n);
    }

    public void pauseConnection(int n) {
        this.amEvent("AM PAUSE " + n);
    }

    public void startConnection(int n) {
        this.amEvent("AM START " + n);
    }

    public void errorConnection(int n, int n2) {
        this.amEvent("AM ERROR " + n + " " + n2);
    }

    public void fadedIn(int n) {
        this.amEvent("AM FADED " + n);
    }

    public void responseActiveConnection(int n, int n2) {
        this.amEvent("AM ACTIVE " + n + " " + n2);
    }

    public void responseActiveEntertainmentConnection(int n, int n2) {
        this.amEvent("AM ACTIVEENT " + n + " " + n2);
    }

    public void asyncException(int n, String string, int n2) {
        this.log("audio management exception " + n + " " + string + " " + n2);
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
