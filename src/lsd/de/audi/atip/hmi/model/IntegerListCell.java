/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.hmi.model;

import de.audi.atip.hmi.model.ListCell;

public class IntegerListCell
implements ListCell {
    private int maxValue;
    private int value;

    public IntegerListCell(int n, int n2) {
        this.value = n;
        this.maxValue = n2;
    }

    public IntegerListCell(int n) {
        this.value = n;
        this.maxValue = Integer.MAX_VALUE;
    }

    public int getMaxValue() {
        return this.maxValue;
    }

    public void setValue(int n) {
        this.value = n;
    }

    public int getValue() {
        return this.value;
    }

    public String toString() {
        return String.valueOf(this.value);
    }

    public boolean equals(ListCell listCell) {
        if (listCell == null || !(listCell instanceof IntegerListCell)) {
            return false;
        }
        return this.value == ((IntegerListCell)listCell).value;
    }
}

