/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.hmi.model;

import de.audi.atip.hmi.model.ListCell;

public class LongListCell
implements ListCell {
    private long value;

    public LongListCell(long l) {
        this.value = l;
    }

    public void setValue(long l) {
        this.value = l;
    }

    public long getValue() {
        return this.value;
    }

    public boolean equals(ListCell listCell) {
        if (listCell == null || !(listCell instanceof LongListCell)) {
            return false;
        }
        return this.value == ((LongListCell)listCell).value;
    }

    public String toString() {
        return Long.toString(this.value);
    }
}

