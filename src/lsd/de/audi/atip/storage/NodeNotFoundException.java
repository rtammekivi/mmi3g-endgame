/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.storage;

import de.audi.atip.storage.NoSuchDataException;
import de.audi.atip.storage.StorageUtils;

public class NodeNotFoundException
extends NoSuchDataException {
    public NodeNotFoundException(int[] nArray, int[] nArray2) {
        super("node does not exist, failedNodeAddress=" + StorageUtils.addressToString(nArray) + ", targetAddress=" + StorageUtils.addressToString(nArray2));
    }
}

