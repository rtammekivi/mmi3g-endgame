/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.hmi.model;

import de.audi.atip.hmi.model.ListCell;

public class ObjectListCell
implements ListCell {
    public final Object value;

    public ObjectListCell(Object object) {
        this.value = object;
    }

    public String toString() {
        if (this.value == null) {
            return "null";
        }
        return this.value.toString();
    }

    public boolean equals(ListCell listCell) {
        if (listCell == null || !(listCell instanceof ObjectListCell)) {
            return false;
        }
        Object object = ((ObjectListCell)listCell).value;
        if (this.value == null) {
            return this.value == null && object == null;
        }
        return this.value.equals(object);
    }

    public Object getValue() {
        return this.value;
    }
}

