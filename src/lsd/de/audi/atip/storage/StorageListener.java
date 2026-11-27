/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.storage;

public interface StorageListener {
    public void dataWritten(int[] var1);

    public void dataDeleted(int[] var1);

    public void attributesChanged(int[] var1);

    public void nodeAdded(int[] var1);

    public void nodeRemoved(int[] var1);
}

