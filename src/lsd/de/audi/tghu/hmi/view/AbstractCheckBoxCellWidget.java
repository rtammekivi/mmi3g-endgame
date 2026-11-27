// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.hmi.view;

import de.audi.atip.hmi.modelaccess.ChoiceModelGUI;
import de.audi.atip.hmi.event.ModelUpdateEvent;

public abstract class AbstractCheckBoxCellWidget extends AbstractCellWidget
{
    protected int[] mapping;
    protected boolean checked;
    
    public AbstractCheckBoxCellWidget() {
        super(5);
    }
    
    public boolean isChecked() {
        return this.checked;
    }
    
    public void setMapping(final int[] mapping) {
        this.mapping = mapping;
    }
    
    public void setValue(final int n) {
        if (this.mapping != null) {
            int n2 = -1;
            for (int i = 0; i < this.mapping.length; ++i) {
                if (n == this.mapping[i]) {
                    n2 = i;
                    break;
                }
            }
            this.checked = (n2 <= 0);
        }
        else {
            this.checked = (n == 1);
        }
    }
    
    public void processModelUpdateEvent(final ModelUpdateEvent modelUpdateEvent) {
        if (modelUpdateEvent.getModelType() == 2) {
            switch (modelUpdateEvent.getUpdateType()) {
                case 1: {
                    this.updateValue();
                    if (super.parent.isInstance(32)) {
                        ((ICellManager)super.parent).cellChanged(this);
                        break;
                    }
                    AbstractWidget.logChannel.log(10000, "AbstractCheckBoxCellWidget#processModelUpdateEvent updateEvent received but parent is not a cell manager. this: %1 parent: %2", this, super.parent);
                    break;
                }
                case 2: {
                    this.setStatus(modelUpdateEvent.getClientData1());
                    break;
                }
                default: {
                    AbstractWidget.logChannel.log(10000, "CheckBoxWidget#processModelUpdateEvent unknown update type: %1 ", modelUpdateEvent.getUpdateType());
                    break;
                }
            }
            this.setCompositeDirty(0);
        }
    }
    
    protected void updateValue() {
        if (super.model != null) {
            this.setValue(((ChoiceModelGUI)super.model).getValue());
        }
    }
}
