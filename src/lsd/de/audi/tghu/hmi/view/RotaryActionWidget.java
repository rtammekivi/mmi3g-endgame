/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.atip.hmi.event.KeyEvent;
import de.audi.atip.hmi.event.ModelUpdateEvent;
import de.audi.atip.hmi.modelaccess.RangeModelGUI;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.tghu.hmi.view.AbstractLineWidget;
import de.audi.tghu.hmi.view.AbstractRangeCellWidget;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.IMenuManager;
import de.audi.tghu.hmi.view.LabelCellWidget;
import de.audi.tghu.hmi.view.Layout;
import de.audi.tghu.hmi.view.LineDescription;
import de.audi.tghu.hmi.view.TextToolExport;

public class RotaryActionWidget
extends AbstractLineWidget
implements TextToolExport {
    private static final int RANGE_CELL_INDEX = 1;
    private int labelId = -1;

    public void connected(HMITerminalImpl hMITerminalImpl, AbstractScreenFactory abstractScreenFactory, boolean bl) {
        this.initConnect(hMITerminalImpl, abstractScreenFactory);
        LineDescription[] lineDescriptionArray = hMITerminalImpl.getLayout().getLineDescription(3);
        this.initializeCells(lineDescriptionArray);
        this.setCurrentLineDescription(lineDescriptionArray[0]);
        this.propagateConnected(hMITerminalImpl, abstractScreenFactory, bl);
    }

    protected void setCurrentLineDescription(final LineDescription currentLineDescription) {
        super.setCurrentLineDescription(currentLineDescription);
        final LabelCellWidget labelCellWidget = (LabelCellWidget)super.cells[0];
        final AbstractRangeCellWidget abstractRangeCellWidget = (AbstractRangeCellWidget)super.cells[1];
        if (labelCellWidget != null) {
            labelCellWidget.setTextId(this.labelId);
            labelCellWidget.setAlignment(1, 0, 0, -1);
        }
        if (abstractRangeCellWidget != null) {
            this.updateLimits();
            this.updateValue();
            if (super.multicolorBitmaps != null) {
                final int colorScheme = super.terminal.getRedrawContext().getColorScheme();
                if (super.multicolorBitmaps.length > colorScheme) {
                    super.bitmapIndices = super.multicolorBitmaps[colorScheme];
                }
            }
            abstractRangeCellWidget.setBitmaps(super.bitmapIndices);
            abstractRangeCellWidget.setAlignment(1, 0, 0, -1);
        }
    }

    public void setLabelId(int n) {
        this.labelId = n;
    }

    public void comboBoxOpened(boolean bl) {
        if (bl) {
            this.cells[1].setVisible(false);
        } else {
            this.cells[1].setVisible(true);
        }
        this.setCompositeDirty(0);
    }

    public void processModelUpdateEvent(ModelUpdateEvent modelUpdateEvent) {
        if (modelUpdateEvent.getModelType() == 5) {
            switch (modelUpdateEvent.getUpdateType()) {
                case 1: {
                    this.updateValue();
                    break;
                }
                case 4: {
                    this.updateLimits();
                    break;
                }
                case 2: {
                    this.setStatus(modelUpdateEvent.getClientData1());
                    break;
                }
                default: {
                    AbstractWidget.logChannel.log(10000, "RotaryActionWidget#processModelUpdateEvent unknown updateType: %1 ", (long)modelUpdateEvent.getUpdateType());
                }
            }
            this.setCompositeDirty(0);
        }
    }

    public void keyPressed(KeyEvent keyEvent, int n) {
        if (!keyEvent.isConsumed() && keyEvent.getKeyCode() == 17 && this.hasState(36)) {
            if (this.model != null) {
                keyEvent.consume();
                if (this.model.getModelType() == 5) {
                    ((RangeModelGUI)this.model).keyPressed();
                    ((RangeModelGUI)this.model).keyTyped();
                }
            } else {
                AbstractWidget.logChannel.log(10000, "RotaryActionWidget#keyPressed no model present.");
            }
        }
    }

    public void keyReleased(KeyEvent keyEvent, int n) {
    }

    private void updateLimits() {
        if (this.model != null && this.cells != null && this.cells.length > 1 && this.cells[1] != null) {
            RangeModelGUI rangeModelGUI = (RangeModelGUI)this.model;
            ((AbstractRangeCellWidget)this.cells[1]).setLimits(rangeModelGUI.getMinimum(), rangeModelGUI.getMaximum(), rangeModelGUI.getStep());
        }
    }

    private void updateValue() {
        if (this.model != null && this.cells != null && this.cells.length > 1 && this.cells[1] != null) {
            ((AbstractRangeCellWidget)this.cells[1]).setValue(((RangeModelGUI)this.model).getValue());
        }
    }

    public int[] getTextMaxDimension() {
        int[] nArray = new int[4];
        Layout layout = this.terminal.getLayout();
        int n = layout.getDistance(26);
        int n2 = layout.getDistance(27);
        int n3 = layout.getDistance(30);
        int n4 = layout.getDistance(33);
        int n5 = layout.getDistance(28);
        nArray[0] = n - n5 - n4;
        nArray[1] = nArray[0];
        nArray[2] = -1;
        nArray[3] = this.height;
        if (this.parent != null && this.parent instanceof IMenuManager) {
            nArray[1] = this.parent.getWidth() - n2 - n5 - n4 + n3;
        }
        return nArray;
    }
}

