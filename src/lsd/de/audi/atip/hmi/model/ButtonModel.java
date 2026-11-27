// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.atip.hmi.model;

import de.audi.atip.hmi.modelaccess.ButtonModelApp;
import de.audi.atip.hmi.modelaccess.ButtonModelGUI;

public class ButtonModel extends AbstractModel implements ButtonModelGUI, ButtonModelApp
{
    private boolean pressed;
    ButtonListener buttonListener;
    
    public ButtonModel(final int n) {
        super(n, 0);
        this.buttonListener = AbstractModel.DUMMY_LISTENER;
    }
    
    public ButtonModel(final int n, final int n2) {
        super(n, n2);
        this.buttonListener = AbstractModel.DUMMY_LISTENER;
    }
    
    public String dumpContent() {
        final StringBuffer sb = new StringBuffer();
        sb.append(super.dumpContent());
        sb.append("\nPressed: ");
        sb.append(this.pressed);
        sb.append("\nButtonListener: ");
        sb.append(this.buttonListener);
        return sb.toString();
    }
    
    protected void copy(final AbstractModel abstractModel) {
        try {
            synchronized (super.mutex) {
                final ButtonModel buttonModel = (ButtonModel)abstractModel;
                this.pressed = buttonModel.pressed;
                this.setChangeState(buttonModel.getChangeState());
            }
        }
        catch (final Exception ex) {
            AbstractModel.LC.log(10000, 1966164, abstractModel, super.id, ex);
        }
    }
    
    public int getModelType() {
        return 1;
    }
    
    public boolean isEmpty() {
        return false;
    }
    
    public void setButtonListener(final ButtonListener buttonListener) {
        if (buttonListener != null) {
            this.buttonListener = buttonListener;
        }
    }
    
    public void setPressed(final boolean pressed) {
        synchronized (super.mutex) {
            if (this.pressed != pressed) {
                this.pressed = pressed;
                this.stateChanged();
            }
        }
        this.fireModelUpdateEvent(1);
    }
    
    public boolean getPressed() {
        return this.pressed;
    }
    
    public void keyPressed() {
        try {
            this.buttonListener.keyPressed(super.id);
        }
        catch (final Exception ex) {
            this.handleListenerException(ex);
        }
    }
    
    public void keyReleased() {
        try {
            this.buttonListener.keyReleased(super.id);
        }
        catch (final Exception ex) {
            this.handleListenerException(ex);
        }
    }
    
    public void keyTyped() {
        try {
            this.buttonListener.keyTyped(super.id);
        }
        catch (final Exception ex) {
            this.handleListenerException(ex);
        }
    }
}
