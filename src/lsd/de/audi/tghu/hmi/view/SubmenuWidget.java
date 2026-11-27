/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.atip.hmi.event.KeyEvent;
import de.audi.atip.hmi.modelaccess.ButtonModelGUI;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.tghu.hmi.view.AbstractLineWidget;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.IMenuManager;
import de.audi.tghu.hmi.view.ImageCellWidget;
import de.audi.tghu.hmi.view.LabelCellWidget;
import de.audi.tghu.hmi.view.Layout;
import de.audi.tghu.hmi.view.LineDescription;
import de.audi.tghu.hmi.view.TextReplacement;
import de.audi.tghu.hmi.view.TextToolExport;

public class SubmenuWidget
extends AbstractLineWidget
implements TextReplacement,
TextToolExport {
    private static final int LABEL_CELL_INDEX = 0;
    private static final int IMAGE_CELL_INDEX = 1;
    protected int labelId = -1;
    private int[] replacementIDs;
    private int[] replacementTextIDs;

    public void connected(HMITerminalImpl hMITerminalImpl, AbstractScreenFactory abstractScreenFactory, boolean bl) {
        this.initConnect(hMITerminalImpl, abstractScreenFactory);
        LineDescription[] lineDescriptionArray = hMITerminalImpl.getLayout().getLineDescription(0);
        this.initializeCells(lineDescriptionArray);
        this.setCurrentLineDescription(lineDescriptionArray[0]);
        this.propagateConnected(hMITerminalImpl, abstractScreenFactory, bl);
    }

    protected void setCurrentLineDescription(final LineDescription currentLineDescription) {
        super.setCurrentLineDescription(currentLineDescription);
        final LabelCellWidget labelCellWidget = (LabelCellWidget)super.cells[0];
        final ImageCellWidget imageCellWidget = (ImageCellWidget)super.cells[1];
        if (labelCellWidget != null) {
            labelCellWidget.setTextId(this.labelId);
            labelCellWidget.setAlignment(1, 0, 0, -1);
            labelCellWidget.setReplacementIDs(this.replacementIDs);
            labelCellWidget.setReplacementTextIDs(this.replacementTextIDs);
        }
        if (imageCellWidget != null) {
            if (super.multicolorBitmaps != null) {
                final int colorScheme = super.terminal.getRedrawContext().getColorScheme();
                if (super.multicolorBitmaps.length > colorScheme) {
                    super.bitmapIndices = super.multicolorBitmaps[colorScheme];
                }
            }
            imageCellWidget.setBitmaps(super.bitmapIndices);
            imageCellWidget.setAlignment(1, 0, 0, -1);
        }
    }

    public void setLabelId(int n) {
        this.labelId = n;
        if (this.cells != null && this.cells.length > 1 && this.cells[0] != null) {
            ((LabelCellWidget)this.cells[0]).setTextId(this.labelId);
        }
    }

    public String getText() {
        return AbstractWidget.hmiService.getText(this.labelId);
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
            if (this.model != null) {
                keyEvent.consume();
                ((ButtonModelGUI)this.model).keyPressed();
                ((ButtonModelGUI)this.model).keyTyped();
            } else if (this.event != 0) {
                keyEvent.consume();
                this.fireSMEvent(0, this.event);
            } else {
                AbstractWidget.logChannel.log(1000000, "SubmenuWidget#keyPressed no model or event configured, keyPressed event is not processed and not consumed");
            }
        }
    }

    public void setReplacementIDs(int[] nArray) {
        this.replacementIDs = nArray;
    }

    public void setReplacementTextIDs(int[] nArray) {
        this.replacementTextIDs = nArray;
    }

    public void processTextReplacementUpdateEvent() {
        if (this.cells != null && this.cells.length > 0) {
            if (this.cells[0] != null) {
                ((LabelCellWidget)this.cells[0]).processTextReplacementUpdateEvent();
                this.setCompositeDirty(0);
            }
        } else {
            AbstractWidget.logChannel.log(10000, "SubmenuWidget#processTextReplacementUpdateEvent event received, but cell which processes event is null");
        }
    }

    public int[] getTextMaxDimension() {
        int[] nArray = new int[4];
        Layout layout = this.terminal.getLayout();
        int n = layout.getDistance(26);
        int n2 = layout.getDistance(27);
        int n3 = layout.getDistance(30);
        int n4 = layout.getDistance(28);
        int n5 = layout.getDistance(34);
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

