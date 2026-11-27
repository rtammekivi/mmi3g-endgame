/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view.combi;

import de.audi.atip.hmi.combi.CombiElementBank;
import de.audi.atip.hmi.combi.CombiTextElement;
import de.audi.atip.hmi.event.KeyEvent;
import de.audi.tghu.hmi.view.IMenuManager;
import de.audi.tghu.hmi.view.MenuItem;
import de.audi.tghu.hmi.view.RedrawContext;
import de.audi.tghu.hmi.view.combi.AbstractCombiLabel;
import de.audi.tghu.hmi.view.combi.CombiWidget;

public class CombiMultiline
extends AbstractCombiLabel
implements MenuItem,
CombiWidget {
    protected boolean dirtyFlag = false;
    protected int visibleRowsPerPage;
    protected int lineOffset;
    protected int visibleRows;
    protected int pageLine;
    protected int widgetID = -1;

    public CombiMultiline() {
        this.role |= 1;
        this.multiLine = true;
    }

    public void setVisible(boolean bl) {
        if (this.isVisible() != bl) {
            super.setVisible(bl);
            if (this.parent != null && this.parent.isInstance(2)) {
                ((IMenuManager)((Object)this.parent)).visibilityChanged(this);
            }
        }
    }

    protected void updateText() {
        int n = this.numberOfRows;
        super.updateText();
        this.setInvalid(true);
        if (n != this.numberOfRows && this.parent != null && this.parent.isInstance(2)) {
            ((IMenuManager)((Object)this.parent)).sizeChanged(this, true, 0);
        }
    }

    public void setFixedNumberOfRows(int n) {
        this.fixedNumberOfRows = n;
    }

    public void comboBoxOpened(boolean bl) {
    }

    public int getMaxNumberOfRows() {
        return this.numberOfRows;
    }

    public int getNumberOfRows() {
        return this.numberOfRows;
    }

    public int getRowsToFocus() {
        return this.numberOfRows;
    }

    public int getSelected() {
        return -1;
    }

    public int getSizeForTabulator(int n) {
        return 0;
    }

    public int getWidgetID() {
        return this.widgetID;
    }

    public boolean isFocusable(int n) {
        return false;
    }

    public boolean isHighlighted(int n) {
        return this.isHighlighted();
    }

    public void keyPressed(KeyEvent keyEvent, int n) {
    }

    public void keyReleased(KeyEvent keyEvent, int n) {
    }

    public void notifyFocusedPosition(int n) {
    }

    public void pageFlipStopped() {
    }

    public void preparePageFlipAnimation(int n) {
    }

    public int releaseNextLine(int n) {
        return 0;
    }

    public int releasePreviousLine(int n) {
        return 0;
    }

    public void releaseStaticComposites() {
    }

    public void render(RedrawContext redrawContext) {
    }

    public int renderNextLine(int n, int n2, int n3, int n4) {
        return 0;
    }

    public int renderPreviousLine(int n, int n2, int n3, int n4, int n5) {
        return 0;
    }

    public void setHighlighted(int n) {
        this.setHighlighted(n >= 0);
    }

    public void setPaintArea(int n, int n2, int n3, int n4, int n5, int n6, int n7) {
        this.lineOffset = n5;
        this.visibleRows = n6;
        this.pageLine = n7;
        if (n6 > 0) {
            this.setOnScreen(true);
            this.setInvalid(true);
        } else {
            this.setOnScreen(false);
        }
    }

    public void setInvalid(boolean bl) {
        super.setInvalid(bl);
        if (bl) {
            this.setDirtyFlag(bl);
        }
    }

    public void setVisibleRowsPerPage(int n) {
        this.visibleRowsPerPage = n;
    }

    public void setWidgetID(int n) {
        this.widgetID = n;
    }

    public void showToolTip(int n, int n2, boolean bl) {
    }

    public boolean supportsToolTip() {
        return false;
    }

    public void addDirtyCombiElements(CombiElementBank combiElementBank, boolean bl) {
        if (this.dirtyFlag && this.isOnScreen() && !bl) {
            if (this.multiLineParts != null) {
                for (int i = 0; i < this.visibleRows; ++i) {
                    CombiTextElement combiTextElement = combiElementBank.getTextElementAt(1 + this.pageLine + i);
                    combiTextElement.setText(this.multiLineParts[this.lineOffset + i]);
                    combiTextElement.setHighlighted(this.isHighlighted());
                }
            } else {
                CombiTextElement combiTextElement = combiElementBank.getTextElementAt(1 + this.pageLine);
                combiTextElement.setText(this.text);
                combiTextElement.setHighlighted(this.isHighlighted());
            }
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

    public boolean isEnumerable(int n) {
        return false;
    }

    public void setSDSMode(boolean bl) {
    }
}

