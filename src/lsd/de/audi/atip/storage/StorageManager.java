/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.storage;

import de.audi.atip.storage.MissingStorageProviderException;
import de.audi.atip.storage.NodeNotFoundException;
import de.audi.atip.storage.StorageAccess;
import de.audi.atip.storage.StorageVisitor;

public interface StorageManager
extends StorageAccess {
    public boolean hasAttribute(int[] var1, int var2) throws NodeNotFoundException, MissingStorageProviderException;

    public boolean nodeExists(int[] var1);

    public boolean keyExists(int[] var1);

    public Object get(int[] var1, Object var2);

    public boolean getBoolean(int[] var1, boolean var2);

    public byte getByte(int[] var1, byte var2);

    public char getChar(int[] var1, char var2);

    public short getShort(int[] var1, short var2);

    public int getInt(int[] var1, int var2);

    public long getLong(int[] var1, long var2);

    public float getFloat(int[] var1, float var2);

    public double getDouble(int[] var1, double var2);

    public String getString(int[] var1, String var2);

    public boolean[] getBooleanArray(int[] var1, boolean[] var2);

    public byte[] getByteArray(int[] var1, byte[] var2);

    public int[] getIntArray(int[] var1, int[] var2);

    public int[] getIntSet(int[] var1, int var2, int[] var3);

    public long[] getLongArray(int[] var1, long[] var2);

    public String[] getStringArray(int[] var1, String[] var2);

    public String[] getStringSet(int[] var1, int var2, String[] var3);

    public Object[] getObjectSet(int[] var1, int var2, Object[] var3);

    public void visitStorageTree(StorageVisitor var1);

    public void visitStorageTree(StorageVisitor var1, int[] var2) throws NodeNotFoundException, MissingStorageProviderException;
}

