// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.atip.util;

public class IntegerList implements Cloneable
{
    private static final int DEFAULT_CAPACITY = 16;
    private static final int DEFAULT_CHUNK_SIZE = 16;
    private final int chunkSize;
    private int[] elementData;
    private int elementCount;
    
    public IntegerList() {
        this(16, 16);
    }
    
    public IntegerList(final int n) {
        this(n, 16);
    }
    
    public IntegerList(final int n, final int chunkSize) {
        this.elementCount = 0;
        this.elementData = new int[n];
        this.chunkSize = chunkSize;
    }
    
    public boolean add(final int n) {
        this.ensureCapacity(this.elementCount);
        this.elementData[this.elementCount] = n;
        ++this.elementCount;
        return true;
    }
    
    public void add(final int n, final int n2) {
        if (n < 0 || n > this.elementCount) {
            throw new IndexOutOfBoundsException("invalid index " + n + " of " + this.elementCount);
        }
        if (n == this.elementCount) {
            this.add(n2);
        }
        else if (this.elementCount == this.elementData.length) {
            final int[] array = new int[this.elementData.length + this.chunkSize];
            System.arraycopy(this.elementData, 0, array, 0, n);
            array[n] = n2;
            System.arraycopy(this.elementData, n, array, n + 1, this.elementCount - n);
            ++this.elementCount;
        }
        else {
            System.arraycopy(this.elementData, n, this.elementData, n + 1, this.elementCount - n);
            ++this.elementCount;
            this.elementData[n] = n2;
        }
    }
    
    public void clear() {
        this.elementCount = 0;
    }
    
    public boolean contains(final int n) {
        for (int i = 0; i < this.elementCount; ++i) {
            if (this.elementData[i] == n) {
                return true;
            }
        }
        return false;
    }
    
    public int get(final int n) {
        this.validateIndex(n);
        return this.elementData[n];
    }
    
    public int indexOf(final int n) {
        for (int i = 0; i < this.elementCount; ++i) {
            if (this.elementData[i] == n) {
                return i;
            }
        }
        return -1;
    }
    
    public int lastIndexOf(final int n) {
        for (int i = this.elementCount - 1; i >= 0; --i) {
            if (this.elementData[i] == n) {
                return i;
            }
        }
        return -1;
    }
    
    public boolean isEmpty() {
        return this.elementCount == 0;
    }
    
    public int remove(final int n) {
        this.validateIndex(n);
        System.arraycopy(this.elementData, n + 1, this.elementData, n, this.elementCount - (n + 1));
        --this.elementCount;
        return 0;
    }
    
    public int set(final int n, final int n2) {
        this.validateIndex(n);
        final int n3 = this.elementData[n];
        this.elementData[n] = n2;
        return n3;
    }
    
    public int size() {
        return this.elementCount;
    }
    
    public void ensureCapacity(final int n) {
        if (n >= this.elementData.length) {
            int n2 = this.elementData.length + this.chunkSize;
            if (n > n2) {
                n2 = n;
            }
            final int[] elementData = new int[n2];
            System.arraycopy(this.elementData, 0, elementData, 0, this.elementCount);
            this.elementData = elementData;
        }
    }
    
    public void trimToSize() {
        final int[] elementData = new int[this.elementCount];
        System.arraycopy(this.elementData, 0, elementData, 0, this.elementCount);
        this.elementData = elementData;
    }
    
    public int[] toArray() {
        final int[] array = new int[this.elementCount];
        System.arraycopy(this.elementData, 0, array, 0, this.elementCount);
        return array;
    }
    
    public int[] toArray(int[] array) {
        if (array.length < this.elementData.length) {
            array = new int[this.elementCount];
        }
        System.arraycopy(this.elementData, 0, array, 0, this.elementCount);
        return array;
    }
    
    protected Object clone() {
        final IntegerList list = new IntegerList(this.elementData.length, this.chunkSize);
        System.arraycopy(this.elementData, 0, list.elementData, 0, this.elementCount);
        list.elementCount = this.elementCount;
        return list;
    }
    
    private void validateIndex(final int n) {
        if (n < 0 || n >= this.elementCount) {
            throw new IndexOutOfBoundsException("Index: " + n + ", Size: " + this.elementCount);
        }
    }
}
