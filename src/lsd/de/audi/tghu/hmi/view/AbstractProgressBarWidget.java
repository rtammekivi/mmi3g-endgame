/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.atip.hmi.event.ModelUpdateEvent;
import de.audi.atip.hmi.modelaccess.RangeModelGUI;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.HMITerminalImpl;

public abstract class AbstractProgressBarWidget
extends AbstractWidget {
    protected int currentValue = 0;
    protected int maxValue = 100;
    protected int minValue = 0;

    public void connected(HMITerminalImpl hMITerminalImpl, AbstractScreenFactory abstractScreenFactory, boolean bl) {
        super.connected(hMITerminalImpl, abstractScreenFactory, bl);
        if (this.model != null) {
            this.updateLimits();
            this.updateValue();
        }
    }

    public float getCurrentProcentage() {
        int n = this.maxValue - this.minValue;
        int n2 = this.currentValue - this.minValue;
        return (float)n2 * 100.0f / (float)n;
    }

    public int getCurrentValue() {
        return this.currentValue;
    }

    public int getMaxValue() {
        return this.maxValue;
    }

    public int getMinValue() {
        return this.minValue;
    }

    public void processModelUpdateEvent(ModelUpdateEvent modelUpdateEvent) {
        if (modelUpdateEvent.getModelType() == 5) {
            switch (modelUpdateEvent.getUpdateType()) {
                case 1: {
                    this.updateValue();
                    break;
                }
                case 4: {
                    this.updateLimits();
                    break;
                }
                case 2: {
                    super.setStatus(modelUpdateEvent.getClientData1());
                    break;
                }
                default: {
                    AbstractWidget.logChannel.log(10000, "AbstractProgressBarWidget#processModelUpdateEvent unknown updateType: %1 ", (long)modelUpdateEvent.getUpdateType());
                }
            }
            this.setCompositeDirty(0);
        }
    }

    public void setCurrentValue(int n) {
        if (n < this.minValue) {
            this.currentValue = this.minValue;
        } else if (n > this.maxValue) {
            this.currentValue = this.maxValue;
        } else {
            this.currentValue = n;
        }
    }

    public void setRange(int n, int n2) throws IllegalArgumentException {
        if (n >= n2) {
            throw new IllegalArgumentException("Illegal Argument: minVal >= maxVal");
        }
        this.minValue = n;
        this.maxValue = n2;
    }

    private void updateLimits() {
        if (super.model == null || !(super.model instanceof RangeModelGUI)) {
            return;
        }
        final RangeModelGUI rangeModelGUI = (RangeModelGUI)super.model;
        final int maximum = rangeModelGUI.getMaximum();
        final int minimum = rangeModelGUI.getMinimum();
        if (maximum <= minimum) {
            return;
        }
        this.maxValue = maximum;
        this.minValue = minimum;
    }

    private void updateValue() {
        if (this.model == null || !(this.model instanceof RangeModelGUI)) {
            return;
        }
        RangeModelGUI rangeModelGUI = (RangeModelGUI)this.model;
        int n = rangeModelGUI.getValue();
        if (n < this.minValue || n > this.maxValue) {
            return;
        }
        this.currentValue = n;
    }
}

