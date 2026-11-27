/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.util;

import java.util.Arrays;

public class SimpleIntIntMap {
    private int[] keys;
    private int[] newkeys;
    private int[] newvalues;
    private int[] values;
    private int currentSize;
    private int nextFreeIndex = 0;

    public SimpleIntIntMap() {
        this.init(25);
    }

    public SimpleIntIntMap(int n) {
        this.init(n);
    }

    public void add(int n, int n2) {
        int n3 = this.getKeyIndex(n);
        if (n3 != -1) {
            this.values[n3] = n2;
            return;
        }
        if (this.nextFreeIndex < this.currentSize && this.nextFreeIndex > -1) {
            this.keys[this.nextFreeIndex] = n;
            this.values[this.nextFreeIndex] = n2;
            this.nextFreeIndex = this.getKeyIndex(Integer.MIN_VALUE);
            return;
        }
        this.nextFreeIndex = this.currentSize;
        this.resize(this.currentSize + this.currentSize / 2);
        this.add(n, n2);
    }

    public int get(int n) {
        int n2 = this.getKeyIndex(n);
        if (n2 == -1) {
            return n2;
        }
        return this.values[n2];
    }

    public int[] getKeys() {
        return this.keys;
    }

    public int getSize() {
        return this.currentSize;
    }

    public int[] getValues() {
        return this.values;
    }

    public boolean isEmpty() {
        for (int i = 0; i < this.keys.length; ++i) {
            if (this.keys[i] != Integer.MIN_VALUE) {
                return false;
            }
        }
        return true;
    }

    public void remove(int n) {
        int n2 = this.getKeyIndex(n);
        if (n2 != -1) {
            this.keys[n2] = Integer.MIN_VALUE;
            this.values[n2] = Integer.MIN_VALUE;
            if (n2 < this.nextFreeIndex) {
                this.nextFreeIndex = n2;
            }
        }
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
        this.values = new int[n];
        Arrays.fill(this.keys, Integer.MIN_VALUE);
        Arrays.fill(this.values, Integer.MIN_VALUE);
    }

    private synchronized void resize(int n) {
        this.newkeys = new int[n];
        this.newvalues = new int[n];
        if (n > this.keys.length) {
            System.arraycopy((Object)this.keys, 0, (Object)this.newkeys, 0, this.keys.length);
            System.arraycopy((Object)this.values, 0, (Object)this.newvalues, 0, this.values.length);
            Arrays.fill(this.newvalues, this.values.length, this.newvalues.length, Integer.MIN_VALUE);
            Arrays.fill(this.newkeys, this.keys.length, this.newkeys.length, Integer.MIN_VALUE);
            this.keys = this.newkeys;
            this.values = this.newvalues;
        }
        this.currentSize = n;
    }
}

