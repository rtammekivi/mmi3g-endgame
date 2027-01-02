package de.audi.tghu.fwhmi;

import de.audi.atip.base.Framework;
import de.audi.atip.hmi.HMIService;
import de.audi.atip.hmi.event.KeyEvent;
import de.audi.atip.hmi.event.TimerSyncer;
import de.audi.atip.statemachine.SMEvent;
import de.audi.atip.sysapp.SysApp;
import de.audi.atip.sysapp.SysConst;
import de.audi.atip.timer.Timer;
import de.audi.atip.timer.TimerListener;
import de.audi.tghu.media.app.SourceController;
import de.audi.tghu.navi.app.guidance.ClusterService;
import java.io.ByteArrayOutputStream;
import java.io.File;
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

public class PhoneLink implements Runnable, DSIAudioManagementListener, TimerListener {
    public static final String NAME = "Android Auto / CarPlay";
    private static final String ANDROID_AUTO = "Android Auto";
    private static volatile String phone = ANDROID_AUTO;
    static final int PORT = 37001;
    static final int TERMINAL = 0;
    static final int MEDIA = 2;
    static final int NAV = 5;
    static final int PTT = 18;
    static final int PTT_LONG = 23;
    static final long KEY_LONG_MS = 800L;
    static final int ANDROID_AUTO_SOURCE = 12;
    static final int SDS = 21;
    static final int BARGRAPH_METERS = 300;
    static final int SOUND_KEY = 12;
    static final int HOME_KEY = 9;
    static final String OFF_FILE = "/HBpersistence/aa_off";
    private static PhoneLink instance;
    private boolean skipShown;
    private static volatile boolean off = new File(OFF_FILE).exists();
    private static int lat;
    private static int lon;
    private static int heading;
    private static int posSpeed;
    private static int reliability;
    private static boolean hasPos;
    private static int height;
    private static boolean hasHeight;
    private static int lights = -1;
    private static int lowFuel = -1;
    private static boolean driving;
    private static int moving = -1;
    private static int speed = -1;
    private volatile Socket client;
    private final Vector parked = new Vector();
    private volatile boolean session;
    private volatile boolean fault;
    private volatile boolean browse = true;
    private volatile boolean listWanted;
    private boolean entered;
    private int litKey;
    private KeyEvent pending;
    private final Timer keyTimer = new Timer("PhoneLinkKey", KEY_LONG_MS, true, new TimerSyncer(this));
    private OutputStream log;
    private static final String TRAIL_SWITCH = "/HBpersistence/aa_trail";
    private static final String TRAIL_FILE = "/HBpersistence/aa-hmi_trail.log";
    private static final String TRAIL_OLD = "/HBpersistence/aa-hmi_trail.old";
    private static final long TRAIL_MAX = 131072L;
    private FileOutputStream trail;
    private long trailLen;
    private boolean trailChecked;
    private final Object logLock = new Object();
    private boolean amListening;
    private DSIAudioManagement am;
    private Vector held = new Vector();
    private boolean pttLong;
    private boolean pttDown;

    public static synchronized void start() {
        if (instance != null) {
            return;
        }
        instance = new PhoneLink();
        Thread thread = new Thread(instance, "PhoneLink");
        thread.setDaemon(true);
        thread.start();
    }

    public static boolean enabled() {
        return !off;
    }

    public static void setEnabled(boolean bl) {
        off = !bl;
        try {
            File file = new File(OFF_FILE);
            if (bl) {
                file.delete();
            } else {
                file.createNewFile();
            }
        }
        catch (Throwable throwable) {
        }
        PhoneLink link = instance;
        if (link != null) {
            link.log("android auto " + (bl ? "on" : "off"));
            if (!bl) {
                link.send("QUIT");
            }
        }
    }

    public static void note(String string) {
        PhoneLink link = instance;
        if (link != null) {
            link.log(string);
        }
    }

    public static void tell(String string) {
        PhoneLink link = instance;
        if (link != null) {
            link.send(string);
        }
    }

    public static void later(final Runnable runnable) {
        EventQueue.invokeLater(new Runnable(){

            public void run() {
                try {
                    runnable.run();
                }
                catch (Throwable throwable) {
                    PhoneLink.note("on the event thread: " + throwable);
                }
            }
        });
    }

    public static boolean inSession() {
        PhoneLink link = instance;
        return link != null && link.session;
    }

    public static void front() {
        PhoneLink link = instance;
        if (link != null) {
            link.show();
        }
    }

    public static void entered(boolean bl) {
        PhoneLink link = instance;
        if (link != null) {
            link.entered = bl;
            link.log("state machine: Android Auto " + (bl ? "entered" : "left"));
        }
    }

    public static int litKey() {
        PhoneLink link = instance;
        return link != null ? link.litKey : 0;
    }

    static void homeKey() {
        PhoneLink link = instance;
        if (link != null && link.session && link.litKey != 0) {
            link.litKey = 0;
            link.fire(SMEvent.ANDROID_AUTO_SHOW);
        }
    }

    static boolean pressed(KeyEvent keyEvent) {
        PhoneLink link = instance;
        if (link == null || !link.session) {
            return false;
        }
        int n = keyEvent.getKeyCode();
        link.log("key " + n + " P" + (link.entered ? " shown" : ""));
        if (n == PTT) {
            link.pttDown = true;
            link.pttLong = false;
            return true;
        }
        if (n == PTT_LONG) {
            link.pttLong = true;
            return false;
        }
        if (n == SDS) {
            link.send("K P " + n);
            return true;
        }
        if (n == MEDIA || n == NAV) {
            link.pending = keyEvent;
            link.keyTimer.restart();
            return true;
        }
        return false;
    }

    static boolean released(KeyEvent keyEvent) {
        PhoneLink link = instance;
        if (link == null) {
            return false;
        }
        int n = keyEvent.getKeyCode();
        if (link.session) {
            link.log("key " + n + " R" + (link.entered ? " shown" : ""));
        }
        if (n == PTT && link.pttDown) {
            link.pttDown = false;
            if (!link.pttLong) {
                link.send("K P " + n);
                link.send("K R " + n);
            }
            return true;
        }
        if (n == SDS && link.session) {
            link.send("K R " + n);
            return true;
        }
        KeyEvent keyEvent2 = link.pending;
        if (keyEvent2 == null || keyEvent2.getKeyCode() != n) {
            return false;
        }
        link.pending = null;
        link.keyTimer.cancel();
        link.appKey(n);
        return true;
    }

    public void fireTimer(Timer timer) {
        KeyEvent keyEvent = this.pending;
        if (keyEvent == null) {
            return;
        }
        this.pending = null;
        this.log("key " + keyEvent.getKeyCode() + " held for " + KEY_LONG_MS + " ms: the stock key");
        KeyEventDistributor.stockPressed(keyEvent);
    }

    public void cancelTimer(Timer timer) {
    }

    private void appKey(int n) {
        if (!this.session) {
            return;
        }
        this.log("key " + n + ": Android Auto's key" + (this.entered ? "" : ", Android Auto comes to the front"));
        this.litKey = n;
        if (!this.entered) {
            this.send("SHOWN 1");
            PhoneLinkScreen.prewarm();
        }
        this.fire(SMEvent.ANDROID_AUTO_SHOW);
        this.send("K P " + n);
        this.send("K R " + n);
        if (n != MEDIA) {
            return;
        }
        if (SourceController.sourceLoaded()) {
            this.log("key " + MEDIA + ": the Android Auto source gets the audio");
            SourceController.mediaKey();
        } else {
            this.log("key " + MEDIA + ": Android Auto source not loaded, the audio stays");
        }
    }

    private void fire(int n) {
        HMIService hMIService = PhoneLink.hmiService();
        if (hMIService != null) {
            hMIService.fireSMEvent(TERMINAL, n);
        }
    }

    static void clusterList() {
        PhoneLink link = instance;
        if (link != null && SourceController.currentSourceType() == ANDROID_AUTO_SOURCE && link.session && link.browse) {
            if (link.skipShown) {
                link.skipShown = false;
                PhoneLinkClusterScreen.reset();
            }
            link.listContent();
            link.log("cluster list: media browser");
        } else {
            if (link != null) {
                link.skipShown = true;
                link.log("cluster list: skip list");
            }
            PhoneLinkClusterScreen.skipList();
        }
    }

    private void listContent() {
        if (PhoneLinkClusterScreen.hasItems()) {
            return;
        }
        if (!this.browse) {
            PhoneLinkClusterScreen.skipList();
        } else if (!this.listWanted) {
            this.listWanted = true;
            this.send("B G 0 ");
        }
    }

    private synchronized void browserNone() {
        this.browse = false;
        this.listWanted = false;
        this.log("media browser not offered by the phone");
        PhoneLinkClusterScreen.refresh();
    }

    static void skip(boolean bl) {
        PhoneLink link = instance;
        if (link != null) {
            link.log("cluster list: " + (bl ? "next" : "previous") + " track");
            SourceController.skip(bl);
        }
    }

    private synchronized void browserReady() {
        if (PhoneLinkClusterScreen.hasItems()) {
            this.listWanted = false;
        }
    }

    static void clusterShown(boolean bl) {
        PhoneLink link = instance;
        if (link != null) {
            link.log("cluster media list " + (bl ? "shown" : "gone"));
        }
    }

    static void clusterKey(String string) {
        PhoneLink link = instance;
        if (link != null) {
            link.log("cluster " + string);
        }
    }

    private void mediaCommand(String string) {
        this.log(string);
        String[] stringArray = PhoneLink.split(string);
        String string2 = stringArray[0];
        if (string2.startsWith("AAB I ") && stringArray.length >= 3) {
            String string3 = stringArray[2];
            int n4 = 0;
            if (string2.equals("AAB I M") && stringArray.length >= 4 && stringArray[3].length() > 0) {
                string3 = string3 + " - " + stringArray[3];
            } else if (string2.equals("AAB I L") && stringArray.length >= 4) {
                try {
                    n4 = Integer.parseInt(stringArray[3]);
                }
                catch (Throwable throwable) {
                }
            }
            PhoneLinkClusterScreen.item(string2.substring(6), stringArray[1], string3, n4);
        } else if (string2.equals("AAB NONE")) {
            this.browserNone();
        } else if (string2.equals("AAB END")) {
            PhoneLinkClusterScreen.end();
            this.browserReady();
        } else if (string2.startsWith("AAB ROOT") || string2.startsWith("AAB SOURCE") || string2.startsWith("AAB LIST")) {
            int n = 0;
            int n2 = -1;
            try {
                String[] stringArray2 = PhoneLink.words(string2);
                n = Integer.parseInt(stringArray2[2]);
                n2 = Integer.parseInt(stringArray2[3]);
            }
            catch (Throwable throwable) {
            }
            PhoneLinkClusterScreen.node(stringArray.length > 1 ? stringArray[1] : "", stringArray.length > 2 ? stringArray[2] : "", n, n2);
        }
    }

    private static String[] split(String string) {
        Vector vector = new Vector();
        int n = 0;
        int n2;
        while ((n2 = string.indexOf(9, n)) >= 0) {
            vector.addElement(string.substring(n, n2));
            n = n2 + 1;
        }
        vector.addElement(string.substring(n));
        String[] stringArray = new String[vector.size()];
        vector.copyInto(stringArray);
        return stringArray;
    }

    private static String[] words(String string) {
        Vector vector = new Vector();
        int n = 0;
        int n2;
        while ((n2 = string.indexOf(32, n)) >= 0) {
            vector.addElement(string.substring(n, n2));
            n = n2 + 1;
        }
        vector.addElement(string.substring(n));
        String[] stringArray = new String[vector.size()];
        vector.copyInto(stringArray);
        return stringArray;
    }

    static void screenKey(String string) {
        PhoneLink link = instance;
        if (link != null && link.session) {
            link.send(string);
        } else if (link != null && link.fault && string.startsWith("K P ")) {
            link.hide();
        }
    }

    static boolean soundKey(int n, boolean bl) {
        PhoneLink link = instance;
        if (link == null || n != SOUND_KEY) {
            return false;
        }
        link.soundPress(bl);
        return true;
    }

    private void soundPress(boolean bl) {
        if (bl && this.session && this.entered) {
            this.log("sound: opening the sound menu (SM event " + SMEvent.ANDROID_AUTO_SOUND + ")");
            this.fire(SMEvent.ANDROID_AUTO_SOUND);
        }
    }

    static void screenShown(boolean bl) {
        PhoneLink link = instance;
        if (link != null) {
            link.send("SHOWN " + (bl ? 1 : 0));
            if (bl && !link.session && !link.fault) {
                link.log("Android Auto's screen without a session, leaving it (SM event " + SMEvent.ANDROID_AUTO_END + ")");
                link.fire(SMEvent.ANDROID_AUTO_END);
            }
        }
    }

    public static void position(int n, int n2, int n3, int n4, int n5) {
        if (n == 0 && n2 == 0) {
            return;
        }
        lat = n;
        lon = n2;
        heading = n3;
        posSpeed = n4;
        reliability = n5;
        hasPos = true;
        PhoneLink.post("POS " + n + " " + n2 + " " + n3 + " " + n4 + " " + n5);
    }

    public static void height(int n) {
        height = n;
        hasHeight = true;
        PhoneLink.post("ALT " + n);
    }

    public static void lights(boolean bl) {
        lights = bl ? 1 : 0;
        PhoneLink.post("LIGHT " + lights);
    }

    public static void fuelWarning(boolean bl) {
        lowFuel = bl ? 1 : 0;
        PhoneLink.post("FUEL " + lowFuel);
    }

    public static void driving(boolean bl) {
        driving = bl;
        PhoneLink.post("DRIVE " + (bl ? 1 : 0));
    }

    public static void moving(boolean bl) {
        moving = bl ? 1 : 0;
        PhoneLink.post("MOVING " + moving);
    }

    public static void velocity(int n) {
        if (n != speed) {
            speed = n;
            PhoneLink.post("SPEED " + n);
        }
    }

    static void post(String string) {
        PhoneLink link = instance;
        if (link != null) {
            link.send(string);
        }
    }

    private void sendState() {
        if (hasHeight) {
            this.send("ALT " + height);
        }
        if (hasPos) {
            this.send("POS " + lat + " " + lon + " " + heading + " " + posSpeed + " " + reliability);
        }
        if (lights >= 0) {
            this.send("LIGHT " + lights);
        }
        if (lowFuel >= 0) {
            this.send("FUEL " + lowFuel);
        }
        this.send("DRIVE " + (driving ? 1 : 0));
        if (moving >= 0) {
            this.send("MOVING " + moving);
        }
        if (speed >= 0) {
            this.send("SPEED " + speed);
        }
    }

    static String carModel() {
        int n = SysConst.getSysConst(30);
        int n2 = SysConst.getSysConst(27);
        int n3 = SysConst.getSysConst(49);
        String string = n3 == 1 ? "S" : (n3 == 2 ? "RS" : "A");
        switch (n) {
            case 0:
            case 5: {
                return n3 == 1 ? "S8" : "A8";
            }
            case 1:
            case 6: {
                switch (n2) {
                    case 1: {
                        return string + "6 Avant";
                    }
                    case 4: {
                        return string + "7 Sportback";
                    }
                    case 5: {
                        return "A6 allroad";
                    }
                }
                return string + "6";
            }
            case 2: {
                return "Q7";
            }
            case 3: {
                switch (n2) {
                    case 0: {
                        return string + "4";
                    }
                    case 1: {
                        return string + "4 Avant";
                    }
                    case 2: {
                        return string + "5 Cabriolet";
                    }
                    case 3: {
                        return string + "5 Coup\u00e9";
                    }
                    case 4: {
                        return string + "5 Sportback";
                    }
                    case 5: {
                        return "A4 allroad";
                    }
                }
                return null;
            }
            case 4: {
                return n3 == 1 ? "SQ5" : "Q5";
            }
            case 7: {
                switch (n2) {
                    case 2: {
                        return string + "3 Cabriolet";
                    }
                    case 4: {
                        return string + "3 Sportback";
                    }
                }
                return string + "3";
            }
            case 8: {
                return (n3 == 1 ? "S1" : "A1") + (n2 == 4 ? " Sportback" : "");
            }
            case 9: {
                return n3 == 1 ? "TTS" : (n3 == 2 ? "TT RS" : "TT");
            }
        }
        return null;
    }

    private void sendCar() {
        String string = PhoneLink.carModel();
        this.send("CAR " + (SysConst.getSysConst(54) == 1 ? 1 : 0) + " " + (string == null ? "" : string));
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
                final Socket socket = serverSocket.accept();
                Thread thread = new Thread("PhoneLinkClient"){

                    public void run() {
                        PhoneLink.this.serve(socket);
                    }
                };
                thread.setDaemon(true);
                thread.start();
            }
            catch (Throwable throwable) {
                this.log("accept failed: " + throwable);
                PhoneLink.sleep(1000L);
            }
        }
    }

    private void serve(Socket socket) {
        boolean taken;
        synchronized (this) {
            taken = this.client != null;
            if (taken) {
                this.parked.addElement(this.client);
            }
            this.client = socket;
        }
        this.log(taken ? "another daemon connected, the idle one is parked" : "aad connected");
        if (taken) {
            this.clientEnd();
        }
        try {
            socket.setTcpNoDelay(true);
        }
        catch (Throwable throwable) {
            this.log("no TCP_NODELAY: " + throwable);
        }
        off = new File(OFF_FILE).exists();
        if (off) {
            this.log("android auto off, QUIT");
            this.send("QUIT");
        }
        this.sendCar();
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
                if (this.client == socket) {
                    this.command(new String(byteArrayOutputStream.toByteArray(), "UTF-8").trim());
                }
                byteArrayOutputStream.reset();
            }
        }
        catch (Throwable throwable) {
            this.log("read failed: " + throwable);
        }
        Vector waiting = new Vector();
        synchronized (this) {
            if (this.client == socket) {
                this.client = null;
                waiting.addAll(this.parked);
                this.parked.removeAllElements();
            } else {
                this.parked.removeElement(socket);
            }
            taken = this.client == null;
        }
        if (taken) {
            this.clientEnd();
        }
        waiting.addElement(socket);
        for (int i = 0; i < waiting.size(); ++i) {
            try {
                ((Socket)waiting.elementAt(i)).close();
            }
            catch (Throwable throwable) {
            }
        }
        this.log("aad disconnected");
    }

    public static String phone() {
        return phone;
    }

    public static String name() {
        PhoneLink link = instance;
        return link != null && link.session ? phone : NAME;
    }

    static boolean isName(String string) {
        return string.equals(NAME) || string.equals(ANDROID_AUTO) || string.equals(phone);
    }

    private void clientEnd() {
        PhoneLink.later(new Runnable(){

            public void run() {
                PhoneLink.this.sessionEnd();
                phone = ANDROID_AUTO;
            }
        });
        this.amReleaseAll();
    }

    private void command(String string) {
        if (string.startsWith("NAV") || string.startsWith("AAB ")) {
            final String string3 = string;
            PhoneLink.later(new Runnable(){

                public void run() {
                    if (string3.startsWith("NAV")) {
                        PhoneLink.this.navCommand(string3);
                    } else {
                        PhoneLink.this.mediaCommand(string3);
                    }
                }
            });
            return;
        }
        if (string.startsWith("AM ")) {
            this.log(string);
            this.amCommand(string);
            return;
        }
        final String string2 = string;
        PhoneLink.later(new Runnable(){

            public void run() {
                PhoneLink.this.handle(string2);
            }
        });
    }

    private void handle(String string) {
        this.log(string);
        if (off && (string.equals("SESSION 1") || string.equals("SHOW") || string.equals("SRC 1"))) {
            this.log("Android Auto is switched off, " + string + " ignored");
            if (string.equals("SRC 1")) {
                this.send("SRC FAIL");
            }
            return;
        }
        if (string.equals("SESSION 1")) {
            this.session = true;
            this.fault = false;
            PhoneLinkWait.fault(null);
            this.browse = true;
            this.listWanted = false;
        } else if (string.equals("VIDEO 1")) {
            PhoneLinkScreen.pictured(true);
        } else if (string.equals("SESSION 0")) {
            this.sessionEnd();
        } else if (string.equals("WAIT 1") || string.equals("WAIT 0")) {
            SourceController.phoneAwaited(string.equals("WAIT 1"));
        } else if (string.equals("SRC 1")) {
            SourceController.phoneMedia(true);
        } else if (string.equals("SRC 0")) {
            SourceController.phoneMedia(false);
        } else if (string.equals("PLAYS")) {
            SourceController.playerPlays();
        } else if (string.equals("SHOW")) {
            this.show();
        } else if (string.equals("HIDE")) {
            this.hide();
        } else if (string.startsWith("PHONE ")) {
            phone = string.substring(6);
        } else if (string.startsWith("FAULT ")) {
            this.fault = true;
            PhoneLinkWait.fault(string.substring(6));
            this.show();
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
            if (clusterService.isRgActive()) {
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
        if (c == 'N') {
            int n3 = 117;
            try {
                n3 = ClusterService.getInstance().getVoiceConnection();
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
        this.held.removeElement(new Integer(n));
        this.amEvent("AM STOP " + n);
    }

    public void pauseConnection(int n) {
        this.amEvent("AM PAUSE " + n);
    }

    public void startConnection(int n) {
        this.amEvent("AM START " + n);
    }

    public void errorConnection(int n, int n2) {
        this.held.removeElement(new Integer(n));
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

    private void show() {
        if (!this.session && !this.fault || this.entered) {
            return;
        }
        this.log("showing Android Auto (SM event " + SMEvent.ANDROID_AUTO_SHOW + ")");
        this.send("SHOWN 1");
        PhoneLinkScreen.prewarm();
        this.fire(SMEvent.ANDROID_AUTO_SHOW);
    }

    private void hide() {
        if (!this.entered) {
            return;
        }
        this.log("leaving Android Auto (SM event " + SMEvent.ANDROID_AUTO_HIDE + ")");
        this.fire(SMEvent.ANDROID_AUTO_HIDE);
    }

    private void sessionEnd() {
        SourceController.phoneAwaited(false);
        boolean bl = this.session;
        this.session = false;
        this.fault = false;
        this.litKey = 0;
        PhoneLinkScreen.ended();
        this.browse = true;
        this.listWanted = false;
        this.pending = null;
        this.keyTimer.cancel();
        this.pttDown = false;
        PhoneLinkClusterScreen.reset();
        this.navEnd();
        PhoneLinkClusterScreen.refresh();
        PhoneLinkWait.fault(null);
        if (bl || this.entered) {
            this.log("session over" + (this.entered ? ", leaving Android Auto (SM event " + SMEvent.ANDROID_AUTO_END + ")" : ""));
        }
        if (this.entered) {
            this.fire(SMEvent.ANDROID_AUTO_END);
        }
    }

    private void send(String string) {
        Socket socket = this.client;
        if (socket == null) {
            return;
        }
        try {
            synchronized (socket) {
                socket.getOutputStream().write((string + "\n").getBytes("UTF-8"));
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

    private void log(String string) {
        synchronized (this.logLock) {
            this.write(string);
        }
    }

    private void write(String string) {
        try {
            if (this.log == null) {
                this.log = new FileOutputStream("/tmp/aa-hmi.log", true);
            }
            byte[] byArray = (System.currentTimeMillis() + " " + string + "\n").getBytes();
            this.log.write(byArray);
            this.log.flush();
            this.trail(byArray);
        }
        catch (Throwable throwable) {
        }
    }

    private void trail(byte[] byArray) {
        try {
            if (!this.trailChecked) {
                this.trailChecked = true;
                if (new File(TRAIL_SWITCH).exists()) {
                    this.trailLen = new File(TRAIL_FILE).length();
                    this.trail = new FileOutputStream(TRAIL_FILE, true);
                }
            }
            if (this.trail == null) {
                return;
            }
            if (this.trailLen + (long)byArray.length > TRAIL_MAX) {
                this.trail.close();
                File file = new File(TRAIL_OLD);
                file.delete();
                new File(TRAIL_FILE).renameTo(file);
                this.trail = new FileOutputStream(TRAIL_FILE);
                this.trailLen = 0L;
            }
            this.trail.write(byArray);
            this.trailLen += (long)byArray.length;
            this.trail.getFD().sync();
        }
        catch (Throwable throwable) {
        }
    }
}
