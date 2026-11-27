/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view.combi;

import de.audi.atip.hmi.event.KeyEvent;
import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.modelaccess.FolderListModelGUI;
import de.audi.atip.hmi.modelaccess.ListModelGUI;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.IMenuManager;
import de.audi.tghu.hmi.view.combi.CombiList;
import de.audi.tghu.hmi.view.combi.CombiUtil;
import de.audi.tghu.hmi.view.MenuItem;

public class CombiFolderList
extends CombiList {
    private int[] pageRowIDs = null;
    private int[] folder = null;
    private int selectedRowID = 0;
    private static final int SELECTED_LINE = 0;
    private static final int SELECTED_ROW_ID = 1;
    private int[] selectionBuffer = new int[2];

    public void connected(HMITerminalImpl hMITerminalImpl, AbstractScreenFactory abstractScreenFactory, boolean bl) {
        super.connected(hMITerminalImpl, abstractScreenFactory, bl);
        if (this.pageRowIDs == null) {
            this.pageRowIDs = new int[4];
        }
        if (this.folder == null) {
            this.folder = new int[4];
        }
        this.resetIDs();
    }

    public void keyPressed(KeyEvent keyEvent, int n) {
        if (keyEvent.getKeyCode() == 20 && this.hasState(36)) {
            CombiUtil.getLogChannel().log(10000000, "CombiFolderList#keyPressed itemSelected( %1 ) called", (long)n);
            keyEvent.consume();
            if (this.model != null) {
                int n2;
                int n3 = n2 = n - this.lineOffset;
                int n4 = this.pageRowIDs[n2];
                FolderListModelGUI folderListModelGUI = (FolderListModelGUI)((Object)this.model);
                if (this.isFolder(n2)) {
                    n = folderListModelGUI.itemSelected(n, n4, this.terminal.getTerminalID());
                    this.readSelection();
                    if (this.parent != null && this.parent.isInstance(2)) {
                        int n5;
                        if (n4 != folderListModelGUI.getRowID(n) && (n5 = folderListModelGUI.getRowForID(n4)) != -1) {
                            n2 = n5;
                        }
                        if (this.folder[n3] == 2) {
                            ((IMenuManager)((Object)this.parent)).sizeChanged(this, this.maxRows != folderListModelGUI.getMaxRows(), this.lineOffset + n2, 0, 0, 0);
                        } else {
                            ((IMenuManager)((Object)this.parent)).sizeChanged(this, this.maxRows != folderListModelGUI.getMaxRows(), -1, -1, -1, 0);
                        }
                        this.triggerRepaint();
                    }
                } else {
                    this.pressed = true;
                    folderListModelGUI.itemSelected(n, this.terminal.getTerminalID());
                }
            }
        }
    }

    public void keyReleased(KeyEvent keyEvent, int n) {
        CombiUtil.getLogChannel().log(10000000, "CombiFolderList#keyReleased itemReleased( %1 ) called", (long)n);
        if (keyEvent.getKeyCode() == 20 && this.hasState(36)) {
            keyEvent.consume();
            if (this.model != null) {
                ((FolderListModelGUI)((Object)this.model)).itemReleased(n, this.terminal.getTerminalID());
            }
        }
    }

    private boolean isFolder(int n) {
        return this.folder[n] > 0;
    }

    protected void readSelection() {
        if (this.model != null) {
            ((FolderListModelGUI)((Object)this.model)).getSelected(this.selectionBuffer);
            this.selectedLine = this.selectionBuffer[0];
            this.selectedRowID = this.selectionBuffer[1];
        } else {
            CombiUtil.getLogChannel().log(10000, "FolderListWidget#readSelection no model present, cannot get current selection, returning NONE");
            this.selectedLine = -1;
            this.selectedRowID = -1;
        }
    }

    protected void contentChanged(int n) {
        this.keepHighlightedLineSteady(n);
    }

    private void keepHighlightedLineSteady(final int n) {
        if (super.model != null) {
            final boolean b = ((ListModelGUI)super.model).getMaxRows() != super.maxRows;
            if (super.parent != null && super.parent.isInstance(2)) {
                final int highlightedLine = super.highlightedLine;
                final int selectedRowID = this.selectedRowID;
                this.readSelection();
                CombiUtil.getLogChannel().log(10000000, "FolderListWidget#keepHighlightedLineSteady - previousSelectedLine: %1, previousSelectedRowID: %2", highlightedLine, selectedRowID);
                CombiUtil.getLogChannel().log(10000000, "FolderListWidget#keepHighlightedLineSteady - selectedLine: %1, selectedRowID: %2", super.selectedLine, this.selectedRowID);
                int n2 = -1;
                int selectedLine = -1;
                if (this.rowVisible(highlightedLine) && selectedRowID == this.selectedRowID) {
                    selectedLine = super.selectedLine;
                    n2 = super.pageLine + highlightedLine - super.lineOffset;
                    CombiUtil.getLogChannel().log(10000000, "CombiFolderList#keepHighlightedLineSteady() - trying to keep highlighted line steady at %1!", n2);
                }
                else {
                    for (int n3 = 0; n3 < this.pageRowIDs.length && this.pageRowIDs[n3] != -1; ++n3) {
                        final int rowForID = ((FolderListModelGUI)super.model).getRowForID(this.pageRowIDs[n3]);
                        if (this.rowVisible(rowForID)) {
                            selectedLine = rowForID;
                            n2 = super.pageLine + n3;
                            CombiUtil.getLogChannel().log(10000000, "CombiFolderList#keepHighlightedLineSteady() - trying to keep visible line %1 steady at %2!", n3, n2);
                            break;
                        }
                    }
                }
                ((IMenuManager)super.parent).sizeChanged(this, b, selectedLine, n2, -1, n);
            }
            else {
                this.setInvalid(true);
            }
        }
    }

    protected void readDataRow(int n, ListCell[] listCellArray) {
        if (listCellArray != null) {
            this.pageRowIDs[n] = ((IntegerListCell)listCellArray[0]).getValue();
            this.folder[n] = ((IntegerListCell)listCellArray[2]).getValue();
            super.readDataRow(n, listCellArray);
        }
    }

    public void setOnScreen(boolean bl) {
        super.setOnScreen(bl);
        if (!bl) {
            this.resetIDs();
        }
    }

    private void resetIDs() {
        for (int i = 0; i < 4; ++i) {
            this.pageRowIDs[i] = -1;
            this.folder[i] = -1;
        }
    }
}

