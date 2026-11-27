/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.dsitrace;

public class Maptable {
    private int elementSize = 0;
    private Object[] keyTable;
    private int threshold;
    private Object[] valueTable;
    private static final float LOAD_FACTOR = 0.45f;

    public Maptable() {
        this(16);
    }

    public Maptable(int n) {
        int n2;
        for (n2 = 1; n2 < n; n2 *= 2) {
        }
        this.keyTable = new Object[n2];
        this.valueTable = new Object[n2];
        this.threshold = (int)((float)n2 * 0.45f);
    }

    public Object get(Object object) {
        int n = this.keyTable.length - 1;
        int n2 = object.hashCode() & n;
        Object object2;
        while ((object2 = this.keyTable[n2]) != null) {
            if (object2.equals(object)) {
                return this.valueTable[n2];
            }
            n2 = n2 + 1 & n;
        }
        return null;
    }

    public boolean isEmpty() {
        return this.elementSize == 0;
    }

    public Object[] keys() {
        Object[] objectArray = new Object[this.elementSize];
        int n = 0;
        for (int i = 0; i < this.keyTable.length; ++i) {
            if (this.keyTable[i] != null) {
                objectArray[n++] = this.keyTable[i];
            }
        }
        return objectArray;
    }

    public Object[] values() {
        Object[] objectArray = new Object[this.elementSize];
        int n = 0;
        for (int i = 0; i < this.keyTable.length; ++i) {
            if (this.keyTable[i] != null) {
                objectArray[n++] = this.valueTable[i];
            }
        }
        return objectArray;
    }

    public Object put(Object object, Object object2) {
        int n = this.keyTable.length - 1;
        int n2 = object.hashCode() & n;
        Object object3;
        while ((object3 = this.keyTable[n2]) != null) {
            if (object3.equals(object)) {
                return this.valueTable[n2] = object2;
            }
            n2 = n2 + 1 & n;
        }
        this.keyTable[n2] = object;
        this.valueTable[n2] = object2;
        if (++this.elementSize > this.threshold) {
            this.rehash(this.keyTable.length * 2);
        }
        return object2;
    }

    private void rehash(int n) {
        Maptable maptable = new Maptable(n);
        Object object;
        int n2 = this.keyTable.length;
        for (int n3 = n2; --n3 >= 0;) {
            if ((object = this.keyTable[n3]) != null) {
                maptable.put(object, this.valueTable[n3]);
            }
        }
        this.keyTable = maptable.keyTable;
        this.valueTable = maptable.valueTable;
        this.threshold = maptable.threshold;
    }

    public Object remove(Object object) {
        int n = this.keyTable.length - 1;
        int n2 = object.hashCode() & n;
        Object object2;
        while ((object2 = this.keyTable[n2]) != null) {
            if (object2.equals(object)) {
                Object object3 = this.valueTable[n2];
                --this.elementSize;
                this.keyTable[n2] = null;
                this.valueTable[n2] = null;
                this.rehash((int)((float)this.elementSize / 0.45f));
                return object3;
            }
            n2 = n2 + 1 & n;
        }
        return null;
    }

    public int size() {
        return this.elementSize;
    }

    public String toString() {
        String string = "";
        Object object;
        for (int i = 0, n = this.valueTable.length; i < n; ++i) {
            if ((object = this.valueTable[i]) != null) {
                string = string + this.keyTable[i] + " -> " + object.toString() + "\n";
            }
        }
        return string;
    }

    private String asText(String string) {
        String string2 = "";
        Object object;
        for (int i = 0, n = this.valueTable.length; i < n; ++i) {
            if ((object = this.valueTable[i]) != null) {
                string2 = string2 + string + object.toString() + " key=" + String.valueOf(this.keyTable[i]) + " impl=" + (this.keyTable[i] != null ? this.keyTable[i].getClass().getName() : "null") + "\n";
            }
        }
        return string2;
    }

    public String toStringTable() {
        String string = "";
        Object object;
        for (int i = 0, n = this.valueTable.length; i < n; ++i) {
            if ((object = this.valueTable[i]) != null) {
                string = string + this.keyTable[i];
                if (object instanceof Maptable) {
                    string = string + "\n" + ((Maptable)object).asText("  ");
                }
                else {
                    string = string + object.toString() + "\n";
                }
            }
        }
        return string;
    }

    public void clear() {
        for (int i = 0; i < this.keyTable.length; ++i) {
            this.keyTable[i] = null;
            this.valueTable[i] = null;
        }
        this.elementSize = 0;
    }

    public boolean containsKey(Object object) {
        int n = this.keyTable.length - 1;
        int n2 = object.hashCode() & n;
        Object object2;
        while ((object2 = this.keyTable[n2]) != null) {
            if (object2.equals(object)) {
                return true;
            }
            n2 = n2 + 1 & n;
        }
        return false;
    }
}

