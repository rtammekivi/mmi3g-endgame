/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view.combi;

import de.audi.atip.hmi.combi.CombiElementBank;
import de.audi.atip.hmi.combi.CombiIntegerElement;
import de.audi.atip.hmi.event.ModelUpdateEvent;
import de.audi.atip.hmi.modelaccess.ChoiceModelGUI;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.RedrawContext;
import de.audi.tghu.hmi.view.combi.CombiWidget;

public class CombiBar
extends AbstractWidget
implements CombiWidget {
    private int logicalID = -1;
    private boolean dirtyFlag = false;
    protected int currentValue = 0;

    public void connected(HMITerminalImpl hMITerminalImpl, AbstractScreenFactory abstractScreenFactory, boolean bl) {
        super.connected(hMITerminalImpl, abstractScreenFactory, bl);
        this.updateValue();
    }

    public void render(RedrawContext redrawContext) {
        throw new UnsupportedOperationException("The CombiBar does not support rendering!");
    }

    public void processModelUpdateEvent(ModelUpdateEvent modelUpdateEvent) {
        switch (modelUpdateEvent.getUpdateType()) {
            case 1: {
                this.updateValue();
                break;
            }
            case 2: {
                this.setStatus(modelUpdateEvent.getClientData1());
                break;
            }
            default:
        }
    }

    private void updateValue() {
        this.currentValue = -1;
        if (this.model != null && this.model.getModelType() == 2) {
            ChoiceModelGUI choiceModelGUI = (ChoiceModelGUI)this.model;
            int n = choiceModelGUI.getValue();
            if (n < -1) {
                this.currentValue = -1;
            } else if (n == -1 || n == 0) {
                this.currentValue = n;
            } else if (n > 100) {
                this.currentValue = 100;
            } else if (0 < n && n <= 5) {
                this.currentValue = 1;
            } else {
                int n2 = 10;
                int n3 = 5;
                int n4 = 10;
                int n5 = n3 + 10;
                while (this.currentValue == -1 && n4 <= 100) {
                    if (n3 < n && n <= n5) {
                        this.currentValue = n4;
                        continue;
                    }
                    n3 += 10;
                    n4 += 10;
                    n5 += 10;
                }
            }
        }
        this.setDirtyFlag(true);
    }

    public void addDirtyCombiElements(CombiElementBank combiElementBank, boolean bl) {
        if (this.dirtyFlag && this.logicalID != -1) {
            CombiIntegerElement combiIntegerElement = combiElementBank.getIntegerElementAt(this.logicalID);
            combiIntegerElement.setValue(this.currentValue);
        }
    }

    public boolean isCell() {
        return true;
    }

    public boolean isFrame() {
        return false;
    }

    public void setLogicalWidgetID(int n) {
        this.logicalID = n;
    }

    public void setDirtyFlag(boolean bl) {
        this.dirtyFlag = bl;
    }
}

