/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.util;

import java.util.Arrays;

public class SimpleIntObjectMap {
    private int[] keys;
    private int[] newkeys;
    private Object[] newvalues;
    private Object[] values;
    private int currentSize;
    private int nextFreeIndex = 0;

    public SimpleIntObjectMap() {
        this.init(25);
    }

    public SimpleIntObjectMap(int n) {
        this.init(n);
    }

    public void add(int n, Object object) {
        int n2 = this.getKeyIndex(n);
        if (n2 != -1) {
            this.values[n2] = object;
            return;
        }
        if (this.nextFreeIndex < this.currentSize && this.nextFreeIndex > -1) {
            this.keys[this.nextFreeIndex] = n;
            this.values[this.nextFreeIndex] = object;
            this.nextFreeIndex = this.getKeyIndex(Integer.MIN_VALUE);
            return;
        }
        this.nextFreeIndex = this.currentSize;
        this.resize(this.currentSize + this.currentSize / 2);
        this.add(n, object);
    }

    public Object get(int n) {
        int n2 = this.getKeyIndex(n);
        if (n2 == -1) {
            return null;
        }
        return this.values[n2];
    }

    public int[] getKeys() {
        int n = this.getSize();
        int[] nArray = new int[n];
        System.arraycopy((Object)this.keys, 0, (Object)nArray, 0, n);
        return nArray;
    }

    public int getSize() {
        return this.nextFreeIndex >= 0 ? this.nextFreeIndex : this.currentSize;
    }

    public Object[] getValues() {
        int n = this.getSize();
        Object[] objectArray = new Object[n];
        System.arraycopy((Object)this.values, 0, (Object)objectArray, 0, n);
        return objectArray;
    }

    public boolean isEmpty() {
        return this.getSize() == 0;
    }

    public void remove(int n) {
        int n2 = this.getKeyIndex(n);
        if (n2 != -1) {
            this.keys[n2] = Integer.MIN_VALUE;
            this.values[n2] = null;
            if (n2 < this.nextFreeIndex) {
                this.nextFreeIndex = n2;
            }
        }
    }

    public void valuesToArray(final Object[] array) throws IllegalArgumentException {
        final int n = (this.nextFreeIndex < 0) ? this.currentSize : this.nextFreeIndex;
        if (n != array.length) {
            throw new IllegalArgumentException("Array size " + array.length + " does not match number of values " + n);
        }
        System.arraycopy(this.values, 0, (Object)array, 0, n);
    }

    private int getKeyIndex(int n) {
        for (int i = 0; i < this.keys.length; ++i) {
            if (this.keys[i] == n) {
                return i;
            }
        }
        return -1;
    }

    private void init(int n) {
        this.currentSize = n;
        this.keys = new int[n];
        this.values = new Object[n];
        Arrays.fill(this.keys, Integer.MIN_VALUE);
        Arrays.fill(this.values, null);
    }

    private synchronized void resize(int n) {
        this.newkeys = new int[n];
        this.newvalues = new Object[n];
        if (n > this.keys.length) {
            System.arraycopy((Object)this.keys, 0, (Object)this.newkeys, 0, this.keys.length);
            System.arraycopy((Object)this.values, 0, (Object)this.newvalues, 0, this.values.length);
            Arrays.fill(this.newvalues, this.values.length, this.newvalues.length, null);
            Arrays.fill(this.newkeys, this.keys.length, this.newkeys.length, Integer.MIN_VALUE);
            this.keys = this.newkeys;
            this.values = this.newvalues;
        }
        this.currentSize = n;
    }
}

