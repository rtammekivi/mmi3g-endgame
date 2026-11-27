/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view.combi;

import de.audi.atip.hmi.combi.CombiElementBank;
import de.audi.atip.hmi.combi.CombiTextElement;
import de.audi.atip.hmi.event.KeyEvent;
import de.audi.atip.hmi.event.ModelUpdateEvent;
import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.atip.hmi.modelaccess.ButtonModelGUI;
import de.audi.atip.hmi.modelaccess.ListModelGUI;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.tghu.hmi.view.AbstractMultilineWidget;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.IMenuManager;
import de.audi.tghu.hmi.view.ListLineDescription;
import de.audi.tghu.hmi.view.RedrawContext;
import de.audi.tghu.hmi.view.combi.CombiSignConverter;
import de.audi.tghu.hmi.view.combi.CombiUtil;
import de.audi.tghu.hmi.view.combi.CombiWidget;
import de.audi.tghu.hmi.view.combi.IDeferredExitManager;
import de.audi.tghu.hmi.view.MenuItem;

public class CombiList
extends AbstractMultilineWidget
implements CombiWidget {
    protected boolean dirtyFlag = false;
    protected int recordSetColumn = -1;
    protected ListCell[] listCells = null;
    protected String[][] cellTable = null;
    protected boolean[] dirtyTable = null;
    protected int[] labelData = null;
    protected int highlightedLine = -1;
    protected int deferredAutoExitModelID = -1;
    protected ButtonModelGUI deferredAutoExitModel = null;
    protected boolean pressed = false;
    private boolean autoExitAllowed = false;

    public void connected(HMITerminalImpl hMITerminalImpl, AbstractScreenFactory abstractScreenFactory, boolean bl) {
        CombiUtil.getLogChannel().log(100000000, "CombiList#connected start model: %2 reinit: %1", bl, (Object)this.model);
        this.initConnect(hMITerminalImpl, abstractScreenFactory);
        if (this.model != null && this.lineDescriptions != null) {
            this.pressed = false;
            this.refreshAutoExitStatus();
            this.maxRows = ((ListModelGUI)((Object)this.model)).getMaxRows();
            this.currentRows = this.getListModelLength();
            int n = ((ListModelGUI)((Object)this.model)).getMaxColumns();
            if (this.listCells == null || this.listCells.length != n) {
                this.listCells = new ListCell[n];
            }
            if (this.cellTable == null || this.cellTable[0].length != this.maxColumns) {
                this.cellTable = new String[this.visibleRowsPerPage][this.maxColumns];
                this.noOfCells = new int[this.visibleRowsPerPage];
                this.dirtyTable = new boolean[this.visibleRowsPerPage];
                this.lineDescriptionIndex = new int[this.visibleRowsPerPage];
            }
            this.readSelection();
        } else {
            CombiUtil.getLogChannel().log(10000, "CombiList#connected, no model or LineDescription present. model: %1 lineDescriptions: %2", (Object)this.model, (Object)this.lineDescriptions);
        }
        CombiUtil.getLogChannel().log(100000000, "CombiList#connected end model: %2 reinit: %1", bl, (Object)this.model);
    }

    public void setLineDescriptions(ListLineDescription[] listLineDescriptionArray) {
        if (listLineDescriptionArray != null) {
            this.lineDescriptions = listLineDescriptionArray;
            this.maxColumns = 0;
            for (int i = 0; i < listLineDescriptionArray.length; ++i) {
                if (!(this.maxColumns >= listLineDescriptionArray[i].cellTypes.length)) {
                    this.maxColumns = listLineDescriptionArray[i].cellTypes.length;
                }
            }
        }
    }

    protected void readSelection() {
        if (this.model != null) {
            int n = this.getNumberOfRows();
            this.selectedLine = ((ListModelGUI)((Object)this.model)).getSelected();
            if (this.selectedLine >= n) {
                CombiUtil.getLogChannel().log(10000, "CombiList#readSelection - selected line: %1 is larger than numberOfRows: %2! Returning NONE", (long)this.selectedLine, (long)n);
                this.selectedLine = -1;
            }
        } else {
            CombiUtil.getLogChannel().log(10000, "CombiList#readSelection no model present, cannot get current selection, returning NONE");
            this.selectedLine = -1;
        }
    }

    public void setLabelData(int[] nArray) {
        this.labelData = nArray;
    }

    public int getNumberOfRows() {
        if (this.model != null) {
            this.currentRows = this.getListModelLength();
            return this.currentRows;
        }
        CombiUtil.getLogChannel().log(10000, "CombiList#getNumberOfRows no model present, cannot get current length, returning 0");
        return 0;
    }

    private int getListModelLength() {
        int n = ((ListModelGUI)((Object)this.model)).getLength();
        if (n > this.maxRows) {
            CombiUtil.getLogChannel().log(10000, "CombiList#getListModelLength currentRows: %1 > maxRows: %2", (long)n, (long)this.maxRows);
            n = this.maxRows;
        }
        return n;
    }

    public int getRowsToFocus() {
        return 1;
    }

    public void setDeferredAutoExitModelID(int n) {
        this.deferredAutoExitModelID = n;
    }

    public int getMaxNumberOfRows() {
        if (this.model != null) {
            return ((ListModelGUI)((Object)this.model)).getMaxRows();
        }
        CombiUtil.getLogChannel().log(10000, "CombiList#getMaxNumberOfRows no model present, cannot get current length, returning 0");
        return 0;
    }

    public boolean isFocusable(int n) {
        if (n >= 0) {
            return this.focusable;
        }
        CombiUtil.getLogChannel().log(100000000, "CombiList#isFocusable called with parameter: %1", (long)n);
        return false;
    }

    public void setHighlighted(int n) {
        CombiUtil.getLogChannel().log(100000000, "CombiList#setHighlighted lineOffset: %1 lineNumber: %2: highlightedLine: %3", (long)this.lineOffset, (long)n, (long)this.highlightedLine);
        int n2 = this.highlightedLine;
        this.highlightedLine = n;
        if (this.rowVisible(n2)) {
            this.setRowDirty(n2 - this.lineOffset);
        }
        if (n >= 0 && this.rowVisible(n)) {
            this.setRowDirty(n - this.lineOffset);
        }
    }

    public boolean isHighlighted(int n) {
        return n == this.highlightedLine;
    }

    public int getSizeForTabulator(int n) {
        return 0;
    }

    public void setRecordSetColumn(int n) {
        this.recordSetColumn = n;
    }

    public void setInvalid(boolean bl) {
        super.setInvalid(bl);
        if (bl) {
            this.setDirtyFlag(bl);
        }
    }

    protected void setCellsInvalid(int n, boolean bl) {
    }

    public void setPaintArea(int n, int n2, int n3, int n4, int n5, int n6, int n7) {
        if (n6 > 0) {
            this.lineOffset = n5;
            this.visibleRows = n6;
            this.pageLine = n7;
            this.setOnScreen(true);
            CombiUtil.getLogChannel().log(10000000, "CombiList#setPaintArea recordSetColumn: %1 ", (long)this.recordSetColumn);
            if (this.recordSetColumn >= 0) {
                for (int i = 0; i < n6; ++i) {
                    ListCell listCell = ((ListModelGUI)((Object)this.model)).getCell(n5 + i, this.recordSetColumn);
                    if (listCell != null) {
                        int n8 = ((IntegerListCell)listCell).getValue();
                        this.setCurrentLineDescription(i, n8);
                    } else {
                        CombiUtil.getLogChannel().log(10000, "CombiList#setPaintArea recordSetColumn cell in line %2 is %1. Wrong line layout possible in line: %3", (Object)listCell, (long)(n5 + i), (long)i);
                    }
                    this.setRowDirty(i);
                }
            } else {
                for (int i = 0; i < n6; ++i) {
                    this.setCurrentLineDescription(i, 0);
                    this.setRowDirty(i);
                }
            }
            this.readData();
        } else {
            this.setOnScreen(false);
        }
    }

    public void setCurrentLineDescription(int n, int n2) {
        CombiUtil.getLogChannel().log(10000000, "CombiList#setCurrentLineDescription called: row %1 index: %2 ", (long)n, (long)n2);
        if (this.lineDescriptions != null && n2 < this.lineDescriptions.length) {
            this.lineDescriptionIndex[n] = n2;
            this.noOfCells[n] = this.lineDescriptions[n2].cellTypes.length;
        } else {
            CombiUtil.getLogChannel().log(10000, "CombiList#setCurrentLineDescription index out of range %1", (long)n2);
        }
    }

    private void readData() {
        if (this.visibleRows > 0) {
            int n = this.getListModelLength();
            if (n != this.currentRows) {
                CombiUtil.getLogChannel().log(100000, "CombiList#readData currentRows: %1 is not equal actual list model length: %2 - errors could occur", (long)this.currentRows, (long)n);
            }
            for (int i = 0; i < this.visibleRows; ++i) {
                if (this.lineOffset + i < n) {
                    for (int j = 0; j < this.cellTable[i].length; ++j) {
                        this.cellTable[i][j] = null;
                    }
                    if (((ListModelGUI)((Object)this.model)).getRow(this.lineOffset + i, this.listCells)) {
                        this.readDataRow(i, this.listCells);
                        continue;
                    }
                    CombiUtil.getLogChannel().log(10000, "CombiList#readData cannot read line number: %1 try to show nothing", (long)(this.lineOffset + i));
                    continue;
                }
                CombiUtil.getLogChannel().log(10000, "CombiList#readData There's no line %1 in the model", (long)(this.lineOffset + i));
            }
        }
    }

    protected void readDataRow(int n, ListCell[] listCellArray) {
        if (listCellArray != null) {
            ListLineDescription listLineDescription = (ListLineDescription)this.lineDescriptions[this.lineDescriptionIndex[n]];
            int n2 = -1;
            int n3 = 0;
            int n4 = 0;
            int n5 = 0;
            int n6 = 0;
            for (int i = 0; i < this.noOfCells[n]; ++i) {
                n2 = listLineDescription.getColumnMapping(i);
                switch (listLineDescription.cellTypes[i]) {
                    case 1: {
                        if (n2 != -1) {
                            if (((ListModelGUI)((Object)this.model)).getColumnType(n2).equals(de.audi.atip.hmi.model.TextListCell.class)) {
                                this.cellTable[n][i] = ((TextListCell)listCellArray[n2]).getText();
                                break;
                            }
                            this.cellTable[n][i] = Integer.toString(((IntegerListCell)listCellArray[n2]).getValue());
                            break;
                        }
                        n5 = listLineDescription.getLabelIndex(n3);
                        if (this.labelData != null && n5 < this.labelData.length) {
                            String string;
                            string = this.screenFactory.getText(this.labelData[n5]);
                            this.cellTable[n][i] = string;
                            ++n3;
                            break;
                        }
                        CombiUtil.getLogChannel().log(10000, "CombiList#readDataRow index out of bounds, currentIndex: %1  labelData.length: %2 ", (long)n5, (long)this.labelData.length);
                        break;
                    }
                    case 2: {
                        if (!(n2 == -1)) {
                            n6 = listLineDescription.getLabelIndex(n3);
                            n5 = ((IntegerListCell)listCellArray[n2]).getValue() + n6;
                            if (this.labelData != null && n5 < this.labelData.length) {
                                String string;
                                string = this.screenFactory.getText(this.labelData[n5]);
                                this.cellTable[n][i] = string;
                                ++n3;
                                ++n4;
                                break;
                            }
                            CombiUtil.getLogChannel().log(10000, "CombiList#readDataRow index out of bounds, currentIndex: %1  labelData.length: %2 ", (long)n5, (long)this.labelData.length);
                        }
                        break;
                    }
                    case 11: {
                        if (n2 != -1) {
                            int value = ((IntegerListCell)listCellArray[n2]).getValue();
                            String string = CombiSignConverter.convertSign(value);
                            this.cellTable[n][i] = string;
                            break;
                        }
                        CombiUtil.getLogChannel().log(10000, "CombiList#readDataRow modelColumn NONE invalid for CELL_COMBI_SIGN!");
                        break;
                    }
                    default: {
                        CombiUtil.getLogChannel().log(10000, "CombiList#readDataRow cell type not supported by CombiList, type: %1 ", (long)n4);
                    }
                }
                this.setRowDirty(n);
            }
        }
    }

    protected void setRowDirty(int n) {
        this.setInvalid(true);
        if (this.dirtyTable != null && this.dirtyTable.length > n) {
            this.dirtyTable[n] = true;
        } else {
            CombiUtil.getLogChannel().log(10000, "CombiList#setRowDirty no dirty table or dirty table too small. Dirty table: %1 row: %2", (Object)this.dirtyTable, (long)n);
        }
    }

    private void refreshAutoExitStatus() {
        CombiUtil.getLogChannel().log(10000000, "CombiList#refreshAutoExitStatus() - deferredAutoExitModelID: %1", (long)this.deferredAutoExitModelID);
        if (this.deferredAutoExitModelID != -1) {
            this.deferredAutoExitModel = (ButtonModelGUI)((Object)AbstractWidget.hmiService.getModel(this.deferredAutoExitModelID));
            if (this.deferredAutoExitModel != null) {
                int n = this.deferredAutoExitModel.getStatus();
                switch (n) {
                    case 1: {
                        this.autoExitAllowed = true;
                        break;
                    }
                    case 0: {
                        this.autoExitAllowed = false;
                        break;
                    }
                    default: {
                        CombiUtil.getLogChannel().log(100000, "CombiList#setStatus() - unknown status: %1", (long)n);
                        this.autoExitAllowed = false;
                        break;
                    }
                }
            } else {
                CombiUtil.getLogChannel().log(100000, "CombiList#refreshAutoExitStatus() - deferredAutoExitModelID could not be resolved!");
                this.autoExitAllowed = false;
            }
        } else {
            this.deferredAutoExitModel = null;
            this.autoExitAllowed = false;
        }
    }

    public void keyPressed(KeyEvent keyEvent, int n) {
        if (keyEvent.getKeyCode() == 20 && this.hasState(36)) {
            CombiUtil.getLogChannel().log(10000000, "CombiList#keyPressed itemSelected( %1 ) called", (long)n);
            this.pressed = true;
            keyEvent.consume();
            if (this.model != null) {
                ((ListModelGUI)((Object)this.model)).itemSelected(n, this.terminal.getTerminalID());
            }
        } else {
            CombiUtil.getLogChannel().log(10000000, "CombiList#keyPressed dropping key event - invalid keyCode %1 or widget not active.", (long)keyEvent.getKeyCode());
        }
    }

    public void keyReleased(KeyEvent keyEvent, int n) {
        CombiUtil.getLogChannel().log(10000000, "CombiList#keyReleased itemReleased( %1 ) called", (long)n);
        if (this.model != null) {
            ((ListModelGUI)((Object)this.model)).itemReleased(n, this.terminal.getTerminalID());
        }
    }

    public void pageFlipStopped() {
    }

    public void preparePageFlipAnimation(int n) {
    }

    public void render(RedrawContext redrawContext) {
    }

    public int renderNextLine(int n, int n2, int n3, int n4) {
        return 0;
    }

    public int renderPreviousLine(int n, int n2, int n3, int n4, int n5) {
        return 0;
    }

    public void notifyFocusedPosition(int n) {
        if (this.model != null) {
            ((ListModelGUI)((Object)this.model)).itemFocused(n, this.terminal.getTerminalID());
        }
    }

    protected String formatCells(String[] stringArray) {
        String string;
        if (stringArray != null && stringArray.length > 0) {
            StringBuffer stringBuffer = new StringBuffer();
            if (stringArray[0] != null) {
                stringBuffer.append(stringArray[0]);
            }
            for (int i = 1; i < stringArray.length; ++i) {
                if (stringArray[i] != null) {
                    stringBuffer.append(" ").append(stringArray[i]);
                }
            }
            string = stringBuffer.toString();
        } else {
            CombiUtil.getLogChannel().log(10000, "constructLine() - cells are null!");
            string = "";
        }
        return string;
    }

    public void processModelUpdateEvent(ModelUpdateEvent modelUpdateEvent) {
        int n = modelUpdateEvent.getModelType();
        int n2 = modelUpdateEvent.getHints();
        CombiUtil.getLogChannel().log(10000000, "CombiList#processModelUpdateEvent received: updateEventType: %1, hints: %2", (long)modelUpdateEvent.getUpdateType(), (long)n2);
        if ((n == 4 || n == 10 || n == 12) && this.isVisible()) {
            switch (modelUpdateEvent.getUpdateType()) {
                case 1: {
                    this.selectionChanged(n2);
                    this.handleDeferredExit();
                    break;
                }
                case 8: 
                case 10: {
                    this.setRow(modelUpdateEvent.getClientData1());
                    break;
                }
                case 7: {
                    this.addRow(modelUpdateEvent.getClientData1());
                    break;
                }
                case 9: {
                    this.removeRow(modelUpdateEvent.getClientData1());
                    break;
                }
                case 5: {
                    this.dimensionChanged(n2);
                    break;
                }
                case 6: 
                case 16: {
                    this.contentChanged(n2);
                    this.handleDeferredExit();
                    break;
                }
                case 12: 
                case 15: {
                    CombiUtil.getLogChannel().log(10000000, "CombiList#processModelUpdateEvent event: %1 received - do nothing", (long)modelUpdateEvent.getUpdateType());
                    break;
                }
                case 2: {
                    this.setStatus(modelUpdateEvent.getClientData1());
                    break;
                }
                default: {
                    CombiUtil.getLogChannel().log(10000, "CombiList#processModelUpdateEvent unknown updateType: %1", (long)modelUpdateEvent.getUpdateType());
                }
            }
        }
    }

    protected void addRow(int n) {
        CombiUtil.getLogChannel().log(100000000, "CombiList#addRow currentRows: %1 maxRows:%2 ", (long)this.currentRows, (long)this.maxRows);
        if (this.currentRows < this.maxRows) {
            if (this.parent != null && this.parent.isInstance(2)) {
                ((IMenuManager)((Object)this.parent)).sizeChanged(this, false, 0);
            }
        } else {
            CombiUtil.getLogChannel().log(10000, "CombiList#addRow cannot addRow in ListWidget, maxRows reached, currentRows: %1 maxRows:%2 ", (long)this.currentRows, (long)this.maxRows);
        }
    }

    protected void removeRow(int n) {
        if (0 <= n && n < this.currentRows && this.parent != null && this.parent.isInstance(2)) {
            ((IMenuManager)((Object)this.parent)).sizeChanged(this, false, 0);
        }
    }

    protected void setRow(int n) {
        CombiUtil.getLogChannel().log(10000000, "CombiList#setRow called, row: %1 ", (long)n);
        if (this.rowVisible(n)) {
            if (((ListModelGUI)((Object)this.model)).getRow(n, this.listCells)) {
                this.readDataRow(n - this.lineOffset, this.listCells);
            } else {
                CombiUtil.getLogChannel().log(10000, "CombiList#setRow cannot read line number: %1 try to show nothing", (long)n);
            }
        }
    }

    protected void contentChanged(final int n) {
        this.readSelection();
        if (super.model != null) {
            final ListModelGUI listModelGUI = (ListModelGUI)super.model;
            super.currentRows = this.getListModelLength();
            final boolean b = listModelGUI.getMaxRows() != super.maxRows;
            if (b) {
                super.maxRows = listModelGUI.getMaxRows();
            }
            if (super.parent != null && super.parent.isInstance(2)) {
                ((IMenuManager)super.parent).sizeChanged(this, b, n);
            }
        }
    }

    private void dimensionChanged(int n) {
        this.readSelection();
        if (this.model != null) {
            this.maxRows = ((ListModelGUI)((Object)this.model)).getMaxRows();
        }
        if (this.parent != null && this.parent.isInstance(2)) {
            ((IMenuManager)((Object)this.parent)).sizeChanged(this, true, n);
        }
    }

    protected void selectionChanged(int n) {
        int n2 = this.selectedLine;
        this.readSelection();
        CombiUtil.getLogChannel().log(10000000, "CombiList#selectionChanged previousSelection: %1, currentSelection: %2, hints: %3 ", (long)n2, (long)this.selectedLine, (long)n);
        if (this.parent != null && this.parent.isInstance(2)) {
            ((IMenuManager)((Object)this.parent)).selectionChanged(this, this.selectedLine, n);
        }
    }

    private void handleDeferredExit() {
        CombiUtil.getLogChannel().log(10000000, "CombiList#handleDeferredExit() - deferredAutoExitModel: %1", (Object)this.deferredAutoExitModel);
        if (this.deferredAutoExitModel != null) {
            CombiUtil.getLogChannel().log(10000000, "CombiList#handleDeferredExit - pressed: %1, autoExitAllowed: %2", this.pressed, this.autoExitAllowed);
            if (this.pressed && this.autoExitAllowed && this.parent != null && this.parent.isInstance(1024)) {
                ((IDeferredExitManager)((Object)this.parent)).triggerAutoExit(this.deferredAutoExitModel);
            }
        }
        this.pressed = false;
    }

    public void addDirtyCombiElements(CombiElementBank combiElementBank, boolean bl) {
        if (this.dirtyFlag && this.isOnScreen() && !bl) {
            for (int i = 0; i < this.visibleRows; ++i) {
                if (this.dirtyTable[i]) {
                    CombiTextElement combiTextElement = combiElementBank.getTextElementAt(1 + this.pageLine + i);
                    combiTextElement.setText(this.formatCells(this.cellTable[i]));
                    combiTextElement.setHighlighted(this.isHighlighted(this.lineOffset + i));
                    this.dirtyTable[i] = false;
                }
            }
        }
    }

    public boolean isCell() {
        return true;
    }

    public boolean isFrame() {
        return false;
    }

    public void setDirtyFlag(boolean bl) {
        this.dirtyFlag = bl;
    }

    public void setLogicalWidgetID(int n) {
    }

}

