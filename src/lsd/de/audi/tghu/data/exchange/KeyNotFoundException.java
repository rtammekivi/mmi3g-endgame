/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.data.exchange;

public class KeyNotFoundException
extends Exception {
    private final int key;

    KeyNotFoundException(int n) {
        super("Key " + n + " not found!");
        this.key = n;
    }

    public int getKey() {
        return this.key;
    }
}

