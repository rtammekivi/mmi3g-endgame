/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.dsitrace.appender;

import de.audi.tghu.dsitrace.TraceServerLog;
import de.audi.tghu.dsitrace.appender.DirectoryScanner;
import java.io.File;

public abstract class FileWatchdog
extends Thread {
    public static final long DEFAULT_DELAY = 5000L;
    protected String filename;
    private int existing = -1;
    protected String path;
    protected long delay = 5000L;
    private boolean interrupted = false;

    protected FileWatchdog(String string) {
        this.filename = string;
        this.setDaemon(true);
        this.checkAndConfigure();
    }

    public void setDelay(long l) {
        this.delay = l;
    }

    protected abstract void doOnInsert();

    protected abstract void doOnExit();

    protected void checkAndConfigure() {
        boolean bl;
        try {
            this.path = FileWatchdog.getSDCardPath(this.filename);
            bl = this.path != null;
        }
        catch (SecurityException securityException) {
            TraceServerLog.warn("FileWatchdog - Was not allowed to read check file existance, file:[" + this.filename + "].");
            this.interrupted = true;
            return;
        }
        if (this.existing == -1) {
            this.existing = bl ? 1 : 0;
        } else if (this.existing == 0 && bl) {
            this.doOnInsert();
            this.existing = 1;
        } else if (this.existing == 1 && !bl) {
            this.doOnExit();
            this.existing = 0;
        }
    }

    public void run() {
        while (!this.interrupted) {
            try {
                Thread.sleep(this.delay);
            }
            catch (InterruptedException interruptedException) {
                // empty catch block
            }
            this.checkAndConfigure();
        }
    }

    public void halt() {
        this.interrupted = true;
    }

    static String getSDCardPath(String string) {
        DirectoryScanner directoryScanner = new DirectoryScanner();
        directoryScanner.setBasedir("/mnt");
        directoryScanner.setCaseSensitive(true);
        directoryScanner.setIncludes(new String[]{string});
        directoryScanner.setExcludes(new String[0]);
        directoryScanner.scan();
        String[] stringArray = directoryScanner.getIncludedFiles();
        if (stringArray.length > 0) {
            String string2 = stringArray[0];
            File file = new File(directoryScanner.getBasedir(), string2);
            String string3 = file.getAbsolutePath();
            string3 = string3.replace('\\', '/');
            int n = string3.lastIndexOf(47);
            return string3.substring(0, n);
        }
        return null;
    }
}

