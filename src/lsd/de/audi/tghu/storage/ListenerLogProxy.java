/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.storage;

import de.audi.atip.log.LogChannel;
import de.audi.atip.storage.MissingStorageProviderException;
import de.audi.atip.storage.StorageListener;
import de.audi.atip.storage.StorageProvider;
import de.audi.atip.storage.StorageUtils;
import de.audi.tghu.storage.MountManager;

class ListenerLogProxy
implements StorageListener {
    private int[] mountPath;
    private StorageListener delegate;
    private LogChannel in;
    private LogChannel out;
    private StorageProvider provider;

    public ListenerLogProxy(StorageListener storageListener, MountManager.SplitAddress splitAddress, LogChannel logChannel, LogChannel logChannel2) throws MissingStorageProviderException {
        this.delegate = storageListener;
        this.provider = splitAddress.getStorageProvider();
        this.mountPath = splitAddress.getMountPath();
        this.out = logChannel;
        this.in = logChannel2;
        if (this.provider == null) {
            throw new MissingStorageProviderException(this.mountPath, splitAddress.getAddress());
        }
        this.provider.addStorageListener(this, splitAddress.getReminder());
    }

    public void close() {
        this.provider.removeStorageListener(this);
    }

    public int[] getMountPath() {
        return this.mountPath;
    }

    public void dataWritten(int[] nArray) {
        this.in.log(10000000, 2033212, (Object)nArray, (Object)this.mountPath);
        int[] nArray2 = StorageUtils.appendAddresses(this.mountPath, nArray);
        this.out.log(10000000, 2033213, (Object)nArray2);
        this.delegate.dataWritten(nArray2);
        this.out.log(10000000, 2033214);
    }

    public void dataDeleted(int[] nArray) {
        this.in.log(10000000, 2033215, (Object)nArray, (Object)this.mountPath);
        int[] nArray2 = StorageUtils.appendAddresses(this.mountPath, nArray);
        this.out.log(10000000, 2033216, (Object)nArray2);
        this.delegate.dataDeleted(nArray2);
        this.out.log(10000000, 2033217);
    }

    public void attributesChanged(int[] nArray) {
        this.in.log(10000000, 2033218, (Object)nArray, (Object)this.mountPath);
        int[] nArray2 = StorageUtils.appendAddresses(this.mountPath, nArray);
        this.out.log(10000000, 2033219, (Object)nArray2);
        this.delegate.attributesChanged(nArray2);
        this.out.log(10000000, 2033220);
    }

    public void nodeAdded(int[] nArray) {
        this.in.log(10000000, 2033221, (Object)nArray, (Object)this.mountPath);
        int[] nArray2 = StorageUtils.appendAddresses(this.mountPath, nArray);
        this.out.log(10000000, 2033222, (Object)nArray2);
        this.delegate.nodeAdded(nArray2);
        this.out.log(10000000, 2033223);
    }

    public void nodeRemoved(int[] nArray) {
        this.in.log(10000000, 2033224, (Object)nArray, (Object)this.mountPath);
        int[] nArray2 = StorageUtils.appendAddresses(this.mountPath, nArray);
        this.out.log(10000000, 2033225, (Object)nArray2);
        this.delegate.nodeRemoved(nArray2);
        this.out.log(10000000, 2033226);
    }
}

