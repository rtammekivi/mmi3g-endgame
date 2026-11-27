/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view.combi;

import de.audi.atip.hmi.combi.CombiElementBank;
import de.audi.atip.hmi.combi.CombiTextElement;
import de.audi.atip.hmi.event.ModelUpdateEvent;
import de.audi.atip.hmi.modelaccess.ChoiceModelGUI;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.RedrawContext;
import de.audi.tghu.hmi.view.combi.CombiSignConverter;
import de.audi.tghu.hmi.view.combi.CombiUtil;
import de.audi.tghu.hmi.view.combi.CombiWidget;

public class CombiReceptionStrength
extends AbstractWidget
implements CombiWidget {
    protected static final int SIGNAL_QUALITY_NONE = 0;
    protected static final int SIGNAL_QUALITY_NO_BARS = 1;
    protected static final int SIGNAL_QUALITY_ONE_BAR = 2;
    protected static final int SIGNAL_QUALITY_TWO_BARS = 3;
    protected static final int SIGNAL_QUALITY_THREE_BARS = 4;
    protected static final int SIGNAL_QUALITY_FOUR_BARS = 5;
    protected static final int SIGNAL_QUALITY_FIVE_BARS = 6;
    private boolean dirtyFlag = false;
    protected int signalQuality = 0;

    public void connected(HMITerminalImpl hMITerminalImpl, AbstractScreenFactory abstractScreenFactory, boolean bl) {
        super.connected(hMITerminalImpl, abstractScreenFactory, bl);
        CombiElementBank.getInstance().setReceptionBarElementAvailable(true);
        this.updateValue();
    }

    public void disconnecting() {
        super.disconnecting();
        CombiElementBank.getInstance().setReceptionBarElementAvailable(false);
    }

    public void render(RedrawContext redrawContext) {
        throw new UnsupportedOperationException("The CombiReceptionStrength does not support rendering!");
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
            default:
        }
    }

    private void updateValue() {
        if (this.model != null && this.model.getModelType() == 2) {
            ChoiceModelGUI choiceModelGUI = (ChoiceModelGUI)this.model;
            this.signalQuality = choiceModelGUI.getValue();
            CombiUtil.getLogChannel().log(10000000, "CombiReceptionStrength#updateValue() - signalQuality: %1", (long)this.signalQuality);
            if (this.signalQuality < 0) {
                this.signalQuality = 0;
            } else if (this.signalQuality > 6) {
                this.signalQuality = 6;
            }
            this.setDirtyFlag(true);
        }
    }

    public void addDirtyCombiElements(final CombiElementBank combiElementBank, final boolean b) {
        if (this.dirtyFlag && !b) {
            final CombiTextElement textElement = combiElementBank.getTextElementAt(12);
            String text;
            switch (this.signalQuality) {
                case 0: {
                    text = CombiSignConverter.convertSign(0);
                    break;
                }
                case 1: {
                    text = CombiSignConverter.convertSign(1);
                    break;
                }
                case 2: {
                    text = CombiSignConverter.convertSign(2);
                    break;
                }
                case 3: {
                    text = CombiSignConverter.convertSign(3);
                    break;
                }
                case 4: {
                    text = CombiSignConverter.convertSign(4);
                    break;
                }
                case 5: {
                    text = CombiSignConverter.convertSign(5);
                    break;
                }
                case 6: {
                    text = CombiSignConverter.convertSign(6);
                    break;
                }
                default: {
                    if (this.signalQuality < 0) {
                        text = CombiSignConverter.convertSign(0);
                        break;
                    }
                    text = CombiSignConverter.convertSign(6);
                    break;
                }
            }
            textElement.setText(text);
            textElement.dirty = true;
        }
    }

    public boolean isCell() {
        return true;
    }

    public boolean isFrame() {
        return false;
    }

    public void setLogicalWidgetID(int n) {
    }

    public void setDirtyFlag(boolean bl) {
        this.dirtyFlag = bl;
    }
}

