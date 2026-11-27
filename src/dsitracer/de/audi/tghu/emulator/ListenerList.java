/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.emulator;

public class ListenerList {
    private int capacity;
    private int size;
    private Object[] listeners = null;
    private static final Object[] EmptyArray = new Object[0];

    public ListenerList() {
        this(1);
    }

    public ListenerList(int n) {
        if (n < 1) {
            throw new IllegalArgumentException();
        }
        this.capacity = n;
    }

    public void add(Object object) {
        if (object == null) {
            return;
        }
        if (this.size == 0) {
            this.listeners = new Object[this.capacity];
        } else {
            for (int i = 0; i < this.size; ++i) {
                if (this.listeners[i] == object) {
                    return;
                }
            }
            if (this.size == this.listeners.length) {
                System.arraycopy(this.listeners, 0, this.listeners = new Object[this.size * 2 + 1], 0, this.size);
            }
        }
        this.listeners[this.size] = object;
        ++this.size;
    }

    public void clear() {
        this.size = 0;
        this.listeners = null;
    }

    public Object[] getListeners() {
        if (this.size == 0) {
            return EmptyArray;
        }
        Object[] objectArray = new Object[this.size];
        System.arraycopy(this.listeners, 0, objectArray, 0, this.size);
        return objectArray;
    }

    public boolean isEmpty() {
        return this.size == 0;
    }

    public void remove(Object object) {
        if (object == null) {
            return;
        }
        for (int i = 0; i < this.size; ++i) {
            if (this.listeners[i] == object) {
                if (this.size == 1) {
                    this.listeners = null;
                    this.size = 0;
                } else {
                    System.arraycopy(this.listeners, i + 1, this.listeners, i, --this.size - i);
                    this.listeners[this.size] = null;
                }
                return;
            }
        }
    }

    public int size() {
        return this.size;
    }
}

