/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.hmi.combi;

import de.audi.atip.hmi.combi.AbstractCombiElement;

public class CombiCursorBarElement
extends AbstractCombiElement {
    public int position;
    public boolean showCursor;
    public boolean showArrowUp;
    public boolean showArrowDown;

    public final void copy(CombiCursorBarElement combiCursorBarElement) {
        super.copy(combiCursorBarElement);
        combiCursorBarElement.position = this.position;
        combiCursorBarElement.showCursor = this.showCursor;
        combiCursorBarElement.showArrowUp = this.showArrowUp;
        combiCursorBarElement.showArrowDown = this.showArrowDown;
    }

    public void reset() {
        this.position = 0;
        this.showCursor = false;
        this.showArrowUp = false;
        this.showArrowDown = false;
        this.dirty = true;
    }

    public String toString() {
        return "pos: " + this.position + " | visible: " + this.showCursor + " | up: " + this.showArrowUp + " | down: " + this.showArrowDown;
    }
}

