/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app.display;

import de.audi.atip.storage.StorageManager;
import de.audi.atip.storage.StorageUtils;
import de.audi.tghu.media.app.Logger;
import de.audi.tghu.media.app.MediaStorage;

public class DisplayStorage {
    private static final byte DEFAULT_VALUE = 0;
    private static final byte NODE_COLOR = 0;
    private static final byte NODE_CONTRAST = 1;
    private static final byte NODE_BRIGHTNESS = 2;
    private static final byte NODE_TINT = 3;
    private final Logger logger;
    private final StorageManager storage;

    DisplayStorage(Logger logger, MediaStorage mediaStorage) {
        this.logger = logger;
        this.storage = mediaStorage.getStorageManager();
    }

    void flush() {
        this.storage.flush();
    }

    int loadColor(byte by) {
        return this.load(by, (byte)0);
    }

    void saveColor(byte by, int n) {
        this.logger.display.log(10000000, 131822, (long)by, (long)n);
        this.save(by, (byte)0, n);
    }

    void removeColor(byte by) throws Exception {
        this.setToDefault(by, (byte)0);
    }

    int loadContrast(byte by) {
        return this.load(by, (byte)1);
    }

    void saveContrast(byte by, int n) {
        this.logger.display.log(10000000, 131823, (long)by, (long)n);
        this.save(by, (byte)1, n);
    }

    void removeContrast(byte by) throws Exception {
        this.setToDefault(by, (byte)1);
    }

    int loadBrightness(byte by) {
        return this.load(by, (byte)2);
    }

    void saveBrightness(byte by, int n) {
        this.logger.display.log(10000000, 131824, (long)by, (long)n);
        this.save(by, (byte)2, n);
    }

    void removeBrightness(byte by) throws Exception {
        this.setToDefault(by, (byte)2);
    }

    int loadTint(byte by) {
        return this.load(by, (byte)3);
    }

    void saveTint(byte by, int n) {
        this.logger.display.log(10000000, 131825, (long)by, (long)n);
        this.save(by, (byte)3, n);
    }

    void removeTint(byte by) throws Exception {
        this.setToDefault(by, (byte)3);
    }

    private int load(byte by, byte by2) {
        try {
            int[] nArray = this.buildAddress(by, by2);
            int n = this.storage.getInt(nArray, 0);
            this.logger.display.log(10000000, 131826, (long)by, (long)by2, (long)n);
            return n;
        }
        catch (Exception exception) {
            this.logger.display.log(10000, 131827, (long)by, (long)by2, (Throwable)exception);
            return 0;
        }
    }

    private void save(byte by, byte by2, int n) {
        try {
            int[] nArray = this.buildAddress(by, by2);
            this.storage.setInt(nArray, n);
        }
        catch (Exception exception) {
            this.logger.display.log(10000, 131828, (long)by, (long)by2, (long)n, (Throwable)exception);
        }
    }

    private int[] buildAddress(byte by, byte by2) {
        return StorageUtils.append(MediaStorage.ROOT_NODE_DISPLAY, by, by2);
    }

    private void setToDefault(byte by, byte by2) throws Exception {
        int[] nArray = this.buildAddress(by, by2);
        this.storage.setInt(nArray, 0);
    }
}

