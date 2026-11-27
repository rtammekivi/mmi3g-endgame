/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.fwhmi;

import de.audi.atip.hmi.event.JoystickEvent;
import de.audi.atip.hmi.event.KeyEvent;
import de.audi.atip.hmi.event.KeyListener;
import de.audi.atip.hmi.event.ModelUpdateEvent;
import de.audi.atip.hmi.event.WheelButtonEvent;
import de.audi.atip.hmi.modelaccess.ButtonModelGUI;
import de.audi.atip.hmi.modelaccess.HMIModelGUI;
import de.audi.atip.hmi.modelaccess.RangeModelGUI;
import de.audi.atip.hmi.view.Screen;
import de.audi.tghu.fwhmi.FwHMI;
import de.audi.tghu.fwhmi.VirtualButtonMultiModel;
import java.util.Vector;

public class VirtualButtonMultiModelImpl
implements KeyListener,
VirtualButtonMultiModel {
    protected HMIModelGUI model = null;
    protected Vector models = new Vector();
    protected int id;
    protected int keyCode;

    public VirtualButtonMultiModelImpl(int n) {
        this.id = n;
    }

    public VirtualButtonMultiModelImpl(int n, int n2) {
        this.id = n;
        this.keyCode = n2;
    }

    public int getModelID() {
        return this.id;
    }

    public void setModel(HMIModelGUI hMIModelGUI) {
        this.model = (ButtonModelGUI)hMIModelGUI;
    }

    public void addModel(ButtonModelGUI buttonModelGUI) {
        this.models.add(buttonModelGUI);
    }

    public void disconnecting() {
    }

    public void connected(Screen screen, boolean bl) {
    }

    public void setStatus(int n) {
    }

    public void notifyChange(int n, int n2) {
    }

    public void keyPressed(final KeyEvent keyEvent) {
        FwHMI.logATIPEvent.log(10000000, 2032420, keyEvent);
        if (this.model != null) {
            ((ButtonModelGUI)this.model).keyPressed();
            ((ButtonModelGUI)this.model).keyTyped();
        }
        if (this.models != null) {
            final int size = this.models.size();
            ButtonModelGUI buttonModelGUI;
            for (int i = 0; i < size; ++i) {
                buttonModelGUI = (ButtonModelGUI)this.models.get(i);
                FwHMI.logHMIServiceHMI.log(10000000, 2032421, buttonModelGUI);
                buttonModelGUI.keyPressed();
                buttonModelGUI.keyTyped();
            }
        }
    }

    public void keyReleased(final KeyEvent keyEvent) {
        FwHMI.logATIPEvent.log(10000000, 2032422, keyEvent);
        if (this.model != null) {
            ((ButtonModelGUI)this.model).keyReleased();
        }
        if (this.models != null) {
            final int size = this.models.size();
            ButtonModelGUI buttonModelGUI;
            for (int i = 0; i < size; ++i) {
                buttonModelGUI = (ButtonModelGUI)this.models.get(i);
                FwHMI.logHMIServiceHMI.log(10000000, 2032423, buttonModelGUI);
                buttonModelGUI.keyReleased();
            }
        }
    }

    public void keyTurned(WheelButtonEvent wheelButtonEvent) {
        FwHMI.logATIPEvent.log(10000000, 2032424, (Object)wheelButtonEvent);
        if (this.model != null && this.model instanceof RangeModelGUI) {
            if (wheelButtonEvent.getDirection() == 1) {
                ((RangeModelGUI)this.model).decrement(wheelButtonEvent.getClickCount());
            } else {
                ((RangeModelGUI)this.model).increment(wheelButtonEvent.getClickCount());
            }
        }
    }

    public void keyMoved(JoystickEvent joystickEvent) {
    }

    public void processModelUpdateEvent(ModelUpdateEvent modelUpdateEvent) {
        System.out.println("VirtualButtonMultiModelImpl.processModelUpdateEvent(): event == " + modelUpdateEvent);
    }
}

