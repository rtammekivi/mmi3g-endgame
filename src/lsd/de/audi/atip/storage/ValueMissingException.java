/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.storage;

import de.audi.atip.storage.NoSuchDataException;
import de.audi.atip.storage.StorageUtils;

public class ValueMissingException
extends NoSuchDataException {
    public ValueMissingException(int[] nArray) {
        super("key/value pair not contained in node, address=" + StorageUtils.addressToString(nArray));
    }
}

