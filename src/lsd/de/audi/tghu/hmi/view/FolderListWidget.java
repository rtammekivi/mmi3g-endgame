/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.atip.hmi.event.KeyEvent;
import de.audi.atip.hmi.event.ModelUpdateEvent;
import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.modelaccess.FolderListModelGUI;
import de.audi.atip.hmi.modelaccess.ListModelGUI;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.IMenuManager;
import de.audi.tghu.hmi.view.ListWidget;

public class FolderListWidget
extends ListWidget {
    public static final int HIGHLIGHTED_LINE_STEADY = 0;
    public static final int HIGHLIGHTED_LINE_STEADY_SINGLE_MODE = 1;
    public static final int FIRST_LINE_STEADY = 2;
    private int[] pageRowIDs = null;
    private int[] ensemble = null;
    private int selectedRowID = 0;
    private static final int SELECTED_LINE = 0;
    private static final int SELECTED_ROW_ID = 1;
    private int[] selectionBuffer = new int[2];
    private int keepLineSteady = 0;

    public FolderListWidget() {
    }

    public FolderListWidget(int n, int n2, int n3, int n4) {
        this();
        this.setBounds(n, n2, n3, n4);
    }

    public void connected(HMITerminalImpl hMITerminalImpl, AbstractScreenFactory abstractScreenFactory, boolean bl) {
        super.connected(hMITerminalImpl, abstractScreenFactory, bl);
        this.pageRowIDs = new int[this.visibleRowsPerPage];
        this.ensemble = new int[this.visibleRowsPerPage];
    }

    public void disconnecting() {
        ListWidget.listLogCh.log(10000000, "FolderListWidget#disconnecting  visibleRowsPerPage: %1 ", (long)this.visibleRowsPerPage);
        if (this.parent != null && this.parent.isInstance(2)) {
            this.resetComposites();
        } else {
            this.freeComposites();
        }
        if (this.cellWidgetTable != null) {
            for (int i = 0; i < this.visibleRowsPerPage; ++i) {
                this.releaseCells(i);
            }
        } else {
            ListWidget.listLogCh.log(10000, "FolderListWidget#disconnecting, Try to release cells but cellWidgetTable is: %1", (Object)this.cellWidgetTable);
        }
        this.propagateDisconnecting();
    }

    public void keyPressed(KeyEvent keyEvent, int n) {
        if (keyEvent.getKeyCode() == 17 && this.hasState(36)) {
            ListWidget.listLogCh.log(10000000, "FolderListWidget#keyPressed itemSelected( %1 ) called", (long)n);
            keyEvent.consume();
            if (this.model != null) {
                int n2;
                int n3 = n2 = n - this.lineOffset;
                int n4 = this.pageRowIDs[n2];
                FolderListModelGUI folderListModelGUI = (FolderListModelGUI)((Object)this.model);
                if (this.isEnsemble(n2)) {
                    n = folderListModelGUI.itemSelected(n, n4, this.terminal.getTerminalID());
                    this.readSelection();
                    if (this.parent != null && this.parent.isInstance(2)) {
                        int n5;
                        if (n4 != folderListModelGUI.getRowID(n) && (n5 = folderListModelGUI.getRowForID(n4)) != -1) {
                            n2 = n5;
                        }
                        if (this.ensemble[n3] == 2) {
                            ((IMenuManager)((Object)this.parent)).sizeChanged(this, this.maxRows != folderListModelGUI.getMaxRows(), this.lineOffset + n2, 0, this.lineOffset, 0);
                        } else {
                            ((IMenuManager)((Object)this.parent)).sizeChanged(this, this.maxRows != folderListModelGUI.getMaxRows(), this.lineOffset, n2, this.lineOffset + n2, 0);
                        }
                    }
                } else {
                    folderListModelGUI.itemSelected(n, this.terminal.getTerminalID());
                }
            }
        }
    }

    private boolean isEnsemble(int n) {
        return this.ensemble[n] > 0;
    }

    public void keyReleased(KeyEvent keyEvent, int n) {
        ListWidget.listLogCh.log(10000000, "ListWidget#keyReleased itemReleased( %1 ) called", (long)n);
        if (keyEvent.getKeyCode() == 17 && this.hasState(36)) {
            keyEvent.consume();
            if (this.model != null) {
                ((FolderListModelGUI)((Object)this.model)).itemReleased(n, this.terminal.getTerminalID());
            }
        }
    }

    public void processModelUpdateEvent(ModelUpdateEvent modelUpdateEvent) {
        ListWidget.listLogCh.log(10000000, "FolderListWidget#processModelUpdateEvent received: updateEventType: %1 ", modelUpdateEvent.getUpdateType());
        if (isVisible()) {
            switch (modelUpdateEvent.getModelType()) {
                case 4:
                    switch (modelUpdateEvent.getUpdateType()) {
                        case 1:
                            selectionChanged(modelUpdateEvent.getHints());
                            break;
                        case 8:
                        case 10:
                            if (!isScrollAnimationRunning()) {
                                setRow(modelUpdateEvent.getClientData1());
                            }
                            break;
                        case 7:
                            addRow(modelUpdateEvent.getClientData1());
                            break;
                        case 9:
                            removeRow(modelUpdateEvent.getClientData1());
                            break;
                        case 5:
                            dimensionChanged();
                            break;
                        case 6:
                        case 16:
                            contentChanged(modelUpdateEvent.getHints());
                            break;
                        case 2:
                        case 12:
                        case 15:
                            ListWidget.listLogCh.log(10000000, "ListWidget#processModelUpdateEvent event: %1 received - do nothing", modelUpdateEvent.getUpdateType());
                            break;
                        case 3:
                        case 4:
                        case 11:
                        case 13:
                        case 14:
                        default:
                            ListWidget.listLogCh.log(10000, "ListWidget#processModelUpdateEvent unknown updateType: %1", modelUpdateEvent.getUpdateType());
                            break;
                    }
                    break;
                default:
                    ListWidget.listLogCh.log(10000, "ListWidget#processModelUpdateEvent unknown model type: %1", modelUpdateEvent.getModelType());
                    break;
            }
        }
    }

    protected void selectionChanged(int n) {
        int n2 = this.selectedLine;
        int n3 = this.selectedRowID;
        this.readSelection();
        ListWidget.listLogCh.log(10000000, "ListWidget#selectionChanged previousSelection: %1 currentSelection: %2 ", (long)n2, (long)this.selectedLine);
        if (this.selectedLine != n2 || this.selectedRowID != n3) {
            boolean bl = false;
            if (this.parent != null && this.parent.isInstance(2)) {
                if (!this.isScrollAnimationRunning() && this.rowVisible(this.selectedLine) && this.pageRowIDs[this.selectedLine - this.lineOffset] != this.selectedRowID) {
                    this.keepFirstLineSteady(n);
                    bl = true;
                }
                if (!bl) {
                    ((IMenuManager)((Object)this.parent)).selectionChanged(this, this.selectedLine, n);
                }
            }
        }
    }

    protected void readSelection() {
        if (this.model != null) {
            ((FolderListModelGUI)((Object)this.model)).getSelected(this.selectionBuffer);
            this.selectedLine = this.selectionBuffer[0];
            this.selectedRowID = this.selectionBuffer[1];
        } else {
            ListWidget.listLogCh.log(10000, "FolderListWidget#readSelection no model present, cannot get current selection, returning NONE");
            this.selectedLine = -1;
            this.selectedRowID = -1;
        }
    }

    public int getSelected() {
        return this.selectedLine;
    }

    protected void contentChanged(int n) {
        switch (this.keepLineSteady) {
            case 0: {
                this.keepHighlightedLineSteady(n);
                break;
            }
            case 1: {
                this.keepHighlightedLineSteadySingleMode(n);
                break;
            }
            case 2: {
                this.keepFirstLineSteady(n);
                break;
            }
            default: {
                ListWidget.listLogCh.log(10000000, "FolderListWidget#contentChanged unsupported keepLineSteady configuration: %1", (long)this.keepLineSteady);
            }
        }
    }

    private void keepFirstLineSteady(final int n) {
        if (super.model != null) {
            final boolean b = ((ListModelGUI)super.model).getMaxRows() != super.maxRows;
            if (super.parent != null && super.parent.isInstance(2)) {
                final FolderListModelGUI folderListModelGUI = (FolderListModelGUI)super.model;
                int n2 = super.lineOffset;
                int n3 = -1;
                int n4 = -1;
                this.readSelection();
                if (folderListModelGUI.getRowID(super.lineOffset) != this.pageRowIDs[0]) {
                    n2 = folderListModelGUI.getRowForID(this.pageRowIDs[0]);
                }
                if (n2 == -1) {
                    n2 = 0;
                    final int n5 = super.highlightedLine - super.lineOffset;
                    if (0 <= n5 && n5 < this.pageRowIDs.length) {
                        n4 = folderListModelGUI.getRowForID(this.pageRowIDs[n5]);
                        n4 += super.lineOffset;
                    }
                    else {
                        n3 = 0;
                    }
                }
                ((IMenuManager)super.parent).sizeChanged(this, b, n2, n3, n4, n);
            }
            else {
                this.setInvalid(true);
            }
        }
    }

    private void keepHighlightedLineSteady(final int n) {
        if (super.model != null) {
            final boolean b = ((ListModelGUI)super.model).getMaxRows() != super.maxRows;
            if (super.parent != null && super.parent.isInstance(2)) {
                int lineOffset = super.lineOffset;
                int n2 = -1;
                int n3 = -1;
                final int selectedRowID = this.selectedRowID;
                this.readSelection();
                if (this.rowVisible(super.highlightedLine)) {
                    n3 = super.highlightedLine - super.lineOffset;
                    if (selectedRowID == this.selectedRowID) {
                        lineOffset = super.selectedLine - n3;
                    }
                }
                if (lineOffset < 0) {
                    lineOffset = 0;
                }
                ((IMenuManager)super.parent).sizeChanged(this, b, lineOffset, n2, n3, n);
            }
            else {
                this.setInvalid(true);
            }
        }
    }

    private void keepHighlightedLineSteadySingleMode(final int n) {
        if (super.model != null) {
            final boolean b = ((ListModelGUI)super.model).getMaxRows() != super.maxRows;
            if (super.parent != null && super.parent.isInstance(2)) {
                final FolderListModelGUI folderListModelGUI = (FolderListModelGUI)super.model;
                int n2 = super.lineOffset;
                int n3 = -1;
                int n4 = -1;
                if (this.rowVisible(super.highlightedLine)) {
                    n4 = super.highlightedLine - super.lineOffset;
                    final int rowForID = folderListModelGUI.getRowForID(this.pageRowIDs[n4]);
                    if (rowForID != super.highlightedLine) {
                        n2 = super.lineOffset + (rowForID - super.highlightedLine);
                        if (n2 < 0) {
                            n2 = 0;
                            n3 = rowForID;
                        }
                    }
                }
                else {
                    if (folderListModelGUI.getRowID(super.lineOffset) != this.pageRowIDs[0]) {
                        n2 = folderListModelGUI.getRowForID(this.pageRowIDs[0]);
                    }
                    if (n2 == -1) {
                        n2 = super.lineOffset;
                    }
                }
                ((IMenuManager)super.parent).sizeChanged(this, b, n2, n3, n4, n);
            }
            else {
                this.setInvalid(true);
            }
        }
    }

    private void dimensionChanged() {
        this.readSelection();
        if (this.parent != null && this.parent.isInstance(2)) {
            ((IMenuManager)((Object)this.parent)).sizeChanged(this, true, 0);
        } else {
            this.setInvalid(true);
        }
    }

    protected void readDataRow(int n, ListCell[] listCellArray) {
        if (listCellArray != null) {
            this.pageRowIDs[n] = ((IntegerListCell)listCellArray[0]).getValue();
            this.ensemble[n] = ((IntegerListCell)listCellArray[2]).getValue();
            super.readDataRow(n, listCellArray);
        }
    }

    public void setSteadyMode(int n) {
        this.keepLineSteady = n;
    }
}

