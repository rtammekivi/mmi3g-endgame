/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.atip.hmi.model.IconCell;
import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.atip.hmi.modelaccess.ListModelGUI;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.tghu.hmi.view.AbstractCellFactory;
import de.audi.tghu.hmi.view.AbstractCellWidget;
import de.audi.tghu.hmi.view.AbstractCheckBoxCellWidget;
import de.audi.tghu.hmi.view.AbstractMixedListItemWidget;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.ChoiceImageCellWidget;
import de.audi.tghu.hmi.view.ChoiceLabelCellWidget;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.HWGManager;
import de.audi.tghu.hmi.view.ImageCellWidget;
import de.audi.tghu.hmi.view.ImageLabelCellWidget;
import de.audi.tghu.hmi.view.LabelCellWidget;
import de.audi.tghu.hmi.view.LineDescription;
import de.audi.tghu.hmi.view.LineEngine;
import de.audi.tghu.hmi.view.ListLineDescription;
import fi.hybrid.hwg.Composite;
import fi.hybrid.hwg.Drawable;
import fi.hybrid.hwg.Font;
import java.util.Collection;
import java.util.HashMap;
import java.util.Iterator;

public class MixedListScrollWidget
extends AbstractMixedListItemWidget {
    private static final int SHIFT_TURN_ARROW_DOWN = 7;
    private static final String EMPTY_SPACE = " ";
    private HashMap availableLineDescriptions = new HashMap();
    private ListCell[] listCells;
    private int format = -1;
    private int modelRow = -1;
    private int[] labelData;
    int maxRowsPerFormat = 0;
    int maxCellsPerRow = 0;

    public void setDepth(int n) {
        super.setDepth((int)n);
        if (this.composites != null) {
            if (this.composites[0] != null) {
                HWGManager hWGManager = this.terminal.getHWGManager();
                hWGManager.releaseDrawable((Drawable)this.composites[0], (int)this.containercompositeID);
                hWGManager.addDrawable((Drawable)this.composites[0], (int)n, (int)this.containercompositeID);
            }
        }
    }

    public void setModelRow(int n) {
        this.modelRow = n;
    }

    public void setVisible(boolean bl) {
        if (this.isVisible() != bl && !bl && this.composites != null && this.composites[0] != null) {
            this.composites[0].clearDrawables();
        }
        super.setVisible((boolean)bl);
    }

    public void disconnecting() {
        this.modelRow = -1;
        this.format = -1;
        this.clearLineDescriptions();
        super.disconnecting();
    }

    public void connected(HMITerminalImpl hMITerminalImpl, AbstractScreenFactory abstractScreenFactory, boolean bl) {
        if (this.cellTable == null) {
            this.initializeCellTable();
        }
        super.connected((HMITerminalImpl)hMITerminalImpl, (AbstractScreenFactory)abstractScreenFactory, (boolean)bl);
    }

    private void initializeCellTable() {
        this.maxCellsPerRow = 0;
        this.maxRowsPerFormat = 0;
        Collection collection = this.availableLineDescriptions.values();
        Iterator iterator = collection.iterator();
        ListLineDescription[] listLineDescriptionArray;
        while (iterator.hasNext()) {
            listLineDescriptionArray = (ListLineDescription[])(Object)iterator.next();
            if (listLineDescriptionArray != null) {
                if (listLineDescriptionArray.length > this.maxRowsPerFormat) {
                    this.maxRowsPerFormat = listLineDescriptionArray.length;
                }
                for (int i = 0; i < listLineDescriptionArray.length; ++i) {
                    if (listLineDescriptionArray[i] != null && listLineDescriptionArray[i].cellTypes.length > this.maxCellsPerRow) {
                        this.maxCellsPerRow = listLineDescriptionArray[i].cellTypes.length;
                    }
                }
            }
        }
        if (this.maxRowsPerFormat == 0 || this.maxCellsPerRow == 0) {
            this.maxRowsPerFormat = 5;
            this.maxCellsPerRow = 5;
        }
        this.cellTable = new AbstractCellWidget[this.maxRowsPerFormat][this.maxCellsPerRow];
    }

    public void update() {
        AbstractWidget.logChannel.log((int)10000000, (String)"MixedListScrollWidget#update isVisible: %2, this: %1", (boolean)this.isVisible(), (Object)this);
        if (this.composites != null && this.composites[0] != null) {
            this.composites[0].clearDrawables();
        }
        if (this.modelRow != -1 && this.model != null) {
            this.readModelData();
        } else {
            this.format = -1;
            this.handleNoContent();
        }
        AbstractWidget.logChannel.log((int)10000000, (String)"MixedListScrollWidget#update modelRow: %1, format: %2", (long)((long)this.modelRow), (long)((long)this.format));
    }

    private void handleNoContent() {
        this.releaseCells();
        this.clearLineDescriptions();
    }

    protected void readModelData() {
        if (!this.checkModelParameters()) {
            return;
        }
        if (this.listCells == null) {
            this.listCells = new ListCell[((ListModelGUI)super.model).getMaxColumns()];
        }
        if (((ListModelGUI)super.model).getRow(this.modelRow, this.listCells)) {
            final int format = this.format;
            this.format = ((IntegerListCell)this.listCells[0]).getValue();
            if (this.format == -1) {
                this.handleNoContent();
            }
            else {
                if (format != this.format) {
                    this.changeFormat();
                }
                this.readData();
                this.setCompositeDirty(0);
            }
        }
    }

    private void changeFormat() {
        this.releaseCells();
        this.assignLineDescriptions();
        this.assignCells();
    }

    private void assignLineDescriptions() {
        if (this.availableLineDescriptions.size() > 0 && this.availableLineDescriptions.get((Object)new Integer((int)this.format)) != null) {
            this.currentLineDescriptions = (ListLineDescription[])(Object)this.availableLineDescriptions.get((Object)new Integer((int)this.format));
        }
        else {
            AbstractWidget.logChannel.log((int)10000, (String)"MixedListScrollWidget#assignLineDescriptions error in configuration with linedescriptions");
        }
    }

    protected void readData() {
        if (this.listCells != null) {
            AbstractCellWidget abstractCellWidget = null;
            ListLineDescription listLineDescription;
            int n2;
            int n3;
            int n4;
            int n5;
            int n6;
            int n7;
            int n = 0;
            while (n < this.currentLineDescriptions.length) {
                if ((listLineDescription = this.currentLineDescriptions[n]) != null) {
                    n2 = -1;
                    n3 = 0;
                    n4 = 0;
                    n5 = 0;
                    n6 = 0;
                    n7 = listLineDescription.cellTypes.length;
                    for (int i = 0; i < n7; ++i) {
                        abstractCellWidget = this.cellTable[n][i];
                        n2 = listLineDescription.columnMapping[i];
                        switch (listLineDescription.cellTypes[i]) {
                            case 1:
                                if (n2 != -1) {
                                    if (((ListModelGUI)((Object)this.model)).getColumnType((int)n2).equals((Object)de.audi.atip.hmi.model.TextListCell.class)) {
                                        ((LabelCellWidget)abstractCellWidget).setText((String)((TextListCell)this.listCells[n2]).getText());
                                        break;
                                    }
                                    ((LabelCellWidget)abstractCellWidget).setText((String)Integer.toString((int)((IntegerListCell)this.listCells[n2]).getValue()));
                                    break;
                                }
                                if (n3 < listLineDescription.labelIndices.length) {
                                    n5 = listLineDescription.labelIndices[n3];
                                    if (this.labelData != null && n5 < this.labelData.length) {
                                        ((LabelCellWidget)abstractCellWidget).setTextId((int)this.labelData[n5]);
                                        ++n3;
                                        break;
                                    }
                                    AbstractWidget.logChannel.log((int)10000, (String)"ListWidget#readDataRow index out of bounds, currentIndex: %1  labelData.length: %2 ", (long)((long)n5), (long)((long)this.labelData.length));
                                    break;
                                }
                                AbstractWidget.logChannel.log((int)10000, (String)"ListWidget#readDataRow index out of bounds, labelCellCounter: %1  currentLineDescription.labelIndices.length: %2 ", (long)((long)n3), (long)((long)listLineDescription.labelIndices.length));
                                break;
                            case 2:
                                ChoiceLabelCellWidget choiceLabelCellWidget = (ChoiceLabelCellWidget)abstractCellWidget;
                                choiceLabelCellWidget.setContent(this.labelData);
                                choiceLabelCellWidget.setWidthBehaviour((boolean)true);
                                if (!(n2 == -1)) {
                                    n6 = listLineDescription.labelIndices[n3];
                                    choiceLabelCellWidget.setRange((int)n6, (int)listLineDescription.bitmapIndicesLLD[n4]);
                                    choiceLabelCellWidget.setValue((int)(((IntegerListCell)this.listCells[n2]).getValue() + n6));
                                    ++n3;
                                    ++n4;
                                }
                                break;
                            case 9:
                                ((ImageCellWidget)abstractCellWidget).setProcessStateChange((boolean)true);
                            case 3:
                                if (!(n2 == -1 || this.bitmapIndices == null)) {
                                    ImageCellWidget imageCellWidget = (ImageCellWidget)abstractCellWidget;
                                    imageCellWidget.setBitmaps(this.bitmapIndices);
                                    imageCellWidget.setValue((int)((IntegerListCell)this.listCells[n2]).getValue());
                                    ++n4;
                                }
                                break;
                            case 12:
                                ChoiceImageCellWidget choiceImageCellWidget2 = (ChoiceImageCellWidget)abstractCellWidget;
                                choiceImageCellWidget2.setProcessStateChange((boolean)true);
                                choiceImageCellWidget2.setBitmaps(this.bitmapIndices);
                                choiceImageCellWidget2.setWidthBehaviour((boolean)true);
                                if (!(n2 == -1)) {
                                    n6 = listLineDescription.bitmapIndicesLLD[n4];
                                    choiceImageCellWidget2.setRange((int)n6, (int)listLineDescription.labelIndices[n3]);
                                    choiceImageCellWidget2.setValue((int)((((IntegerListCell)this.listCells[n2]).getValue() << 2) + n6));
                                    ++n4;
                                    ++n3;
                                }
                                break;
                            case 4:
                                ChoiceImageCellWidget choiceImageCellWidget = (ChoiceImageCellWidget)abstractCellWidget;
                                choiceImageCellWidget.setBitmaps(this.bitmapIndices);
                                choiceImageCellWidget.setWidthBehaviour((boolean)true);
                                if (!(n2 == -1)) {
                                    n6 = listLineDescription.bitmapIndicesLLD[n4];
                                    choiceImageCellWidget.setRange((int)n6, (int)listLineDescription.labelIndices[n3]);
                                    choiceImageCellWidget.setValue((int)(((IntegerListCell)this.listCells[n2]).getValue() + n6));
                                    ++n4;
                                    ++n3;
                                }
                                break;
                            case 10:
                                if (n2 != -1) {
                                    IconCell iconCell = (IconCell)this.listCells[n2];
                                    if (iconCell != null) {
                                        ((ImageLabelCellWidget)abstractCellWidget).initializeFromIconCell((IconCell)iconCell);
                                    }
                                }
                                break;
                            case 5:
                                if (!(n2 == -1)) {
                                    ((AbstractCheckBoxCellWidget)abstractCellWidget).setValue((int)((IntegerListCell)this.listCells[n2]).getValue());
                                }
                                break;
                            default:
                                AbstractWidget.logChannel.log((int)10000, (String)"ListWidget#readDataRow cell type not supported by ListWidget, type: %1 ", (long)((long)n4));
                        }
                        this.doVerticalPositioning((AbstractCellWidget)abstractCellWidget, (int)n, (n + 1 == this.currentLineDescriptions.length));
                    }
                    this.handleLineWrap(abstractCellWidget, (ListLineDescription)listLineDescription, (int)n);
                }
                ++n;
            }
        }
    }

    private void handleLineWrap(final AbstractCellWidget abstractCellWidget, final ListLineDescription listLineDescription, final int n) {
        if (this.isLineWrapNeeded(abstractCellWidget, listLineDescription, n)) {
            if (this.isLineWrapPossible(n)) {
                this.doLineWrap(n, (LabelCellWidget)abstractCellWidget);
            }
        }
        else if (this.isLineWrapPossible(n) && super.cellTable[n + 1][0] != null) {
            super.terminal.getCellFactory().releaseCell(super.cellTable[n + 1][0]);
            this.remove(super.cellTable[n + 1][0]);
            super.cellTable[n + 1][0] = null;
        }
    }

    private boolean isLineWrapPossible(int n) {
        if (this.format == 0) {
            return false;
        }
        if (n + 1 < this.currentLineDescriptions.length && this.currentLineDescriptions[n + 1] == null) {
            return true;
        }
        return false;
    }

    private void doLineWrap(int n, LabelCellWidget labelCellWidget) {
        String string;
        String[] wrapText;
        int width = super.width - 4 - 18;
        if ((wrapText = super.terminal.getStringUtility().wrapText(labelCellWidget.getLabelText(), this.getFont(0), width, width)).length == 1) {
            labelCellWidget.setText("");
            string = wrapText[0];
        }
        else {
            wrapText = super.terminal.getStringUtility().wrapText(labelCellWidget.getLabelText(), this.getFont(0), labelCellWidget.getWidth(), width);
            labelCellWidget.setText(wrapText[0]);
            if (wrapText.length == 2) {
                string = wrapText[1];
            }
            else {
                StringBuffer sb = new StringBuffer(wrapText[1]);
                for (int i = 2; i < wrapText.length; ++i) {
                    sb.append(" ");
                    sb.append(wrapText[i]);
                }
                string = sb.toString();
            }
        }
        if (super.cellTable[n + 1][0] != null) {
            LabelCellWidget labelCellWidget1;
            (labelCellWidget1 = (LabelCellWidget)super.cellTable[n + 1][0]).setText(string);
        }
        else {
            LabelCellWidget labelCell = super.terminal.getCellFactory().getLabelCell();
            labelCell.setWidth(width);
            labelCell.setText(string);
            int[] nArray = new int[]{1, 0, 0, 0};
            this.initializeCell(labelCell, n + 1, nArray, -1);
            this.doVerticalPositioning(labelCell, n + 1, n + 2 == super.currentLineDescriptions.length);
            labelCell.setX(11);
            this.add(labelCell);
            super.cellTable[n + 1][0] = labelCell;
        }
    }

    private boolean isLineWrapNeeded(final AbstractCellWidget abstractCellWidget, final ListLineDescription listLineDescription, final int n) {
        if (abstractCellWidget.cellType == 1) {
            final LineEngine instance = LineEngine.getInstance();
            instance.initializeEngine(listLineDescription, super.cellTable[n], listLineDescription.cellTypes.length, super.width - 4 - 18);
            instance.evaluatePositions();
            abstractCellWidget.setX(abstractCellWidget.getLeftPosition());
            abstractCellWidget.setWidth(abstractCellWidget.getRightPosition() - abstractCellWidget.getLeftPosition() + 1);
            if (abstractCellWidget.getContentWidth() > abstractCellWidget.getWidth()) {
                return true;
            }
        }
        return false;
    }

    protected void assignCells() {
        if (this.currentLineDescriptions != null) {
            AbstractCellFactory abstractCellFactory = this.terminal.getCellFactory();
            AbstractCellWidget abstractCellWidget;
            ListLineDescription listLineDescription;
            int n;
            int[] nArray;
            int n2;
            for (int i = 0; i < this.currentLineDescriptions.length; ++i) {
                if (this.currentLineDescriptions[i] != null) {
                    abstractCellFactory = this.terminal.getCellFactory();
                    listLineDescription = this.currentLineDescriptions[i];
                    n = listLineDescription.cellTypes.length;
                    AbstractWidget.logChannel.log(10000000, "MixedListScrollWidget#assignCells format: %1 row: %2 currentNoOfCells: %2", (long)this.format, (long)i, (long)n);
                    for (int j = 0; j < n; ++j) {
                        switch (listLineDescription.cellTypes[j]) {
                            case 1: {
                                abstractCellWidget = abstractCellFactory.getLabelCell();
                                ((LabelCellWidget)abstractCellWidget).setInversePaint(false);
                                break;
                            }
                            case 2: {
                                abstractCellWidget = abstractCellFactory.getChoiceLabelCell();
                                break;
                            }
                            case 3: {
                                abstractCellWidget = abstractCellFactory.getImageCell();
                                ((ImageCellWidget)abstractCellWidget).processStateChange = 0;
                                break;
                            }
                            case 10: {
                                abstractCellWidget = abstractCellFactory.getImageLabelCell();
                                break;
                            }
                            case 4: {
                                abstractCellWidget = abstractCellFactory.getChoiceImageCell();
                                ((ChoiceImageCellWidget)abstractCellWidget).processStateChange = 0;
                                break;
                            }
                            case 5: {
                                abstractCellWidget = abstractCellFactory.getCheckBoxCell();
                                break;
                            }
                            case 6: {
                                abstractCellWidget = abstractCellFactory.getComboBoxCell();
                                break;
                            }
                            case 7: {
                                abstractCellWidget = abstractCellFactory.getRangeCell();
                                break;
                            }
                            case 9: {
                                abstractCellWidget = abstractCellFactory.getImageCell();
                                ((ImageCellWidget)abstractCellWidget).processStateChange = 1;
                                break;
                            }
                            case 12: {
                                abstractCellWidget = abstractCellFactory.getChoiceImageCell();
                                ((ChoiceImageCellWidget)abstractCellWidget).processStateChange = 1;
                                break;
                            }
                            default: {
                                AbstractWidget.logChannel.log(10000, "MixedListScrollWidget#assignCell: unknown cell type: %1", (long)listLineDescription.cellTypes[j]);
                                abstractCellWidget = null;
                            }
                        }
                        if (abstractCellWidget != null) {
                            n2 = listLineDescription.cellAttributes[j][6];
                            nArray = listLineDescription.alignment[j];
                            this.initializeCell(abstractCellWidget, i, nArray, n2);
                            this.add(abstractCellWidget);
                            this.cellTable[i][j] = abstractCellWidget;
                        }
                    }
                }
            }
        } else {
            AbstractWidget.logChannel.log(10000, "MixedListScrollWidget#assignCells currentLineDescriptions are null");
        }
    }

    private void initializeCell(AbstractCellWidget abstractCellWidget, int n, int[] nArray, int n2) {
        abstractCellWidget.screenFactory = this.screenFactory;
        abstractCellWidget.terminal = this.terminal;
        abstractCellWidget.setEnabled((boolean)this.isEnabled());
        abstractCellWidget.setHighlighted((boolean)false);
        abstractCellWidget.setOnScreen((boolean)true);
        abstractCellWidget.setStandardComposite(this.composites, this.compositeDirty, (int)0);
        abstractCellWidget.setAlignment((int)nArray[0], (int)nArray[1], (int)nArray[2], (int)nArray[3]);
        abstractCellWidget.setCellEvaluationDirection((int)n2);
        abstractCellWidget.setHighlighted((boolean)true);
    }

    private void doVerticalPositioning(final AbstractCellWidget abstractCellWidget, final int n, final boolean b) {
        int y;
        int height;
        if (n == 0) {
            height = 34;
        }
        else if (b) {
            height = 33;
        }
        else {
            height = 31;
        }
        if (n == 0) {
            abstractCellWidget.setY(2);
        }
        else {
            abstractCellWidget.setY(36 + (n - 1) * 31);
        }
        abstractCellWidget.setHeight(height);
        if (this.format == 0 && abstractCellWidget.cellType == 4) {
            abstractCellWidget.setY(36 + (n - 1) * 31 + 7);
        }
    }

    private boolean checkModelParameters() {
        if (super.model == null) {
            AbstractWidget.logChannel.log(10000000, "AbstractMixedListItemWidget#readModelData model is null");
            return false;
        }
        if (this.modelRow == -1) {
            AbstractWidget.logChannel.log(10000000, "AbstractMixedListItemWidget#readModelData modelRow is -1");
            return false;
        }
        if (super.model.getModelType() != 4) {
            AbstractWidget.logChannel.log(10000000, "AbstractMixedListItemWidget#readModelData model %1 is not ListModel", super.model);
            return false;
        }
        if (this.modelRow >= ((ListModelGUI)super.model).getLength()) {
            AbstractWidget.logChannel.log(10000000, "AbstractMixedListItemWidget#readModelData modelRow: %1 is greater than length of model: %2", this.modelRow, ((ListModelGUI)super.model).getLength());
            return false;
        }
        return true;
    }

    public void setLabelData(int[] nArray) {
        this.labelData = nArray;
    }

    public void setLineDescriptions(ListLineDescription[] listLineDescriptionArray, int n) {
        if (listLineDescriptionArray != null && n >= 0) {
            this.availableLineDescriptions.put((Object)new Integer((int)n), (Object)listLineDescriptionArray);
        }
        else {
            AbstractWidget.logChannel.log((int)10000, (String)"MixedListScrollWidget#setLineDescriptions invalid parameters set");
        }
    }

    public int getFormat() {
        return this.format;
    }

    public int getModelRow() {
        return this.modelRow;
    }

}

