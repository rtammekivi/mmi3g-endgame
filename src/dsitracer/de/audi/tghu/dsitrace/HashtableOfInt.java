/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.dsitrace;

public final class HashtableOfInt {
    private int[] keyTable;
    private Object[] valueTable;
    private static final float GROWTH_FACTOR = 1.33f;
    private int elementSize = 0;
    private int threshold;

    public HashtableOfInt() {
        this(13);
    }

    public HashtableOfInt(int n) {
        this.threshold = n;
        int n2 = (int)((float)n * 1.33f);
        if (this.threshold == n2) {
            ++n2;
        }
        this.keyTable = new int[n2];
        this.valueTable = new Object[n2];
    }

    public boolean containsKey(int n) {
        int n3 = n % this.valueTable.length;
        int n2;
        while ((n2 = this.keyTable[n3]) != 0) {
            if (n2 == n) {
                return true;
            }
            n3 = (n3 + 1) % this.keyTable.length;
        }
        return false;
    }

    public Object get(int n) {
        int n3 = n % this.valueTable.length;
        int n2;
        while ((n2 = this.keyTable[n3]) != 0) {
            if (n2 == n) {
                return this.valueTable[n3];
            }
            n3 = (n3 + 1) % this.keyTable.length;
        }
        return null;
    }

    public Object removeKey(int n) {
        int n3 = n % this.valueTable.length;
        int n2;
        while ((n2 = this.keyTable[n3]) != 0) {
            if (n2 == n) {
                return this.valueTable[n3];
            }
            n3 = (n3 + 1) % this.keyTable.length;
        }
        return null;
    }

    public Object put(int n, Object object) {
        int n3 = n % this.valueTable.length;
        int n2;
        while ((n2 = this.keyTable[n3]) != 0) {
            if (n2 == n) {
                return this.valueTable[n3] = object;
            }
            n3 = (n3 + 1) % this.keyTable.length;
        }
        this.keyTable[n3] = n;
        this.valueTable[n3] = object;
        if (++this.elementSize > this.threshold) {
            this.rehash();
        }
        return object;
    }

    private void rehash() {
        HashtableOfInt hashtableOfInt = new HashtableOfInt((int)((float)this.elementSize * 1.33f));
        int n2;
        for (int n = this.keyTable.length; --n >= 0;) {
            if ((n2 = this.keyTable[n]) != 0) {
                hashtableOfInt.put(n2, this.valueTable[n]);
            }
        }
        this.keyTable = hashtableOfInt.keyTable;
        this.valueTable = hashtableOfInt.valueTable;
        this.threshold = hashtableOfInt.threshold;
    }

    public int size() {
        return this.elementSize;
    }

    public String toString() {
        String string = "";
        Object object;
        for (int i = 0, n = this.valueTable.length; i < n; ++i) {
            if ((object = this.valueTable[i]) != null) {
                string = string + this.keyTable[i] + " -> " + object + "\n";
            }
        }
        return string;
    }

    public void clear() {
        this.elementSize = 0;
        for (int i = 0; i < this.keyTable.length; ++i) {
            this.keyTable[i] = 0;
        }
    }

    public int[] keys() {
        int[] nArray = new int[this.elementSize];
        int n = 0;
        for (int i = 0; i < this.keyTable.length; ++i) {
            if (this.keyTable[i] != 0) {
                nArray[n] = this.keyTable[i];
                ++n;
            }
        }
        return nArray;
    }

    public Object[] values() {
        Object[] objectArray = new Object[this.elementSize];
        int n = 0;
        for (int i = 0; i < this.keyTable.length; ++i) {
            if (this.keyTable[i] != 0) {
                objectArray[n] = this.valueTable[i];
                ++n;
            }
        }
        return objectArray;
    }
}

