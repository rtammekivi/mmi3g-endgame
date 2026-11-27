/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app.video.setup;

import de.audi.atip.storage.NodeNotFoundException;
import de.audi.atip.storage.StorageManager;
import de.audi.atip.storage.StorageUtils;
import de.audi.atip.storage.ValueMissingException;
import de.audi.tghu.media.app.Logger;
import de.audi.tghu.media.app.MediaStorage;

public class DVDStorage {
    private static String LABEL = "[MC Video] DVDStorage";
    public static String DEFAULT_PM_PASSWORD = "1234";
    public static int DEFAULT_PM_LEVEL = 0;
    private static final int[] ADDRESS_VIDEO = StorageUtils.append(MediaStorage.ROOT_NODE_CONTENT, 4);
    private static final int[] ADDRESS_CHILDLOCK_PASSWORD = StorageUtils.append(ADDRESS_VIDEO, 0);
    private static final int[] ADDRESS_CHILDLOCK_LEVEL = StorageUtils.append(ADDRESS_VIDEO, 1);
    private static final int[] ADDRESS_VIDEO_FORMAT = StorageUtils.append(ADDRESS_VIDEO, 2);
    private final StorageManager storage;
    private final Logger logger;

    DVDStorage(StorageManager storageManager, Logger logger) {
        this.storage = storageManager;
        this.logger = logger;
    }

    String loadChildlockPassword() {
        return this.load(ADDRESS_CHILDLOCK_PASSWORD, DEFAULT_PM_PASSWORD, "loadChildlockPassword");
    }

    void saveChildlockPassword(String string) {
        try {
            this.logger.main.log(10000000, 132426, (Object)LABEL, (Object)string);
            this.storage.setString(ADDRESS_CHILDLOCK_PASSWORD, string);
            this.storage.flush();
        }
        catch (Exception exception) {
            this.logger.main.log(10000, 132427, (Object)LABEL, (Object)string, (Throwable)exception);
        }
    }

    int loadChildlockLevel() {
        return this.load(ADDRESS_CHILDLOCK_LEVEL, DEFAULT_PM_LEVEL, "loadChildlockLevel");
    }

    void saveChildlockLevel(int n) {
        this.save(ADDRESS_CHILDLOCK_LEVEL, n, "saveChildlockLevel");
    }

    int loadVideoFormat() {
        return this.load(ADDRESS_VIDEO_FORMAT, 5, "saveVideoFormat");
    }

    void saveVideoFormat(int n) {
        this.save(ADDRESS_VIDEO_FORMAT, n, "saveVideoFormat");
    }

    private int load(int[] nArray, int n, String string) {
        int n2 = n;
        try {
            n2 = this.storage.getInt(nArray);
            this.logger.main.log(10000000, "%1.%2() --> %3", (Object)LABEL, (Object)string, (long)n2);
        }
        catch (ValueMissingException valueMissingException) {
            this.logger.main.log(1000000, "%1.%2() --> %3 (ValueMissingException)", (Object)string, (long)n2);
        }
        catch (NodeNotFoundException nodeNotFoundException) {
            this.logger.main.log(1000000, "%1.%2() --> %3 (NodeNotFoundException)", (Object)string, (long)n2);
        }
        catch (Exception exception) {
            this.logger.main.log(10000, "%1.%2() failed! --> %3", (Object)LABEL, (Object)string, (long)n2, (Throwable)exception);
        }
        return n2;
    }

    private void save(int[] nArray, int n, String string) {
        try {
            this.logger.main.log(10000000, 132430, (Object)LABEL, (Object)string, (long)n);
            this.storage.setInt(nArray, n);
        }
        catch (Exception exception) {
            this.logger.main.log(10000, 132431, (Object)LABEL, (Object)string, (long)n, (Throwable)exception);
        }
    }

    private String load(int[] nArray, String string, String string2) {
        String string3 = string;
        try {
            string3 = this.storage.getString(nArray);
            this.logger.main.log(10000000, "%1.%2() --> %3", (Object)LABEL, (Object)string2, (Object)string3);
        }
        catch (ValueMissingException valueMissingException) {
            this.logger.main.log(1000000, "%1.%2() --> %3 (ValueMissingException)", (Object)string2, (Object)string3);
        }
        catch (NodeNotFoundException nodeNotFoundException) {
            this.logger.main.log(1000000, "%1.%2() --> %3 (NodeNotFoundException)", (Object)string2, (Object)string3);
        }
        catch (Exception exception) {
            this.logger.main.log(10000, "%1.%2() failed! --> %3", (Object)LABEL, (Object)string2, (Object)string3, (Throwable)exception);
        }
        return string3;
    }
}

