/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.car.app;

import de.audi.atip.base.Framework;
import de.audi.atip.storage.NoSuchDataException;
import de.audi.atip.storage.StorageManager;
import de.audi.atip.storage.StorageUtils;
import de.audi.tghu.car.app.CarMenus;

public class CarStorage {
    private static final int NAMESPACE = StorageUtils.getNamespaceHash("de.audi.tghu.car.app");
    private static final int CAR_APP = 6;
    private static final int AIRSUSPENSION_LASTMODE = 1;
    private static final int ACC_ENGINERUNNING_LASTMODE = 2;
    private static final int HCA_AVAILABILITY_LASTMODE = 3;
    private static final int[] AIRSUSPENSION_LASTMODE_ADDRESS = new int[]{NAMESPACE, 6, 1, 1};
    private static final int[] ACC_ENGINERUNNING_LASTMODE_ADDRESS = new int[]{NAMESPACE, 6, 2, 1};
    private static final int[] HCA_AVAILABILITY_LASTMODE_ADDRESS = new int[]{NAMESPACE, 6, 3, 1};
    private static CarMenus carMenus;
    private static StorageManager storageManager;

    public CarStorage(CarMenus carMenus) {
        CarStorage.carMenus = carMenus;
        storageManager = Framework.getStorageManager();
    }

    public static StorageManager getStorageManager() {
        if (storageManager == null) {
            storageManager = Framework.getStorageManager();
        }
        return storageManager;
    }

    public static void storeLastAirSuspensionMode(int n) {
        StorageManager storageManager = CarStorage.getStorageManager();
        if (storageManager == null) {
            CarStorage.carMenus.logChannel.log(10000, 393511);
        } else {
            try {
                storageManager.setInt(AIRSUSPENSION_LASTMODE_ADDRESS, n);
                CarStorage.carMenus.logChannel.log(10000000, 393512);
            }
            catch (NoSuchDataException noSuchDataException) {
                CarStorage.carMenus.logChannel.log(10000, 393513, (Throwable)noSuchDataException);
            }
        }
    }

    public static int loadLastAirSuspensionMode() {
        StorageManager storageManager = CarStorage.getStorageManager();
        int n = -1;
        if (storageManager == null) {
            CarStorage.carMenus.logChannel.log(10000, 393514);
        } else {
            try {
                n = storageManager.getInt(AIRSUSPENSION_LASTMODE_ADDRESS, n);
                CarStorage.carMenus.logChannel.log(10000000, 393515);
            }
            catch (NoSuchDataException noSuchDataException) {
                CarStorage.carMenus.logChannel.log(10000, 393516, (Throwable)noSuchDataException);
            }
        }
        CarStorage.carMenus.logChannel.log(10000000, 393517, (long)n);
        return n;
    }

    public static void storeLastACCEngineRunningMode(boolean bl) {
        StorageManager storageManager = CarStorage.getStorageManager();
        if (storageManager == null) {
            CarStorage.carMenus.logChannel.log(10000, 393518);
        } else {
            try {
                storageManager.setBoolean(ACC_ENGINERUNNING_LASTMODE_ADDRESS, bl);
                CarStorage.carMenus.logChannel.log(10000000, 393519);
            }
            catch (NoSuchDataException noSuchDataException) {
                CarStorage.carMenus.logChannel.log(10000, 393520, (Throwable)noSuchDataException);
            }
        }
    }

    public static boolean loadLastACCEngineRunningMode() {
        StorageManager storageManager = CarStorage.getStorageManager();
        boolean bl = true;
        if (storageManager == null) {
            CarStorage.carMenus.logChannel.log(10000, 393521);
        } else {
            try {
                bl = storageManager.getBoolean(ACC_ENGINERUNNING_LASTMODE_ADDRESS, bl);
                CarStorage.carMenus.logChannel.log(10000000, 393522);
            }
            catch (NoSuchDataException noSuchDataException) {
                CarStorage.carMenus.logChannel.log(10000, 393523, (Throwable)noSuchDataException);
            }
        }
        CarStorage.carMenus.logChannel.log(10000000, 393524, bl);
        return bl;
    }

    public static void storeLastHCAAvailability(int n) {
        StorageManager storageManager = CarStorage.getStorageManager();
        if (storageManager == null) {
            CarStorage.carMenus.logChannel.log(10000, "Storage manager missing; skipping storeLastHCAAvailability");
        } else {
            try {
                storageManager.setInt(HCA_AVAILABILITY_LASTMODE_ADDRESS, n);
                CarStorage.carMenus.logChannel.log(10000000, "lastHCAAvailability persisted.");
            }
            catch (NoSuchDataException noSuchDataException) {
                CarStorage.carMenus.logChannel.log(10000, "Error while storeLastHCAAvailability", (Throwable)noSuchDataException);
            }
        }
    }

    public static int loadLastHCAAvailability() {
        StorageManager storageManager = CarStorage.getStorageManager();
        int n = -1;
        if (storageManager == null) {
            CarStorage.carMenus.logChannel.log(10000, "Storage manager missing; skipping loadLastHCAAvailability");
        } else {
            try {
                n = storageManager.getInt(HCA_AVAILABILITY_LASTMODE_ADDRESS, n);
                CarStorage.carMenus.logChannel.log(10000000, "lastHCAAvailability loaded.");
            }
            catch (NoSuchDataException noSuchDataException) {
                CarStorage.carMenus.logChannel.log(10000, "Error while lastHCAAvailability", (Throwable)noSuchDataException);
            }
        }
        CarStorage.carMenus.logChannel.log(10000000, "lastHCAAvailability loaded: %1", (long)n);
        return n;
    }

    public static void flush() {
        CarStorage.carMenus.logChannel.log(10000000, 393525);
        if (storageManager == null) {
            CarStorage.carMenus.logChannel.log(10000, 393526);
        } else {
            try {
                storageManager.flush();
            }
            catch (NoSuchDataException noSuchDataException) {
                CarStorage.carMenus.logChannel.log(10000, 393527, (Throwable)noSuchDataException);
            }
        }
    }
}

