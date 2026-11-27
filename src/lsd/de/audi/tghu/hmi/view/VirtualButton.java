/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.atip.hmi.event.JoystickEvent;
import de.audi.atip.hmi.event.KeyEvent;
import de.audi.atip.hmi.event.WheelButtonEvent;
import de.audi.atip.hmi.model.BrowserModel;
import de.audi.atip.hmi.modelaccess.BrowserModelGUI;
import de.audi.atip.hmi.modelaccess.ButtonModelGUI;
import de.audi.atip.hmi.modelaccess.RangeModelGUI;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.RedrawContext;

public class VirtualButton
extends AbstractWidget {
    public void keyPressed(KeyEvent keyEvent) {
        AbstractWidget.logChannelEvent.log(10000000, "VirtualButton.keyPressed(): event = %1", (Object)keyEvent);
        if (keyEvent.isConsumed()) {
            return;
        }
        if (this.model != null && this.model instanceof ButtonModelGUI) {
            ((ButtonModelGUI)this.model).keyPressed();
            ((ButtonModelGUI)this.model).keyTyped();
            keyEvent.consume();
        } else if (this.model != null && this.model instanceof BrowserModelGUI) {
            int n = keyEvent.getKeyCode();
            switch (n) {
                case 17: {
                    ((BrowserModelGUI)this.model).keyTyped(17);
                    keyEvent.consume();
                    break;
                }
                case 12: {
                    ((BrowserModelGUI)this.model).keyTyped(12);
                    keyEvent.consume();
                    break;
                }
                case 10: {
                    ((BrowserModelGUI)this.model).keyTyped(10);
                    keyEvent.consume();
                    break;
                }
                case 9: {
                    ((BrowserModelGUI)this.model).keyTyped(9);
                    keyEvent.consume();
                    break;
                }
                case 11: {
                    ((BrowserModelGUI)this.model).keyTyped(11);
                    keyEvent.consume();
                    break;
                }
                default:
            }
        }
    }

    public void keyReleased(KeyEvent keyEvent) {
        AbstractWidget.logChannelEvent.log(10000000, "VirtualButton.keyReleased(): event = %1", (Object)keyEvent);
        if (keyEvent.isConsumed()) {
            return;
        }
        if (this.model != null && this.model instanceof ButtonModelGUI) {
            ((ButtonModelGUI)this.model).keyReleased();
            keyEvent.consume();
        } else if (this.model != null && this.model instanceof BrowserModelGUI) {
            ((BrowserModelGUI)this.model).keyReleased(keyEvent.getKeyCode());
            keyEvent.consume();
        }
    }

    public void keyTurned(WheelButtonEvent wheelButtonEvent) {
        AbstractWidget.logChannelEvent.log(10000000, "VirtualButton.keyTurned(): event = %1", (Object)wheelButtonEvent);
        if (wheelButtonEvent.isConsumed()) {
            return;
        }
        if (this.model != null && this.model instanceof RangeModelGUI) {
            if (wheelButtonEvent.getDirection() == 1) {
                ((RangeModelGUI)this.model).decrement(wheelButtonEvent.getClickCount());
            } else {
                ((RangeModelGUI)this.model).increment(wheelButtonEvent.getClickCount());
            }
            wheelButtonEvent.consume();
        } else if (this.model != null && this.model instanceof BrowserModelGUI) {
            if (wheelButtonEvent.getDirection() == 1) {
                ((BrowserModelGUI)this.model).decrement(wheelButtonEvent.getClickCount());
            } else {
                ((BrowserModelGUI)this.model).increment(wheelButtonEvent.getClickCount());
            }
            wheelButtonEvent.consume();
        }
    }

    public void keyMoved(JoystickEvent joystickEvent) {
        AbstractWidget.logChannelEvent.log(10000000, "VirtualButton.keyMoved(): event = %1", (Object)joystickEvent);
        if (joystickEvent.isConsumed()) {
            return;
        }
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
                case 0: {
                    browserModel.moveMiddle();
                    break;
                }
                default:
            }
            joystickEvent.consume();
        }
    }

    public void render(RedrawContext redrawContext) {
    }
}

