/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.hmi.combi;

import de.audi.atip.hmi.combi.AbstractCombiElement;

public class CombiTextElement
extends AbstractCombiElement {
    public String text = null;
    public boolean highlighted = false;

    public final void setText(String string) {
        if (this.text != null) {
            if (string != null) {
                if (this.text.compareTo(string) != 0) {
                    this.text = string;
                    this.dirty = true;
                }
            } else {
                this.text = string;
                this.dirty = true;
            }
        } else if (string != null) {
            this.text = string;
            this.dirty = true;
        }
    }

    public final void setHighlighted(boolean bl) {
        if (this.highlighted != bl) {
            this.highlighted = bl;
            this.dirty = true;
        }
    }

    public final void copy(CombiTextElement combiTextElement) {
        super.copy(combiTextElement);
        combiTextElement.text = this.text;
        combiTextElement.highlighted = this.highlighted;
    }

    public void reset() {
        this.setText(null);
        this.setHighlighted(false);
    }

    public String toString() {
        return "text: " + this.text + " | highlighted: " + this.highlighted;
    }
}

