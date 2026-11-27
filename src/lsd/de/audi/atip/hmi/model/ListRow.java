/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.hmi.model;

import de.audi.atip.hmi.model.ListCell;

public abstract class ListRow {
    int index = -1;
    protected ListCell[] cells;

    public ListRow() {
    }

    public ListRow(ListCell[] listCellArray) {
        this.cells = listCellArray;
    }

    public void setCells(ListCell[] listCellArray) {
        this.cells = listCellArray;
    }

    public ListCell getCell(int n) throws IndexOutOfBoundsException, NegativeArraySizeException {
        return this.cells[n];
    }

    public ListCell[] getCells() {
        return this.cells;
    }

    public int getColumnCount() {
        return this.cells.length;
    }

    public Class getColumnType(int n) throws IndexOutOfBoundsException, NegativeArraySizeException {
        return this.cells[n].getClass();
    }

    public abstract boolean equals(Object var1);

    public String toString() {
        if (this.cells == null) {
            return super.toString();
        }
        StringBuffer stringBuffer = new StringBuffer(super.toString());
        stringBuffer.append(':');
        for (int i = 0; i < this.cells.length; ++i) {
            ListCell listCell = this.cells[i];
            stringBuffer.append(' ');
            stringBuffer.append(listCell != null ? listCell.toString() : "null");
        }
        return stringBuffer.toString();
    }
}

