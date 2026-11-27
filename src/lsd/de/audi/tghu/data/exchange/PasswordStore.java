/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.data.exchange;

import de.audi.atip.log.LogChannel;
import de.audi.atip.storage.StorageManager;
import de.audi.atip.storage.StorageUtils;

public class PasswordStore {
    private static final int NAMESPACE = StorageUtils.getNamespaceHash("de.audi.tghu.redengineering.app");
    private static final int[] KEY_PW = new int[]{NAMESPACE, 0, 1};
    private static final String DEFAULT_PW = "MMI3G";
    private final StorageManager storage;
    private final LogChannel lc;

    public PasswordStore(StorageManager storageManager, LogChannel logChannel) {
        this.storage = storageManager;
        this.lc = logChannel;
    }

    public String getPassword() {
        try {
            String string = this.storage.getString(KEY_PW, DEFAULT_PW);
            this.lc.log(10000000, 2032045, (Object)string);
            return string;
        }
        catch (Exception exception) {
            this.lc.log(10000, 2032046, (Object)DEFAULT_PW, (Throwable)exception);
            return DEFAULT_PW;
        }
    }

    public void setPassword(String string) {
        try {
            this.lc.log(10000000, 2032047, (Object)string);
            this.storage.setString(KEY_PW, string);
            this.storage.flush();
        }
        catch (Exception exception) {
            this.lc.log(10000, 2032048, (Object)string, (Throwable)exception);
        }
    }
}

