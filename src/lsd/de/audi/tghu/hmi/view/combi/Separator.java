/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view.combi;

import de.audi.atip.hmi.combi.CombiElementBank;
import de.audi.atip.hmi.combi.CombiTextElement;
import de.audi.tghu.hmi.view.AbstractLineWidget;
import de.audi.tghu.hmi.view.RedrawContext;
import de.audi.tghu.hmi.view.combi.CombiWidget;

public class Separator
extends AbstractLineWidget
implements CombiWidget {
    protected static final String DEFAULT_SEPARATOR_TEXT = "---";
    protected static String SEPARATOR_TEXT = "---";
    private boolean dirtyFlag = false;

    public static void setSeparatorText(String string) {
        SEPARATOR_TEXT = string;
    }

    public void render(RedrawContext redrawContext) {
    }

    public void setInvalid(boolean bl) {
        super.setInvalid(bl);
        if (bl) {
            this.setDirtyFlag(bl);
        }
    }

    public boolean isFocusable(int n) {
        return false;
    }

    public void comboBoxOpened(boolean bl) {
    }

    public void setPaintArea(int n, int n2, int n3, int n4, int n5, int n6, int n7) {
        this.lineOffset = n5;
        this.visibleRows = n6;
        this.pageLine = n7;
        this.setOnScreen(n6 > 0);
        this.setInvalid(true);
    }

    public void addDirtyCombiElements(CombiElementBank combiElementBank, boolean bl) {
        if (this.dirtyFlag && this.isOnScreen() && !bl) {
            CombiTextElement combiTextElement = combiElementBank.getTextElementAt(1 + this.pageLine);
            combiTextElement.setText(SEPARATOR_TEXT);
            combiTextElement.setHighlighted(false);
        }
    }

    public boolean isCell() {
        return true;
    }

    public boolean isFrame() {
        return false;
    }

    public void setDirtyFlag(boolean bl) {
        this.dirtyFlag = bl;
    }

    public void setLogicalWidgetID(int n) {
    }
}

