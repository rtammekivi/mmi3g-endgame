/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.hmi.model;

import de.audi.atip.hmi.model.ListCell;

public class ImageListCell
implements ListCell {
    public static final int SUBMENU = 1;
    private int imageType;

    public ImageListCell(int n) {
        this.imageType = n;
    }

    public void setImageType(int n) {
        this.imageType = n;
    }

    public int getImageType() {
        return this.imageType;
    }

    public boolean equals(ListCell listCell) {
        if (listCell == null || !(listCell instanceof ImageListCell)) {
            return false;
        }
        return this.imageType == ((ImageListCell)listCell).imageType;
    }

    public String toString() {
        return Integer.toString(this.imageType);
    }
}

