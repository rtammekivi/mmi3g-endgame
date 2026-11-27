/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.hmi.combi;

public abstract class AbstractCombiElement {
    public boolean dirty = false;

    public final void copy(AbstractCombiElement abstractCombiElement) {
        abstractCombiElement.dirty = this.dirty;
    }

    public abstract void reset();
}

