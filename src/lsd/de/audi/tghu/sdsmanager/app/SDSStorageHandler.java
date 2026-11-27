/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.sdsmanager.app;

import de.audi.atip.log.LogChannel;
import de.audi.atip.storage.StorageManager;
import de.audi.atip.storage.StorageUtils;

public class SDSStorageHandler {
    private static final int NAMESPACE = StorageUtils.getNamespaceHash("de.audi.tghu.sdsmanager.app");
    private static final int SETUP_DIR = 1;
    private static final int BEEP_ON_DIR = 1;
    private static final int EXPERT_DIR = 2;
    private static final int QUICK_DIR = 3;
    private static final int[] PATH_BEEP_ON = new int[]{NAMESPACE, 1, 1, 1};
    private static final int[] PATH_EXPERT_MODE = new int[]{NAMESPACE, 1, 2, 1};
    private static final int[] PATH_QUICK_MODE = new int[]{NAMESPACE, 1, 3, 1};
    private LogChannel lc;
    private StorageManager storageManager;

    SDSStorageHandler(LogChannel logChannel, StorageManager storageManager) {
        this.lc = logChannel;
        this.storageManager = storageManager;
        this.lc.log(10000000, 0x140001);
    }

    boolean loadBeepOn() {
        try {
            boolean bl = this.storageManager.getBoolean(PATH_BEEP_ON, true);
            this.lc.log(10000000, 1310722, bl);
            return bl;
        }
        catch (Exception exception) {
            this.lc.log(10000, 1310723, (Throwable)exception);
            return true;
        }
    }

    void storeBeepOn(boolean bl) {
        try {
            this.lc.log(10000000, 0x140004, bl);
            this.storageManager.setBoolean(PATH_BEEP_ON, bl);
        }
        catch (Exception exception) {
            this.lc.log(10000, 1310725, (Throwable)exception);
        }
    }

    boolean loadExpertMode() {
        try {
            boolean bl = this.storageManager.getBoolean(PATH_EXPERT_MODE, false);
            this.lc.log(10000000, 1310726, bl);
            return bl;
        }
        catch (Exception exception) {
            this.lc.log(10000, 1310727, (Throwable)exception);
            return false;
        }
    }

    void storeExpertMode(boolean bl) {
        try {
            this.lc.log(10000000, 1310728, bl);
            this.storageManager.setBoolean(PATH_EXPERT_MODE, bl);
        }
        catch (Exception exception) {
            this.lc.log(10000, 1310729, (Throwable)exception);
        }
    }

    boolean loadQuickMode() {
        try {
            boolean bl = this.storageManager.getBoolean(PATH_QUICK_MODE, true);
            this.lc.log(10000000, 1310730, bl);
            return bl;
        }
        catch (Exception exception) {
            this.lc.log(10000, 1310731, (Throwable)exception);
            return true;
        }
    }

    void storeQuickMode(boolean bl) {
        try {
            this.lc.log(10000000, 1310732, bl);
            this.storageManager.setBoolean(PATH_QUICK_MODE, bl);
            this.storageManager.flush();
        }
        catch (Exception exception) {
            this.lc.log(10000, 1310733, (Throwable)exception);
        }
    }
}

