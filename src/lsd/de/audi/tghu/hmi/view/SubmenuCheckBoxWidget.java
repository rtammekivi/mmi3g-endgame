/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.atip.hmi.event.KeyEvent;
import de.audi.atip.hmi.modelaccess.ChoiceModelGUI;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.CheckBoxWidget;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.ImageCellWidget;
import de.audi.tghu.hmi.view.LineDescription;

public class SubmenuCheckBoxWidget
extends CheckBoxWidget {
    protected static final int ARROW_IMAGE_CELL_INDEX = 2;
    private static LineDescription[] lineDescriptions = null;

    public void connected(HMITerminalImpl hMITerminalImpl, AbstractScreenFactory abstractScreenFactory, boolean bl) {
        this.initConnect(hMITerminalImpl, abstractScreenFactory);
        this.initializeCells(lineDescriptions);
        this.setCurrentLineDescription(lineDescriptions[0]);
        this.propagateConnected(hMITerminalImpl, abstractScreenFactory, bl);
    }

    public void keyPressed(KeyEvent keyEvent) {
        if (!keyEvent.isConsumed() && keyEvent.getKeyCode() == 17 && this.hasState(36) && this.cells != null && this.cells.length > 2) {
            if (this.model != null) {
                ChoiceModelGUI choiceModelGUI = (ChoiceModelGUI)this.model;
                int n = choiceModelGUI.getValue();
                if (n == 1) {
                    choiceModelGUI.itemSelected(0, this.terminal.getTerminalID());
                } else if (n == 0) {
                    choiceModelGUI.keyPressed();
                    choiceModelGUI.keyTyped();
                } else {
                    AbstractWidget.logChannel.log(100000, "SubmenuCheckBoxWidget#keyPressed invalid value: %1", (long)n);
                }
                keyEvent.consume();
            } else if (this.event != 0) {
                keyEvent.consume();
                this.fireSMEvent(0, this.event);
            } else {
                AbstractWidget.logChannel.log(1000000, "SubmenuCheckBoxWidget#keyPressed no model or event configured, keyPressed while checkbox unchecked for event is not processed and not consumed");
            }
        }
    }

    protected void setCurrentLineDescription(LineDescription lineDescription) {
        super.setCurrentLineDescription(lineDescription);
        this.configureArrowImageCell();
    }

    private void configureArrowImageCell() {
        ImageCellWidget imageCellWidget = (ImageCellWidget)this.cells[2];
        imageCellWidget.setProcessStateChange(true);
        if (this.bitmapIndices != null) {
            ImageCellWidget imageCellWidget2 = (ImageCellWidget)this.cells[2];
            imageCellWidget2.setBitmaps(this.bitmapIndices);
        }
    }

    public void comboBoxOpened(boolean bl) {
        ImageCellWidget imageCellWidget = (ImageCellWidget)this.cells[2];
        if (imageCellWidget != null) {
            if (bl) {
                imageCellWidget.setVisible(false);
            } else {
                imageCellWidget.setVisible(true);
            }
        }
        super.comboBoxOpened(bl);
    }

    protected static void initializeLineDescriptions() {
        LineDescription lineDescription = new LineDescription();
        lineDescription.evaluationDirection = 1;
        lineDescription.cellTypes = new int[]{1, 5, 3};
        lineDescription.cellAttributes = new int[3][8];
        int[] nArray = lineDescription.cellAttributes[0];
        nArray[0] = -1;
        nArray[1] = 0;
        nArray[2] = -1;
        nArray[3] = 1;
        nArray[4] = -1;
        nArray[5] = 1;
        nArray[6] = 1;
        nArray = lineDescription.cellAttributes[1];
        nArray[0] = -1;
        nArray[1] = 1;
        nArray[2] = -1;
        nArray[3] = 1;
        nArray[4] = -1;
        nArray[5] = 1;
        nArray[6] = 1;
        nArray = lineDescription.cellAttributes[2];
        nArray[0] = -1;
        nArray[1] = 1;
        nArray[2] = -1;
        nArray[3] = 0;
        nArray[4] = -1;
        nArray[5] = 1;
        nArray[6] = 1;
        lineDescription.cellSpaces = new int[]{5, 10};
        lineDescriptions = new LineDescription[1];
        SubmenuCheckBoxWidget.lineDescriptions[0] = lineDescription;
    }

    static {
        SubmenuCheckBoxWidget.initializeLineDescriptions();
    }
}

