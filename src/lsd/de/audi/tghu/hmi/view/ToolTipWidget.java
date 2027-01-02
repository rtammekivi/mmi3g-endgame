/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.atip.hmi.event.ModelUpdateEvent;
import de.audi.atip.hmi.model.HMIModel;
import de.audi.atip.hmi.model.IconCell;
import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.atip.hmi.modelaccess.HMIModelGUI;
import de.audi.atip.hmi.modelaccess.ListModelGUI;
import de.audi.atip.hmi.modelaccess.TextfieldModelGUI;
import de.audi.atip.hmi.modelaccess.TooltipModelGUI;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.tghu.hmi.view.AbstractCellFactory;
import de.audi.tghu.hmi.view.AbstractCellWidget;
import de.audi.tghu.hmi.view.AbstractCheckBoxCellWidget;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.ChoiceImageCellWidget;
import de.audi.tghu.hmi.view.ChoiceLabelCellWidget;
import de.audi.tghu.hmi.view.DropShadowRenderer;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.HWGManager;
import de.audi.tghu.hmi.view.ImageCellWidget;
import de.audi.tghu.hmi.view.ImageLabelCellWidget;
import de.audi.tghu.hmi.view.LabelCellWidget;
import de.audi.tghu.hmi.view.LineDescription;
import de.audi.tghu.hmi.view.LineEngine;
import de.audi.tghu.hmi.view.ListLineDescription;
import de.audi.tghu.hmi.view.RedrawContext;
import de.audi.tghu.hmi.view.StringUtility;
import fi.hybrid.a2dg.Graphics2D;
import fi.hybrid.a2dg.Path;
import fi.hybrid.a2dg.SolidPaint;
import fi.hybrid.hwg.Bitmap;
import fi.hybrid.hwg.Composite;
import fi.hybrid.a2dg.Paint;
import fi.hybrid.hwg.Drawable;

public class ToolTipWidget
extends AbstractWidget {
    public static final int SHOW_ONLY_ON_TEXT_ABBREVIATION = 0;
    public static final int SHOW_ALWAYS = 1;
    public static final int SHOW_ON_APPLICATION_DECISION = 2;
    private static final int STANDARD_LINEDESCRIPTION_INDEX = 0;
    private static final int WRAPPED_CELL_SPACING = 5;
    protected int distanceToBorderH = 10;
    protected int distanceToBorderV = 10;
    protected static final int COMPOSITE_BACKGROUND = 0;
    private static byte[] roundRectCmds;
    private static float[] roundRectPoly;
    private static Path roundRectPath;
    private static SolidPaint backgroundColor;
    protected Bitmap backgroundTexture;
    protected AbstractCellWidget[][] cellWidgetTable = null;
    protected int[] labelData = null;
    protected int[] lineDescriptionIndex = null;
    protected LineDescription[] lineDescriptions = null;
    protected ListCell[] listCells = null;
    protected int[] noOfCells = null;
    protected int maxColumns = 0;
    protected int maxColumnsListModel = 0;
    protected int recordSetColumn = -1;
    private DropShadowRenderer dropShadow;
    private boolean doLineWrap = false;
    private int maxRowsToolTip;
    private int modelRowsToolTip;
    private int rowsToolTip;
    private boolean isShown = false;
    private boolean isRequested = false;
    private AbstractCellWidget[] originalRow;
    private HMIModelGUI originalListModel;
    private int modelRow;
    private int pageLine;
    private int visibleRowsPerPage;
    private int pageLineY;
    private int showCondition = 0;
    private int widthForContent;

    public void setLabelData(int[] nArray) {
        this.labelData = nArray;
    }

    public void setLineDescriptions(ListLineDescription[] listLineDescriptionArray) {
        this.lineDescriptions = listLineDescriptionArray;
    }

    public void setLineWrap(boolean bl) {
        this.doLineWrap = bl;
    }

    public void setMaxRowsToolTip(int n) {
        this.releaseAllCells();
        this.cellWidgetTable = null;
        this.maxRowsToolTip = n;
    }

    public void setModelRowsToolTip(int n) {
        this.modelRowsToolTip = n;
    }

    public void setRecordSetColumn(int n) {
        this.recordSetColumn = n;
    }

    public void setRowsConfig(final int modelRowsToolTip, final int maxRowsToolTip) {
        this.maxRowsToolTip = maxRowsToolTip;
        this.modelRowsToolTip = modelRowsToolTip;
        if (maxRowsToolTip == modelRowsToolTip) {
            this.doLineWrap = false;
        }
        else {
            this.doLineWrap = true;
        }
    }

    public void connected(HMITerminalImpl hMITerminalImpl, AbstractScreenFactory abstractScreenFactory, boolean bl) {
        super.connected(hMITerminalImpl, abstractScreenFactory, bl);
        this.distanceToBorderH = hMITerminalImpl.getLayout().getDistance(18);
        this.distanceToBorderV = hMITerminalImpl.getLayout().getDistance(19);
        this.isShown = false;
        this.isRequested = false;
        if (this.model != null) {
            this.initializeCellWidgetTable();
            this.checkForMultiColour();
            this.setEnabled(true);
            this.setHighlighted(true);
        } else {
            AbstractWidget.logChannel.log(10000, "ToolTipWidget#connected, no model present.");
        }
    }

    private void checkForMultiColour() {
        if (super.multicolorBitmaps != null) {
            final int colorScheme = super.terminal.getRedrawContext().getColorScheme();
            if (super.multicolorBitmaps.length > colorScheme) {
                super.bitmapIndices = super.multicolorBitmaps[colorScheme];
            }
        }
    }

    private void initializeCellWidgetTable() {
        this.defineMaxColumns();
        if (this.cellWidgetTable == null || this.cellWidgetTable[0] == null || this.cellWidgetTable[0].length != this.maxColumns) {
            this.listCells = new ListCell[this.maxColumnsListModel];
            this.cellWidgetTable = new AbstractCellWidget[this.maxRowsToolTip][this.maxColumns];
            this.noOfCells = new int[this.maxRowsToolTip];
            this.lineDescriptionIndex = new int[this.maxRowsToolTip];
        }
    }

    private void defineMaxColumns() {
        if (this.model.getModelType() == 4 || this.model.getModelType() == 13 || this.model.getModelType() == 10) {
            this.maxColumns = 0;
            this.maxColumnsListModel = ((ListModelGUI)((Object)this.model)).getMaxColumns();
            if (this.lineDescriptions != null) {
                for (int i = 0; i < this.lineDescriptions.length; ++i) {
                    if (!(this.maxColumns >= this.lineDescriptions[i].cellTypes.length)) {
                        this.maxColumns = this.lineDescriptions[i].cellTypes.length;
                    }
                }
            } else {
                AbstractWidget.logChannel.log(10000, "ToolTipWidget#connected, no LineDescription present. lineDescriptions: %1", (Object)this.lineDescriptions);
            }
        }
        if (this.model.getModelType() == 8) {
            this.maxColumns = 2;
            this.maxColumnsListModel = 0;
        }
    }

    public void disconnecting() {
        if (this.dropShadow != null) {
            DropShadowRenderer.releaseDropShadow(this.dropShadow);
            this.dropShadow = null;
        }
        this.destroyHWGElements();
        if (this.cellWidgetTable != null) {
            this.releaseAllCells();
        } else {
            AbstractWidget.logChannel.log(10000, "ToolTipWidget#disconnecting, Try to release cells but cellWidgetTable is: %1", (Object)this.cellWidgetTable);
        }
        this.originalListModel = null;
        super.disconnecting();
    }

    public void hide(HMIModelGUI hMIModelGUI) {
        AbstractWidget.logChannel.log(10000000, "TooltipWidget#hide is called is shown: %1 , is requested: %2 ", this.isShown, this.isRequested);
        if (hMIModelGUI == null) {
            AbstractWidget.logChannel.log(10000, "TooltipWidget#hide originalModel for tooltip is null, model-id for tooltip: %1", (long)this.modelID);
        } else if (this.isShown) {
            if (this.composites[0] != null) {
                HWGManager hWGManager = this.terminal.getHWGManager();
                this.composites[0].clearDrawables();
                hWGManager.releaseDrawable(this.composites[0]);
            }
            if (this.dropShadow != null) {
                this.dropShadow.hide();
            }
            if (this.model != null && this.model.getModelType() == 13) {
                ((TooltipModelGUI)((Object)this.model)).tooltipHidden(hMIModelGUI);
            }
        }
        this.modelRow = -1;
        this.pageLine = -1;
        this.visibleRowsPerPage = -1;
        this.pageLineY = -1;
        this.isShown = false;
        this.isRequested = false;
        this.originalListModel = null;
    }

    public void processModelUpdateEvent(ModelUpdateEvent modelUpdateEvent) {
        AbstractWidget.logChannel.log(10000000, "TooltipWidget#processModelUpdateEvent tooltip shall be shown: %1, was requested: %2", this.isShown, this.isRequested);
        if ((this.isShown || this.isRequested) && this.model != null && (modelUpdateEvent.getModelType() == 4 || this.model.getModelType() == 13) && this.showToolTipForList()) {
            this.prepareListTooltip();
            if (this.isRequested && this.model.getModelType() == 13) {
                ((TooltipModelGUI)((Object)this.model)).tooltipVisible(this.originalListModel);
                this.isShown = true;
                this.isRequested = false;
            }
        }
    }

    public void render(RedrawContext redrawContext) {
        if (this.composites != null && this.compositeDirty != null && this.compositeDirty[0]) {
            if (!this.isShown) {
                AbstractWidget.logChannel.log(10000, "ToolTipWidget#render tooltip is rendered although state is hidden, set state to shown");
                this.isShown = true;
            }
            this.prepareBackground(redrawContext);
            this.renderDropShadow(redrawContext);
        }
    }

    public void showListToolTip(HMIModelGUI hMIModelGUI, AbstractCellWidget[] abstractCellWidgetArray, int n, int n2, int n3, int n4) {
        AbstractWidget.logChannel.log(10000000, "TooltipWidget#showListToolTip called pageLine: %1, pageLineY: %2, visibleRowsPerPage: %3", (long)n2, (long)n4, (long)n3);
        this.originalListModel = hMIModelGUI;
        if (hMIModelGUI == null) {
            AbstractWidget.logChannel.log(10000, "TooltipWidget#showListToolTip originalListModel for tooltip is null, model-id for tooltip: %1", (long)this.modelID);
            return;
        }
        this.initializeListTooltip(abstractCellWidgetArray, n, n2, n3, n4);
        if (this.showToolTipForList()) {
            AbstractWidget.logChannel.log(10000000, "TooltipWidget#showListToolTip tooltip will be shown for pageLine: %1, pageLineY: %2, visibleRowsPerPage: %3", (long)n2, (long)n4, (long)n3);
            if (this.isShown && this.model.getModelType() == 13) {
                ((TooltipModelGUI)((Object)this.model)).requestTooltipData(hMIModelGUI, n, this.wasTextAbbreviated());
            }
            this.prepareListTooltip();
            this.isShown = true;
            if (this.model.getModelType() == 13) {
                ((TooltipModelGUI)((Object)this.model)).tooltipVisible(hMIModelGUI);
            }
        } else if (this.model != null) {
            if (this.model.getModelType() == 13) {
                AbstractWidget.logChannel.log(10000000, "TooltipWidget#showListToolTip status of tooltipmodel: %1", (long)this.model.getStatus());
                if (this.model.getStatus() != 0) {
                    if (this.showCondition == 0) {
                        if (this.wasTextAbbreviated()) {
                            AbstractWidget.logChannel.log(10000000, "TooltipWidget#showListToolTip request tooltipdata status of model: %1", (long)this.model.getStatus());
                            AbstractWidget.logChannel.log(10000000, "TooltipWidget#showListToolTip request tooltipdata model is empty: %1", ((HMIModel)this.model).isEmpty());
                            ((TooltipModelGUI)((Object)this.model)).requestTooltipData(hMIModelGUI, n, true);
                            this.isRequested = true;
                        }
                    } else {
                        AbstractWidget.logChannel.log(10000000, "TooltipWidget#showListToolTip request tooltipdata status of model: %1", (long)this.model.getStatus());
                        AbstractWidget.logChannel.log(10000000, "TooltipWidget#showListToolTip request tooltipdata model is empty: %1", ((HMIModel)this.model).isEmpty());
                        ((TooltipModelGUI)((Object)this.model)).requestTooltipData(hMIModelGUI, n, this.wasTextAbbreviated());
                        this.isRequested = true;
                    }
                }
            } else if (this.isShown) {
                this.hide(hMIModelGUI);
            }
        }
    }

    private void initializeListTooltip(AbstractCellWidget[] abstractCellWidgetArray, int n, int n2, int n3, int n4) {
        if (this.model != null && this.model.getModelType() == 13) {
            n = 0;
        }
        this.originalRow = abstractCellWidgetArray;
        this.modelRow = n;
        this.pageLine = n2;
        this.visibleRowsPerPage = n3;
        this.pageLineY = n4;
        this.x = this.parent.x - this.terminal.getLayout().getDistance(18);
        this.width = this.parent.width + 2 * this.distanceToBorderH;
        this.widthForContent = this.parent.width;
    }

    private void initializeTextFieldTooltip(int n, int n2, int n3) {
        this.pageLine = n;
        this.visibleRowsPerPage = n2;
        this.pageLineY = n3;
        this.x = this.parent.x - this.terminal.getLayout().getDistance(18);
        this.width = this.parent.width + 2 * this.distanceToBorderH;
        this.widthForContent = this.parent.width;
    }

    private void prepareListTooltip() {
        this.releaseAllCells();
        this.readDataFromListModel();
        if (this.rowsToolTip > 0) {
            this.prepareRendering();
        }
    }

    private boolean showToolTipForList() {
        if (this.model != null) {
            if (this.model.getModelType() == 13) {
                return this.showTooltipForTooltipModel();
            }
            return this.showTooltipForListModel();
        }
        AbstractWidget.logChannel.log(10000, "TooltipWidget#showTooltipForList no model present for tooltip");
        return false;
    }

    private boolean showTooltipForListModel() {
        if (this.showCondition == 1) {
            return true;
        }
        if (this.showCondition == 0) {
            return this.wasTextAbbreviated();
        }
        return false;
    }

    private boolean showTooltipForTooltipModel() {
        if (this.model.getStatus() != 0 && !((HMIModel)this.model).isEmpty()) {
            if (this.isShown) {
                return true;
            }
            if (this.showCondition == 0) {
                return this.wasTextAbbreviated();
            }
            return true;
        }
        return false;
    }

    private boolean wasTextAbbreviated() {
        AbstractCellWidget abstractCellWidget;
        for (int i = 0; i < this.originalRow.length; ++i) {
            abstractCellWidget = this.originalRow[i];
            if (!(abstractCellWidget == null || abstractCellWidget.cellType != 1 && abstractCellWidget.cellType != 2 || !((LabelCellWidget)abstractCellWidget).isTextAbbreviated())) {
                return true;
            }
        }
        return false;
    }

    private void prepareRendering() {
        this.height = this.rowsToolTip * this.terminal.getLayout().getRowOverallToolTip() + 2 * this.distanceToBorderV;
        this.y = this.calculateYPosition(this.pageLine, this.visibleRowsPerPage, this.pageLineY);
        this.checkSizeChange();
        this.setCompositeDirty(0);
    }

    private void checkSizeChange() {
        Composite composite = this.composites[0];
        if (composite != null && (composite.getWidth() != this.width + 1 || composite.getHeight() != this.height + 1)) {
            this.destroyHWGElements();
        }
    }

    public void showTextFieldToolTip(LabelCellWidget labelCellWidget, LabelCellWidget labelCellWidget2, int n, int n2, int n3) {
        this.initializeTextFieldTooltip(n, n2, n3);
        if (this.isToolTipNeededTextField(labelCellWidget, labelCellWidget2)) {
            this.releaseAllCells();
            this.readDataFromTextFieldModel();
            if (this.rowsToolTip > 0) {
                this.prepareRendering();
                this.isShown = true;
            }
        }
    }

    protected void setCellsInvalid(int n, boolean bl) {
        if (this.noOfCells != null && this.noOfCells.length > n) {
            for (int i = 0; i < this.noOfCells[n]; ++i) {
                AbstractCellWidget abstractCellWidget = this.cellWidgetTable[n][i];
                if (abstractCellWidget != null) {
                    abstractCellWidget.setInvalid(bl);
                }
            }
        } else {
            AbstractWidget.logChannel.log(10000, "ToolTipWidget#setCellsInvalid noOfCells[] is null or too small. noOfCells: %1", (Object)this.noOfCells);
        }
    }

    protected int getCompositeCount() {
        return 1;
    }

    protected void assignCells(int n) {
        AbstractCellFactory abstractCellFactory = this.terminal.getCellFactory();
        AbstractCellWidget abstractCellWidget;
        LineDescription lineDescription = this.lineDescriptions[this.lineDescriptionIndex[n]];
        int n2 = lineDescription.cellTypes.length;
        this.noOfCells[n] = n2;
        AbstractWidget.logChannel.log(100000000, "ToolTipWidget#assignCells: row: %1 currentNoOfCells: %2", (long)n, (long)n2);
        for (int i = 0; i < n2; ++i) {
            switch (lineDescription.cellTypes[i]) {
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
                case 4: {
                    abstractCellWidget = abstractCellFactory.getChoiceImageCell();
                    break;
                }
                case 5: {
                    abstractCellWidget = abstractCellFactory.getCheckBoxCell();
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
                case 10: {
                    abstractCellWidget = abstractCellFactory.getImageLabelCell();
                    break;
                }
                default: {
                    AbstractWidget.logChannel.log(10000, "ToolTipWidget#assignCell: unsupported cell type: %1", (long)lineDescription.cellTypes[i]);
                    abstractCellWidget = null;
                }
            }
            if (abstractCellWidget != null) {
                this.add(abstractCellWidget);
                this.initializeCell(abstractCellWidget);
                abstractCellWidget.setCellEvaluationDirection(lineDescription.cellAttributes[i][6]);
                this.cellWidgetTable[n][i] = abstractCellWidget;
            }
        }
    }

    protected void readListData(int n, ListCell[] listCellArray, int n2) {
        if (listCellArray != null) {
            AbstractCellWidget abstractCellWidget = null;
            ListLineDescription listLineDescription = (ListLineDescription)this.lineDescriptions[this.lineDescriptionIndex[n]];
            int[] nArray = null;
            int n3 = -1;
            int n4 = 0;
            int n5 = 0;
            int n6 = 0;
            int n7 = 0;
            for (int i = 0; i < this.noOfCells[n]; ++i) {
                abstractCellWidget = this.cellWidgetTable[n][i];
                abstractCellWidget.setY(n2);
                n3 = listLineDescription.columnMapping[i];
                switch (listLineDescription.cellTypes[i]) {
                    case 1:
                        if (n3 != -1) {
                            if (((ListModelGUI)((Object)this.model)).getColumnType(n3).equals(de.audi.atip.hmi.model.TextListCell.class)) {
                                ((LabelCellWidget)abstractCellWidget).setText(((TextListCell)listCellArray[n3]).getText());
                                break;
                            }
                            ((LabelCellWidget)abstractCellWidget).setText(Integer.toString(((IntegerListCell)listCellArray[n3]).getValue()));
                            break;
                        }
                        if (n4 < listLineDescription.labelIndices.length) {
                            n6 = listLineDescription.labelIndices[n4];
                            if (this.labelData != null && n6 < this.labelData.length) {
                                ((LabelCellWidget)abstractCellWidget).setTextId(this.labelData[n6]);
                                ++n4;
                                break;
                            }
                            AbstractWidget.logChannel.log(10000, "ToolTipWidget#readDataRow index out of bounds, currentIndex: %1  labelData.length: %2 ", (long)n6, (long)this.labelData.length);
                            break;
                        }
                        AbstractWidget.logChannel.log(10000, "ToolTipWidget#readDataRow index out of bounds, labelCellCounter: %1  currentLineDescription.labelIndices.length: %2 ", (long)n4, (long)listLineDescription.labelIndices.length);
                        break;
                    case 2:
                        ChoiceLabelCellWidget choiceLabelCellWidget = (ChoiceLabelCellWidget)abstractCellWidget;
                        choiceLabelCellWidget.setContent(this.labelData);
                        choiceLabelCellWidget.setWidthBehaviour(true);
                        if (!(n3 == -1)) {
                            n7 = listLineDescription.labelIndices[n4];
                            choiceLabelCellWidget.setRange(n7, listLineDescription.bitmapIndicesLLD[n5]);
                            choiceLabelCellWidget.setValue(((IntegerListCell)listCellArray[n3]).getValue() + n7);
                            ++n4;
                            ++n5;
                        }
                        break;
                    case 9:
                        ((ImageCellWidget)abstractCellWidget).setProcessStateChange(true);
                    case 3:
                        if (n3 != -1) {
                            ((ImageCellWidget)abstractCellWidget).setBitmapPath(((TextListCell)listCellArray[n3]).getText());
                            break;
                        }
                        if (n5 < listLineDescription.bitmapIndicesLLD.length) {
                            n6 = listLineDescription.bitmapIndicesLLD[n5];
                            if (this.bitmapIndices != null && n6 < this.bitmapIndices.length) {
                                ImageCellWidget imageCellWidget = (ImageCellWidget)abstractCellWidget;
                                imageCellWidget.setBitmaps(this.bitmapIndices);
                                imageCellWidget.setValue(n6);
                                ++n5;
                                break;
                            }
                            AbstractWidget.logChannel.log(10000, "ListWidget#readDataRow index out of bounds, currentIndex: %1 ", (long)n6);
                            break;
                        }
                        AbstractWidget.logChannel.log(10000, "ListWidget#readDataRow index out of bounds, bitmapCellCounter: %1 currentLineDescription.bitmapIndices.length: %2 ", (long)n5, (long)listLineDescription.bitmapIndicesLLD.length);
                        break;
                    case 4:
                        ChoiceImageCellWidget choiceImageCellWidget4 = (ChoiceImageCellWidget)abstractCellWidget;
                        choiceImageCellWidget4.setBitmaps(this.bitmapIndices);
                        choiceImageCellWidget4.setWidthBehaviour(true);
                        if (!(n3 == -1)) {
                            n7 = listLineDescription.bitmapIndicesLLD[n5];
                            choiceImageCellWidget4.setRange(n7, listLineDescription.labelIndices[n4]);
                            choiceImageCellWidget4.setValue(((IntegerListCell)listCellArray[n3]).getValue() + n7);
                            ++n5;
                            ++n4;
                        }
                        break;
                    case 12:
                        ChoiceImageCellWidget choiceImageCellWidget = (ChoiceImageCellWidget)abstractCellWidget;
                        choiceImageCellWidget.setProcessStateChange(true);
                        choiceImageCellWidget.setBitmaps(this.bitmapIndices);
                        choiceImageCellWidget.setWidthBehaviour(true);
                        if (!(n3 == -1)) {
                            n7 = listLineDescription.bitmapIndicesLLD[n5];
                            choiceImageCellWidget.setRange(n7, listLineDescription.labelIndices[n4] << 2);
                            choiceImageCellWidget.setValue((((IntegerListCell)listCellArray[n3]).getValue() << 2) + n7);
                            ++n5;
                            ++n4;
                        }
                        break;
                    case 10:
                        if (n3 != -1) {
                            IconCell iconCell;
                            if ((iconCell = (IconCell)listCellArray[n3]) != null) {
                                ((ImageLabelCellWidget)abstractCellWidget).initializeFromIconCell(iconCell);
                            }
                        }
                        break;
                    case 5:
                        if (!(n3 == -1)) {
                            ((AbstractCheckBoxCellWidget)abstractCellWidget).setValue(((IntegerListCell)listCellArray[n3]).getValue());
                        }
                        break;
                    default:
                        AbstractWidget.logChannel.log(10000, "ListWidget#readDataRow cell type not supported by ListWidget, type: %1 ", (long)n5);
                }
                nArray = listLineDescription.alignment[i];
                abstractCellWidget.setAlignment(nArray[0], nArray[1], nArray[2], nArray[3]);
                this.setCellsInvalid(n, true);
            }
        }
    }

    protected void releaseCells(int n) {
        if (this.cellWidgetTable != null && this.cellWidgetTable.length > n) {
            AbstractCellFactory abstractCellFactory = this.terminal.getCellFactory();
            AbstractCellWidget[] abstractCellWidgetArray = this.cellWidgetTable[n];
            AbstractCellWidget abstractCellWidget;
            for (int i = 0; i < abstractCellWidgetArray.length; ++i) {
                abstractCellWidget = abstractCellWidgetArray[i];
                if (abstractCellWidget != null) {
                    this.remove(abstractCellWidget);
                    abstractCellFactory.releaseCell(abstractCellWidget);
                    abstractCellWidgetArray[i] = null;
                }
            }
            this.noOfCells[n] = 0;
        } else {
            AbstractWidget.logChannel.log(10000, "ToolTipWidget#releaseCells. Try to release row %2 but cellWidgetTable is: %1", (Object)this.cellWidgetTable, (long)n);
            if (this.cellWidgetTable != null) {
                AbstractWidget.logChannel.log(10000, "and cellWidgetTable.length is: %1", (long)this.cellWidgetTable.length);
            }
        }
    }

    private void setCurrentLineDescription(int n, int n2) {
        AbstractWidget.logChannel.log(10000000, "TooltipWidget#setCurrentLineDescription called: row %1 index: %2 ", (long)n, (long)n2);
        if (this.lineDescriptions != null && n2 < this.lineDescriptions.length) {
            if (this.lineDescriptionIndex[n] != n2) {
                this.lineDescriptionIndex[n] = n2;
                if (this.noOfCells[n] > 0) {
                    this.releaseCells(n);
                }
                this.assignCells(n);
            } else {
                if (this.doLineWrap && this.noOfCells[n] > 0) {
                    this.releaseCells(n);
                }
                if (this.noOfCells[n] == 0) {
                    this.assignCells(n);
                }
            }
        } else {
            AbstractWidget.logChannel.log(10000, "ToolTipWidget#setCurrentLineDescription index out of range %1", (long)n2);
        }
    }

    private void addRowWithLabelCell(int n, int n2, String string) {
        LabelCellWidget labelCellWidget = this.terminal.getCellFactory().getLabelCell();
        this.add(labelCellWidget);
        this.cellWidgetTable[n][0] = labelCellWidget;
        this.noOfCells[n] = 1;
        this.initializeCell(labelCellWidget);
        labelCellWidget.setText(string);
        labelCellWidget.setBounds(this.distanceToBorderH, n2, labelCellWidget.getContentWidth(), this.terminal.getLayout().getRowHeightToolTip());
    }

    private void assignLineDescription(int n, int n2) {
        if (this.recordSetColumn != -1) {
            ListCell listCell = ((ListModelGUI)((Object)this.model)).getCell(this.modelRow + n2, this.recordSetColumn);
            if (listCell != null) {
                int n3 = ((IntegerListCell)listCell).getValue();
                this.setCurrentLineDescription(n, n3);
            } else {
                AbstractWidget.logChannel.log(1000000, "ToolTipWidget#readModelData recordSetColumn cell in line %2 is %1. Wrong line layout possible in line: %3", (Object)listCell, (long)(this.modelRow + n2), (long)n2);
            }
        } else {
            this.setCurrentLineDescription(n, 0);
        }
    }

    private void calculateRoundRectPoly() {
        ToolTipWidget.roundRectPoly[0] = 5.0f;
        ToolTipWidget.roundRectPoly[1] = 0.0f;
        ToolTipWidget.roundRectPoly[2] = (float)this.width - 5.0f;
        ToolTipWidget.roundRectPoly[3] = 0.0f;
        ToolTipWidget.roundRectPoly[4] = 5.0f;
        ToolTipWidget.roundRectPoly[5] = 5.0f;
        ToolTipWidget.roundRectPoly[6] = 0.0f;
        ToolTipWidget.roundRectPoly[7] = this.width;
        ToolTipWidget.roundRectPoly[8] = 5.0f;
        ToolTipWidget.roundRectPoly[9] = this.width;
        ToolTipWidget.roundRectPoly[10] = (float)this.height - 5.0f;
        ToolTipWidget.roundRectPoly[11] = 5.0f;
        ToolTipWidget.roundRectPoly[12] = 5.0f;
        ToolTipWidget.roundRectPoly[13] = 0.0f;
        ToolTipWidget.roundRectPoly[14] = (float)this.width - 5.0f;
        ToolTipWidget.roundRectPoly[15] = this.height;
        ToolTipWidget.roundRectPoly[16] = 5.0f;
        ToolTipWidget.roundRectPoly[17] = this.height;
        ToolTipWidget.roundRectPoly[18] = 5.0f;
        ToolTipWidget.roundRectPoly[19] = 5.0f;
        ToolTipWidget.roundRectPoly[20] = 0.0f;
        ToolTipWidget.roundRectPoly[21] = 0.0f;
        ToolTipWidget.roundRectPoly[22] = (float)this.height - 5.0f;
        ToolTipWidget.roundRectPoly[23] = 0.0f;
        ToolTipWidget.roundRectPoly[24] = 5.0f;
        ToolTipWidget.roundRectPoly[25] = 5.0f;
        ToolTipWidget.roundRectPoly[26] = 5.0f;
        ToolTipWidget.roundRectPoly[27] = 0.0f;
        ToolTipWidget.roundRectPoly[28] = 5.0f;
        ToolTipWidget.roundRectPoly[29] = 0.0f;
    }

    protected int calculateYPosition(int n, int n2, int n3) {
        int n4 = this.terminal.getLayout().getRowHeightToolTip();
        int n5 = this.terminal.getLayout().getRowOverallToolTip();
        int n6 = this.terminal.getLayout().getDistance(21);
        int n7 = n3 - n * this.terminal.getLayout().getRowOverall() - this.terminal.getLayout().getDistance(24);
        int n8 = (n5 - n4) / 2;
        int n9 = this.height / 2;
        int n10 = n3 - n9 + this.terminal.getLayout().getRowOverall() / 2 - n8;
        if (n10 + this.height > n6) {
            n10 = n6 - this.height;
        }
        if (n10 < n7) {
            n10 = n7;
        }
        return n10;
    }

    private void destroyHWGElements() {
        if (this.composites != null && this.composites.length > 0 && this.composites[0] != null) {
            HWGManager hWGManager = this.terminal.getHWGManager();
            this.composites[0].clearDrawables();
            hWGManager.releaseDrawable(this.composites[0]);
            hWGManager.destroyDrawable(this.composites[0]);
            this.composites[0] = null;
        }
        if (this.backgroundTexture != null) {
            this.terminal.getHWGManager().destroyDrawable(this.backgroundTexture);
            this.backgroundTexture = null;
        }
    }

    private int wrapLine(int n, int n2) {
        int n3 = this.terminal.getLayout().getRowOverallToolTip();
        StringUtility stringUtility = this.terminal.getStringUtility();
        AbstractCellWidget abstractCellWidget;
        int n4 = 0;
        for (int i = 0; i < this.maxColumns; ++i) {
            abstractCellWidget = this.cellWidgetTable[n][i];
            if (abstractCellWidget != null && (abstractCellWidget.getContentWidth() > abstractCellWidget.getWidth() || this.containsLineBreak(abstractCellWidget))) {
                if (abstractCellWidget.cellType == 1 || abstractCellWidget.cellType == 2) {
                    String string = ((LabelCellWidget)abstractCellWidget).getLabelText();
                    String[] stringArray = stringUtility.wrapText(string, this.getFont(0), this.width - abstractCellWidget.getX() - this.distanceToBorderH, this.widthForContent);
                    ((LabelCellWidget)abstractCellWidget).setText(stringArray[0]);
                    abstractCellWidget.setWidth(abstractCellWidget.getContentWidth());
                    if (stringArray.length == 1) {
                        this.transferCellsToNextRow(n, n, i + 1, i + 1, this.cellWidgetTable[n][i].getX() + this.cellWidgetTable[n][i].getContentWidth() + 5, n2);
                    }
                    else {
                        for (int j = 1; j < stringArray.length; ++j) {
                            if (n + n4 + 1 >= this.maxRowsToolTip) {
                                this.removeCellsFromRow(n, i + 1);
                                LabelCellWidget labelCellWidget;
                                if (n4 > 0) {
                                    labelCellWidget = (LabelCellWidget)this.cellWidgetTable[n + n4][0];
                                }
                                else {
                                    labelCellWidget = (LabelCellWidget)this.cellWidgetTable[n + n4][i];
                                }
                                this.abbreviateTextOfLastCell(stringArray, j, labelCellWidget);
                                return n4;
                            }
                            n2 += n3;
                            this.addRowWithLabelCell(n + j, n2, stringArray[j]);
                            ++n4;
                            if (j == stringArray.length - 1) {
                                this.transferCellsToNextRow(n, n + n4, i + 1, 1, this.cellWidgetTable[n + n4][0].getX() + this.cellWidgetTable[n + n4][0].getContentWidth() + 5, n2);
                            }
                        }
                    }
                }
                else {
                    if (n + n4 + 1 >= this.maxRowsToolTip) {
                        return n4;
                    }
                    n2 += n3;
                    ++n4;
                    if (i == 0 && abstractCellWidget.getContentWidth() >= this.widthForContent) {
                        abstractCellWidget.setX(0);
                        abstractCellWidget.setWidth(this.widthForContent);
                        this.transferCellsToNextRow(n, n + n4, 1, 0, this.distanceToBorderH, n2);
                    }
                    else {
                        this.transferCellsToNextRow(n, n + n4, i, 0, this.distanceToBorderH, n2);
                    }
                }
            }
        }
        return n4;
    }

    private boolean containsLineBreak(AbstractCellWidget abstractCellWidget) {
        if (abstractCellWidget == null) {
            return false;
        }
        if (abstractCellWidget.cellType == 1 || abstractCellWidget.cellType == 2) {
            String string = ((LabelCellWidget)abstractCellWidget).getLabelText();
            if (string != null && string.indexOf(10) != -1) {
                return true;
            }
            return false;
        }
        return false;
    }

    private void abbreviateTextOfLastCell(String[] stringArray, int n, LabelCellWidget labelCellWidget) {
        StringBuffer stringBuffer = new StringBuffer(stringArray[n - 1]);
        stringBuffer.append(' ').append(stringArray[n]);
        labelCellWidget.setText(stringBuffer.toString());
        labelCellWidget.setWidth(this.width - labelCellWidget.getX() - this.distanceToBorderH);
    }

    private void removeCellsFromRow(int n, int n2) {
        AbstractCellFactory abstractCellFactory = this.terminal.getCellFactory();
        AbstractCellWidget abstractCellWidget;
        int n3 = this.noOfCells[n];
        for (int i = n2; i < n3; ++i) {
            abstractCellWidget = this.cellWidgetTable[n][i];
            if (abstractCellWidget != null) {
                this.cellWidgetTable[n][i] = null;
                --this.noOfCells[n];
                this.remove(abstractCellWidget);
                abstractCellFactory.releaseCell(abstractCellWidget);
            }
        }
    }

    private void transferCellsToNextRow(int n, int n2, int n3, int n4, int n5, int n6) {
        AbstractCellWidget abstractCellWidget;
        int n7 = this.width - n5 - this.distanceToBorderH;
        int n8 = this.noOfCells[n];
        for (int i = n3; i < n8; ++i) {
            abstractCellWidget = this.cellWidgetTable[n][i];
            this.cellWidgetTable[n][i] = null;
            --this.noOfCells[n];
            this.cellWidgetTable[n2][n4] = abstractCellWidget;
            ++this.noOfCells[n2];
            ++n4;
            if (n7 >= abstractCellWidget.getContentWidth()) {
                abstractCellWidget.setBounds(n5, n6, abstractCellWidget.getContentWidth(), this.terminal.getLayout().getRowHeightToolTip());
                if ((n7 -= abstractCellWidget.getContentWidth() - 5) < 0) {
                    n7 = 0;
                }
            } else {
                abstractCellWidget.setBounds(n5, n6, n7, this.terminal.getLayout().getRowHeightToolTip());
                n7 = 0;
            }
            n5 += abstractCellWidget.getContentWidth() + 5;
        }
    }

    private void evaluateCellPositionsList(int n) {
        LineEngine lineEngine = LineEngine.getInstance();
        int n2 = this.terminal.getLayout().getRowHeightToolTip();
        int n3 = this.terminal.getLayout().getRowOverallToolTip();
        int n4 = (n3 - n2) / 2 + this.distanceToBorderV;
        AbstractCellWidget[] abstractCellWidgetArray = this.cellWidgetTable[n];
        AbstractWidget.logChannel.log(100000000, "ListWidget#renderLine currentLineDescription: %1 numberOfCells: %2", (Object)this.lineDescriptions[this.lineDescriptionIndex[n]], (Object)this.noOfCells);
        if (this.lineDescriptions[this.lineDescriptionIndex[n]] != null && this.noOfCells[n] > 0) {
            lineEngine.initializeEngine(this.lineDescriptions[this.lineDescriptionIndex[n]], this.cellWidgetTable[n], this.noOfCells[n], this.widthForContent);
            lineEngine.evaluatePositions();
            AbstractCellWidget abstractCellWidget;
            for (int i = 0; i < this.noOfCells[n]; ++i) {
                abstractCellWidget = abstractCellWidgetArray[i];
                if (abstractCellWidget != null) {
                    abstractCellWidget.setBounds(abstractCellWidget.getLeftPosition() + this.distanceToBorderH, n * n3 + n4, abstractCellWidget.getRightPosition() - abstractCellWidget.getLeftPosition() + 1, n2);
                }
            }
        }
    }

    private void evaluateCellPositionsTextField(int n) {
        int n2 = this.terminal.getLayout().getRowHeightToolTip();
        int n3 = this.terminal.getLayout().getRowOverallToolTip();
        int n4 = (n3 - n2) / 2 + this.distanceToBorderV;
        AbstractCellWidget abstractCellWidget;
        int n5 = this.distanceToBorderH;
        int n6 = this.widthForContent;
        for (int i = 0; i < 2; ++i) {
            abstractCellWidget = this.cellWidgetTable[n][i];
            if (abstractCellWidget != null) {
                if (abstractCellWidget.getContentWidth() <= n6) {
                    abstractCellWidget.setBounds(n5, n * n3 + n4, abstractCellWidget.getContentWidth(), n2);
                    n6 -= abstractCellWidget.getWidth() + 5;
                } else {
                    abstractCellWidget.setBounds(n5, n * n3 + n4, n6, n2);
                    n6 = 0;
                }
                n5 += abstractCellWidget.getWidth() + 5;
            }
        }
    }

    private static void initializePaths() {
        if (roundRectPath == null || roundRectCmds == null || roundRectPoly == null) {
            roundRectPath = new Path(10, 30);
            roundRectCmds = new byte[]{2, 4, 20, 4, 20, 4, 20, 4, 20, 0};
            roundRectPoly = new float[30];
            roundRectPath.append(roundRectCmds, roundRectPoly);
        }
    }

    private void initializeCell(AbstractCellWidget abstractCellWidget) {
        abstractCellWidget.screenFactory = this.screenFactory;
        abstractCellWidget.terminal = this.terminal;
        abstractCellWidget.setEnabled(this.isEnabled());
        abstractCellWidget.setHighlighted(this.isHighlighted());
        abstractCellWidget.setOnScreen(true);
        abstractCellWidget.setStandardComposite(this.composites, this.compositeDirty, 0);
    }

    private void prepareBackground(RedrawContext redrawContext) {
        HWGManager hWGManager = this.terminal.getHWGManager();
        if (this.composites[0] == null) {
            this.composites[0] = hWGManager.getComposite(this.width + 1, this.height + 1);
        }
        this.composites[0].setPosition(this.x, this.y);
        this.composites[0].clearDrawables();
        hWGManager.addDrawable(this.composites[0], 7);
        if (this.backgroundTexture == null) {
            this.renderBackgroundTexture(redrawContext);
        }
        this.composites[0].addDrawable(this.backgroundTexture, 0);
    }

    private void readDataFromTextFieldModel() {
        if (this.model == null) {
            AbstractWidget.logChannel.log(10000, "ToolTipWidget#readDataFromTextFieldModel no model available");
            return;
        }
        int n = this.terminal.getLayout().getRowHeightToolTip();
        int n2 = this.terminal.getLayout().getRowOverallToolTip();
        int n3 = (n2 - n) / 2 + this.distanceToBorderV;
        int n4 = -1;
        int n5 = 0;
        int n6 = 0;
        this.rowsToolTip = 0;
        while (n6 < this.modelRowsToolTip && this.rowsToolTip < this.maxRowsToolTip) {
            n4 = -1;
            if (this.readTextFieldData(n6, this.rowsToolTip)) {
                ++n6;
                this.evaluateCellPositionsTextField(n5);
                if (this.doLineWrap) {
                    while (n4 != 0) {
                        n4 = this.wrapLine(n5, n3);
                        if (n5 + n4 >= this.maxRowsToolTip) {
                            this.rowsToolTip = this.maxRowsToolTip;
                            return;
                        }
                        n5 += n4;
                        n3 += n4 * n2;
                    }
                }
                n3 += n2;
                ++n5;
                this.rowsToolTip = n5;
                continue;
            }
            AbstractWidget.logChannel.log(10000000, "ToolTipWidget#readDataFromTextFieldModel no data for row %1 ", (long)n6);
            this.releaseCells(n6);
            return;
        }
    }

    private boolean isToolTipNeededTextField(LabelCellWidget labelCellWidget, LabelCellWidget labelCellWidget2) {
        if (labelCellWidget != null && labelCellWidget.isTextAbbreviated()) {
            return true;
        }
        if (labelCellWidget2 != null && labelCellWidget2.isTextAbbreviated()) {
            return true;
        }
        return false;
    }

    private boolean readTextFieldData(final int n, final int n2) {
        String text = null;
        int bitmapRessourceID = -1;
        if (n == 0) {
            text = ((TextfieldModelGUI)super.model).getText1();
            bitmapRessourceID = ((TextfieldModelGUI)super.model).getBitmapRessourceID();
        }
        if (n == 1) {
            text = ((TextfieldModelGUI)super.model).getText2();
        }
        if (bitmapRessourceID > -1) {
            if (this.cellWidgetTable[n2][0] == null) {
                this.assignImageLabelCell(n2, 0);
            }
            final ImageLabelCellWidget imageLabelCellWidget = (ImageLabelCellWidget)this.cellWidgetTable[n2][0];
            imageLabelCellWidget.setAlignment(1, 0, 0, -1);
            imageLabelCellWidget.setIconRessourceID(bitmapRessourceID);
        }
        if (text != null && text.length() > 0) {
            if (this.cellWidgetTable[n2][1] == null) {
                this.assignLabelCell(n2, 1);
            }
            LabelCellWidget labelCellWidget1;
            (labelCellWidget1 = (LabelCellWidget)this.cellWidgetTable[n2][1]).setText(text);
            this.setCellsInvalid(n2, true);
            return true;
        }
        return false;
    }

    private void assignLabelCell(final int n, final int n2) {
        final AbstractCellFactory cellFactory = super.terminal.getCellFactory();
        final LabelCellWidget labelCell = cellFactory.getLabelCell();
        this.cellWidgetTable[n][n2] = labelCell;
        ++this.noOfCells[n];
        labelCell.setInversePaint(false);
        this.add(labelCell);
        this.initializeCell(labelCell);
    }

    private void assignImageLabelCell(final int n, final int n2) {
        final AbstractCellFactory cellFactory = super.terminal.getCellFactory();
        final ImageLabelCellWidget imageLabelCell = cellFactory.getImageLabelCell();
        this.cellWidgetTable[n][n2] = imageLabelCell;
        ++this.noOfCells[n];
        this.add(imageLabelCell);
        this.initializeCell(imageLabelCell);
    }

    private void readDataFromListModel() {
        if (super.model == null) {
            AbstractWidget.logChannel.log(10000, "ToolTipWidget#readModelData no model available");
            return;
        }
        final int rowHeightToolTip = super.terminal.getLayout().getRowHeightToolTip();
        final int rowOverallToolTip = super.terminal.getLayout().getRowOverallToolTip();
        int n = (rowOverallToolTip - rowHeightToolTip) / 2 + this.distanceToBorderV;
        int i = -1;
        int rowsToolTip = 0;
        int n2 = 0;
        this.rowsToolTip = 0;
        final int length = ((ListModelGUI)super.model).getLength();
        while (n2 < this.modelRowsToolTip && n2 < length && rowsToolTip < this.maxRowsToolTip) {
            this.assignLineDescription(rowsToolTip, n2);
            if (((ListModelGUI)super.model).getRow(n2 + this.modelRow, this.listCells)) {
                this.readListData(rowsToolTip, this.listCells, n);
                ++n2;
                this.evaluateCellPositionsList(rowsToolTip);
                if (this.doLineWrap) {
                    while (i != 0) {
                        i = this.wrapLine(rowsToolTip, n);
                        if (rowsToolTip + i + 1 >= this.maxRowsToolTip) {
                            this.rowsToolTip = this.maxRowsToolTip;
                            return;
                        }
                        rowsToolTip += i;
                        n += i * rowOverallToolTip;
                    }
                }
                n += rowOverallToolTip;
                ++rowsToolTip;
                this.rowsToolTip = rowsToolTip;
            }
            else {
                AbstractWidget.logChannel.log(1000000, "ToolTipWidget#readData cannot read line number: %1 try to show nothing for this row", rowsToolTip);
                break;
            }
        }
    }

    private void releaseAllCells() {
        if (this.composites != null && this.composites[0] != null) {
            this.composites[0].clearDrawables();
        }
        for (int i = 0; i < this.maxRowsToolTip; ++i) {
            this.releaseCells(i);
        }
    }

    private void renderBackgroundTexture(RedrawContext redrawContext) {
        if (this.backgroundTexture == null) {
            this.backgroundTexture = this.terminal.getHWGManager().getBitmap(1, this.width + 1, this.height + 1);
        }
        this.calculateRoundRectPoly();
        roundRectPath.modify(0, 10, roundRectPoly, 0);
        Graphics2D graphics2D = Graphics2D.getInstance();
        graphics2D.getTransform().translate(0.5f, 0.5f);
        graphics2D.bindTarget(this.backgroundTexture);
        graphics2D.clear(0);
        graphics2D.setStroke(Theme.graphics(RedrawContext.whitePaint));
        graphics2D.setFill(Theme.isLight() ? new SolidPaint(0xFFF6F8FB) : backgroundColor);
        graphics2D.fillAndStrokePath(roundRectPath);
        graphics2D.releaseTarget();
        graphics2D.getTransform().setIdentity();
    }

    private void renderDropShadow(RedrawContext redrawContext) {
        if (this.dropShadow == null) {
            this.dropShadow = DropShadowRenderer.getDropShadow(2, this.terminal, this.x - 1, this.y, this.width + 2, this.height + 1, 12);
        } else {
            this.dropShadow.setParameters(2, this.terminal, this.x - 1, this.y, this.width + 2, this.height + 1, 12);
        }
        this.dropShadow.show(redrawContext.getCompositeID());
    }

    public void showAlways(boolean bl) {
        if (bl) {
            this.showCondition = 1;
        }
    }

    public void setShowCondition(int n) {
        this.showCondition = n;
    }

    static {
        backgroundColor = new SolidPaint(-369098752);
        ToolTipWidget.initializePaths();
    }
}

