/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view.combi;

import de.audi.atip.hmi.combi.CombiCursorBarElement;
import de.audi.atip.hmi.combi.CombiElementBank;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.tghu.hmi.view.AbstractCursorBarWidget;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.RedrawContext;
import de.audi.tghu.hmi.view.combi.CombiWidget;

public class CombiCursorBar
extends AbstractCursorBarWidget
implements CombiWidget {
    private boolean dirtyFlag = false;

    public void connected(HMITerminalImpl hMITerminalImpl, AbstractScreenFactory abstractScreenFactory, boolean bl) {
        super.connected(hMITerminalImpl, abstractScreenFactory, bl);
        this.pos0 = 0;
        this.setDirtyFlag(true);
    }

    public void disconnecting() {
        this.propagateDisconnecting();
    }

    public void render(RedrawContext redrawContext) {
        throw new UnsupportedOperationException("The CombiCursorBar does not support rendering!");
    }

    public void setArrowDown(boolean bl) {
        if (this.arrowDown != bl) {
            super.setArrowDown(bl);
            this.setDirtyFlag(true);
        }
    }

    public void setArrowUp(boolean bl) {
        if (this.arrowUp != bl) {
            super.setArrowUp(bl);
            this.setDirtyFlag(true);
        }
    }

    public void setPosition(int n, boolean bl) {
        if (n != this.position) {
            if (n < 4) {
                super.setPosition(n, bl);
                this.setDirtyFlag(true);
            } else {
                AbstractWidget.logChannel.log(10000, "CombiCursorBar#setPosition position is invalid. pos0: %1 pos: %2 absolutePosition: %3", (long)this.pos0, (long)n, (long)(this.pos0 + n));
            }
        }
    }

    public void showCursor(boolean bl) {
        if (bl != this.showCursor) {
            super.showCursor(bl);
            this.setDirtyFlag(true);
        }
    }

    public void addDirtyCombiElements(CombiElementBank combiElementBank, boolean bl) {
        if (this.dirtyFlag && !bl) {
            CombiCursorBarElement combiCursorBarElement = combiElementBank.getCursorBarElement();
            combiCursorBarElement.dirty = true;
            combiCursorBarElement.position = this.position;
            combiCursorBarElement.showCursor = this.showCursor;
            combiCursorBarElement.showArrowUp = this.arrowUp;
            combiCursorBarElement.showArrowDown = this.arrowDown;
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

