/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.power;

import de.audi.atip.base.Framework;
import de.audi.atip.metrics.DateMetric;
import de.audi.atip.power.PowerStatistics;
import de.audi.atip.storage.MissingStorageProviderException;
import de.audi.atip.storage.StorageManager;
import de.audi.atip.storage.StorageUtils;
import de.audi.tghu.power.PowerManagerImpl;

public class PowerStatisticsHandler
implements PowerStatistics {
    private static final int NAMESPACE = StorageUtils.getNamespaceHash("de.audi.tghu.power");
    private static final int POWER_MGR = 1;
    private static final int POWER_STATISTICS = 0;
    private static final int[] POWER_BOOTCOUNT = new int[]{NAMESPACE, 1, 0, 0};
    private int lastState = 3;
    private int preOnState = 0;
    private int shutdownEvent = -1;
    private int wakeupEvent = -1;
    private long bootcount = 0L;
    private long boottime = -1L;

    public PowerStatisticsHandler() {
        this.storeBootCount(this.loadBootCount() + 1L);
    }

    public void calculateBootTime() {
        long l = (long)((DateMetric)Framework.getSysApp().getClock().getMetric()).getValue();
        long l2 = System.currentTimeMillis() - PowerManagerImpl.timeStamp;
        this.boottime = l - l2;
    }

    public long getBootcount() {
        return this.bootcount;
    }

    public long getBoottime() {
        if (this.boottime == -1L) {
            this.calculateBootTime();
        }
        return this.boottime;
    }

    public int getLastState() {
        return this.lastState;
    }

    public int getPreOnState() {
        return this.preOnState;
    }

    public int getShutdownEvent() {
        return this.shutdownEvent;
    }

    public int getWakeupEvent() {
        return this.wakeupEvent;
    }

    void setPowerState(int n) {
        if (n != 1) {
            this.preOnState = n;
        }
        this.lastState = n;
    }

    void setShutdownEvent(int n) {
        this.shutdownEvent = n;
    }

    void setWakeupEvent(int n) {
        this.wakeupEvent = n;
    }

    private long loadBootCount() {
        if (!Framework.getStartupManager().isDownloadActive()) {
            try {
                StorageManager storageManager = Framework.getStorageManager();
                this.bootcount = storageManager.getLong(POWER_BOOTCOUNT, 0L);
            }
            catch (MissingStorageProviderException missingStorageProviderException) {
                return 0L;
            }
        }
        return this.bootcount;
    }

    private void storeBootCount(long l) {
        this.bootcount = l;
        if (!Framework.getStartupManager().isDownloadActive()) {
            try {
                StorageManager storageManager = Framework.getStorageManager();
                storageManager.setLong(POWER_BOOTCOUNT, this.bootcount);
                Framework.getErrorManager().setSessionId(1000000 + (int)this.bootcount);
            }
            catch (MissingStorageProviderException missingStorageProviderException) {
                return;
            }
        }
    }
}

