// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.atip.hmi.model;

import de.audi.atip.hmi.modelaccess.LabelModelApp;
import de.audi.atip.hmi.modelaccess.LabelModelGUI;

public class LabelModel extends AbstractModel implements LabelModelGUI, LabelModelApp
{
    private String text;
    
    public LabelModel(final int n) {
        super(n, 0);
    }
    
    public String dumpContent() {
        final StringBuffer sb = new StringBuffer(100);
        sb.append(super.dumpContent());
        sb.append("\ntext: ");
        sb.append('\"');
        sb.append(this.text);
        sb.append('\"');
        return sb.toString();
    }
    
    public boolean isEmpty() {
        synchronized (super.mutex) {
            return this.text == null || this.text.length() == 0;
        }
    }
    
    public int getModelType() {
        return 3;
    }
    
    protected void copy(final AbstractModel abstractModel) {
        try {
            synchronized (super.mutex) {
                final LabelModel labelModel = (LabelModel)abstractModel;
                this.text = labelModel.text;
                this.setChangeState(labelModel.getChangeState());
            }
        }
        catch (final Exception ex) {
            AbstractModel.LC.log(10000, 1966127, abstractModel, super.id, ex);
        }
    }
    
    public String getText() {
        return this.text;
    }
    
    public int getLength() {
        synchronized (super.mutex) {
            return (this.text != null) ? this.text.length() : 0;
        }
    }
    
    public synchronized void setText(final String text) {
        synchronized (super.mutex) {
            this.text = text;
            this.stateChanged();
        }
        this.fireModelUpdateEvent(1);
    }
}
