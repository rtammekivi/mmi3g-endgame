/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.storage;

import de.audi.atip.storage.NoSuchDataException;
import de.audi.atip.storage.StorageUtils;

public class IncompatibleTypeException
extends NoSuchDataException {
    public IncompatibleTypeException(int[] nArray, Class clazz, Class clazz2) {
        super("incompatible type, cannot convert; address=\"" + StorageUtils.addressToString(nArray) + "\", found=" + clazz.getName() + ", required=" + clazz2.getName());
    }

    public IncompatibleTypeException(int[] nArray, Class clazz) {
        super("incompatible type, cannot write data at node address (except collective Map access); address=\"" + StorageUtils.addressToString(nArray) + "\", found=" + clazz.getName());
    }
}

