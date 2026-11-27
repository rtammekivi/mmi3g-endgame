/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.tghu.hmi.view.AbstractCellFactory;
import de.audi.tghu.hmi.view.AbstractCellWidget;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.ChoiceImageCellWidget;
import de.audi.tghu.hmi.view.HWGManager;
import de.audi.tghu.hmi.view.IMenuManager;
import de.audi.tghu.hmi.view.ImageCellWidget;
import de.audi.tghu.hmi.view.LabelCellWidget;
import de.audi.tghu.hmi.view.LineDescription;
import de.audi.tghu.hmi.view.MenuItem;
import fi.hybrid.hwg.Composite;

public abstract class AbstractMultilineWidget
extends AbstractWidget
implements MenuItem {
    protected static final int DESCRIPTION_STANDARD = 0;
    protected AbstractCellWidget[][] cellWidgetTable = null;
    protected int[] lineDescriptionIndex = null;
    protected LineDescription[] lineDescriptions = null;
    protected int[] noOfCells = null;
    protected boolean comboBoxOpen = false;
    protected boolean focusable = true;
    protected int currentRows = 0;
    protected int lineOffset = 0;
    protected int maxColumns = 0;
    protected int maxRows = 0;
    protected int pageLine = 0;
    protected int selectedLine = -1;
    protected int visibleRows = 0;
    protected int visibleRowsPerPage = 5;
    protected int staticCompositeCount = 0;
    protected int widgetID = -1;

    public AbstractMultilineWidget() {
        this.role |= 1;
    }

    public void setCurrentLineDescription(int n, int n2) {
        AbstractWidget.logChannel.log(10000000, "AbstractMultipleLineWidget#setCurrentLineDescription called: row %1 index: %2 ", (long)n, (long)n2);
        int n3 = -1;
        if (this.lineDescriptions != null && n2 < this.lineDescriptions.length && n3 != n2) {
            this.lineDescriptionIndex[n] = n2;
            if (this.noOfCells[n] > 0) {
                this.releaseCells(n);
            }
            this.assignCells(n);
        } else {
            AbstractWidget.logChannel.log(10000, "AbstractMultipleLineWidget#setCurrentLineDescription index out of range %1", (long)n2);
        }
    }

    public int getMaxNumberOfRows() {
        return this.maxRows;
    }

    public int getNumberOfRows() {
        return this.currentRows;
    }

    public int getSelected() {
        return this.selectedLine;
    }

    public void setVisible(boolean bl) {
        if (this.isVisible() != bl) {
            super.setVisible(bl);
            if (this.parent != null && this.parent.isInstance(2)) {
                ((IMenuManager)((Object)this.parent)).visibilityChanged(this);
            }
        }
    }

    public void setVisibleRowsPerPage(int n) {
        this.visibleRowsPerPage = n;
    }

    public int getVisibleRowsPerPage() {
        return this.visibleRowsPerPage;
    }

    public void comboBoxOpened(boolean bl) {
        this.comboBoxOpen = bl;
    }

    public void notifyFocusedPosition(int n) {
    }

    protected void setCellsEnabled(int n, boolean bl) {
        if (this.noOfCells != null && this.noOfCells.length > n) {
            for (int i = 0; i < this.noOfCells[n]; ++i) {
                AbstractCellWidget abstractCellWidget = this.cellWidgetTable[n][i];
                if (abstractCellWidget != null) {
                    abstractCellWidget.setEnabled(bl);
                }
            }
            this.setRowDirty(n);
        } else {
            AbstractWidget.logChannel.log(10000, "AbstractMultilineWidget#setCellsEnabled noOfCells[] is null or too small. noOfCells: %1", (Object)this.noOfCells);
        }
    }

    protected void setCellsHighlighted(int n, boolean bl) {
        AbstractWidget.logChannel.log(100000000, "AbstractMultipleLineWidget#setCellsHighlighted: row: %1 ", (long)n);
        if (this.noOfCells != null && this.noOfCells.length > n) {
            for (int i = 0; i < this.noOfCells[n]; ++i) {
                AbstractCellWidget abstractCellWidget = this.cellWidgetTable[n][i];
                if (abstractCellWidget != null) {
                    abstractCellWidget.setHighlighted(bl);
                }
            }
            this.setRowDirty(n);
        } else {
            AbstractWidget.logChannel.log(10000, "AbstractMultilineWidget#setCellsHighlighted noOfCells[] is null or too small. noOfCells: %1", (Object)this.noOfCells);
        }
    }

    protected void setCellsOnScreen(int n, boolean bl) {
        if (this.noOfCells != null && this.noOfCells.length > n) {
            for (int i = 0; i < this.noOfCells[n]; ++i) {
                AbstractCellWidget abstractCellWidget = this.cellWidgetTable[n][i];
                if (abstractCellWidget != null) {
                    abstractCellWidget.setOnScreen(bl);
                }
            }
        } else {
            AbstractWidget.logChannel.log(10000, "AbstractMultilineWidget#setCellsOnScreen noOfCells[] is null or too small. noOfCells: %1", (Object)this.noOfCells);
        }
    }

    protected void setStandardComposite(int n, Composite[] compositeArray, boolean[] blArray, int n2) {
        AbstractCellWidget abstractCellWidget;
        for (int i = 0; i < this.noOfCells[n]; ++i) {
            abstractCellWidget = this.cellWidgetTable[n][i];
            if (abstractCellWidget != null) {
                abstractCellWidget.setStandardComposite(compositeArray, blArray, n2);
            }
        }
    }

    public void releaseStaticComposites() {
        if (this.composites != null) {
            HWGManager hWGManager = this.terminal.getHWGManager();
            for (int i = 0; i < this.composites.length; ++i) {
                if (this.composites[i] != null) {
                    hWGManager.releaseMenuLine(this.composites[i]);
                    this.composites[i] = null;
                }
            }
            this.staticCompositeCount = 0;
        }
    }

    public int releasePreviousLine(int n) {
        return this.releaseLine(n);
    }

    public int releaseNextLine(int n) {
        return this.releaseLine(n);
    }

    protected int releaseLine(int n) {
        if (this.composites != null && this.composites.length > n && this.composites[n] != null) {
            this.terminal.getHWGManager().releaseMenuLine(this.composites[n]);
            this.composites[n] = null;
        } else {
            AbstractWidget.logChannel.log(10000, "AbstractMultilineWidget#releaseLine - no composite available for line number: %1", (long)n);
        }
        return 1;
    }

    protected void setLineDescriptions(LineDescription[] lineDescriptionArray) {
        if (lineDescriptionArray != null) {
            this.lineDescriptions = lineDescriptionArray;
            this.maxColumns = 0;
            for (int i = 0; i < lineDescriptionArray.length; ++i) {
                if (!(this.maxColumns >= lineDescriptionArray[i].cellTypes.length)) {
                    this.maxColumns = lineDescriptionArray[i].cellTypes.length;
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
                    AbstractWidget.logChannel.log(10000, "AbstractMultipleLineWidget#assignCell: unknown cell type: %1", (long)lineDescription.cellTypes[i]);
                    abstractCellWidget = null;
                }
            }
            if (abstractCellWidget != null) {
                this.add(abstractCellWidget);
                abstractCellWidget.setEnabled(this.isEnabled());
                abstractCellWidget.setHighlighted(false);
                abstractCellWidget.setOnScreen(true);
                abstractCellWidget.terminal = this.terminal;
                abstractCellWidget.setParent(this);
                abstractCellWidget.setCellEvaluationDirection(lineDescription.cellAttributes[i][6]);
                this.cellWidgetTable[n][i] = abstractCellWidget;
            }
        }
    }

    public void setInvalid(boolean bl) {
        super.setInvalid(bl);
        for (int i = 0; i < this.visibleRows; ++i) {
            this.setCellsInvalid(i, bl);
        }
    }

    protected void setRowDirty(int n) {
        super.setInvalid(true);
        if (this.compositeDirty != null && this.compositeDirty.length > n) {
            this.compositeDirty[n] = true;
            this.setCellsInvalid(n, true);
        } else {
            AbstractWidget.logChannel.log(10000, "AbstractMultilineWidget#setRowDirty no compositeDirty array or compositeDirty array too small compositeDirty: %1 compositeIndex: %2", (Object)this.compositeDirty, (long)n);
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
            AbstractWidget.logChannel.log(10000, "AbstractMultilineWidget#setCellsInvalid noOfCells[] is null or too small. noOfCells: %1", (Object)this.noOfCells);
        }
    }

    protected void releaseCells(int n) {
        if (this.cellWidgetTable != null && this.cellWidgetTable.length > n) {
            AbstractCellFactory abstractCellFactory = this.terminal.getCellFactory();
            AbstractCellWidget[] abstractCellWidgetArray = this.cellWidgetTable[n];
            AbstractCellWidget abstractCellWidget;
            for (int i = 0; i < this.noOfCells[n]; ++i) {
                abstractCellWidget = abstractCellWidgetArray[i];
                if (abstractCellWidget != null) {
                    this.remove(abstractCellWidget);
                    abstractCellFactory.releaseCell(abstractCellWidget);
                    abstractCellWidgetArray[i] = null;
                    continue;
                }
                AbstractWidget.logChannel.log(10000, "AbstractMultilineWidget#releaseCells current cell at row: %1", (long)n);
            }
            this.noOfCells[n] = 0;
        } else {
            AbstractWidget.logChannel.log(10000, "AbstractMultipleLineWidget#releaseCells. Try to release row %2 but cellWidgetTable is: %1", (Object)this.cellWidgetTable, (long)n);
            if (this.cellWidgetTable != null) {
                AbstractWidget.logChannel.log(10000, "and cellWidgetTable.length is: %1", (long)this.cellWidgetTable.length);
            }
        }
    }

    protected boolean rowVisible(int n) {
        return this.isOnScreen() && this.lineOffset <= n && n < this.lineOffset + this.visibleRows;
    }

    public boolean supportsToolTip() {
        return false;
    }

    public void showToolTip(int n, int n2, boolean bl) {
        AbstractWidget.logChannel.log(10000000, "AbstractMultiLineWidget#showToolTip method must be overwritten to show tooltip");
    }

    public void setWidgetID(int n) {
        this.widgetID = n;
    }

    public int getWidgetID() {
        return this.widgetID;
    }

    public void setSDSMode(boolean bl) {
    }

    public boolean isEnumerable(int n) {
        return true;
    }
}

