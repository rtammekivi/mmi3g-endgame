/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view.combi;

import de.audi.atip.hmi.combi.CombiElementBank;
import de.audi.atip.hmi.event.WheelButtonEvent;
import de.audi.atip.hmi.modelaccess.RangeModelGUI;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.RedrawContext;
import de.audi.tghu.hmi.view.combi.CombiWidget;

public class CombiRotary
extends AbstractWidget
implements CombiWidget {
    public void keyTurned(WheelButtonEvent wheelButtonEvent) {
        if (!wheelButtonEvent.isConsumed()) {
            wheelButtonEvent.consume();
            int n = wheelButtonEvent.getDirection();
            int n2 = wheelButtonEvent.getClickCount();
            if (n == 0) {
                if (this.model != null) {
                    ((RangeModelGUI)this.model).increment(n2);
                }
            } else if (n == 1 && this.model != null) {
                ((RangeModelGUI)this.model).decrement(n2);
            }
        }
    }

    public void render(RedrawContext redrawContext) {
    }

    public void addDirtyCombiElements(CombiElementBank combiElementBank, boolean bl) {
        if (this.children != null) {
            CombiWidget combiWidget = null;
            int n = this.children.size();
            for (int i = 0; i < n; ++i) {
                combiWidget = (CombiWidget)this.children.get(i);
                combiWidget.addDirtyCombiElements(combiElementBank, bl);
                combiWidget.setDirtyFlag(false);
            }
        }
    }

    public boolean isCell() {
        return false;
    }

    public boolean isFrame() {
        return false;
    }

    public void setLogicalWidgetID(int n) {
    }

    public void setDirtyFlag(boolean bl) {
    }
}

