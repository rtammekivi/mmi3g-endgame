/*
 * Decompiled with CFR 0.152.
 */
package java.util;

import java.io.IOException;
import java.io.ObjectInputStream;
import java.io.ObjectOutputStream;
import java.io.ObjectStreamField;
import java.io.Serializable;
import java.lang.reflect.Array;
import java.util.AbstractList;
import java.util.Arrays;
import java.util.Collection;
import java.util.Iterator;
import java.util.List;

public class ArrayList
extends AbstractList
implements List,
Cloneable,
Serializable {
    private static final long serialVersionUID = 8683452581122892189L;
    private transient int firstIndex;
    private transient int lastIndex;
    private transient Object[] array;
    private static final ObjectStreamField[] serialPersistentFields = new ObjectStreamField[]{new ObjectStreamField("size", Integer.TYPE)};

    public ArrayList() {
        this(0);
    }

    public ArrayList(int n) {
        this.lastIndex = 0;
        this.firstIndex = 0;
        try {
            this.array = new Object[n];
        }
        catch (NegativeArraySizeException negativeArraySizeException) {
            throw new IllegalArgumentException();
        }
    }

    public ArrayList(Collection collection) {
        int n = collection.size();
        this.lastIndex = 0;
        this.firstIndex = 0;
        this.array = new Object[n + n / 10];
        this.addAll(collection);
    }

    public void add(int n, Object object) {
        int n2 = this.size();
        if (n > 0 && n < n2) {
            if (this.firstIndex == 0 && this.lastIndex == this.array.length) {
                this.growForInsert(n, 1);
            } else if (n < n2 / 2 && this.firstIndex > 0 || this.lastIndex == this.array.length) {
                System.arraycopy((Object)this.array, this.firstIndex, (Object)this.array, --this.firstIndex, n);
            } else {
                int n3 = n + this.firstIndex;
                System.arraycopy((Object)this.array, n3, (Object)this.array, n3 + 1, n2 - n);
                ++this.lastIndex;
            }
            this.array[n + this.firstIndex] = object;
        } else if (n == 0) {
            if (this.firstIndex == 0) {
                this.growAtFront(1);
            }
            this.array[--this.firstIndex] = object;
        } else if (n == n2) {
            if (this.lastIndex == this.array.length) {
                this.growAtEnd(1);
            }
            this.array[this.lastIndex++] = object;
        } else {
            throw new IndexOutOfBoundsException();
        }
        ++this.modCount;
    }

    public boolean add(Object object) {
        if (this.lastIndex == this.array.length) {
            this.growAtEnd(1);
        }
        this.array[this.lastIndex++] = object;
        ++this.modCount;
        return true;
    }

    public boolean addAll(int n, Collection collection) {
        int n2;
        int n3 = this.size();
        int n4 = collection.size();
        if (n > 0 && n < n3) {
            int n5;
            if (this.array.length - n3 < n4) {
                this.growForInsert(n, n4);
            } else if (n < n3 / 2 && this.firstIndex > 0 || this.lastIndex > this.array.length - n4) {
                n5 = this.firstIndex - n4;
                if (n5 < 0) {
                    n2 = n + this.firstIndex;
                    System.arraycopy((Object)this.array, n2, (Object)this.array, n2 - n5, n3 - n);
                    this.lastIndex -= n5;
                    n5 = 0;
                }
                System.arraycopy((Object)this.array, this.firstIndex, (Object)this.array, n5, n);
                this.firstIndex = n5;
            } else {
                n5 = n + this.firstIndex;
                System.arraycopy((Object)this.array, n5, (Object)this.array, n5 + n4, n3 - n);
                this.lastIndex += n4;
            }
        } else if (n == 0) {
            if (this.firstIndex == 0) {
                this.growAtFront(n4);
            }
            this.firstIndex -= n4;
        } else if (n == n3) {
            if (this.lastIndex > this.array.length - n4) {
                this.growAtEnd(n4);
            }
            this.lastIndex += n4;
        } else {
            throw new IndexOutOfBoundsException();
        }
        if (n4 > 0) {
            Iterator iterator = collection.iterator();
            n2 = n + this.firstIndex;
            int n6 = n2 + n4;
            while (n2 < n6) {
                this.array[n2++] = iterator.next();
            }
            ++this.modCount;
            return true;
        }
        return false;
    }

    public boolean addAll(Collection collection) {
        int n = collection.size();
        if (n > 0) {
            if (this.lastIndex > this.array.length - n) {
                this.growAtEnd(n);
            }
            Iterator iterator = collection.iterator();
            int n2 = this.lastIndex + n;
            while (this.lastIndex < n2) {
                this.array[this.lastIndex++] = iterator.next();
            }
            ++this.modCount;
            return true;
        }
        return false;
    }

    public void clear() {
        if (this.firstIndex != this.lastIndex) {
            Arrays.fill(this.array, this.firstIndex, this.lastIndex, null);
            this.lastIndex = 0;
            this.firstIndex = 0;
            ++this.modCount;
        }
    }

    public Object clone() {
        try {
            ArrayList arrayList = (ArrayList)super.clone();
            arrayList.array = (Object[])this.array.clone();
            return arrayList;
        }
        catch (CloneNotSupportedException cloneNotSupportedException) {
            return null;
        }
    }

    public boolean contains(Object object) {
        if (object != null) {
            int n = this.firstIndex;
            while (n < this.lastIndex) {
                if (object.equals(this.array[n])) {
                    return true;
                }
                ++n;
            }
        } else {
            int n = this.firstIndex;
            while (n < this.lastIndex) {
                if (this.array[n] == null) {
                    return true;
                }
                ++n;
            }
        }
        return false;
    }

    public void ensureCapacity(int n) {
        if (this.array.length < n) {
            if (this.firstIndex > 0) {
                this.growAtFront(n - this.array.length);
            } else {
                this.growAtEnd(n - this.array.length);
            }
        }
    }

    public Object get(int n) {
        if (n >= 0 && n < this.size()) {
            return this.array[this.firstIndex + n];
        }
        throw new IndexOutOfBoundsException();
    }

    private void growAtEnd(int n) {
        int n2 = this.size();
        if (this.firstIndex >= n - (this.array.length - this.lastIndex)) {
            int n3 = this.lastIndex - this.firstIndex;
            if (n2 > 0) {
                System.arraycopy((Object)this.array, this.firstIndex, (Object)this.array, 0, n2);
                int n4 = n3 < this.firstIndex ? this.firstIndex : n3;
                Arrays.fill(this.array, n4, this.array.length, null);
            }
            this.firstIndex = 0;
            this.lastIndex = n3;
        } else {
            int n5 = n2 / 2;
            if (n > n5) {
                n5 = n;
            }
            if (n5 < 12) {
                n5 = 12;
            }
            Object[] objectArray = new Object[n2 + n5];
            if (n2 > 0) {
                System.arraycopy((Object)this.array, this.firstIndex, (Object)objectArray, this.firstIndex, n2);
            }
            this.array = objectArray;
        }
    }

    private void growAtFront(int n) {
        int n2 = this.size();
        if (this.array.length - this.lastIndex >= n) {
            int n3 = this.array.length - this.lastIndex;
            if (n2 > 0) {
                System.arraycopy((Object)this.array, this.firstIndex, (Object)this.array, n3, n2);
                int n4 = this.firstIndex + n2 > n3 ? n3 : this.firstIndex + n2;
                Arrays.fill(this.array, this.firstIndex, n4, null);
            }
            this.firstIndex = n3;
            this.lastIndex = this.array.length;
        } else {
            int n5 = n2 / 2;
            if (n > n5) {
                n5 = n;
            }
            if (n5 < 12) {
                n5 = 12;
            }
            Object[] objectArray = new Object[n2 + n5];
            if (n2 > 0) {
                System.arraycopy((Object)this.array, this.firstIndex, (Object)objectArray, objectArray.length - this.lastIndex, n2);
            }
            this.firstIndex = objectArray.length - this.lastIndex;
            this.lastIndex = objectArray.length;
            this.array = objectArray;
        }
    }

    private void growForInsert(int n, int n2) {
        int n3 = this.size();
        int n4 = n3 / 2;
        if (n2 > n4) {
            n4 = n2;
        }
        if (n4 < 12) {
            n4 = 12;
        }
        Object[] objectArray = new Object[n3 + n4];
        if (n < n3 / 2) {
            int n5 = objectArray.length - (n3 + n2);
            System.arraycopy((Object)this.array, n, (Object)objectArray, n + n4, n3 - n);
            System.arraycopy((Object)this.array, this.firstIndex, (Object)objectArray, n5, n);
            this.firstIndex = n5;
            this.lastIndex = objectArray.length;
        } else {
            System.arraycopy((Object)this.array, this.firstIndex, (Object)objectArray, 0, n);
            System.arraycopy((Object)this.array, n, (Object)objectArray, n + n2, n3 - n);
            this.firstIndex = 0;
            this.lastIndex += n2;
        }
        this.array = objectArray;
    }

    public int indexOf(Object object) {
        if (object != null) {
            int n = this.firstIndex;
            while (n < this.lastIndex) {
                if (object.equals(this.array[n])) {
                    return n - this.firstIndex;
                }
                ++n;
            }
        } else {
            int n = this.firstIndex;
            while (n < this.lastIndex) {
                if (this.array[n] == null) {
                    return n - this.firstIndex;
                }
                ++n;
            }
        }
        return -1;
    }

    public boolean isEmpty() {
        return this.lastIndex == this.firstIndex;
    }

    public int lastIndexOf(Object object) {
        if (object != null) {
            int n = this.lastIndex - 1;
            while (n >= this.firstIndex) {
                if (object.equals(this.array[n])) {
                    return n - this.firstIndex;
                }
                --n;
            }
        } else {
            int n = this.lastIndex - 1;
            while (n >= this.firstIndex) {
                if (this.array[n] == null) {
                    return n - this.firstIndex;
                }
                --n;
            }
        }
        return -1;
    }

    public Object remove(int n) {
        Object object;
        int n2 = this.size();
        if (n >= 0 && n < n2) {
            if (n == n2 - 1) {
                object = this.array[--this.lastIndex];
                this.array[this.lastIndex] = null;
            } else if (n == 0) {
                object = this.array[this.firstIndex];
                this.array[this.firstIndex++] = null;
            } else {
                int n3 = this.firstIndex + n;
                object = this.array[n3];
                if (n < n2 / 2) {
                    System.arraycopy((Object)this.array, this.firstIndex, (Object)this.array, this.firstIndex + 1, n);
                    this.array[this.firstIndex++] = null;
                } else {
                    System.arraycopy((Object)this.array, n3 + 1, (Object)this.array, n3, n2 - n - 1);
                    this.array[--this.lastIndex] = null;
                }
            }
        } else {
            throw new IndexOutOfBoundsException();
        }
        ++this.modCount;
        return object;
    }

    protected void removeRange(int n, int n2) {
        if (n >= 0 && n <= n2 && n2 <= this.size()) {
            if (n == n2) {
                return;
            }
            int n3 = this.size();
            if (n2 == n3) {
                Arrays.fill(this.array, this.firstIndex + n, this.lastIndex, null);
                this.lastIndex = this.firstIndex + n;
            } else if (n == 0) {
                int n4 = this.firstIndex;
                Arrays.fill(this.array, n4, n4 + n2, null);
                this.firstIndex += n2;
            } else {
                System.arraycopy((Object)this.array, this.firstIndex + n2, (Object)this.array, this.firstIndex + n, n3 - n2);
                int n5 = this.lastIndex + n - n2;
                Arrays.fill(this.array, n5, this.lastIndex, null);
                this.lastIndex = n5;
            }
            ++this.modCount;
        } else {
            throw new IndexOutOfBoundsException();
        }
    }

    public Object set(int n, Object object) {
        if (n >= 0 && n < this.size()) {
            Object object2 = this.array[this.firstIndex + n];
            this.array[this.firstIndex + n] = object;
            return object2;
        }
        throw new IndexOutOfBoundsException();
    }

    public int size() {
        return this.lastIndex - this.firstIndex;
    }

    public Object[] toArray() {
        int n = this.size();
        Object[] objectArray = new Object[n];
        System.arraycopy((Object)this.array, this.firstIndex, (Object)objectArray, 0, n);
        return objectArray;
    }

    public Object[] toArray(Object[] objectArray) {
        int n = this.size();
        if (n > objectArray.length) {
            objectArray = (Object[])Array.newInstance(objectArray.getClass().getComponentType(), n);
        }
        System.arraycopy((Object)this.array, this.firstIndex, (Object)objectArray, 0, n);
        if (n < objectArray.length) {
            objectArray[n] = null;
        }
        return objectArray;
    }

    public void trimToSize() {
        int n = this.size();
        Object[] objectArray = new Object[n];
        System.arraycopy((Object)this.array, this.firstIndex, (Object)objectArray, 0, n);
        this.array = objectArray;
        this.firstIndex = 0;
        this.lastIndex = this.array.length;
    }

    private void writeObject(ObjectOutputStream objectOutputStream) throws IOException {
        ObjectOutputStream.PutField putField = objectOutputStream.putFields();
        putField.put("size", this.size());
        objectOutputStream.writeFields();
        objectOutputStream.writeInt(this.array.length);
        Iterator iterator = this.iterator();
        while (iterator.hasNext()) {
            objectOutputStream.writeObject(iterator.next());
        }
    }

    private void readObject(ObjectInputStream objectInputStream) throws IOException, ClassNotFoundException {
        ObjectInputStream.GetField getField = objectInputStream.readFields();
        this.lastIndex = getField.get("size", 0);
        this.array = new Object[objectInputStream.readInt()];
        int n = 0;
        while (n < this.lastIndex) {
            this.array[n] = objectInputStream.readObject();
            ++n;
        }
    }
}

