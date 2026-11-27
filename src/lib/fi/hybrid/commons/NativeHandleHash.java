/*
 * Decompiled with CFR 0.152.
 */
package fi.hybrid.commons;

import fi.hybrid.commons.NativeProxy;
import java.lang.ref.WeakReference;

final class NativeHandleHash {
    public NativeHandleHash() {
    }

    private static final int INITIAL_CAPACITY = 8;
    private int[] keys = new int[8];
    private WeakReference[] values = new WeakReference[8];
    private int numUsed;
    private int numNonEmpty;

    private static int search(int[] nArray, int n, boolean bl) {
        int n2;
        int n3;
        int n4;
        int n5 = n4 = n;
        int n6 = n4 = n5 ^ n5 << 3;
        int n7 = n4 = n6 + (n6 >> 5);
        int n8 = n4 = n7 ^ n7 << 2;
        int n9 = n4 = n8 + (n8 >> 15);
        n4 = n9 ^ n9 << 10;
        int n10 = nArray.length - 1;
        int n11 = n3 = n4 & n10;
        int n12 = n4 >> 15 | 3;
        int n13 = n2 = bl ? -1 : n;
        do {
            if (nArray[n11] == 0) {
                return bl ? n11 : -1;
            }
            if (nArray[n11] == n2) {
                return n11;
            }
            n11 = n11 + n12 & n10;
            n12 += 4;
        } while (n11 != n3);
        return -1;
    }

    private void cleanDestroyed() {
        for (int i = 0; i < this.keys.length; ++i) {
            if (this.values[i] == null || this.values[i].get() != null) continue;
            this.keys[i] = -1;
            this.values[i] = null;
            --this.numUsed;
        }
    }

    private void rehash(int n) {
        int[] nArray = new int[n];
        WeakReference[] weakReferenceArray = new WeakReference[n];
        for (int i = 0; i < this.keys.length; ++i) {
            if (this.values[i] == null) continue;
            int n2 = NativeHandleHash.search(nArray, this.keys[i], true);
            nArray[n2] = this.keys[i];
            weakReferenceArray[n2] = this.values[i];
        }
        this.keys = nArray;
        this.values = weakReferenceArray;
    }

    public void add(NativeProxy nativeProxy) {
        if (nativeProxy == null) {
            throw new NullPointerException();
        }
        if (nativeProxy.handle == 0 || nativeProxy.handle == -1) {
            throw new RuntimeException("HGJ: native object destroyed");
        }
        int n = NativeHandleHash.search(this.keys, nativeProxy.handle, false);
        if (n != -1) {
            NativeProxy nativeProxy2 = (NativeProxy)this.values[n].get();
            if (nativeProxy2 != null && nativeProxy2.handle != -1) {
                throw new RuntimeException("HGJ: duplicate handle");
            }
            this.values[n] = new WeakReference(nativeProxy);
            return;
        }
        if (this.numNonEmpty << 1 >= this.keys.length) {
            this.cleanDestroyed();
            if (this.numUsed << 2 >= this.keys.length) {
                this.rehash(this.keys.length << 1);
            } else {
                this.rehash(this.keys.length);
            }
        }
        n = NativeHandleHash.search(this.keys, nativeProxy.handle, true);
        this.keys[n] = nativeProxy.handle;
        this.values[n] = new WeakReference(nativeProxy);
        ++this.numUsed;
        ++this.numNonEmpty;
    }

    public void remove(NativeProxy nativeProxy) {
        if (nativeProxy == null) {
            throw new NullPointerException();
        }
        if (nativeProxy.handle == 0 || nativeProxy.handle == -1) {
            throw new RuntimeException("HGJ: native object destroyed");
        }
        int n = NativeHandleHash.search(this.keys, nativeProxy.handle, false);
        if (n == -1) {
            throw new RuntimeException("HGJ: proxy not in hash");
        }
        this.keys[n] = -1;
        this.values[n] = null;
        --this.numUsed;
    }

    public NativeProxy find(int n) {
        if (n == 0 || n == -1) {
            return null;
        }
        int n2 = NativeHandleHash.search(this.keys, n, false);
        if (n2 == -1) {
            throw new RuntimeException("HGJ: invalid handle");
        }
        NativeProxy nativeProxy = (NativeProxy)this.values[n2].get();
        if (nativeProxy == null) {
            throw new RuntimeException("HGJ: proxy destroyed");
        }
        return nativeProxy;
    }
}

