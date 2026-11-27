// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.fwhmi;

import de.audi.atip.hmi.event.KeyEvent;
import de.audi.atip.hmi.event.JoystickEvent;
import de.audi.atip.hmi.event.WheelButtonEvent;
import de.audi.atip.hmi.IRootWindow;
import de.audi.atip.hmi.view.HMIView;
import de.audi.atip.hmi.event.KeyListener;

public class ApplicationManagerGUI implements VirtualGUI, KeyListener
{
    private static final int SM_EVENT_BACK = 121;
    private HMIView[] views;
    private VirtualButton virtualButtonF1;
    private VirtualButton virtualButtonF2;
    private VirtualButton virtualButtonF3;
    private VirtualButton virtualButtonF4;
    private VirtualButton virtualButtonF5;
    private VirtualButton virtualButtonF6;
    private VirtualButton virtualButtonF7;
    private VirtualButton virtualButtonF8;
    private VirtualButton virtualButtonMode;
    private VirtualButton virtualButtonSetupReturn;
    private VirtualButton virtualButtonSetupCar;
    private VirtualButton virtualButtonSetupInfo;
    private VirtualButton virtualButtonCarInfo;
    
    public ApplicationManagerGUI() {
        this.views = new HMIView[13];
        FwHMI.logHMIServiceHMI.log(10000000, 2032348);
        this.virtualButtonF1 = new VirtualButton(1, 1);
        this.views[0] = this.virtualButtonF1;
        this.virtualButtonF2 = new VirtualButton(2, 2);
        this.views[1] = this.virtualButtonF2;
        this.virtualButtonF3 = new VirtualButton(3, 3);
        this.views[2] = this.virtualButtonF3;
        this.virtualButtonF4 = new VirtualButton(4, 4);
        this.views[3] = this.virtualButtonF4;
        this.virtualButtonF5 = new VirtualButton(5, 5);
        this.views[4] = this.virtualButtonF5;
        this.virtualButtonF6 = new VirtualButton(6, 6);
        this.views[5] = this.virtualButtonF6;
        this.virtualButtonF7 = new VirtualButton(7, 7);
        this.views[6] = this.virtualButtonF7;
        this.virtualButtonF8 = new VirtualButton(8, 8);
        this.views[7] = this.virtualButtonF8;
        this.virtualButtonMode = new VirtualButton(9, 19);
        this.views[8] = this.virtualButtonMode;
        this.virtualButtonSetupReturn = new VirtualButton(10, 24);
        this.views[9] = this.virtualButtonSetupReturn;
        this.virtualButtonSetupCar = new VirtualButton(11, 25);
        this.views[10] = this.virtualButtonSetupCar;
        this.virtualButtonSetupInfo = new VirtualButton(12, 26);
        this.views[11] = this.virtualButtonSetupInfo;
        this.virtualButtonCarInfo = new VirtualButton(13, 27);
        this.views[12] = this.virtualButtonCarInfo;
        FwHMI.logHMIServiceHMI.log(10000000, 2032349);
    }
    
    public HMIView[] getViews() {
        return this.views;
    }
    
    public void setRootWindow(final IRootWindow rootWindow) {
        rootWindow.addHardkeyListener(this);
    }
    
    public void keyTurned(final WheelButtonEvent wheelButtonEvent) {
        FwHMI.logATIPEvent.log(10000000, 2032350, wheelButtonEvent);
        switch (wheelButtonEvent.getKeyCode()) {
            case 1: {
                this.virtualButtonF1.keyTurned(wheelButtonEvent);
                break;
            }
            case 2: {
                this.virtualButtonF2.keyTurned(wheelButtonEvent);
                break;
            }
            case 3: {
                this.virtualButtonF3.keyTurned(wheelButtonEvent);
                break;
            }
            case 4: {
                this.virtualButtonF4.keyTurned(wheelButtonEvent);
                break;
            }
            case 5: {
                this.virtualButtonF5.keyTurned(wheelButtonEvent);
                break;
            }
            case 6: {
                this.virtualButtonF6.keyTurned(wheelButtonEvent);
                break;
            }
            case 7: {
                this.virtualButtonF7.keyTurned(wheelButtonEvent);
                break;
            }
            case 8: {
                this.virtualButtonF8.keyTurned(wheelButtonEvent);
                break;
            }
            case 19: {
                this.virtualButtonMode.keyTurned(wheelButtonEvent);
                break;
            }
            default: {
                FwHMI.logHMIServiceHMI.log(10000000, 2032351);
                break;
            }
        }
    }
    
    public void keyMoved(final JoystickEvent joystickEvent) {
    }
    
    public void keyPressed(final KeyEvent keyEvent) {
        FwHMI.logATIPEvent.log(10000000, 2032352, keyEvent);
        switch (keyEvent.getKeyCode()) {
            case 1: {
                this.virtualButtonF1.keyPressed(keyEvent);
                break;
            }
            case 2: {
                this.virtualButtonF2.keyPressed(keyEvent);
                break;
            }
            case 3: {
                this.virtualButtonF3.keyPressed(keyEvent);
                break;
            }
            case 4: {
                this.virtualButtonF4.keyPressed(keyEvent);
                break;
            }
            case 5: {
                this.virtualButtonF5.keyPressed(keyEvent);
                break;
            }
            case 6: {
                this.virtualButtonF6.keyPressed(keyEvent);
                break;
            }
            case 7: {
                this.virtualButtonF7.keyPressed(keyEvent);
                break;
            }
            case 8: {
                this.virtualButtonF8.keyPressed(keyEvent);
                break;
            }
            case 15: {
                FwHMI.logHMIServiceHMI.log(10000000, 2032353);
                if (FwHMI.getHMIServiceImpl() != null) {
                    FwHMI.getHMIServiceImpl().fireSMEvent(0, 121);
                    FwHMI.getHMIServiceImpl().fireSMEvent(1, 121);
                    break;
                }
                break;
            }
            case 19: {
                this.virtualButtonMode.keyPressed(keyEvent);
                break;
            }
            case 24: {
                this.virtualButtonSetupReturn.keyPressed(keyEvent);
                break;
            }
            case 25: {
                this.virtualButtonSetupCar.keyPressed(keyEvent);
                break;
            }
            case 26: {
                this.virtualButtonSetupInfo.keyPressed(keyEvent);
                break;
            }
            case 27: {
                this.virtualButtonCarInfo.keyPressed(keyEvent);
                break;
            }
            default: {
                FwHMI.logHMIServiceHMI.log(10000000, 2032354);
                break;
            }
        }
    }
    
    public void keyReleased(final KeyEvent keyEvent) {
        FwHMI.logATIPEvent.log(10000000, 2032355, keyEvent);
        switch (keyEvent.getKeyCode()) {
            case 1: {
                this.virtualButtonF1.keyReleased(keyEvent);
                break;
            }
            case 2: {
                this.virtualButtonF2.keyReleased(keyEvent);
                break;
            }
            case 3: {
                this.virtualButtonF3.keyReleased(keyEvent);
                break;
            }
            case 4: {
                this.virtualButtonF4.keyReleased(keyEvent);
                break;
            }
            case 5: {
                this.virtualButtonF5.keyReleased(keyEvent);
                break;
            }
            case 6: {
                this.virtualButtonF6.keyReleased(keyEvent);
                break;
            }
            case 7: {
                this.virtualButtonF7.keyReleased(keyEvent);
                break;
            }
            case 8: {
                this.virtualButtonF8.keyReleased(keyEvent);
                break;
            }
            case 19: {
                this.virtualButtonMode.keyReleased(keyEvent);
                break;
            }
            case 24: {
                this.virtualButtonSetupReturn.keyReleased(keyEvent);
                break;
            }
            case 25: {
                this.virtualButtonSetupCar.keyReleased(keyEvent);
                break;
            }
            case 26: {
                this.virtualButtonSetupInfo.keyReleased(keyEvent);
                break;
            }
            case 27: {
                this.virtualButtonCarInfo.keyReleased(keyEvent);
                break;
            }
            default: {
                FwHMI.logHMIServiceHMI.log(10000000, 2032356);
                break;
            }
        }
    }
}
