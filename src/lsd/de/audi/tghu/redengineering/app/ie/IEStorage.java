/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.redengineering.app.ie;

import de.audi.atip.log.LogChannel;
import de.audi.atip.storage.StorageManager;

public class IEStorage {
    private final StorageManager storage;
    private final LogChannel logger;

    public IEStorage(StorageManager storageManager, LogChannel logChannel) {
        this.storage = storageManager;
        this.logger = logChannel;
    }

    public boolean load(int[] nArray, boolean bl, String string) {
        try {
            boolean bl2 = this.storage.getBoolean(nArray, bl);
            this.logger.log(10000000, 1114159, (Object)string, (Object)String.valueOf(bl2));
            return bl2;
        }
        catch (Exception exception) {
            this.logger.log(10000, 0x110030, (Object)string, (Object)String.valueOf(bl));
            return bl;
        }
    }

    public void save(int[] nArray, boolean bl, String string) {
        try {
            this.logger.log(10000000, 0x110031, (Object)string, (Object)String.valueOf(bl));
            this.storage.setBoolean(nArray, bl);
        }
        catch (Exception exception) {
            this.logger.log(10000, 1114162, (Object)string, (Object)String.valueOf(bl), (Throwable)exception);
        }
    }

    public int load(int[] nArray, int n, String string) {
        try {
            int n2 = this.storage.getInt(nArray, n);
            this.logger.log(10000000, 1114159, (Object)string, (long)n2);
            return n2;
        }
        catch (Exception exception) {
            this.logger.log(10000, 0x110030, (Object)string, (long)n);
            return n;
        }
    }

    public long load(int[] nArray, long l, String string) {
        try {
            long l2 = this.storage.getLong(nArray, l);
            this.logger.log(10000000, 1114159, (Object)string, l2);
            return l2;
        }
        catch (Exception exception) {
            this.logger.log(10000, 0x110030, (Object)string, l);
            return l;
        }
    }

    public void save(int[] nArray, int n, String string) {
        try {
            this.logger.log(10000000, 0x110031, (Object)string, (long)n);
            this.storage.setInt(nArray, n);
        }
        catch (Exception exception) {
            this.logger.log(10000, 1114162, (Object)string, (long)n, (Throwable)exception);
        }
    }

    public void save(int[] nArray, long l, String string) {
        try {
            this.logger.log(10000000, 0x110031, (Object)string, l);
            this.storage.setLong(nArray, l);
        }
        catch (Exception exception) {
            this.logger.log(10000, 1114162, (Object)string, l, (Throwable)exception);
        }
    }

    public int[] load(int[] nArray, int[] nArray2, String string) {
        try {
            int[] nArray3 = this.storage.getIntArray(nArray, nArray2);
            this.logger.log(10000000, 1114159, (Object)string, (Object)nArray3);
            return nArray3;
        }
        catch (Exception exception) {
            this.logger.log(10000, 0x110030, (Object)string, (Object)nArray2);
            return nArray2;
        }
    }

    public void save(int[] nArray, int[] nArray2, String string) {
        try {
            this.logger.log(10000000, 0x110031, (Object)string, (Object)nArray2);
            this.storage.setIntArray(nArray, nArray2);
        }
        catch (Exception exception) {
            this.logger.log(10000, 1114162, (Object)string, (Object)nArray2, (Throwable)exception);
        }
    }

    public String load(int[] nArray, String string, String string2) {
        try {
            String string3 = (String)this.storage.get(nArray, string);
            this.logger.log(10000000, 0x110033, (Object)string2, (Object)string3);
            return string3;
        }
        catch (Exception exception) {
            this.logger.log(10000, 1114164, (Object)string2, (Object)string);
            return string;
        }
    }

    public String[] load(int[] nArray, String[] stringArray, String string) {
        try {
            String[] stringArray2 = this.storage.getStringArray(nArray, stringArray);
            this.logger.log(10000000, 1114159, (Object)string, (Object)stringArray2);
            return stringArray2;
        }
        catch (Exception exception) {
            this.logger.log(10000, 0x110030, (Object)string, (Object)stringArray);
            return stringArray;
        }
    }

    public void save(int[] nArray, String[] stringArray, String string) {
        try {
            this.logger.log(10000000, 0x110031, (Object)string, (Object)stringArray);
            this.storage.setStringArray(nArray, stringArray);
        }
        catch (Exception exception) {
            this.logger.log(10000, 1114162, (Object)string, (Object)stringArray, (Throwable)exception);
        }
    }

    public Object load(int[] nArray, Object object, String string) {
        try {
            Object object2 = this.storage.get(nArray, object);
            this.logger.log(10000000, 1114159, (Object)string, object2);
            return object2;
        }
        catch (Exception exception) {
            this.logger.log(10000, 0x110030, (Object)string, object);
            return object;
        }
    }

    public void save(int[] nArray, Object object, String string) {
        try {
            this.logger.log(10000000, 0x110031, (Object)string, object);
            this.storage.set(nArray, object);
        }
        catch (Exception exception) {
            this.logger.log(10000, 1114162, (Object)string, object, (Throwable)exception);
        }
    }
}

