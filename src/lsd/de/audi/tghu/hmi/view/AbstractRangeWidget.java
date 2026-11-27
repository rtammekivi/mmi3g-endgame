/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.atip.hmi.event.ModelUpdateEvent;
import de.audi.atip.hmi.modelaccess.RangeModelGUI;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.Alignment;
import de.audi.tghu.hmi.view.HMITerminalImpl;

public abstract class AbstractRangeWidget
extends AbstractWidget
implements Alignment {
    protected int currentValue = 0;
    protected int maximum = 1;
    protected int minimum = 0;
    protected int steps = 1;
    protected int[] replacementIDs = null;
    protected int alignmentH = 1;
    protected int alignmentV = 4;
    protected int textId = -1;

    public void setLimits(int n, int n2, int n3) {
        if (n3 < 1) {
            n3 = 1;
        }
        this.minimum = n;
        this.maximum = n2;
        this.steps = n3;
    }

    public void setAlignment(int n, int n2) {
        this.alignmentH = n;
        this.alignmentV = n2;
    }

    public void setReplacementIDs(int[] nArray) {
        this.replacementIDs = nArray;
    }

    public int[] getReplacementIDs() {
        return this.replacementIDs;
    }

    public void connected(HMITerminalImpl hMITerminalImpl, AbstractScreenFactory abstractScreenFactory, boolean bl) {
        this.initConnect(hMITerminalImpl, abstractScreenFactory);
        this.freeComposites();
        this.updateValue();
        this.propagateConnected(hMITerminalImpl, abstractScreenFactory, bl);
    }

    public void processModelUpdateEvent(ModelUpdateEvent modelUpdateEvent) {
        if (modelUpdateEvent.getModelId() == this.model.getID() && modelUpdateEvent.getModelType() == 5) {
            switch (modelUpdateEvent.getUpdateType()) {
                case 1: {
                    this.updateValue();
                    break;
                }
                case 2: {
                    this.setStatus(modelUpdateEvent.getClientData1());
                    break;
                }
                default: {
                    AbstractWidget.logChannel.log(10000, "AbstractRangeWidget#processModelUpdateEvent unknown updateType: %1", (long)modelUpdateEvent.getUpdateType());
                }
            }
        }
    }

    public void setTextId(int n) {
        this.textId = n;
    }

    protected void processTextReplacementUpdateEvent() {
        if (this.replacementIDs != null) {
            this.updateText();
        } else {
            AbstractWidget.logChannel.log(10000, "AbstractRangeWidget#processTextReplacementUpdateEvent event received, but there are no models configured at this widget: %1 which could have sent the event", (Object)this);
        }
    }

    protected void updateText() {
    }

    protected void updateValue() {
        if (this.model != null) {
            this.currentValue = ((RangeModelGUI)this.model).getValue();
        } else {
            AbstractWidget.logChannel.log(10000, "AbstractRangeWidget#updateValue no model configured.");
        }
    }

    public void setValue(int n) {
        this.currentValue = n;
    }

    public void setCompositeID(int n) {
        this.compositeID = n;
    }
}

