/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.settings.app.bluetooth;

import de.audi.atip.hmi.model.ListCell;
import java.util.Arrays;

public class IntegerArrayListCell
implements ListCell {
    private int[] values;

    public IntegerArrayListCell(int[] nArray) {
        this.values = nArray;
    }

    public void setIntArray(int[] nArray) {
        this.values = nArray;
    }

    public int[] getIntArray() {
        return this.values;
    }

    public boolean equals(ListCell listCell) {
        try {
            IntegerArrayListCell integerArrayListCell = (IntegerArrayListCell)listCell;
            return Arrays.equals(this.values, integerArrayListCell.getIntArray());
        }
        catch (Exception exception) {
            exception.printStackTrace();
            return false;
        }
    }
}

