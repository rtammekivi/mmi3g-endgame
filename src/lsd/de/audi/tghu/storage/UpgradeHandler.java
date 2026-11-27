/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.storage;

import de.audi.atip.base.Framework;
import de.audi.atip.log.LogChannel;
import de.audi.atip.storage.NoSuchDataException;
import de.audi.atip.storage.NodeNotFoundException;
import de.audi.atip.storage.ValueMissingException;

public class UpgradeHandler {
    private static final int[] VERSION_PATH = new int[]{256, 3, 1};
    private static final int SYS_TYPE_3G = 0;
    private static final int SYS_TYPE_3G_PLUS = 65536;
    private static final int SYS_TYPE_MASK = 65536;
    private static final int VERSION_ROLLOUT = 1;
    private static final int VERSION_D4 = 1;
    private static final int CURRENT_VERSION = 1;
    private static final int DEFAULT_VERSION = 0;
    private static final String LOG_UPGRADE = "Fw.Storage.Upgrade";
    static LogChannel log = Framework.getLogChannel("Fw.Storage.Upgrade");

    static int readVersion() throws NoSuchDataException {
        try {
            return Framework.getStorageManager().getInt(VERSION_PATH);
        }
        catch (NodeNotFoundException nodeNotFoundException) {
            return 0;
        }
        catch (ValueMissingException valueMissingException) {
            return 0;
        }
    }

    static void writeVersion(int n) {
        Framework.getStorageManager().setInt(VERSION_PATH, n);
    }

    static void writeCurrentVersion() {
        UpgradeHandler.writeVersion(1);
        Framework.getStorageManager().flush();
    }

    static int getSysType(int n) {
        return n & 0x10000;
    }

    static int getVersionOnly(int n) {
        return n & ~n;
    }

    static void upgrade_to_ROLLOUT() {
        log.log(1000, "Upgrading to %1", 1L);
        UpgradeHandler.writeVersion(1);
    }

    static void doVersionUpgrade3G(int n) {
        log.log(1000, "Upgrading 3G from %1 to %2", (long)UpgradeHandler.getVersionOnly(n), 1L);
        if (UpgradeHandler.getVersionOnly(n) < 1) {
            log.log(1000, "Upgrading from %1 to %2", (long)UpgradeHandler.getVersionOnly(n), 1L);
            UpgradeHandler.upgrade_to_ROLLOUT();
        }
    }

    static void doVersionUpgrade3GPlus(int n) {
        log.log(1000, "Upgrading 3G+ from %1 to %2", (long)UpgradeHandler.getVersionOnly(n), 1L);
    }

    public static boolean checkVersionUpdate() {
        try {
            int n = UpgradeHandler.readVersion();
            if (n != 1) {
                if (UpgradeHandler.getSysType(n) != UpgradeHandler.getSysType(1)) {
                    log.log(1000, "This is a cross version update! Please reinitialize persistence db!");
                    return false;
                }
                if (n > 1) {
                    log.log(1000, "This is a downgrade! Please reinitialize persistence db!");
                    return false;
                }
                if (UpgradeHandler.getSysType(1) == 0) {
                    UpgradeHandler.doVersionUpgrade3G(n);
                } else if (UpgradeHandler.getSysType(1) == 65536) {
                    UpgradeHandler.doVersionUpgrade3GPlus(n);
                }
                UpgradeHandler.writeCurrentVersion();
                return true;
            }
        }
        catch (NoSuchDataException noSuchDataException) {
            log.log(10000, "Cannot read current Persistence Version! No version upgrade is done!");
        }
        return false;
    }
}

