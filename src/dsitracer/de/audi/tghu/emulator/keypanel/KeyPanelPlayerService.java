/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.emulator.keypanel;

import de.audi.tghu.emulator.DSIBaseAdapter;
import de.audi.tghu.emulator.PlayerRunnable;
import de.audi.tghu.emulator.keypanel.DSIKeyPanelPlayerAdapter;
import de.audi.tghu.emulator.keypanel.KeyPanelPlayer;
import java.io.File;
import java.io.PrintWriter;
import java.io.StringWriter;

public class KeyPanelPlayerService
implements PlayerRunnable {
    private static final String DEFAULT_FILE = "/mnt/hdisk/etc/keypanel.rec";
    private static final String PROP_SRC_FILE = "srcFile";
    private static final String PROP_PREPARE_FILE = "prepareFile";
    private static final String PROP_START_DELAY = "startDelay";
    private static final String PROP_PLAY_SPEED = "playSpeed";
    private static final String PROP_USE_BUFFER = "bufferSrcFile";
    private static final long START_DELAY = 90000L;
    private KeyPanelPlayer player;
    private String fileName;
    private String prepareFileName;
    private long startDelay;

    public void setAdapter(DSIBaseAdapter dSIBaseAdapter) {
        Object object = dSIBaseAdapter.getConfigProperty(PROP_PREPARE_FILE);
        if (object != null && object instanceof String && ((String)object).length() > 0) {
            this.prepareFileName = (String)object;
        }
        object = dSIBaseAdapter.getConfigProperty(PROP_SRC_FILE);
        if (object != null && object instanceof String && ((String)object).length() > 0) {
            this.fileName = (String)object;
        }
        object = dSIBaseAdapter.getConfigProperty(PROP_START_DELAY);
        if (object != null && object instanceof String) {
            try {
                long l = Long.parseLong((String)object);
                if (l > 0L) {
                    this.startDelay = l;
                }
            }
            catch (Exception exception) {
                // empty catch block
            }
        }
        double d = 1.0;
        object = dSIBaseAdapter.getConfigProperty(PROP_PLAY_SPEED);
        if (object != null && object instanceof String) {
            try {
                d = Double.parseDouble((String)object);
            }
            catch (Exception exception) {
                // empty catch block
            }
        }
        boolean bl = KeyPanelPlayerService.toBoolean(dSIBaseAdapter.getConfigProperty(PROP_USE_BUFFER), false);
        this.player = new KeyPanelPlayer((DSIKeyPanelPlayerAdapter)dSIBaseAdapter, d, bl);
    }

    public KeyPanelPlayerService() {
        this.fileName = DEFAULT_FILE;
        this.startDelay = 90000L;
        this.prepareFileName = null;
    }

    public KeyPanelPlayerService(DSIKeyPanelPlayerAdapter dSIKeyPanelPlayerAdapter, String string, long l, String string2, boolean bl) {
        this.player = new KeyPanelPlayer(dSIKeyPanelPlayerAdapter, 1.0, bl);
        this.fileName = string;
        this.startDelay = l;
        this.prepareFileName = string2;
    }

    public KeyPanelPlayerService(DSIKeyPanelPlayerAdapter dSIKeyPanelPlayerAdapter) {
        this(dSIKeyPanelPlayerAdapter, DEFAULT_FILE, 90000L, null, false);
    }

    public void run() {
        try {
            Thread.sleep(this.startDelay);
        }
        catch (InterruptedException interruptedException) {
            // empty catch block
        }
        File file = this.prepareFileName == null ? null : new File(this.prepareFileName);
        File file2 = new File(this.fileName);
        System.out.println("=====[KeyPanelPlayerService running] waiting for file: " + file2.getPath());
        try {
            KeyPanelPlayerService.waitForFile(file2);
            if (file2.exists()) {
                this.player.play(file, file2);
            }
        }
        catch (Throwable throwable) {
            StringWriter stringWriter = new StringWriter(60);
            PrintWriter printWriter = new PrintWriter(stringWriter);
            printWriter.print("=====[KeyPanelPlayerService] ERROR - ");
            if (throwable != null) {
                throwable.printStackTrace(printWriter);
            }
            printWriter.flush();
            String string = stringWriter.toString();
            printWriter.close();
            System.err.println(string);
        }
    }

    public static void waitForFile(File file) {
        while (true) {
            if (file.exists() && file.canRead()) {
                break;
            }
            try {
                Thread.sleep(5000L);
            }
            catch (InterruptedException interruptedException) {}
        }
    }

    static boolean toBoolean(Object object, boolean bl) {
        if (object == null || !(object instanceof String)) {
            return bl;
        }
        String string = ((String)object).trim();
        if ("true".equalsIgnoreCase(string)) {
            return true;
        }
        if ("false".equalsIgnoreCase(string)) {
            return false;
        }
        return bl;
    }
}

