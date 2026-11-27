/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view.combi;

import de.audi.atip.hmi.combi.CombiElementBank;
import de.audi.atip.hmi.combi.CombiRGIElement;
import de.audi.atip.hmi.event.ModelUpdateEvent;
import de.audi.atip.hmi.modelaccess.DataModelGUI;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.tghu.hmi.view.DecoratorWidget;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.combi.CombiUtil;
import de.audi.tghu.hmi.view.combi.CombiWidget;

public class RGIWidget
extends DecoratorWidget
implements CombiWidget {
    public static final int X = 30;
    public static final int Y = 0;
    public static final int WIDTH = 240;
    public static final int HEIGHT = 165;
    private boolean dirtyFlag = false;
    private short[] data;

    public void connected(HMITerminalImpl hMITerminalImpl, AbstractScreenFactory abstractScreenFactory, boolean bl) {
        super.connected(hMITerminalImpl, abstractScreenFactory, bl);
        this.updateValue();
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

    protected void updateValue() {
        if (this.model != null && this.model.getModelType() == 11) {
            DataModelGUI dataModelGUI = (DataModelGUI)this.model;
            this.data = (short[])(Object)dataModelGUI.get();
            this.setDirtyFlag(true);
            CombiUtil.getLogChannel().log(10000000, "RGIWidget#updateValue - data: %1", (Object)this.data);
        }
    }

    public void setInvalid(boolean bl) {
        super.setInvalid(bl);
        if (bl) {
            this.setDirtyFlag(true);
        }
    }

    public void addDirtyCombiElements(CombiElementBank combiElementBank, boolean bl) {
        CombiUtil.getLogChannel().log(10000000, "RGIWidget#addDirtyCombiElements - dirtyFlag: %1, hidden: %2", this.dirtyFlag, bl);
        if (this.dirtyFlag) {
            CombiRGIElement combiRGIElement = combiElementBank.getRGIElement();
            combiRGIElement.dirty = true;
            combiRGIElement.rgiStream = this.data;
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

