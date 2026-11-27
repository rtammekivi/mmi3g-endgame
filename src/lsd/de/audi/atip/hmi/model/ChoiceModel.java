/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.hmi.model;

import de.audi.atip.hmi.model.AbstractModel;
import de.audi.atip.hmi.model.ButtonModel;
import de.audi.atip.hmi.model.ChoiceListener;
import de.audi.atip.hmi.model.JoystickListener;
import de.audi.atip.hmi.modelaccess.ChoiceModelApp;
import de.audi.atip.hmi.modelaccess.ChoiceModelGUI;

public class ChoiceModel
extends ButtonModel
implements ChoiceModelApp,
ChoiceModelGUI {
    private int value;
    private boolean forceUpdate;

    public ChoiceModel(int n) {
        super(n, 0);
    }

    public ChoiceModel(int n, int n2) {
        super(n, n2);
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public String dumpContent() {
        StringBuffer stringBuffer = new StringBuffer(100);
        stringBuffer.append(super.dumpContent());
        synchronized (this.mutex) {
            stringBuffer.append("\nvalue: ");
            stringBuffer.append(this.value);
            stringBuffer.append("\nforceUpdate: ");
            stringBuffer.append(this.forceUpdate);
        }
        return stringBuffer.toString();
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    protected void copy(AbstractModel abstractModel) {
        try {
            synchronized (this.mutex) {
                ChoiceModel choiceModel = (ChoiceModel)abstractModel;
                this.value = choiceModel.value;
                super.copy(abstractModel);
            }
        }
        catch (Exception exception) {
            AbstractModel.LC.log(10000, 1966149, (Object)abstractModel, (long)this.id, (Throwable)exception);
        }
    }

    public int getModelType() {
        return 2;
    }

    public boolean isEmpty() {
        return this.value < 0;
    }

    public int getValue() {
        return this.value;
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void setValue(final int value) {
        AbstractModel.LC.log(10000000, "(%1) ChoiceModel.setValue( %2 )", super.id, value);
        final boolean b;
        synchronized (super.mutex) {
            b = (this.forceUpdate || value != this.value);
            if (b) {
                this.value = value;
                this.stateChanged();
            }
        }
        if (b) {
            this.fireModelUpdateEvent(1, value);
        }
    }

    public void setChoiceListener(ChoiceListener choiceListener) {
        this.setButtonListener(choiceListener);
    }

    public void forceUpdate(boolean bl) {
        this.forceUpdate = bl;
    }

    public void itemSelected(int n, int n2) {
        try {
            ((ChoiceListener)this.buttonListener).itemSelected(this.id, n, n2);
        }
        catch (Exception exception) {
            this.handleListenerException(exception);
        }
    }

    public void joyN() {
        if (this.buttonListener instanceof JoystickListener) {
            try {
                ((JoystickListener)this.buttonListener).stickN(this.id);
            }
            catch (Exception exception) {
                this.handleListenerException(exception);
            }
        }
    }

    public void joyNW() {
        if (this.buttonListener instanceof JoystickListener) {
            try {
                ((JoystickListener)this.buttonListener).stickNW(this.id);
            }
            catch (Exception exception) {
                this.handleListenerException(exception);
            }
        }
    }

    public void joyW() {
        if (this.buttonListener instanceof JoystickListener) {
            try {
                ((JoystickListener)this.buttonListener).stickW(this.id);
            }
            catch (Exception exception) {
                this.handleListenerException(exception);
            }
        }
    }

    public void joySW() {
        if (this.buttonListener instanceof JoystickListener) {
            try {
                ((JoystickListener)this.buttonListener).stickSW(this.id);
            }
            catch (Exception exception) {
                this.handleListenerException(exception);
            }
        }
    }

    public void joyS() {
        if (this.buttonListener instanceof JoystickListener) {
            try {
                ((JoystickListener)this.buttonListener).stickS(this.id);
            }
            catch (Exception exception) {
                this.handleListenerException(exception);
            }
        }
    }

    public void joySE() {
        if (this.buttonListener instanceof JoystickListener) {
            try {
                ((JoystickListener)this.buttonListener).stickSE(this.id);
            }
            catch (Exception exception) {
                this.handleListenerException(exception);
            }
        }
    }

    public void joyE() {
        if (this.buttonListener instanceof JoystickListener) {
            try {
                ((JoystickListener)this.buttonListener).stickE(this.id);
            }
            catch (Exception exception) {
                this.handleListenerException(exception);
            }
        }
    }

    public void joyNE() {
        if (this.buttonListener instanceof JoystickListener) {
            try {
                ((JoystickListener)this.buttonListener).stickNE(this.id);
            }
            catch (Exception exception) {
                this.handleListenerException(exception);
            }
        }
    }

    public void joyIdle() {
        if (this.buttonListener instanceof JoystickListener) {
            try {
                ((JoystickListener)this.buttonListener).stickIdle(this.id);
            }
            catch (Exception exception) {
                this.handleListenerException(exception);
            }
        }
    }
}

