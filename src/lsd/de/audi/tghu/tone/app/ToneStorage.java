/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.tone.app;

import de.audi.atip.storage.StorageManager;
import de.audi.atip.sysapp.SysConst;
import de.audi.tghu.tone.app.Logger;

public class ToneStorage {
    private final Logger logger;

    ToneStorage(StorageManager storageManager, Logger logger) {
        this.logger = logger;
    }

    int getVehicleDerivat() {
        int n = SysConst.getSysConst(27);
        this.logger.app.log(10000000, 655409, (long)n);
        return n;
    }
}

