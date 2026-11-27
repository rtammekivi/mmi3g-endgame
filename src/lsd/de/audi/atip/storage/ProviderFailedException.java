/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.storage;

import de.audi.atip.storage.NoSuchDataException;
import de.audi.atip.storage.StorageUtils;

public class ProviderFailedException
extends NoSuchDataException {
    Throwable cause = null;
    int errorCode = 0;

    public ProviderFailedException(int[] nArray, Throwable throwable) {
        super("storage provider does not reply! targetAddress=" + StorageUtils.addressToString(nArray));
        this.cause = throwable;
    }

    public ProviderFailedException(int[] nArray, int n) {
        super("storage provider access failed with error code " + n + "! targetAddress=" + StorageUtils.addressToString(nArray));
        this.errorCode = n;
    }
}

