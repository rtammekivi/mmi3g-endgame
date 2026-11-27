/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.storage;

import de.audi.atip.storage.IncompatibleTypeException;
import de.audi.atip.storage.MissingStorageProviderException;
import de.audi.atip.storage.NodeNotFoundException;
import de.audi.atip.storage.ProviderFailedException;
import de.audi.atip.storage.StorageListener;
import de.audi.atip.storage.ValueMissingException;

public interface StorageAccess {
    public void flush();

    public void allowFlush(boolean var1);

    public Object get(int[] var1) throws MissingStorageProviderException, NodeNotFoundException, ValueMissingException, ProviderFailedException;

    public boolean getBoolean(int[] var1) throws MissingStorageProviderException, NodeNotFoundException, ValueMissingException, ProviderFailedException, IncompatibleTypeException;

    public boolean[] getBooleanArray(int[] var1) throws MissingStorageProviderException, NodeNotFoundException, ValueMissingException, ProviderFailedException, IncompatibleTypeException;

    public byte getByte(int[] var1) throws MissingStorageProviderException, NodeNotFoundException, ValueMissingException, ProviderFailedException, IncompatibleTypeException;

    public byte[] getByteArray(int[] var1) throws MissingStorageProviderException, NodeNotFoundException, ValueMissingException, ProviderFailedException, IncompatibleTypeException;

    public char getChar(int[] var1) throws MissingStorageProviderException, NodeNotFoundException, ValueMissingException, ProviderFailedException, IncompatibleTypeException;

    public short getShort(int[] var1) throws MissingStorageProviderException, NodeNotFoundException, ValueMissingException, ProviderFailedException, IncompatibleTypeException;

    public int getInt(int[] var1) throws MissingStorageProviderException, NodeNotFoundException, ValueMissingException, ProviderFailedException, IncompatibleTypeException;

    public long getLong(int[] var1) throws MissingStorageProviderException, NodeNotFoundException, ValueMissingException, ProviderFailedException, IncompatibleTypeException;

    public float getFloat(int[] var1) throws MissingStorageProviderException, NodeNotFoundException, ValueMissingException, ProviderFailedException, IncompatibleTypeException;

    public double getDouble(int[] var1) throws MissingStorageProviderException, NodeNotFoundException, ValueMissingException, ProviderFailedException, IncompatibleTypeException;

    public String getString(int[] var1) throws MissingStorageProviderException, NodeNotFoundException, ValueMissingException, ProviderFailedException, IncompatibleTypeException;

    public int[] getIntArray(int[] var1) throws MissingStorageProviderException, NodeNotFoundException, ValueMissingException, ProviderFailedException, IncompatibleTypeException;

    public int[] getIntSet(int[] var1, int var2) throws MissingStorageProviderException, NodeNotFoundException, ValueMissingException, ProviderFailedException, IncompatibleTypeException;

    public long[] getLongArray(int[] var1) throws MissingStorageProviderException, NodeNotFoundException, ValueMissingException, ProviderFailedException, IncompatibleTypeException;

    public String[] getStringArray(int[] var1) throws MissingStorageProviderException, NodeNotFoundException, ValueMissingException, ProviderFailedException, IncompatibleTypeException;

    public String[] getStringSet(int[] var1, int var2) throws MissingStorageProviderException, NodeNotFoundException, ValueMissingException, ProviderFailedException, IncompatibleTypeException;

    public Object[] getObjectSet(int[] var1, int var2) throws MissingStorageProviderException, NodeNotFoundException, ValueMissingException, ProviderFailedException, IncompatibleTypeException;

    public void set(int[] var1, Object var2) throws MissingStorageProviderException, NodeNotFoundException, ProviderFailedException;

    public void setBoolean(int[] var1, boolean var2) throws MissingStorageProviderException, NodeNotFoundException, ProviderFailedException, IncompatibleTypeException;

    public void setBooleanArray(int[] var1, boolean[] var2) throws MissingStorageProviderException, NodeNotFoundException, ProviderFailedException, IncompatibleTypeException;

    public void setByte(int[] var1, byte var2) throws MissingStorageProviderException, NodeNotFoundException, ProviderFailedException, IncompatibleTypeException;

    public void setByteArray(int[] var1, byte[] var2) throws MissingStorageProviderException, NodeNotFoundException, ProviderFailedException, IncompatibleTypeException;

    public void setChar(int[] var1, char var2) throws MissingStorageProviderException, NodeNotFoundException, ProviderFailedException, IncompatibleTypeException;

    public void setShort(int[] var1, short var2) throws MissingStorageProviderException, NodeNotFoundException, ProviderFailedException, IncompatibleTypeException;

    public void setInt(int[] var1, int var2) throws MissingStorageProviderException, NodeNotFoundException, ProviderFailedException, IncompatibleTypeException;

    public void setLong(int[] var1, long var2) throws MissingStorageProviderException, NodeNotFoundException, ProviderFailedException, IncompatibleTypeException;

    public void setFloat(int[] var1, float var2) throws MissingStorageProviderException, NodeNotFoundException, ProviderFailedException, IncompatibleTypeException;

    public void setDouble(int[] var1, double var2) throws MissingStorageProviderException, NodeNotFoundException, ProviderFailedException, IncompatibleTypeException;

    public void setString(int[] var1, String var2) throws MissingStorageProviderException, NodeNotFoundException, ProviderFailedException, IncompatibleTypeException;

    public void setIntArray(int[] var1, int[] var2) throws MissingStorageProviderException, NodeNotFoundException, ProviderFailedException, IncompatibleTypeException;

    public void setIntSet(int[] var1, int var2, int[] var3) throws MissingStorageProviderException, NodeNotFoundException, ProviderFailedException, IncompatibleTypeException;

    public void setLongArray(int[] var1, long[] var2) throws MissingStorageProviderException, NodeNotFoundException, ProviderFailedException, IncompatibleTypeException;

    public void setStringArray(int[] var1, String[] var2) throws MissingStorageProviderException, NodeNotFoundException, ProviderFailedException, IncompatibleTypeException;

    public void setStringSet(int[] var1, int var2, String[] var3) throws MissingStorageProviderException, NodeNotFoundException, ProviderFailedException, IncompatibleTypeException;

    public void setObjectSet(int[] var1, int var2, Object[] var3) throws MissingStorageProviderException, NodeNotFoundException, ProviderFailedException, IncompatibleTypeException;

    public void secWrite(int[] var1, Object var2, Object var3) throws MissingStorageProviderException, NodeNotFoundException, ProviderFailedException, IncompatibleTypeException;

    public byte[] exportData(int[] var1) throws MissingStorageProviderException, NodeNotFoundException, ProviderFailedException;

    public void importData(int[] var1, byte[] var2) throws MissingStorageProviderException, NodeNotFoundException, ProviderFailedException;

    public void setAttribute(int[] var1, int var2, boolean var3) throws MissingStorageProviderException, NodeNotFoundException, ProviderFailedException;

    public int getAttributes(int[] var1) throws MissingStorageProviderException, NodeNotFoundException, ProviderFailedException;

    public boolean exists(int[] var1) throws ProviderFailedException;

    public boolean isNode(int[] var1) throws MissingStorageProviderException, NodeNotFoundException, ProviderFailedException;

    public void addNode(int[] var1) throws MissingStorageProviderException, NodeNotFoundException, ProviderFailedException;

    public void removeNode(int[] var1) throws MissingStorageProviderException, NodeNotFoundException, ProviderFailedException;

    public void delete(int[] var1) throws MissingStorageProviderException, NodeNotFoundException, ProviderFailedException, ValueMissingException;

    public int[] getChildren(int[] var1) throws MissingStorageProviderException, NodeNotFoundException, ProviderFailedException;

    public int[] getKeys(int[] var1) throws MissingStorageProviderException, NodeNotFoundException, ProviderFailedException;

    public void addStorageListener(StorageListener var1) throws MissingStorageProviderException;

    public void addStorageListener(StorageListener var1, int[] var2) throws MissingStorageProviderException, NodeNotFoundException;

    public void removeStorageListener(StorageListener var1);
}

