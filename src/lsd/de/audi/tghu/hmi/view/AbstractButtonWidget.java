/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.atip.hmi.event.JoystickEvent;
import de.audi.atip.hmi.event.KeyEvent;
import de.audi.atip.hmi.event.ModelUpdateEvent;
import de.audi.atip.hmi.event.WheelButtonEvent;
import de.audi.atip.hmi.modelaccess.ButtonModelGUI;
import de.audi.atip.hmi.modelaccess.ChoiceModelGUI;
import de.audi.atip.hmi.modelaccess.RangeModelGUI;
import de.audi.atip.hmi.modelaccess.SpellerModelGUI;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.IButtonManager;

public abstract class AbstractButtonWidget
extends AbstractWidget {
    protected boolean pressed = false;
    protected int step = 1;
    private int toggleState = 0;
    private boolean multiChoice = false;

    public boolean isPressed() {
        return this.pressed;
    }

    public void connected(final HMITerminalImpl hmiTerminalImpl, final AbstractScreenFactory abstractScreenFactory, final boolean b) {
        this.initConnect(hmiTerminalImpl, abstractScreenFactory);
        this.updateValue();
        this.setCompositesDirty(true);
        if (super.multicolorBitmaps != null) {
            final int colorScheme = hmiTerminalImpl.getRedrawContext().getColorScheme();
            if (super.multicolorBitmaps.length > colorScheme) {
                super.bitmapIndices = super.multicolorBitmaps[colorScheme];
            }
        }
        this.propagateConnected(hmiTerminalImpl, abstractScreenFactory, b);
    }

    public void disconnecting() {
        this.propagateDisconnecting();
        this.freeComposites();
    }

    public void keyPressed(KeyEvent keyEvent) {
        super.keyPressed(keyEvent);
        if (!keyEvent.isConsumed() && keyEvent.getKeyCode() == 17 && this.hasState(36)) {
            if (this.model != null) {
                keyEvent.consume();
                int n = this.model.getModelType();
                switch (n) {
                    case 1: 
                    case 2: {
                        ((ButtonModelGUI)this.model).keyPressed();
                        ((ButtonModelGUI)this.model).keyTyped();
                        break;
                    }
                    case 5: {
                        ((RangeModelGUI)this.model).keyPressed();
                        ((RangeModelGUI)this.model).keyTyped();
                        break;
                    }
                    case 6: {
                        ((SpellerModelGUI)this.model).keyPressed();
                        ((SpellerModelGUI)this.model).keyTyped();
                        break;
                    }
                    default: {
                        AbstractWidget.logChannel.log(10000, "AbstractButtonWidget#keyPressed modelType: %1 not supperted by this widget", (long)n);
                        break;
                    }
                }
            } else if (this.event != 0) {
                keyEvent.consume();
                this.fireSMEvent(0, this.event);
            }
        }
    }

    public void keyReleased(KeyEvent keyEvent) {
        super.keyReleased(keyEvent);
        if (!keyEvent.isConsumed() && keyEvent.getKeyCode() == 17 && this.hasState(36) && this.model != null) {
            keyEvent.consume();
            int n = this.model.getModelType();
            switch (n) {
                case 1: 
                case 2: {
                    ((ButtonModelGUI)this.model).keyReleased();
                    break;
                }
                case 5: {
                    ((RangeModelGUI)this.model).keyReleased();
                    break;
                }
                case 6: {
                    ((SpellerModelGUI)this.model).keyReleased();
                    break;
                }
                default: {
                    AbstractWidget.logChannel.log(10000, "AbstractButtonWidget#keyReleased modelType: %1 not supperted by this widget", (long)n);
                }
            }
        }
    }

    public void keyTurned(WheelButtonEvent wheelButtonEvent) {
        super.keyTurned(wheelButtonEvent);
        if (this.pressed && !wheelButtonEvent.isConsumed() && this.model != null && this.model.getModelType() == 5 && this.hasState(36)) {
            wheelButtonEvent.consume();
            int n = wheelButtonEvent.getDirection();
            int n2 = wheelButtonEvent.getClickCount();
            n2 *= this.step;
            if (n == 0) {
                if (n2 > 0) {
                    ((RangeModelGUI)this.model).increment(n2);
                }
            } else if (n == 1 && n2 > 0) {
                ((RangeModelGUI)this.model).decrement(n2);
            }
        }
    }

    public void keyMoved(JoystickEvent joystickEvent) {
        if (this.model != null && this.model.getModelType() == 2 && !joystickEvent.isConsumed()) {
            switch (joystickEvent.getDirection()) {
                case 2: {
                    joystickEvent.consume();
                    ((ChoiceModelGUI)this.model).joyN();
                    break;
                }
                case 1: {
                    joystickEvent.consume();
                    ((ChoiceModelGUI)this.model).joyNW();
                    break;
                }
                case 8: {
                    joystickEvent.consume();
                    ((ChoiceModelGUI)this.model).joyW();
                    break;
                }
                case 7: {
                    joystickEvent.consume();
                    ((ChoiceModelGUI)this.model).joySW();
                    break;
                }
                case 6: {
                    joystickEvent.consume();
                    ((ChoiceModelGUI)this.model).joyS();
                    break;
                }
                case 5: {
                    joystickEvent.consume();
                    ((ChoiceModelGUI)this.model).joySE();
                    break;
                }
                case 4: {
                    joystickEvent.consume();
                    ((ChoiceModelGUI)this.model).joyE();
                    break;
                }
                case 3: {
                    joystickEvent.consume();
                    ((ChoiceModelGUI)this.model).joyNE();
                    break;
                }
                case 0: {
                    joystickEvent.consume();
                    ((ChoiceModelGUI)this.model).joyIdle();
                    break;
                }
                default: {
                    AbstractWidget.logChannel.log(1000000, "AbstractButtonWidget#keyMoved event not consumed by widget: %1", (long)joystickEvent.getKeyCode());
                }
            }
        }
    }

    public void processModelUpdateEvent(ModelUpdateEvent modelUpdateEvent) {
        switch (modelUpdateEvent.getUpdateType()) {
            case 1: {
                this.updateValue();
                break;
            }
            case 2: {
                this.setStatus(modelUpdateEvent.getClientData1());
                break;
            }
            default: {
                AbstractWidget.logChannel.log(10000, "AbstractButtonWidget#processModelUpdateEvent unknown updateType: %1 ", (long)modelUpdateEvent.getUpdateType());
            }
        }
    }

    protected int getCurrentVisState() {
        int n = 2;
        if (this.isEnabled()) {
            if (this.pressed) {
                n = 4;
            } else if (this.isHighlighted()) {
                n = 3;
            } else {
                n = 1;
            }
        }
        return n + this.toggleState * 5;
    }

    protected void setPressed(boolean bl) {
        AbstractWidget.logChannel.log(100000000, "AbstractButtonWidget#setPressed: %1", bl);
        if (this.hasChainedChildren) {
            this.notifyChained(8);
        }
        if (this.parent != null && this.parent.isInstance(512) && this.pressed != bl) {
            ((IButtonManager)((Object)this.parent)).pressed(this, bl);
        }
        this.pressed = bl;
    }

    public void setEnabled(boolean bl) {
        boolean bl2 = this.isEnabled();
        super.setEnabled(bl);
        if (this.parent != null && this.parent.isInstance(512) && bl2 != bl) {
            ((IButtonManager)((Object)this.parent)).enabledStateChanged(this, bl);
        }
    }

    protected void updateValue() {
        if (this.model != null) {
            switch (this.model.getModelType()) {
                case 2: {
                    this.toggleState = ((ChoiceModelGUI)this.model).getValue();
                }
                case 1: {
                    this.setPressed(((ButtonModelGUI)this.model).getPressed());
                    break;
                }
                case 5: {
                    RangeModelGUI rangeModelGUI = (RangeModelGUI)this.model;
                    this.step = rangeModelGUI.getStep();
                    if (this.step < 1) {
                        this.step = 1;
                    }
                    this.setPressed(rangeModelGUI.getPressed());
                    break;
                }
            }
        }
    }

    public int getValue() {
        return this.toggleState;
    }

    public void setMultiChoice(boolean bl) {
        this.multiChoice = bl;
    }

    public boolean isMultiChoice() {
        return this.multiChoice;
    }
}

