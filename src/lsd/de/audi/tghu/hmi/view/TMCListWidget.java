/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.tghu.hmi.view.AbstractCellFactory;
import de.audi.tghu.hmi.view.AbstractCellWidget;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.ChoiceImageCellWidget;
import de.audi.tghu.hmi.view.HWGManager;
import de.audi.tghu.hmi.view.ImageCellWidget;
import de.audi.tghu.hmi.view.LabelCellWidget;
import de.audi.tghu.hmi.view.Layout;
import de.audi.tghu.hmi.view.LineDescription;
import de.audi.tghu.hmi.view.LineEngine;
import de.audi.tghu.hmi.view.ListWidget;
import de.audi.tghu.hmi.view.RedrawContext;
import fi.hybrid.a2dg.Graphics2D;
import fi.hybrid.hwg.Bitmap;
import fi.hybrid.hwg.TextElement;

public class TMCListWidget
extends ListWidget {
    private TextElement messageInfo = null;
    private Bitmap borderLineTexture = null;
    private int borderLineColumn;
    private int borderRow = -1;
    private boolean optimizeTMCLayout = false;

    public TMCListWidget() {
        this.recordSetColumn = 0;
        this.borderLineColumn = -1;
    }

    public int getRowsToFocus() {
        return 2;
    }

    public boolean isFocusable(int n) {
        return n % 2 == 0;
    }

    public void setHighlighted(int n) {
        AbstractWidget.logChannel.log(100000000, "TMCListWidget#setHighlighted lineOffset: %1 lineNumber: %2: highlightedLine: %3", (long)this.lineOffset, (long)n, (long)this.highlightedLine);
        if (n > -1) {
            n = n / 2 << 1;
        }
        if (this.highlightedLine == n || this.cellWidgetTable == null) {
            return;
        }
        if (this.rowVisible(this.highlightedLine)) {
            this.setCellsHighlighted(this.highlightedLine - this.lineOffset, false);
        }
        if (this.rowVisible(this.highlightedLine + 1)) {
            this.setCellsHighlighted(this.highlightedLine + 1 - this.lineOffset, false);
        }
        this.highlightedLine = n;
        if (this.highlightedLine >= 0) {
            if (this.rowVisible(this.highlightedLine)) {
                this.setCellsHighlighted(this.highlightedLine - this.lineOffset, true);
            }
            if (this.rowVisible(this.highlightedLine + 1)) {
                this.setCellsHighlighted(this.highlightedLine + 1 - this.lineOffset, true);
            }
        }
    }

    public boolean isHighlighted(int n) {
        return n / 2 << 1 == this.highlightedLine;
    }

    public void setPaintArea(int n, int n2, int n3, int n4, int n5, int n6, int n7) {
        super.setPaintArea(n, n2, n3, n4, n5, n6, n7);
        if (this.highlightedLine != -1 && this.rowVisible(this.highlightedLine + 1)) {
            this.setCellsHighlighted(this.highlightedLine + 1 - n5, true);
        }
    }

    public void render(RedrawContext redrawContext) {
        ListWidget.addRingBufferLog("ListWidget#render is called");
        ListWidget.listLogCh.log(10000000, "TMCListWidget#render called - currentUsedListRowsSize: %1", (long)this.currentUsedListRows.size());
        if (!this.parent.isInstance(2)) {
            this.resetComposites();
            this.setPaintArea(this.x, this.y, this.width, this.height, this.lineOffset, this.visibleRows, 0);
        }
        int n = this.terminal.getLayout().getRowHeight();
        for (int i = 0; i < this.visibleRows; ++i) {
            if (this.compositeDirty[i]) {
                this.evaluateRow(i, n);
                if (i == this.borderRow) {
                    this.addBorderLine(i);
                }
            }
        }
    }

    private void addBorderLine(int n) {
        if (this.borderLineTexture == null) {
            this.renderBorderLine(this.width);
        }
        this.composites[n].addDrawable(this.borderLineTexture, 0);
        this.borderRow = -1;
    }

    private void renderMessageInfo(RedrawContext redrawContext) {
        HWGManager hWGManager = this.terminal.getHWGManager();
        int n = this.lineOffset / 2 + 1;
        int n2 = this.getNumberOfRows() / 2;
        String string = String.valueOf(n) + "/" + String.valueOf(n2);
        if (this.messageInfo == null) {
            this.messageInfo = hWGManager.getTextElement(redrawContext.getCurrentFont(), string, redrawContext.getColor(this.getCurrentVisState()));
        }
        this.messageInfo.setString(string);
        this.messageInfo.setPosition(this.x + this.width - 50, this.y + this.height + 10);
        hWGManager.addDrawable(this.messageInfo, 60);
    }

    public void preparePageFlipAnimation(int n) {
        super.preparePageFlipAnimation(n);
        if (this.messageInfo != null) {
            this.terminal.getHWGManager().releaseDrawable(this.messageInfo);
        }
    }

    public void disconnecting() {
        super.disconnecting();
        if (this.messageInfo != null) {
            this.terminal.getHWGManager().destroyDrawable(this.messageInfo);
            this.messageInfo = null;
        }
        if (this.borderLineTexture != null) {
            this.terminal.getHWGManager().destroyDrawable(this.borderLineTexture);
            this.borderLineTexture = null;
        }
    }

    private void renderBorderLine(int n) {
        this.borderLineTexture = this.terminal.getHWGManager().getBitmap(1, n, 1);
        Layout layout = this.terminal.getLayout();
        int n2 = layout.getRowHeight();
        int n3 = n2 + (layout.getRowOverall() - n2) / 2;
        this.borderLineTexture.setPosition(0, n3);
        Graphics2D graphics2D = Graphics2D.getInstance();
        graphics2D.bindTarget(this.borderLineTexture);
        graphics2D.clear(-1);
        graphics2D.releaseTarget();
    }

    private void evaluateRow(int n, int n2) {
        LineEngine lineEngine = LineEngine.getInstance();
        AbstractCellWidget[] abstractCellWidgetArray = this.cellWidgetTable[n];
        if (this.lineDescriptions[this.lineDescriptionIndex[n]] != null && this.noOfCells[n] > 0) {
            lineEngine.initializeEngine(this.lineDescriptions[this.lineDescriptionIndex[n]], this.cellWidgetTable[n], this.noOfCells[n], this.width);
            lineEngine.evaluatePositions();
            if (this.borderLineTexture != null && this.composites[n].removeDrawable(this.borderLineTexture)) {
                this.composites[n].clearDrawables();
                this.addBorderLine(n);
            } else {
                this.composites[n].clearDrawables();
            }
            AbstractCellWidget abstractCellWidget;
            for (int i = 0; i < this.noOfCells[n]; ++i) {
                abstractCellWidget = abstractCellWidgetArray[i];
                if (abstractCellWidget != null) {
                    abstractCellWidget.setBounds(abstractCellWidget.getLeftPosition(), 0, abstractCellWidget.getRightPosition() - abstractCellWidget.getLeftPosition() + 1, n2);
                }
            }
        }
    }

    protected void assignCells(int n) {
        AbstractCellFactory abstractCellFactory = this.terminal.getCellFactory();
        AbstractCellWidget abstractCellWidget;
        LineDescription lineDescription = this.lineDescriptions[this.lineDescriptionIndex[n]];
        int n2 = lineDescription.cellTypes.length;
        this.noOfCells[n] = n2;
        AbstractWidget.logChannel.log(100000000, "AbstractMultipleLineWidget#assignCells: row: %1 currentNoOfCells: %2", (long)n, (long)n2);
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
                    if (!(this.lineDescriptionIndex[n] != 0 && this.lineDescriptionIndex[n] != 3)) {
                        ((ChoiceImageCellWidget)abstractCellWidget).setProcessStateChange(true);
                    }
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
                case 10: {
                    abstractCellWidget = abstractCellFactory.getImageLabelCell();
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
                    AbstractWidget.logChannel.log(10000, "TMCListWidget#assignCell: unknown cell type: %1", (long)lineDescription.cellTypes[i]);
                    abstractCellWidget = null;
                }
            }
            this.add(abstractCellWidget);
            abstractCellWidget.setEnabled(this.isEnabled());
            abstractCellWidget.setHighlighted(false);
            abstractCellWidget.setOnScreen(true);
            abstractCellWidget.setCellEvaluationDirection(lineDescription.cellAttributes[i][6]);
            this.cellWidgetTable[n][i] = abstractCellWidget;
        }
    }

    protected void readDataRow(int n, ListCell[] listCellArray) {
        IntegerListCell integerListCell;
        super.readDataRow(n, listCellArray);
        if ((this.lineDescriptionIndex[n] == 4 || this.lineDescriptionIndex[n] == 5) && this.borderLineColumn != -1 && (integerListCell = (IntegerListCell)listCellArray[this.borderLineColumn]).getValue() != -1) {
            this.borderRow = n;
        }
    }

    public void setBorderLineColumn(int n) {
        this.borderLineColumn = n;
    }

    protected void setRow(int n) {
        this.contentChanged(0);
    }

    public void setTMCLayout(boolean bl) {
        this.optimizeTMCLayout = bl;
    }
}

