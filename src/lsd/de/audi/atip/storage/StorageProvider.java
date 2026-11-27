/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.storage;

import de.audi.atip.storage.StorageAccess;

public interface StorageProvider
extends StorageAccess {
    public void start();

    public void stop();

    public boolean getBoolean(int[] var1) throws UnsupportedOperationException;

    public byte getByte(int[] var1) throws UnsupportedOperationException;

    public char getChar(int[] var1) throws UnsupportedOperationException;

    public short getShort(int[] var1) throws UnsupportedOperationException;

    public int getInt(int[] var1) throws UnsupportedOperationException;

    public long getLong(int[] var1) throws UnsupportedOperationException;

    public float getFloat(int[] var1) throws UnsupportedOperationException;

    public double getDouble(int[] var1) throws UnsupportedOperationException;

    public String getString(int[] var1) throws UnsupportedOperationException;

    public void setBoolean(int[] var1, boolean var2) throws UnsupportedOperationException;

    public void setByte(int[] var1, byte var2) throws UnsupportedOperationException;

    public void setChar(int[] var1, char var2) throws UnsupportedOperationException;

    public void setShort(int[] var1, short var2) throws UnsupportedOperationException;

    public void setInt(int[] var1, int var2) throws UnsupportedOperationException;

    public void setLong(int[] var1, long var2) throws UnsupportedOperationException;

    public void setFloat(int[] var1, float var2) throws UnsupportedOperationException;

    public void setDouble(int[] var1, double var2) throws UnsupportedOperationException;

    public void setString(int[] var1, String var2) throws UnsupportedOperationException;
}

