/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.atip.hmi.event.KeyEvent;
import de.audi.atip.hmi.event.ModelUpdateEvent;
import de.audi.atip.hmi.modelaccess.ChoiceModelGUI;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.tghu.hmi.view.AbstractLineWidget;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.ChoiceLabelCellWidget;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.IMenuManager;
import de.audi.tghu.hmi.view.Layout;
import de.audi.tghu.hmi.view.LineDescription;
import de.audi.tghu.hmi.view.TextReplacement;
import de.audi.tghu.hmi.view.TextToolExport;

public class ActionChoiceLabelWidget
extends AbstractLineWidget
implements TextReplacement,
TextToolExport {
    private int[] choiceTexts = null;
    private int[] mapping = null;
    private int[] replacementTextIDs = null;
    private int[] replacementIds = null;
    private static LineDescription[] lineDescriptions = null;

    public void connected(HMITerminalImpl hMITerminalImpl, AbstractScreenFactory abstractScreenFactory, boolean bl) {
        this.initConnect(hMITerminalImpl, abstractScreenFactory);
        this.initializeLineDescriptions();
        this.initializeCells(lineDescriptions);
        this.setCurrentLineDescription(lineDescriptions[0]);
        this.propagateConnected(hMITerminalImpl, abstractScreenFactory, bl);
        this.updateValue();
    }

    protected void initializeLineDescriptions() {
        if (lineDescriptions == null) {
            this.buildLineDescriptions();
        }
    }

    private void buildLineDescriptions() {
        LineDescription lineDescription = new LineDescription();
        lineDescription.evaluationDirection = 0;
        lineDescription.cellTypes = new int[]{2};
        lineDescription.cellAttributes = new int[1][8];
        int[] nArray = lineDescription.cellAttributes[0];
        nArray[0] = -1;
        nArray[1] = 0;
        nArray[2] = -1;
        nArray[3] = 0;
        nArray[4] = -1;
        nArray[5] = 1;
        nArray[6] = 0;
        lineDescription.cellSpaces = new int[]{5};
        lineDescriptions = new LineDescription[1];
        ActionChoiceLabelWidget.lineDescriptions[0] = lineDescription;
    }

    protected void setCurrentLineDescription(LineDescription lineDescription) {
        super.setCurrentLineDescription(lineDescription);
        ChoiceLabelCellWidget choiceLabelCellWidget = (ChoiceLabelCellWidget)this.cells[0];
        if (choiceLabelCellWidget != null) {
            choiceLabelCellWidget.setContent(this.mapping, this.choiceTexts);
            choiceLabelCellWidget.setAlignment(1, 0, 0, -1);
            choiceLabelCellWidget.setReplacementIDs(this.replacementIds);
            choiceLabelCellWidget.setReplacementTextIDs(this.replacementTextIDs);
            choiceLabelCellWidget.setStandardComposite(this.composites, this.compositeDirty, 0);
        }
    }

    public void setContent(int[] nArray, int[] nArray2) {
        this.mapping = nArray;
        this.choiceTexts = nArray2;
    }

    public void setContent(int[] nArray) {
        this.choiceTexts = nArray;
    }

    private void updateValue() {
        if (this.model != null && this.cells != null && this.cells.length > 0 && this.cells[0] != null) {
            ((ChoiceLabelCellWidget)this.cells[0]).setValue(((ChoiceModelGUI)this.model).getValue());
        }
    }

    public void comboBoxOpened(boolean bl) {
    }

    public void keyPressed(KeyEvent keyEvent) {
        if (!keyEvent.isConsumed() && keyEvent.getKeyCode() == 17 && this.hasState(36) && this.model != null) {
            if (this.model.getModelType() == 2) {
                keyEvent.consume();
                ((ChoiceModelGUI)this.model).keyPressed();
                ((ChoiceModelGUI)this.model).keyTyped();
            } else {
                AbstractWidget.logChannel.log(10000, "ActionChoiceLabelWidget#keyPressed unknown modelType %1", (long)this.model.getModelType());
            }
        }
    }

    public void keyReleased(KeyEvent keyEvent) {
        if (!keyEvent.isConsumed() && keyEvent.getKeyCode() == 17 && this.hasState(36)) {
            if (this.model != null) {
                if (this.model.getModelType() == 2) {
                    keyEvent.consume();
                    ((ChoiceModelGUI)this.model).keyReleased();
                } else {
                    AbstractWidget.logChannel.log(10000, "ActionChoiceLabelWidget#keyPressed unknown modelType %1", (long)this.model.getModelType());
                }
            } else {
                AbstractWidget.logChannel.log(1000000, "ActionChoiceLabelWidget#keyReleased no model configured, keyReleased event is not processed and not consumed");
            }
        }
    }

    public void processModelUpdateEvent(ModelUpdateEvent modelUpdateEvent) {
        if (modelUpdateEvent.getModelType() == 2) {
            switch (modelUpdateEvent.getUpdateType()) {
                case 1:
                    updateValue();
                    break;
                case 2:
                default:
                    AbstractWidget.logChannel.log(10000, "ActionChoiceLabelCellWidget#processModelUpdateEvent unknown update type: %1", modelUpdateEvent.getUpdateType());
                    break;
            }
            setCompositeDirty(0);
        }
    }

    public void setReplacementIDs(int[] nArray) {
        this.replacementIds = nArray;
    }

    public void setReplacementTextIDs(int[] nArray) {
        this.replacementTextIDs = nArray;
    }

    public void processTextReplacementUpdateEvent() {
        this.updateValue();
        this.setCompositeDirty(0);
    }

    public int[] getTextMaxDimension() {
        int[] nArray = new int[4];
        Layout layout = this.terminal.getLayout();
        int n = layout.getDistance(26);
        int n2 = layout.getDistance(27);
        int n3 = layout.getDistance(30);
        nArray[0] = n;
        nArray[1] = n;
        nArray[2] = -1;
        nArray[3] = this.height;
        if (this.parent != null && this.parent instanceof IMenuManager) {
            nArray[1] = this.parent.getWidth() - n2 + n3;
        }
        return nArray;
    }
}

