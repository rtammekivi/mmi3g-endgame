/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.emulator;

import java.util.Enumeration;
import java.util.NoSuchElementException;

public class EmptyEnumerator
implements Enumeration {
    protected String name;

    public EmptyEnumerator(String string) {
        this.name = string;
    }

    public boolean hasMoreElements() {
        return false;
    }

    public Object nextElement() {
        throw new NoSuchElementException(this.name);
    }
}

