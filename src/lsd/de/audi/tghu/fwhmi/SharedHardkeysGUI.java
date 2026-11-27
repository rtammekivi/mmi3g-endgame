/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.fwhmi;

import de.audi.atip.hmi.IRootWindow;
import de.audi.atip.hmi.event.JoystickEvent;
import de.audi.atip.hmi.event.KeyEvent;
import de.audi.atip.hmi.event.KeyListener;
import de.audi.atip.hmi.event.WheelButtonEvent;
import de.audi.atip.hmi.view.HMIView;
import de.audi.tghu.fwhmi.FwHMI;
import de.audi.tghu.fwhmi.VirtualButtonMultiModelImpl;
import de.audi.tghu.fwhmi.VirtualGUI;

public class SharedHardkeysGUI
implements VirtualGUI,
KeyListener {
    private HMIView[] views = new HMIView[5];
    private VirtualButtonMultiModelImpl virtualButtonPrev;
    private VirtualButtonMultiModelImpl virtualButtonNext;
    private VirtualButtonMultiModelImpl virtualButtonSDS;
    private VirtualButtonMultiModelImpl virtualButtonRCAC;
    private VirtualButtonMultiModelImpl virtualButtonInfo;

    public SharedHardkeysGUI() {
        FwHMI.logHMIServiceHMI.log(10000000, 2032412);
        this.virtualButtonPrev = new VirtualButtonMultiModelImpl(1, 13);
        this.views[0] = this.virtualButtonPrev;
        this.virtualButtonNext = new VirtualButtonMultiModelImpl(2, 14);
        this.views[1] = this.virtualButtonNext;
        this.virtualButtonSDS = new VirtualButtonMultiModelImpl(4, 21);
        this.views[2] = this.virtualButtonSDS;
        this.virtualButtonRCAC = new VirtualButtonMultiModelImpl(5, 36);
        this.views[3] = this.virtualButtonRCAC;
        this.virtualButtonInfo = new VirtualButtonMultiModelImpl(6, 43);
        this.views[4] = this.virtualButtonInfo;
        FwHMI.logHMIServiceHMI.log(10000000, 2032413);
    }

    public HMIView[] getViews() {
        return this.views;
    }

    public void setRootWindow(IRootWindow iRootWindow) {
        iRootWindow.addHardkeyListener(this);
    }

    public void keyTurned(WheelButtonEvent wheelButtonEvent) {
        FwHMI.logHMIServiceHMI.log(10000000, 2032414, (Object)wheelButtonEvent);
        switch (wheelButtonEvent.getKeyCode()) {
            case 13: {
                this.virtualButtonPrev.keyTurned(wheelButtonEvent);
                break;
            }
            case 14: {
                this.virtualButtonNext.keyTurned(wheelButtonEvent);
                break;
            }
            default: {
                FwHMI.logHMIServiceHMI.log(10000000, 2032415);
            }
        }
    }

    public void keyPressed(KeyEvent keyEvent) {
        FwHMI.logHMIServiceHMI.log(10000000, 2032416, (Object)keyEvent);
        switch (keyEvent.getKeyCode()) {
            case 13: {
                this.virtualButtonPrev.keyPressed(keyEvent);
                break;
            }
            case 14: {
                this.virtualButtonNext.keyPressed(keyEvent);
                break;
            }
            case 21: {
                this.virtualButtonSDS.keyPressed(keyEvent);
                break;
            }
            case 36: {
                this.virtualButtonRCAC.keyPressed(keyEvent);
                break;
            }
            case 43: {
                this.virtualButtonInfo.keyPressed(keyEvent);
                break;
            }
            default: {
                FwHMI.logHMIServiceHMI.log(10000000, 2032417);
            }
        }
    }

    public void keyReleased(KeyEvent keyEvent) {
        FwHMI.logHMIServiceHMI.log(10000000, 2032418, (Object)keyEvent);
        switch (keyEvent.getKeyCode()) {
            case 13: {
                this.virtualButtonPrev.keyReleased(keyEvent);
                break;
            }
            case 14: {
                this.virtualButtonNext.keyReleased(keyEvent);
                break;
            }
            case 21: {
                this.virtualButtonSDS.keyReleased(keyEvent);
                break;
            }
            case 36: {
                this.virtualButtonRCAC.keyReleased(keyEvent);
                break;
            }
            case 43: {
                this.virtualButtonInfo.keyReleased(keyEvent);
                break;
            }
            default: {
                FwHMI.logHMIServiceHMI.log(10000000, 2032419);
            }
        }
    }

    public void keyMoved(JoystickEvent joystickEvent) {
    }
}

