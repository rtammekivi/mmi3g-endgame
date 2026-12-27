// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.hmi.view;

import de.audi.atip.hmi.modelaccess.ChoiceModelGUI;
import de.audi.atip.hmi.modelaccess.LabelModelGUI;
import de.audi.atip.hmi.modelaccess.RangeModelGUI;
import fi.hybrid.hwg.Font;
import fi.hybrid.hwg.Drawable;
import de.audi.atip.hmi.event.ModelUpdateEvent;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import fi.hybrid.hwg.TextElement;
import de.audi.tghu.hmi.view.AbstractCellWidget;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.ICellManager;
import de.audi.tghu.hmi.view.IMenuManager;
import de.audi.tghu.hmi.view.MenuItem;
import de.audi.tghu.hmi.view.RedrawContext;
import de.audi.tghu.hmi.view.StringUtility;
import de.audi.tghu.hmi.view.TextReplacement;
import de.audi.tghu.hmi.view.TextToolExport;

public class LabelCellWidget extends AbstractCellWidget implements TextReplacement, TextToolExport
{
    protected int textId;
    protected String text;
    protected int[] replacementIDs;
    protected int[] replacementTextIDs;
    protected boolean inverse;
    protected TextElement textElement;
    protected boolean elementReady;
    protected boolean textAbbreviated;
    private int fixedWidth = -1;
    
    public LabelCellWidget() {
        super(1);
        this.textId = -1;
        this.text = null;
        this.replacementIDs = null;
        this.replacementTextIDs = null;
        this.inverse = false;
        this.textAbbreviated = false;
    }
    
    public void setFixedWidth(final int fixedWidth) {
        this.fixedWidth = fixedWidth;
    }
    
    public int getContentWidth() {
        if (this.fixedWidth >= 0) {
            return this.fixedWidth;
        }
        if (this.text == null) {
            this.updateValue();
        }
        if (this.text != null) {
            if (this.textAbbreviated) {
                this.elementReady = false;
            }
            this.initializeTextElement(this.getFont(super.fontIndex), this.text);
            return this.textElement.getWidth();
        }
        AbstractWidget.logChannel.log(1000000, "LabelCellWidget#getContentWidth text is null cannot calculate text");
        return 0;
    }
    
    private int getRenderTextWidth() {
        if (!this.elementReady) {
            AbstractWidget.logChannel.log(10000, "LabelCellWidget#getRenderTextWidth textelement is not ready, now we don't consider textabbreviation");
            return this.getContentWidth();
        }
        if (this.textAbbreviated) {
            return super.width - super.leftOffset - super.rightOffset;
        }
        return this.textElement.getWidth();
    }
    
    public void setInversePaint(final boolean inverse) {
        this.inverse = inverse;
    }
    
    public void setReplacementIDs(final int[] replacementIDs) {
        this.replacementIDs = replacementIDs;
    }
    
    public void setReplacementTextIDs(final int[] replacementTextIDs) {
        this.replacementTextIDs = replacementTextIDs;
    }
    
    public int[] getReplacementIDs() {
        return this.replacementIDs;
    }
    
    public void setTextId(final int textId) {
        this.textId = textId;
        this.text = null;
        this.textAbbreviated = false;
        this.elementReady = false;
    }
    
    public void setText(final String text) {
        this.text = text;
        this.textAbbreviated = false;
        this.elementReady = false;
    }
    
    public void connected(final HMITerminalImpl hmiTerminalImpl, final AbstractScreenFactory abstractScreenFactory, final boolean b) {
        super.connected(hmiTerminalImpl, abstractScreenFactory, b);
        this.updateValue();
        this.propagateConnected(hmiTerminalImpl, abstractScreenFactory, b);
    }
    
    public void processModelUpdateEvent(final ModelUpdateEvent modelUpdateEvent) {
        if (super.modelID == 30218) {
            AbstractCellWidget.cellsLogChannel.log(10000000, "LabelCellWidget#updateValue telephone title model updateEvent received");
        }
        switch (modelUpdateEvent.getUpdateType()) {
            case 1:
            case 14: {
                this.updateValue();
                this.updateCellManager();
                break;
            }
            case 2:
            case 3: {
                break;
            }
            default: {
                AbstractWidget.logChannel.log(10000, "LabelCellWidget#processModelUpdateEvent unknown update type: %1", modelUpdateEvent.getUpdateType());
                break;
            }
        }
    }
    
    public void render(final RedrawContext redrawContext) {
        if (!this.checkComposites()) {
            return;
        }
        if (this.isCompositeDirty()) {
            final Font font = redrawContext.getFont(super.fontIndex);
            final String labelText = this.getLabelText();
            if (super.modelID == 30218) {
                AbstractCellWidget.cellsLogChannel.log(10000000, "LabelCellWidget#render telephone title model rendering text: %1", labelText);
            }
            final StringUtility stringUtility = super.terminal.getStringUtility();
            final int calculateBaselineY = stringUtility.calculateBaselineY(super.height, font, 5);
            AbstractWidget.logChannel.log(100000000, "LabelCellWidget#render this: %1 currentFont is: %2 drawText: %3", this, font, labelText);
            if (this.textAbbreviated) {
                this.elementReady = false;
            }
            this.initializeTextElement(font, labelText);
            final int n = super.width - super.leftOffset - super.rightOffset;
            if (this.textElement.getWidth() > n) {
                stringUtility.abbreviateText(labelText, this.textElement, n);
                this.textAbbreviated = true;
            }
            else {
                this.textElement.enableFade(false);
                this.textAbbreviated = false;
            }
            if (this.inverse) {
                this.textElement.setColor(-16777216);
            }
            else {
                this.textElement.setColor(redrawContext.getColor(this.getCurrentVisState()));
            }
            this.textElement.setPosition(super.x + this.calculateXOffsetForRenderText(), super.y + calculateBaselineY);
            super.composites[super.compositeIndex].addDrawable(this.textElement, 0);
        }
    }
    
    protected int calculateXOffsetForRenderText() {
        int n;
        switch (this.alignmentH) {
            case 1: {
                n = this.leftOffset;
                break;
            }
            case 2: {
                if (this.centerPosition < 0) {
                    n = (this.width - this.getRenderTextWidth()) / 2;
                    break;
                }
                if (this.cellEvaluationDirection == 0) {
                    n = this.centerPosition - this.getRenderTextWidth() / 2;
                    break;
                }
                n = this.width - this.centerPosition - this.getRenderTextWidth() / 2;
                break;
            }
            case 3: {
                n = this.width - this.getRenderTextWidth() - this.rightOffset;
                break;
            }
            default: {
                n = 0;
            }
        }
        return n;
    }
    
    protected void initializeTextElement(final Font font, final String string) {
        if (this.textElement == null) {
            this.textElement = super.terminal.getHWGManager().getTextElement(font, string, 0);
        }
        else if (!this.elementReady) {
            if (this.textElement.getFont() != font) {
                this.textElement.setFont(font);
            }
            this.textElement.setString(string);
        }
        this.elementReady = true;
    }
    
    protected String getLabelText() {
        String string = null;
        if (this.text == null) {
            this.updateValue();
        }
        if ((string = this.text) == null) {
            string = "";
            AbstractWidget.logChannel.log(1000000, "LabelCellWidget#getLabelText drawText is null ");
        }
        return string;
    }
    
    public void processTextReplacementUpdateEvent() {
        if (this.replacementIDs != null) {
            this.updateValue();
            this.updateCellManager();
        }
        else {
            AbstractWidget.logChannel.log(10000, "LabelCellWidget#processTextReplacementUpdateEvent event received, but there are no models configured at this widget: %1 which could have sent the event", this);
        }
    }
    
    protected void updateCellManager() {
        if (super.parent != null && super.parent.isInstance(32)) {
            ((ICellManager)super.parent).cellChanged(this);
        }
        else {
            AbstractWidget.logChannel.log(1000000, "LabelCellWidget#processModelUpdateEvent updateEvent received but parent is not a cell manager. this: %1 parent: %2", this, super.parent);
        }
    }
    
    protected void updateValue() {
        if (super.model != null) {
            switch (super.model.getModelType()) {
                case 3: {
                    this.text = ((LabelModelGUI)super.model).getText();
                    break;
                }
                case 2: {
                    this.text = Integer.toString(((ChoiceModelGUI)super.model).getValue());
                    break;
                }
                case 5: {
                    this.text = Integer.toString(((RangeModelGUI)super.model).getValue());
                    break;
                }
                default: {
                    AbstractWidget.logChannel.log(10000, "LabelCellWidget#updateValue() unknown model type: %1", super.model.getModelType());
                    break;
                }
            }
        }
        else if (this.textId >= 0) {
            if (super.screenFactory != null) {
                this.text = super.screenFactory.getText(this.textId);
            }
            else {
                AbstractWidget.logChannel.log(10000, "LabelCellWidget#updateValue screenFactory is null, cannot access resource manager");
            }
        }
        if (this.replacementIDs != null && super.terminal != null) {
            this.text = super.terminal.getStringUtility().processTextReplacement(this.text, AbstractWidget.hmiService, this.replacementIDs, this.replacementTextIDs, 0);
        }
        this.textAbbreviated = false;
        this.elementReady = false;
    }
    
    public void cleanUp(final boolean b) {
        this.textId = -1;
        this.text = null;
        this.replacementIDs = null;
        this.inverse = false;
        this.elementReady = false;
        this.textAbbreviated = false;
        if (this.textElement != null) {
            this.textElement.enableFade(false);
        }
        if (b) {
            this.destroyHWGElements();
        }
        super.cleanUp(b);
    }
    
    protected void destroyHWGElements() {
        if (this.textElement != null) {
            super.terminal.getHWGManager().destroyDrawable(this.textElement);
            this.textElement = null;
        }
    }
    
    public boolean isTextAbbreviated() {
        return this.textAbbreviated;
    }
    
    public String toString() {
        return this.getClass() + " - content: " + this.getLabelText();
    }
    
    public int[] getTextMaxDimension() {
        final int[] array = new int[4];
        array[0] = -1;
        array[1] = array[0];
        array[2] = -1;
        array[3] = super.height;
        AbstractWidget abstractWidget;
        for (abstractWidget = super.parent; abstractWidget != null && !(abstractWidget instanceof ICellManager); abstractWidget = abstractWidget.parent) {}
        if (abstractWidget != null) {
            if (abstractWidget instanceof MenuItem) {
                while (abstractWidget != null && !(abstractWidget instanceof IMenuManager)) {
                    abstractWidget = abstractWidget.parent;
                }
            }
            if (abstractWidget != null) {
                array[1] = abstractWidget.getWidth();
                array[3] = abstractWidget.getHeight();
            }
        }
        return array;
    }
}
