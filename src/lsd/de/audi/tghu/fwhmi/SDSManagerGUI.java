/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.fwhmi;

import de.audi.atip.base.Framework;
import de.audi.atip.hmi.IRootWindow;
import de.audi.atip.hmi.event.JoystickEvent;
import de.audi.atip.hmi.event.KeyEvent;
import de.audi.atip.hmi.event.KeyListener;
import de.audi.atip.hmi.event.WheelButtonEvent;
import de.audi.atip.hmi.modelaccess.ChoiceModelApp;
import de.audi.atip.hmi.view.HMIView;
import de.audi.atip.sysapp.SysConst;
import de.audi.atip.timer.Timer;
import de.audi.atip.timer.TimerListener;
import de.audi.tghu.fwhmi.FwHMI;
import de.audi.tghu.fwhmi.VirtualButton;
import de.audi.tghu.fwhmi.VirtualGUI;

public class SDSManagerGUI
implements VirtualGUI,
KeyListener,
TimerListener {
    private static final int SDS_PTTButtonId = 140001;
    private static final int SDS_PTTButtonIdLongPressed = 140002;
    private static final int SDS_PTTButtonIdDoublePressed = 140003;
    private HMIView[] views = new HMIView[3];
    private VirtualButton virtualButtonPTT;
    private VirtualButton virtualButtonPTTLongPressed;
    private VirtualButton virtualButtonPTTDoublePressed;
    private long pttTimerDuration;
    private Timer pttTimer;
    private ChoiceModelApp sdsStatusChoice;
    private ChoiceModelApp stateSDSManagerChoice;

    public SDSManagerGUI() {
        FwHMI.logHMIServiceHMI.log(10000000, 2032313);
        this.sdsStatusChoice = Framework.getSysApp().getModelBank().sdsStatusChoice;
        this.stateSDSManagerChoice = Framework.getSysApp().getModelBank().stateSDSManagerChoice;
        this.pttTimerDuration = SysConst.getSysConst(209);
        if (this.pttTimerDuration == 0L) {
            FwHMI.logHMIServiceHMI.log(10000000, 2032314);
            this.pttTimerDuration = 3000L;
        }
        this.pttTimer = new Timer("pttTimer", 5, null, this, this.pttTimerDuration, true);
        this.virtualButtonPTT = new VirtualButton(140001, 18);
        this.views[0] = this.virtualButtonPTT;
        this.virtualButtonPTTLongPressed = new VirtualButton(140002, 23);
        this.views[1] = this.virtualButtonPTTLongPressed;
        this.virtualButtonPTTDoublePressed = new VirtualButton(140003, 28);
        this.views[2] = this.virtualButtonPTTDoublePressed;
        FwHMI.logHMIServiceHMI.log(10000000, 2032315);
    }

    public HMIView[] getViews() {
        return this.views;
    }

    public void setRootWindow(IRootWindow iRootWindow) {
        iRootWindow.addHardkeyListener(this);
    }

    public void keyTurned(WheelButtonEvent wheelButtonEvent) {
        FwHMI.logATIPEvent.log(10000000, 2032316, (Object)wheelButtonEvent);
        if (wheelButtonEvent.getKeyCode() == 18) {
            this.virtualButtonPTT.keyTurned(wheelButtonEvent);
        } else {
            FwHMI.logHMIServiceHMI.log(10000000, 2032317);
        }
    }

    public void keyPressed(KeyEvent keyEvent) {
        FwHMI.logATIPEvent.log(10000000, 2032318, (Object)keyEvent);
        if (keyEvent.getKeyCode() == 18) {
            this.setSDSStatusChoice();
            this.virtualButtonPTT.keyPressed(keyEvent);
        } else if (keyEvent.getKeyCode() == 23) {
            this.setSDSStatusChoice();
            this.virtualButtonPTTLongPressed.keyPressed(keyEvent);
        } else if (keyEvent.getKeyCode() == 28) {
            this.setSDSStatusChoice();
            this.virtualButtonPTTDoublePressed.keyPressed(keyEvent);
        } else {
            FwHMI.logHMIServiceHMI.log(10000000, 2032319);
        }
    }

    private void setSDSStatusChoice() {
        int n = this.stateSDSManagerChoice.getValue();
        switch (n) {
            case 0: {
                this.sdsStatusChoice.setValue(1);
                break;
            }
            case 1024: {
                this.sdsStatusChoice.setValue(5);
                break;
            }
            case 1: {
                FwHMI.logHMIServiceHMI.log(10000000, 2032320);
                return;
            }
            default: {
                FwHMI.logHMIServiceHMI.log(10000000, 2032321, (long)n);
                return;
            }
        }
        FwHMI.logHMIServiceHMI.log(10000000, 2032322, this.pttTimerDuration);
        this.pttTimer.restart();
    }

    public void keyReleased(KeyEvent keyEvent) {
        FwHMI.logATIPEvent.log(10000000, 2032323, (Object)keyEvent);
        if (keyEvent.getKeyCode() == 18) {
            this.virtualButtonPTT.keyReleased(keyEvent);
        } else {
            FwHMI.logHMIServiceHMI.log(10000000, 2032324);
        }
    }

    public void keyMoved(JoystickEvent joystickEvent) {
    }

    public void fireTimer(Timer timer) {
        if (timer == this.pttTimer) {
            FwHMI.logHMIServiceHMI.log(10000000, 2032325);
            this.sdsStatusChoice.setValue(0);
        }
    }

    public void cancelTimer(Timer timer) {
    }
}

