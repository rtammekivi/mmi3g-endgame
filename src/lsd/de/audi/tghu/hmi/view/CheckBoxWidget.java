/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.atip.hmi.event.KeyEvent;
import de.audi.atip.hmi.event.ModelUpdateEvent;
import de.audi.atip.hmi.modelaccess.ChoiceModelGUI;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.tghu.hmi.view.AbstractCheckBoxCellWidget;
import de.audi.tghu.hmi.view.AbstractLineWidget;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.IMenuManager;
import de.audi.tghu.hmi.view.LabelCellWidget;
import de.audi.tghu.hmi.view.Layout;
import de.audi.tghu.hmi.view.LineDescription;
import de.audi.tghu.hmi.view.TextReplacement;
import de.audi.tghu.hmi.view.TextToolExport;

public class CheckBoxWidget
extends AbstractLineWidget
implements TextReplacement,
TextToolExport {
    private static final int LABEL_CELL_INDEX = 0;
    protected static final int CHECK_BOX_CELL_INDEX = 1;
    private int labelId = -1;
    private int[] mapping = null;
    private int[] replacementIds = null;

    public void connected(HMITerminalImpl hMITerminalImpl, AbstractScreenFactory abstractScreenFactory, boolean bl) {
        this.initConnect(hMITerminalImpl, abstractScreenFactory);
        LineDescription[] lineDescriptionArray = hMITerminalImpl.getLayout().getLineDescription(1);
        this.initializeCells(lineDescriptionArray);
        this.setCurrentLineDescription(lineDescriptionArray[0]);
        this.propagateConnected(hMITerminalImpl, abstractScreenFactory, bl);
    }

    protected void setCurrentLineDescription(LineDescription lineDescription) {
        super.setCurrentLineDescription(lineDescription);
        LabelCellWidget labelCellWidget = (LabelCellWidget)this.cells[0];
        AbstractCheckBoxCellWidget abstractCheckBoxCellWidget = (AbstractCheckBoxCellWidget)this.cells[1];
        if (labelCellWidget != null) {
            labelCellWidget.setTextId(this.labelId);
            labelCellWidget.setAlignment(1, 0, 0, -1);
            labelCellWidget.setReplacementIDs(this.replacementIds);
        }
        if (abstractCheckBoxCellWidget != null && this.model != null) {
            this.assignBitmapNames();
            abstractCheckBoxCellWidget.setMapping(this.mapping);
            this.updateValue();
            abstractCheckBoxCellWidget.setAlignment(1, 0, 0, -1);
        }
    }

    protected void assignBitmapNames() {
        this.cells[1].setBitmaps(this.bitmapIndices);
    }

    public void setLabelId(int n) {
        this.labelId = n;
    }

    public String getText() {
        return AbstractWidget.hmiService.getText(this.labelId);
    }

    public void setMapping(int[] nArray) {
        this.mapping = nArray;
    }

    public void comboBoxOpened(boolean bl) {
        if (bl) {
            this.cells[1].setVisible(false);
        } else {
            this.cells[1].setVisible(true);
        }
        this.setCompositeDirty(0);
    }

    public void keyPressed(KeyEvent keyEvent) {
        if (!keyEvent.isConsumed() && keyEvent.getKeyCode() == 17 && this.hasState(36)) {
            keyEvent.consume();
            if (this.model != null && this.cells != null && this.cells.length > 1) {
                AbstractCheckBoxCellWidget abstractCheckBoxCellWidget = (AbstractCheckBoxCellWidget)this.cells[1];
                if (abstractCheckBoxCellWidget != null) {
                    if (abstractCheckBoxCellWidget.isChecked()) {
                        if (this.mapping != null) {
                            ((ChoiceModelGUI)this.model).itemSelected(this.mapping[0], this.terminal.getTerminalID());
                        } else {
                            ((ChoiceModelGUI)this.model).itemSelected(0, this.terminal.getTerminalID());
                        }
                    } else if (this.mapping != null) {
                        ((ChoiceModelGUI)this.model).itemSelected(this.mapping[1], this.terminal.getTerminalID());
                    } else {
                        ((ChoiceModelGUI)this.model).itemSelected(1, this.terminal.getTerminalID());
                    }
                }
            } else {
                AbstractWidget.logChannel.log(10000, "CheckBoxWidget#keyPressed: model is %1 ", (Object)this.model);
            }
        }
    }

    public void processModelUpdateEvent(ModelUpdateEvent modelUpdateEvent) {
        if (modelUpdateEvent.getModelType() == 2) {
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
                    AbstractWidget.logChannel.log(10000, "CheckBoxWidget#processModelUpdateEvent unknown update type: %1 ", (long)modelUpdateEvent.getUpdateType());
                }
            }
            this.setCompositeDirty(0);
        }
    }

    protected void updateValue() {
        if (this.model != null && this.cells != null && this.cells.length > 1 && this.cells[1] != null) {
            ((AbstractCheckBoxCellWidget)this.cells[1]).setValue(((ChoiceModelGUI)this.model).getValue());
        }
    }

    public void setReplacementIDs(int[] nArray) {
        this.replacementIds = nArray;
    }

    public void setReplacementTextIDs(int[] nArray) {
    }

    public void processTextReplacementUpdateEvent() {
        if (this.cells != null && this.cells.length > 1) {
            LabelCellWidget labelCellWidget = (LabelCellWidget)this.cells[0];
            if (labelCellWidget != null) {
                labelCellWidget.processTextReplacementUpdateEvent();
                this.setCompositeDirty(0);
            } else {
                AbstractWidget.logChannel.log(10000, "CheckBoxWidget#processTextReplacementUpdateEvent event received, but cell which processes event is null");
            }
        } else {
            AbstractWidget.logChannel.log(10000, "CheckBoxWidget#processTextReplacementUpdateEvent event received, but no cells available cells: %1", (Object)this.cells);
        }
    }

    public int[] getTextMaxDimension() {
        int[] nArray = new int[4];
        Layout layout = this.terminal.getLayout();
        int n = layout.getDistance(26);
        int n2 = layout.getDistance(27);
        int n3 = layout.getDistance(30);
        int n4 = layout.getDistance(32);
        int n5 = layout.getDistance(28);
        nArray[0] = n - n4 - n5;
        nArray[1] = nArray[0];
        nArray[2] = -1;
        nArray[3] = this.height;
        if (this.parent != null && this.parent instanceof IMenuManager) {
            nArray[1] = this.parent.getWidth() - n2 - n4 - n5 + n3;
        }
        return nArray;
    }
}

