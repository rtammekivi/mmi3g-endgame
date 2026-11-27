/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.settings.app.bluetooth;

import de.audi.atip.log.LogChannel;
import de.audi.atip.storage.StorageManager;
import de.audi.atip.sysapp.SysConst;

public class BluetoothStorage {
    private static final int NAMESPACE = 1846283667;
    private static final int DIR_ROOT = 0;
    private static final int[] AUTO_DISCOVERABLE = new int[]{1846283667, 0, 0};
    private static final int[] SPEED_THRESHOLD_DISABLE_ENABLE = new int[]{4, 0, 0, 0, 0, 0, 2, 1};
    private static final int DEFAULT_DISCOVERABILITY_EU = 2;
    private static final int DEFAULT_DISCOVERABILITY_NAR = 1;
    private final StorageManager storage;
    private final LogChannel logCh;
    private int autoDiscoverabilityCache;
    private boolean storedAutoDiscoverabilityRead = false;

    public BluetoothStorage(StorageManager storageManager, LogChannel logChannel) {
        this.storage = storageManager;
        this.logCh = logChannel;
    }

    int getDiscoverabilityActive() {
        if (this.storedAutoDiscoverabilityRead) {
            this.logCh.log(10000000, 721586);
            return this.autoDiscoverabilityCache;
        }
        try {
            int n = this.storage.getInt(AUTO_DISCOVERABLE, BluetoothStorage.getDefaultDiscoverability(this.logCh));
            this.logCh.log(10000000, 721587, (long)n);
            this.autoDiscoverabilityCache = n;
            this.storedAutoDiscoverabilityRead = true;
            return n;
        }
        catch (Exception exception) {
            this.logCh.log(10000, 721588, (Throwable)exception);
            return BluetoothStorage.getDefaultDiscoverability(this.logCh);
        }
    }

    public static int getDefaultDiscoverability(LogChannel logChannel) {
        logChannel.log(10000000, "[BluetoothStorage#getDefaultDiscoverability] Called. ");
        if (SysConst.getSysConst(29) == 1) {
            logChannel.log(10000000, "[BluetoothStorage#getDefaultDiscoverability] NAR version, return '%1'.", 1L);
            return 1;
        }
        logChannel.log(10000000, "[BluetoothStorage#getDefaultDiscoverability] Not NAR version, return '%1'.", 2L);
        return 2;
    }

    boolean isSpeedThresholdReactionEnabled() {
        try {
            int n = this.storage.getInt(SPEED_THRESHOLD_DISABLE_ENABLE, -1);
            this.logCh.log(10000000, 721589, (long)n);
            if (n == 0) {
                this.logCh.log(10000000, 721590);
                return false;
            }
            this.logCh.log(10000000, 721591);
            return true;
        }
        catch (Exception exception) {
            this.logCh.log(10000, 721592, (Throwable)exception);
            return true;
        }
    }

    void saveDiscoverabilityMode(int n) {
        if (this.autoDiscoverabilityCache == n) {
            this.logCh.log(10000000, 721593);
            return;
        }
        try {
            this.logCh.log(10000000, 721594, (long)n);
            this.storage.setInt(AUTO_DISCOVERABLE, n);
            this.storage.flush();
            this.autoDiscoverabilityCache = n;
        }
        catch (Exception exception) {
            this.logCh.log(10000, 721595, (Throwable)exception);
        }
    }
}

