/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

public interface LRUCache {
    public Object get(Comparable var1);

    public void put(Comparable var1, Object var2);

    public void put(Comparable var1, Object var2, int var3, int var4);

    public void remove(Comparable var1);

    public Object[] elements();

    public int size();

    public void clear();
}

