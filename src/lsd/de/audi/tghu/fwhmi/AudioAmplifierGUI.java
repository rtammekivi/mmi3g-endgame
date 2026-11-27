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
import de.audi.tghu.fwhmi.VirtualButton;
import de.audi.tghu.fwhmi.VirtualGUI;

public class AudioAmplifierGUI
implements VirtualGUI,
KeyListener {
    private HMIView[] views = new HMIView[2];
    private VirtualButton virtualButtonVolume;
    private VirtualButton virtualButtonRollerRight;

    public AudioAmplifierGUI() {
        FwHMI.logHMIServiceHMI.log(10000000, 2032432);
        this.virtualButtonVolume = new VirtualButton(3, 16);
        this.views[0] = this.virtualButtonVolume;
        this.virtualButtonRollerRight = new VirtualButton(4, 21);
        this.views[1] = this.virtualButtonRollerRight;
        FwHMI.logHMIServiceHMI.log(10000000, 2032433);
    }

    public HMIView[] getViews() {
        return this.views;
    }

    public void setRootWindow(IRootWindow iRootWindow) {
        iRootWindow.addHardkeyListener(this);
    }

    public void keyTurned(WheelButtonEvent wheelButtonEvent) {
        FwHMI.logATIPEvent.log(10000000, 2032434, (Object)wheelButtonEvent);
        if (wheelButtonEvent.getKeyCode() == 16) {
            this.virtualButtonVolume.keyTurned(wheelButtonEvent);
        } else {
            FwHMI.logHMIServiceHMI.log(10000000, 2032435);
        }
    }

    public void keyPressed(KeyEvent keyEvent) {
        FwHMI.logATIPEvent.log(10000000, 2032436, (Object)keyEvent);
        switch (keyEvent.getKeyCode()) {
            case 16: {
                this.virtualButtonVolume.keyPressed(keyEvent);
                break;
            }
            case 21: {
                this.virtualButtonRollerRight.keyPressed(keyEvent);
                break;
            }
            default: {
                FwHMI.logHMIServiceHMI.log(10000000, 2032437);
            }
        }
    }

    public void keyReleased(KeyEvent keyEvent) {
        FwHMI.logATIPEvent.log(10000000, 2032438, (Object)keyEvent);
        switch (keyEvent.getKeyCode()) {
            case 16: {
                this.virtualButtonVolume.keyReleased(keyEvent);
                break;
            }
            case 21: {
                this.virtualButtonRollerRight.keyReleased(keyEvent);
                break;
            }
            default: {
                FwHMI.logHMIServiceHMI.log(10000000, 2032439);
            }
        }
    }

    public void keyMoved(JoystickEvent joystickEvent) {
    }
}

