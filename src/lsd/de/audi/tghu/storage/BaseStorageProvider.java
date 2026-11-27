/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.storage;

import de.audi.atip.storage.StorageListener;
import de.audi.atip.storage.StorageUtils;
import java.util.ArrayList;

public class BaseStorageProvider {
    static final int DATA_WRITTEN = 1;
    static final int ATTRIBUTES_CHANGED = 2;
    static final int NODE_ADDED = 3;
    static final int NODE_REMOVED = 4;
    static final int DATA_DELETED = 5;
    private final ArrayList listenerAddresses = new ArrayList();
    private final ArrayList listeners = new ArrayList();

    void start() {
    }

    void stop() {
        this.listenerAddresses.clear();
        this.listeners.clear();
    }

    public synchronized void addStorageListener(StorageListener storageListener) {
        if (storageListener == null) {
            throw new IllegalArgumentException("listener must not be null!");
        }
        this.listenerAddresses.add(new int[0]);
        this.listeners.add(storageListener);
    }

    public synchronized void addStorageListener(StorageListener storageListener, int[] nArray) {
        if (storageListener == null) {
            throw new IllegalArgumentException("listener must not be null!");
        }
        if (nArray == null) {
            throw new IllegalArgumentException("address must not be null!");
        }
        this.listenerAddresses.add(nArray);
        this.listeners.add(storageListener);
    }

    public synchronized void removeStorageListener(final StorageListener storageListener) {
        boolean b = false;
        int i;
        do {
            i = this.listeners.indexOf(storageListener);
            if (i >= 0) {
                b = true;
                this.listeners.remove(i);
                this.listenerAddresses.remove(i);
            }
        } while (i >= 0);
        if (!b) {
            throw new IllegalArgumentException("listener was not registered: " + storageListener);
        }
    }

    protected synchronized void broadcast(int[] nArray, int n) {
        StorageListener storageListener;
        int n2 = this.listenerAddresses.size();
        block7: for (int i = 0; i < n2; ++i) {
            if (StorageUtils.startsWith(nArray, (int[])(Object)this.listenerAddresses.get(i))) {
                storageListener = (StorageListener)this.listeners.get(i);
                switch (n) {
                    case 1: {
                        storageListener.dataWritten(nArray);
                        continue block7;
                    }
                    case 2: {
                        storageListener.attributesChanged(nArray);
                        continue block7;
                    }
                    case 3: {
                        storageListener.nodeAdded(nArray);
                        continue block7;
                    }
                    case 4: {
                        storageListener.nodeRemoved(nArray);
                        continue block7;
                    }
                    case 5: {
                        storageListener.dataDeleted(nArray);
                        continue block7;
                    }
                    default: {
                        throw new Error("assertion failed: " + n);
                    }
                }
            }
        }
    }
}

