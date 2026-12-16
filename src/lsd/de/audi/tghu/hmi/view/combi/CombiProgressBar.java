package de.audi.tghu.hmi.view.combi;

import de.audi.atip.hmi.combi.CombiElementBank;
import de.audi.atip.hmi.combi.CombiSign;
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

public class CombiProgressBar
extends AbstractWidget
implements CombiWidget {
    protected static final int SEGMENTS = 10;
    private boolean dirtyFlag = false;
    private boolean bar = false;
    private boolean resend = false;
    protected int filled = 0;

    public void connected(HMITerminalImpl hMITerminalImpl, AbstractScreenFactory abstractScreenFactory, boolean bl) {
        super.connected(hMITerminalImpl, abstractScreenFactory, bl);
        this.bar = false;
        this.resend = false;
        this.updateValue();
    }

    public void disconnecting() {
        super.disconnecting();
        if (this.bar) {
            this.bar = false;
            CombiElementBank.getInstance().setReceptionBarElementAvailable(false);
        }
    }

    public void render(RedrawContext redrawContext) {
        throw new UnsupportedOperationException("The CombiProgressBar does not support rendering!");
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
            int n = ((ChoiceModelGUI)this.model).getValue();
            boolean bl = n > 0;
            this.filled = Math.min(SEGMENTS, Math.max(0, n - 1));
            CombiUtil.getLogChannel().log(10000000, "CombiProgressBar#updateValue() - value: %1", (long)n);
            if (bl != this.bar) {
                this.bar = bl;
                this.resend = true;
                CombiElementBank.getInstance().setReceptionBarElementAvailable(bl);
                CombiUtil.getLogChannel().log(1000000, "CombiProgressBar#updateValue() - bar shown: %1", bl);
            }
            this.setDirtyFlag(true);
        }
    }

    public void addDirtyCombiElements(CombiElementBank combiElementBank, boolean bl) {
        CombiTextElement combiTextElement = combiElementBank.getTextElementAt(9);
        CombiTextElement combiTextElement2 = combiElementBank.getTextElementAt(12);
        if (!this.bar) {
            if (this.resend) {
                this.resend = false;
                combiTextElement.dirty = true;
                combiTextElement2.setText("");
            }
            return;
        }
        String string = combiTextElement.text == null ? "" : combiTextElement.text;
        CombiTextElement combiTextElement3 = combiElementBank.getTextElementAt(11);
        if (this.resend || !string.equals(combiTextElement3.text)) {
            combiTextElement3.text = string;
            combiTextElement3.dirty = true;
        }
        if (this.resend || this.dirtyFlag) {
            StringBuffer stringBuffer = new StringBuffer();
            for (int i = 0; i < SEGMENTS; ++i) {
                stringBuffer.append(CombiSignConverter.convertSign(i < this.filled ? CombiSign.FULL_FISHBONE : CombiSign.EMPTY_FISHBONE));
            }
            combiTextElement2.setText(stringBuffer.toString());
            combiTextElement2.dirty = true;
        }
        this.resend = false;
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
