/*
 * Decompiled with CFR 0.152.
 */
package fi.hybrid.commons;

import fi.hybrid.commons.HGContext;

public abstract class NativeProxy {
    public static final int HANDLE_NULL = 0;
    public static final int HANDLE_DESTROYED = -1;
    private static final int MIN_HASH_CAPACITY = 4;
    private static final int MAX_HASH_USAGE = 192;
    private static final int MIN_HASH_USAGE = 48;
    private static final int THR_HASH_USAGE = 144;
    private static final Object KEY_EMPTY = null;
    private static final Object KEY_DELETED = fi.hybrid.commons.HGContext.class;
    protected int handle;
    private HGContext ctx;
    protected int classID;
    private Object javaPeer;
    private Object[] refKeys;
    private int[] refCounts;
    private int numUsedRefs;
    private int numNonEmptyRefs;

    public void init(int n, HGContext hGContext, int n2) {
        if (n == 0) throw new RuntimeException((String)"HGJ: invalid proxy parameters");
        if (n == -1) throw new RuntimeException((String)"HGJ: invalid proxy parameters");
        if (hGContext == null) {
            throw new RuntimeException((String)"HGJ: invalid proxy parameters");
        }
        this.handle = n;
        this.ctx = hGContext;
        this.classID = n2;
    }

    protected static native void doFinalize(int var0);

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public final int getHandle() {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            if (this.handle == 0) throw new RuntimeException((String)"HGJ: native object destroyed");
            if (this.handle == -1) {
                throw new RuntimeException((String)"HGJ: native object destroyed");
            }
            this.ctx.peer.addReference((NativeProxy)this);
            return this.handle;
        }
    }

    public final HGContext getContext() {
        return this.ctx;
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public final void setJavaPeer(Object object) {
        if (object instanceof Integer) {
            throw new RuntimeException((String)"HGJ: invalid java peer");
        }
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            this.javaPeer = object;
            return;
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public final Object getJavaPeer() {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            if (this.javaPeer != null) return this.javaPeer;
            int n = this.classID >> 14;
            int n2 = this.classID & 0x3FFF;
            this.javaPeer = this.ctx.createJavaPeer((NativeProxy)this, (int)n2, (int)n);
            if (this.javaPeer != null) return this.javaPeer;
            throw new RuntimeException((String)"HGJ: unable to create java peer");
        }
    }

    private final int searchRef(Object[] objectArray, Object object, boolean bl) {
        Object object2;
        int n;
        int n2 = System.identityHashCode((Object)object);
        int n3 = objectArray.length - 1;
        int n4 = n = n2 & n3;
        int n5 = n2 >> 15 | 3;
        Object object3 = object2 = bl ? KEY_DELETED : object;
        do {
            if (objectArray[n4] == KEY_EMPTY) {
                if (!bl) return -1;
                int n6 = n4;
                return n6;
            }
            if (objectArray[n4] == object2) {
                return n4;
            }
            n4 = n4 + n5 & n3;
            n5 += 4;
        } while (n4 != n);
        return -1;
    }

    private final void rehashRefs(int n) {
        Object[] objectArray = new Object[n];
        int[] nArray = new int[n];
        if (this.refKeys != null) {
            for (int i = 0; i < this.refKeys.length; ++i) {
                if (this.refKeys[i] == null) continue;
                int n2 = this.searchRef((Object[])objectArray, (Object)this.refKeys[i], (boolean)true);
                objectArray[n2] = this.refKeys[i];
                nArray[n2] = this.refCounts[i];
            }
        }
        this.refKeys = objectArray;
        this.refCounts = nArray;
    }

    final void addReference(NativeProxy nativeProxy) {
        int n;
        if (nativeProxy == null) {
            throw new NullPointerException();
        }
        if (this.refKeys != null && (n = this.searchRef((Object[])this.refKeys, (Object)nativeProxy, (boolean)false)) != -1) {
            int n2 = n;
            this.refCounts[n2] = this.refCounts[n2] + 1;
            return;
        }
        if (this.refKeys == null) {
            this.rehashRefs((int)4);
        } else if (this.numNonEmptyRefs << 8 >= this.refKeys.length * 192) {
            if (this.numUsedRefs << 8 >= this.refKeys.length * 144) {
                this.rehashRefs((int)(this.refKeys.length << 1));
            } else {
                this.rehashRefs((int)this.refKeys.length);
            }
        }
        n = this.searchRef((Object[])this.refKeys, (Object)nativeProxy, (boolean)true);
        this.refKeys[n] = nativeProxy;
        this.refCounts[n] = 1;
        ++this.numUsedRefs;
        ++this.numNonEmptyRefs;
    }

    final void removeReference(NativeProxy nativeProxy) {
        int n;
        if (nativeProxy == null) {
            throw new NullPointerException();
        }
        if (this.numUsedRefs << 8 <= this.refKeys.length * 48 && this.refKeys.length >> 1 >= 4) {
            this.rehashRefs((int)(this.refKeys.length >> 1));
        }
        int n2 = n = this.refKeys == null ? -1 : this.searchRef((Object[])this.refKeys, (Object)nativeProxy, (boolean)false);
        if (n == -1) {
            throw new RuntimeException((String)"HGJ: proxy not referenced");
        }
        int n3 = n;
        this.refCounts[n3] = this.refCounts[n3] - 1;
        if (this.refCounts[n] != 0) {
            return;
        }
        this.refKeys[n] = KEY_DELETED;
        --this.numUsedRefs;
        if (this.numUsedRefs != 0) return;
        this.clearReferences();
    }

    final void clearReferences() {
        this.refKeys = null;
        this.refCounts = null;
        this.numUsedRefs = 0;
        this.numNonEmptyRefs = 0;
    }

}

