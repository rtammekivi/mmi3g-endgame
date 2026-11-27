/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.fwhmi;

import de.audi.atip.hmi.event.JoystickEvent;
import de.audi.atip.hmi.event.KeyEvent;
import de.audi.atip.hmi.event.KeyListener;
import de.audi.atip.hmi.event.ModelUpdateEvent;
import de.audi.atip.hmi.event.WheelButtonEvent;
import de.audi.atip.hmi.model.BrowserModel;
import de.audi.atip.hmi.modelaccess.ButtonModelGUI;
import de.audi.atip.hmi.modelaccess.HMIModelGUI;
import de.audi.atip.hmi.modelaccess.RangeModelGUI;
import de.audi.atip.hmi.view.HMIView;
import de.audi.atip.hmi.view.Screen;

public class VirtualButton
implements HMIView,
KeyListener {
    private static final boolean DEBUG = false;
    private int id;
    protected HMIModelGUI model = null;

    public VirtualButton(int n) {
        this.id = n;
    }

    public VirtualButton(int n, int n2) {
        this.id = n;
    }

    public int getModelID() {
        return this.id;
    }

    public void setModel(HMIModelGUI hMIModelGUI) {
        this.model = hMIModelGUI;
    }

    public void setStatus(int n) {
    }

    public void disconnecting() {
    }

    public void connected(Screen screen, boolean bl) {
    }

    public void processModelUpdateEvent(ModelUpdateEvent modelUpdateEvent) {
    }

    public void keyPressed(KeyEvent keyEvent) {
        if (this.model != null) {
            ((ButtonModelGUI)this.model).keyPressed();
            ((ButtonModelGUI)this.model).keyTyped();
        }
    }

    public void keyReleased(KeyEvent keyEvent) {
        if (this.model != null) {
            ((ButtonModelGUI)this.model).keyReleased();
        }
    }

    public void keyTurned(WheelButtonEvent wheelButtonEvent) {
        if (this.model != null && this.model instanceof RangeModelGUI) {
            if (wheelButtonEvent.getDirection() == 1) {
                ((RangeModelGUI)this.model).decrement(wheelButtonEvent.getClickCount());
            } else {
                ((RangeModelGUI)this.model).increment(wheelButtonEvent.getClickCount());
            }
        }
    }

    public void keyMoved(JoystickEvent joystickEvent) {
        if (this.model != null && this.model instanceof BrowserModel) {
            BrowserModel browserModel = (BrowserModel)this.model;
            switch (joystickEvent.getDirection()) {
                case 2: {
                    browserModel.moveN(1);
                    break;
                }
                case 3: {
                    browserModel.moveNE(1);
                    break;
                }
                case 4: {
                    browserModel.moveE(1);
                    break;
                }
                case 5: {
                    browserModel.moveSE(1);
                    break;
                }
                case 6: {
                    browserModel.moveS(1);
                    break;
                }
                case 7: {
                    browserModel.moveSW(1);
                    break;
                }
                case 8: {
                    browserModel.moveW(1);
                    break;
                }
                case 1: {
                    browserModel.moveNW(1);
                    break;
                }
                default:
            }
        }
    }
}

