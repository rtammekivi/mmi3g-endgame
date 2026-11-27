/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.storage;

import de.audi.atip.storage.NoSuchDataException;
import de.audi.atip.storage.StorageUtils;

public class MissingStorageProviderException
extends NoSuchDataException {
    public MissingStorageProviderException(int[] nArray, int[] nArray2) {
        super("failed to access data due to missing storage provider, failedMountAddress=" + StorageUtils.addressToString(nArray) + ", targetAddress=" + StorageUtils.addressToString(nArray2));
    }

    public MissingStorageProviderException(int[] nArray) {
        super("failed to access data due to missing storage provider, no provider found, targetAddress=" + StorageUtils.addressToString(nArray));
    }
}

