/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.hmi.model;

import de.audi.atip.hmi.model.ListCell;

public class TextListCell
implements ListCell {
    private String text;

    public TextListCell(String string) {
        this.text = string;
    }

    public void setText(String string) {
        this.text = string;
    }

    public String getText() {
        return this.text;
    }

    public String toString() {
        return this.text;
    }

    public boolean equals(ListCell listCell) {
        if (listCell == null || !(listCell instanceof TextListCell)) {
            return false;
        }
        String string = ((TextListCell)listCell).text;
        if (this.text == null) {
            return this.text == null && string == null;
        }
        return this.text.equals(string);
    }
}

