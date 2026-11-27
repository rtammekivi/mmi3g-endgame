// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.hmi.view;

import de.audi.atip.hmi.modelaccess.ButtonModelGUI;
import de.audi.atip.hmi.event.KeyEvent;
import de.audi.atip.hmi.view.AbstractScreenFactory;

public abstract class AbstractSoftKeyWidget extends AbstractButtonWidget
{
    protected boolean immediateResponse;
    protected int listenEvent;
    protected boolean isClimaSoftkey;
    
    public AbstractSoftKeyWidget() {
        this.immediateResponse = false;
        this.listenEvent = 0;
        this.isClimaSoftkey = false;
        super.role |= 0xC0;
    }
    
    public void connected(final HMITerminalImpl hmiTerminalImpl, final AbstractScreenFactory abstractScreenFactory, final boolean b) {
        super.connected(hmiTerminalImpl, abstractScreenFactory, b);
        if (super.parent != null && super.parent.isInstance(65536)) {
            this.setHighlightSK(((ScreenWidget)super.parent).getDefaultSKKeyCode());
        }
    }
    
    public void setHighlightSK(final int n) {
        if (this.listenEvent != 0) {
            if (n == this.listenEvent) {
                super.pressed = true;
            }
            else {
                super.pressed = false;
            }
            super.setPressed(super.pressed);
        }
    }
    
    public void setImmediateResponse(final boolean immediateResponse) {
        this.immediateResponse = immediateResponse;
    }
    
    public void setListenEvent(final int listenEvent) {
        this.listenEvent = listenEvent;
    }
    
    public void keyPressed(final KeyEvent keyEvent) {
        AbstractWidget.logChannel.log(100000000, "AbstractSoftKeyWidget#keyPressed event keyCode: %1 listenEvent: %2", keyEvent.getKeyCode(), this.listenEvent);
        if (!keyEvent.isConsumed() && keyEvent.getKeyCode() == this.listenEvent && this.hasState(37)) {
            if (this.immediateResponse) {
                super.pressed = true;
                if (AbstractWidget.kbdService != null) {
                    AbstractWidget.kbdService.setSKIllumination(this.listenEvent, true);
                }
                this.setCompositeDirty(0);
            }
            if (super.model != null) {
                keyEvent.consume();
                ((ButtonModelGUI)super.model).keyPressed();
                ((ButtonModelGUI)super.model).keyTyped();
            }
            else if (super.event != 0) {
                keyEvent.consume();
                this.fireSMEvent(0, super.event);
            }
        }
    }
    
    public void keyReleased(final KeyEvent keyEvent) {
        if (!keyEvent.isConsumed() && keyEvent.getKeyCode() == this.listenEvent && this.hasState(37)) {
            if (this.immediateResponse) {
                super.pressed = false;
                if (AbstractWidget.kbdService != null) {
                    AbstractWidget.kbdService.setSKIllumination(this.listenEvent, false);
                }
                this.setCompositeDirty(0);
            }
            if (super.model != null) {
                keyEvent.consume();
                ((ButtonModelGUI)super.model).keyReleased();
            }
        }
    }
    
    public void setClimaSoftkey(final boolean isClimaSoftkey) {
        this.isClimaSoftkey = isClimaSoftkey;
    }
}
