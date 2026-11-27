// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.atip.hmi.model;

import de.audi.atip.hmi.modelaccess.RangeModelApp;
import de.audi.atip.hmi.modelaccess.RangeModelGUI;

public class RangeModel extends ButtonModel implements RangeModelGUI, RangeModelApp
{
    private int maximum;
    private int minimum;
    private int step;
    private int value;
    private int medialPosition;
    
    public RangeModel(final int n) {
        super(n);
        this.maximum = 9;
        this.step = 1;
        this.medialPosition = 5;
    }
    
    public RangeModel(final int n, final int n2) {
        super(n, n2);
        this.maximum = 9;
        this.step = 1;
        this.medialPosition = 5;
    }
    
    public String dumpContent() {
        final StringBuffer sb = new StringBuffer(100);
        sb.append(super.dumpContent());
        synchronized (super.mutex) {
            sb.append("\nvalue: ");
            sb.append(this.value);
            sb.append("\nmaximum: ");
            sb.append(this.maximum);
            sb.append("\nminimum: ");
            sb.append(this.minimum);
            sb.append("\nstep: ");
            sb.append(this.step);
            sb.append("\nmedialPosition: ");
            sb.append(this.medialPosition);
        }
        return sb.toString();
    }
    
    protected void copy(final AbstractModel abstractModel) {
        try {
            synchronized (super.mutex) {
                final RangeModel rangeModel = (RangeModel)abstractModel;
                this.minimum = rangeModel.minimum;
                this.maximum = rangeModel.maximum;
                this.value = rangeModel.value;
                this.step = rangeModel.step;
                this.medialPosition = rangeModel.medialPosition;
                super.copy(abstractModel);
            }
        }
        catch (final Exception ex) {
            AbstractModel.LC.log(10000, 1966154, abstractModel, super.id, ex);
        }
    }
    
    public int getModelType() {
        return 5;
    }
    
    public boolean isEmpty() {
        return false;
    }
    
    public int getMaximum() {
        return this.maximum;
    }
    
    public int getMinimum() {
        return this.minimum;
    }
    
    public int getStep() {
        return this.step;
    }
    
    public int getValue() {
        return this.value;
    }
    
    public void setLimits(final int n, final int n2, final int step) {
        AbstractModel.LC.log(10000000, "(%1) RangeModel.setLimits() min:%2 max:%3", super.id, n, n2);
        final boolean updateData;
        synchronized (super.mutex) {
            this.step = step;
            updateData = this.updateData(this.value, n, n2);
        }
        if (updateData) {
            this.fireModelUpdateEvent(1, this.value);
        }
        this.fireModelUpdateEvent(4, n, n2);
    }
    
    public void setLimits(final int n, final int n2, final int n3, final int medialPosition) {
        this.medialPosition = medialPosition;
        this.setLimits(n, n2, n3);
    }
    
    public void setMedialPosition(final int medialPosition) {
        this.medialPosition = medialPosition;
    }
    
    public void setRangeListener(final RangeListener buttonListener) {
        this.setButtonListener(buttonListener);
    }
    
    public void setValue(final int n) {
        AbstractModel.LC.log(10000000, "(%1) RangeModel.setValue( %2 )", super.id, n);
        synchronized (super.mutex) {
            this.updateData(n);
        }
        this.fireModelUpdateEvent(1, n);
    }
    
    protected void updateData(final int n) {
        this.updateData(n, this.minimum, this.maximum);
    }
    
    private boolean updateData(int value, final int minimum, final int maximum) {
        this.minimum = minimum;
        this.maximum = maximum;
        boolean b = false;
        if (value < minimum) {
            AbstractModel.LC.log(1000000, "(%1) RangeModel.updateData() --> correct value:%2 to min:%3", super.id, value, minimum);
            value = minimum;
            b = true;
        }
        else if (value > maximum) {
            AbstractModel.LC.log(1000000, "(%1) RangeModel.updateData() --> correct value:%2 to max:%3", super.id, value, maximum);
            value = maximum;
            b = true;
        }
        if (value != this.value) {
            this.value = value;
            this.stateChanged();
        }
        return b;
    }
    
    public void decrement(final int n) {
        try {
            ((RangeListener)super.buttonListener).decrement(super.id, n);
        }
        catch (final Exception ex) {
            this.handleListenerException(ex);
        }
    }
    
    public void increment(final int n) {
        try {
            ((RangeListener)super.buttonListener).increment(super.id, n);
        }
        catch (final Exception ex) {
            this.handleListenerException(ex);
        }
    }
    
    public int getMedialPosition() {
        return this.medialPosition;
    }
}
