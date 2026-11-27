/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.atip.base.Framework;
import de.audi.atip.hmi.event.KeyEvent;
import de.audi.atip.hmi.event.ModelUpdateEvent;
import de.audi.atip.hmi.model.IconCell;
import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.atip.hmi.modelaccess.ListModelGUI;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.atip.log.LogChannel;
import de.audi.tghu.hmi.view.AbstractCellFactory;
import de.audi.tghu.hmi.view.AbstractCellWidget;
import de.audi.tghu.hmi.view.AbstractCheckBoxCellWidget;
import de.audi.tghu.hmi.view.AbstractMultilineWidget;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.AnimationController;
import de.audi.tghu.hmi.view.ChoiceImageCellWidget;
import de.audi.tghu.hmi.view.ChoiceLabelCellWidget;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.HWGManager;
import de.audi.tghu.hmi.view.ICellManager;
import de.audi.tghu.hmi.view.IMenuManager;
import de.audi.tghu.hmi.view.ISpellerRenderer;
import de.audi.tghu.hmi.view.ImageCellWidget;
import de.audi.tghu.hmi.view.ImageLabelCellWidget;
import de.audi.tghu.hmi.view.LabelCellWidget;
import de.audi.tghu.hmi.view.Layout;
import de.audi.tghu.hmi.view.LineDescription;
import de.audi.tghu.hmi.view.LineEngine;
import de.audi.tghu.hmi.view.ListLineDescription;
import de.audi.tghu.hmi.view.RedrawContext;
import de.audi.tghu.hmi.view.TextToolExport;
import de.audi.tghu.hmi.view.ToolTipWidget;
import fi.hybrid.hwg.Composite;
import fi.hybrid.hwg.Drawable;
import java.util.ArrayList;

public class ListWidget
extends AbstractMultilineWidget
implements ICellManager,
TextToolExport {
    private LabelCellWidget moveCursor = null;
    private int moveCursorPosition = 0;
    protected int[] labelData = null;
    protected ListCell[] listCells = null;
    protected int highlightedLine = -1;
    protected int recordSetColumn = -1;
    protected int enabledColumn = -1;
    private boolean[] rowEnabled = null;
    protected int focusableColumn = -1;
    private static ArrayList cellRowPool = new ArrayList(20);
    private static ArrayList rowObjects = new ArrayList(20);
    private static final int ROW_BUFFER_MAX_COLUMNS = 12;
    protected ArrayList currentUsedListRows = new ArrayList(9);
    protected ToolTipWidget toolTip;
    protected int toolTipLine = -1;
    protected int toolTipCursorPos = -1;
    private int sdsLineDescriptionOffset = 0;
    protected int currentSDSLineDescriptionOffset = 0;
    protected static final LogChannel listLogCh = Framework.getLogChannel("Fw.Widgets.List");
    private static final int RING_BUFFER_SIZE = 50;
    private static final String renderNextLineString = "ListWidget#renderNextLine called";
    private static final String renderPrevLineString = "ListWidget#renderPreviousLine called";
    private static final String releaseNextLineString = "ListWidget#releaseNextLine called";
    private static final String releasePrevLineString = "ListWidget#releasePreviousLine called";
    private static final String preparePageFlipString = "ListWidget#preparePageflipAnimation called";
    private static final String stopPageFlipString = "ListWidget#pageFlipStopped called";
    protected static final String renderStrng = "ListWidget#render is called";
    private static final ArrayList ringBuffer = new ArrayList(50);
    private boolean pageFlipPrepared = false;

    public ListWidget() {
        this.role |= 0x20;
    }

    public ListWidget(int n, int n2, int n3, int n4) {
        this();
        this.setBounds(n, n2, n3, n4);
    }

    public void setFocusable(boolean bl) {
        this.focusable = bl;
    }

    public boolean isFocusable(int n) {
        if (this.focusableColumn == -1) {
            if (n >= 0) {
                return this.focusable;
            }
            listLogCh.log(100000000, "ListWidget#isFocusable called with lineNumber: %1", (long)n);
            return false;
        }
        if (((ListModelGUI)((Object)this.model)).getRow(n, this.listCells)) {
            return ((IntegerListCell)this.listCells[this.focusableColumn]).getValue() > 0;
        }
        listLogCh.log(1000000, "ListWidget#isFocusable focusableColumn: %1 - cannot read focusable information for line number: %2 - maybe list became shorter and update event haven't been received yet. returning false", (long)this.focusableColumn, (long)n);
        return false;
    }

    public void setHighlightText(String string) {
    }

    public void setEnabled(final boolean enabled) {
        super.setEnabled(enabled);
        if (super.model != null) {
            if (this.enabledColumn != -1 && enabled) {
                for (int i = 0; i < super.visibleRows; ++i) {
                    this.setCellsEnabled(i, this.rowEnabled[i]);
                }
            }
            else {
                for (int j = 0; j < super.visibleRows; ++j) {
                    this.setCellsEnabled(j, enabled);
                }
            }
        }
    }

    public void setHighlighted(int n) {
        listLogCh.log(100000000, "ListWidget#setHighlighted lineOffset: %1 lineNumber: %2: highlightedLine: %3", (long)this.lineOffset, (long)n, (long)this.highlightedLine);
        int n2 = this.highlightedLine;
        this.highlightedLine = n;
        if (this.cellWidgetTable == null) {
            listLogCh.log(1000000, "ListWidget#setHighlighted cellWidgetTable is null - highlighted won't change");
            return;
        }
        if (this.rowVisible(n2)) {
            this.setCellsHighlighted(n2 - this.lineOffset, false);
        }
        if (n >= 0) {
            if (this.moveCursor != null) {
                if (this.moveCursorPosition - this.lineOffset >= 0) {
                    this.setCompositeDirty(this.moveCursorPosition - this.lineOffset);
                }
                this.moveCursorPosition = n;
            }
            if (this.rowVisible(n) && this.isEnabled(n)) {
                this.setCellsHighlighted(this.highlightedLine - this.lineOffset, true);
            }
        } else {
            this.moveCursorPosition = -1;
        }
    }

    public boolean isEnabled(int n) {
        if (this.isEnabled()) {
            if (this.enabledColumn == -1) {
                return true;
            }
            if (this.rowEnabled != null) {
                return this.rowEnabled[n - this.lineOffset];
            }
            listLogCh.log(10000, "ListWidget#isEnabled enabledColumn is configured but rowEnabled array is null");
        }
        return false;
    }

    public boolean isHighlighted(int n) {
        return n == this.highlightedLine;
    }

    public void setLabelData(int[] nArray) {
        this.labelData = nArray;
    }

    public void setLineDescriptions(ListLineDescription[] listLineDescriptionArray) {
        if (listLineDescriptionArray != null && listLineDescriptionArray.length > 0) {
            this.lineDescriptions = listLineDescriptionArray;
            this.maxColumns = 0;
            for (int i = 0; i < listLineDescriptionArray.length; ++i) {
                if (!(this.maxColumns >= listLineDescriptionArray[i].cellTypes.length)) {
                    this.maxColumns = listLineDescriptionArray[i].cellTypes.length;
                }
            }
        }
    }

    public void setMoveCursor(LabelCellWidget labelCellWidget) {
        if (labelCellWidget != null) {
            this.remove(labelCellWidget);
        }
        this.moveCursor = labelCellWidget;
        this.add(labelCellWidget);
    }

    public int getNumberOfRows() {
        if (this.model != null) {
            this.currentRows = this.getListModelLength();
            return this.currentRows;
        }
        listLogCh.log(10000, "ListWidget#getNumberOfRows no model present, cannot get current length, returning 0");
        return 0;
    }

    public int getMaxNumberOfRows() {
        if (this.model != null) {
            return this.maxRows;
        }
        listLogCh.log(10000, "ListWidget#getMaxNumberOfRows no model present, cannot get current length, returning 0");
        return 0;
    }

    public int getRowsToFocus() {
        return 1;
    }

    public void setPaintArea(int n, int n2, int n3, int n4, int n5, int n6, int n7) {
        listLogCh.log(100000000, "ListWidget#setPaintArea x: %1 y: %2 width: %3", (long)n, (long)n2, (long)n3);
        listLogCh.log(100000000, "ListWidget#setPaintArea height: %1 lineOffset: %2 visibleRows: %3", (long)n4, (long)n5, (long)n6);
        if (this.staticCompositeCount > 0) {
            listLogCh.log(10000, "ListWidget#setPaintArea There must not be any composites assigned when setPaintArea is called. Number of composites is: %1", (long)this.staticCompositeCount);
        }
        if (n6 > 0) {
            this.setBounds(n, n2, n3, n4);
            this.setOnScreen(true);
            this.lineOffset = n5;
            this.visibleRows = n6;
            this.pageLine = n7;
            if (this.composites != null && this.composites.length >= this.visibleRowsPerPage) {
                listLogCh.log(10000000, "ListWidget#setPaintArea recordSetColumn: %1 ", (long)this.recordSetColumn);
                if (this.recordSetColumn != -1) {
                    ListModelGUI listModelGUI = (ListModelGUI)((Object)this.model);
                    for (int i = 0; i < n6; ++i) {
                        if (listModelGUI.getRow(n5 + i, this.listCells)) {
                            ListCell listCell = this.listCells[this.recordSetColumn];
                            if (listCell != null) {
                                this.setCurrentLineDescription(i, ((IntegerListCell)listCell).getValue() + this.currentSDSLineDescriptionOffset);
                            } else {
                                listLogCh.log(1000, "ListWidget#setPaintArea recordSetColumn cannot be determined for line: %1. Cell is null !! Wrong line layout possible in line: %2", (long)(n5 + i), (long)i);
                            }
                        } else {
                            listLogCh.log(10000, "ListWidget#setPaintArea recordSetColumn cannot be determined for line: %1. Wrong line layout possible in line: %2", (long)(n5 + i), (long)i);
                        }
                        this.assignComposites(i);
                        this.setCellsOnScreen(i, true);
                        this.setRowDirty(i);
                    }
                } else {
                    for (int i = 0; i < n6; ++i) {
                        this.setCurrentLineDescription(i, 0 + this.currentSDSLineDescriptionOffset);
                        this.assignComposites(i);
                        this.setCellsOnScreen(i, true);
                        this.setRowDirty(i);
                    }
                }
                for (int i = n6; i < this.visibleRowsPerPage; ++i) {
                    this.setStandardComposite(i, null, null, 0);
                    this.setCellsOnScreen(i, false);
                }
                this.readData();
                if (this.rowVisible(this.highlightedLine) && this.isEnabled(this.highlightedLine)) {
                    this.setCellsHighlighted(this.highlightedLine - n5, true);
                }
            } else {
                listLogCh.log(10000, "ListWidget#setPaintArea composites array is not initialized correctly. Composites is: %1 ", (Object)this.composites);
            }
        } else {
            this.setOnScreen(false);
        }
    }

    private void assignComposites(int n) {
        int n2 = this.terminal.getLayout().getRowOverall();
        HWGManager hWGManager = this.terminal.getHWGManager();
        if (this.isParentMenuManager()) {
            this.composites[n] = hWGManager.getMenuLine();
            this.composites[n].setPosition(0, this.y - hWGManager.getMenuClippingY() + n * n2);
            ++this.staticCompositeCount;
        } else {
            if (this.composites[n] == null) {
                this.composites[n] = hWGManager.getComposite(this.width, n2);
                hWGManager.addDrawable(this.composites[n], 0);
            }
            this.composites[n].clearDrawables();
            this.composites[n].setPosition(this.x, this.y + n * n2);
        }
        this.composites[n].setOpacity(this.opacity);
        this.setStandardComposite(n, this.composites, this.compositeDirty, n);
    }

    private boolean isParentMenuManager() {
        return this.parent != null && this.parent.isInstance(2);
    }

    public void setRecordSetColumn(int n) {
        this.recordSetColumn = n;
    }

    public void setEnabledStateColumn(int n) {
        this.enabledColumn = n;
    }

    public void setFocusableColumn(int n) {
        this.focusableColumn = n;
    }

    public String getText() {
        return "";
    }

    protected void setRow(int n) {
        AbstractWidget.logChannelEvent.log(10000000, "ListWidget#setRow called, row: %1 ", (long)n);
        if (this.rowVisible(n)) {
            if (((ListModelGUI)((Object)this.model)).getRow(n, this.listCells)) {
                int n2 = n - this.lineOffset;
                if (this.recordSetColumn != -1) {
                    ListCell listCell = this.listCells[this.recordSetColumn];
                    if (listCell != null) {
                        int n3 = ((IntegerListCell)listCell).getValue();
                        if (this.lineDescriptionIndex[n2] != n3) {
                            if (this.composites != null && this.composites.length > n2 && this.composites[n2] != null) {
                                this.composites[n2].clearDrawables();
                            } else {
                                listLogCh.log(10000, "ListWidget#setRow cannot clear composite for row: %1 pageRow: %2", (long)n, (long)n2);
                            }
                            this.setCurrentLineDescription(n2, n3 + this.currentSDSLineDescriptionOffset);
                            this.setCellsOnScreen(n2, true);
                            this.setStandardComposite(n2, this.composites, this.compositeDirty, n2);
                        }
                        if (this.highlightedLine == n) {
                            this.setCellsHighlighted(n2, true);
                        }
                    } else {
                        listLogCh.log(10000, "ListWidget#setRow recordSetColumn cell in line %1 is null. Wrong line layout possible in line: %2", (long)n, 1L);
                    }
                }
                this.readDataRow(n2, this.listCells);
            } else {
                listLogCh.log(10000, "ListWidget#setRow cannot read line number: %1 try to show nothing", (long)n);
            }
        }
    }

    public int getSizeForTabulator(int n) {
        return 0;
    }

    public void setVisibleRows(int n) {
        this.visibleRows = n;
        if (n > 0) {
            this.setOnScreen(true);
        } else {
            this.setOnScreen(false);
            if (this.isParentMenuManager()) {
                this.releaseStaticComposites();
            } else if (this.composites != null) {
                HWGManager hWGManager = this.terminal.getHWGManager();
                for (int i = 0; i < this.composites.length; ++i) {
                    if (this.composites[i] != null) {
                        this.composites[i].clearDrawables();
                        hWGManager.releaseDrawable(this.composites[i]);
                        this.composites[i] = null;
                    }
                }
                this.staticCompositeCount = 0;
            }
        }
    }

    public void setLineOffset(int n) {
        this.lineOffset = n;
    }

    protected void addRow(int n) {
        listLogCh.log(10000000, "ListWidget#addRow currentRows: %1 maxRows:%2 ", (long)this.currentRows, (long)this.maxRows);
        if (this.currentRows <= this.maxRows) {
            if (this.isParentMenuManager()) {
                ((IMenuManager)((Object)this.parent)).sizeChanged(this, false, 0);
            } else {
                this.setInvalid(true);
            }
        } else {
            listLogCh.log(10000, "ListWidget#addRow cannot addRow in ListWidget, maxRows reached, currentRows: %1 maxRows:%2 ", (long)this.currentRows, (long)this.maxRows);
        }
    }

    public void connected(final HMITerminalImpl hmiTerminalImpl, final AbstractScreenFactory abstractScreenFactory, final boolean b) {
        this.initConnect(hmiTerminalImpl, abstractScreenFactory);
        this.pageFlipPrepared = false;
        ListWidget.listLogCh.log(100000000, "ListWidget#connected start model: %2 reinit: %1", b, super.model);
        if (super.model != null && super.lineDescriptions != null) {
            super.maxRows = this.getListModelMaxRows();
            super.currentRows = this.getListModelLength();
            if (super.multicolorBitmaps != null) {
                final int colorScheme = hmiTerminalImpl.getRedrawContext().getColorScheme();
                if (super.multicolorBitmaps.length > colorScheme) {
                    super.bitmapIndices = super.multicolorBitmaps[colorScheme];
                }
            }
            ListWidget.listLogCh.log(100000000, "ListWidget#connected cellWidgetTable: %1 ", super.cellWidgetTable);
            final int maxColumns = ((ListModelGUI)super.model).getMaxColumns();
            if (this.listCells == null || this.listCells.length != maxColumns) {
                this.listCells = new ListCell[maxColumns];
            }
            if (super.cellWidgetTable == null || super.cellWidgetTable[0].length != super.maxColumns) {
                if (super.noOfCells != null) {
                    for (int i = 0; i < super.visibleRowsPerPage; ++i) {
                        this.releaseCells(i);
                    }
                }
                super.cellWidgetTable = new AbstractCellWidget[super.visibleRowsPerPage][super.maxColumns];
                super.noOfCells = new int[super.visibleRowsPerPage];
                super.lineDescriptionIndex = new int[super.visibleRowsPerPage];
                super.composites = new Composite[super.visibleRowsPerPage];
                super.compositeDirty = new boolean[super.visibleRowsPerPage];
                if (this.enabledColumn != -1) {
                    this.rowEnabled = new boolean[super.visibleRowsPerPage];
                }
            }
            this.readSelection();
            if (this.moveCursor != null) {
                this.moveCursor.connected(hmiTerminalImpl, abstractScreenFactory, b);
            }
            if (this.toolTip != null) {
                this.toolTip.connected(hmiTerminalImpl, abstractScreenFactory, b);
            }
        }
        else {
            ListWidget.listLogCh.log(10000, "ListWidget#connected, no model or LineDescription present. model: %1 lineDescriptions: %2", super.model, super.lineDescriptions);
        }
        ListWidget.listLogCh.log(100000000, "ListWidget#connected end model: %2 reinit: %1", b, super.model);
    }

    public void disconnecting() {
        listLogCh.log(100000000, "ListWidget#disconnecting  visibleRowsPerPage: %1 ", (long)this.visibleRowsPerPage);
        if (this.isParentMenuManager()) {
            this.resetComposites();
        } else {
            this.freeComposites();
        }
        if (this.cellWidgetTable != null) {
            for (int i = 0; i < this.visibleRowsPerPage; ++i) {
                this.releaseCells(i);
            }
        } else {
            listLogCh.log(10000, "ListWidget#disconnecting, Try to release cells but cellWidgetTable is: %1", (Object)this.cellWidgetTable);
        }
        this.toolTipLine = -1;
        this.propagateDisconnecting();
    }

    private int getListModelLength() {
        int n = ((ListModelGUI)((Object)this.model)).getLength();
        if (n > this.maxRows) {
            listLogCh.log(10000, "ListWidget#getListModelLength currentRows: %1 > maxRows: %2", (long)n, (long)this.maxRows);
            n = this.maxRows;
        }
        return n;
    }

    public void keyPressed(KeyEvent keyEvent, int n) {
        if (keyEvent.getKeyCode() == 17 && this.hasState(36)) {
            AbstractWidget.logChannelEvent.log(10000000, "ListWidget#keyPressed itemSelected( %1 ) called", (long)n);
            keyEvent.consume();
            if (this.model != null) {
                ((ListModelGUI)((Object)this.model)).itemSelected(n, this.terminal.getTerminalID());
            }
        }
    }

    public void keyReleased(KeyEvent keyEvent, int n) {
        AbstractWidget.logChannelEvent.log(10000000, "ListWidget#keyReleased itemReleased( %1 ) called", (long)n);
        if (keyEvent.getKeyCode() == 17 && this.hasState(36)) {
            keyEvent.consume();
            if (this.model != null) {
                ((ListModelGUI)((Object)this.model)).itemReleased(n, this.terminal.getTerminalID());
            }
        }
    }

    public void preparePageFlipAnimation(int n) {
        ListWidget.addRingBufferLog(preparePageFlipString);
        if (this.pageFlipPrepared) {
            listLogCh.log(10000, "ListWidget#preparePageFlipAnimation - is prepared a second time");
        }
        this.pageFlipPrepared = true;
        if (this.composites != null && this.composites.length >= n) {
            for (int i = 0; i < n; ++i) {
                if (this.composites[i] != null) {
                    AbstractCellWidget[] abstractCellWidgetArray = ListWidget.getRowBuffer();
                    ListRowObject listRowObject = ListWidget.getListRowObject(this.composites[i], abstractCellWidgetArray);
                    this.composites[i] = null;
                    this.currentUsedListRows.add(listRowObject);
                    if (i >= 0) {
                        this.setCellsOnScreen(i, false);
                    }
                    AbstractCellWidget[] abstractCellWidgetArray2 = this.cellWidgetTable[i];
                    int n2 = abstractCellWidgetArray2.length;
                    if (abstractCellWidgetArray.length < abstractCellWidgetArray2.length) {
                        listLogCh.log(1000, "ListWidget#preparePageFlipAnimation row buffer is too small - only %1 columns possible, but %2 columns are configured", 12L, (long)n2);
                        n2 = abstractCellWidgetArray.length;
                    }
                    for (int j = 0; j < n2; ++j) {
                        abstractCellWidgetArray[j] = abstractCellWidgetArray2[j];
                        abstractCellWidgetArray2[j] = null;
                    }
                }
                this.noOfCells[i] = 0;
            }
        }
    }

    public void pageFlipStopped() {
        try {
            ListWidget.addRingBufferLog(stopPageFlipString);
            AbstractWidget.logChannel.log(10000000, "ListWidget#pageFlipStopped called ");
            HWGManager hWGManager = this.terminal.getHWGManager();
            int n = this.currentUsedListRows.size();
            for (int i = 0; i < n; ++i) {
                ListRowObject listRowObject = (ListRowObject)this.currentUsedListRows.get(n - 1 - i);
                Composite composite = listRowObject.getComposite();
                AbstractCellWidget[] abstractCellWidgetArray = listRowObject.getCellRow();
                if (composite != null) {
                    hWGManager.releaseMenuLine(composite);
                }
                if (abstractCellWidgetArray != null) {
                    this.releaseCellRowBuffer(abstractCellWidgetArray);
                }
            }
            this.currentUsedListRows.clear();
            if (this.composites != null && this.composites.length > 0) {
                this.composites[0] = null;
            }
            AbstractCellWidget[] abstractCellWidgetArray = this.cellWidgetTable[0];
            for (int i = 0; i < abstractCellWidgetArray.length; ++i) {
                abstractCellWidgetArray[i] = null;
            }
            this.noOfCells[0] = 0;
            this.pageFlipPrepared = false;
        }
        catch (Exception exception) {
            listLogCh.log(1000, "ListWidget#pageFlipStopped dump current list state: %1", (Object)this.dumpCurrentState());
            listLogCh.log(1000, "ListWidget#pageFlipStopped dump current ring buffer state: %1", (Object)ListWidget.getCurrentRingBufferState());
        }
    }

    public void notifyFocusedPosition(int n) {
        if (this.model != null) {
            ((ListModelGUI)((Object)this.model)).itemFocused(n, this.terminal.getTerminalID());
        }
        if (this.moveCursor != null) {
            this.moveCursor.updateValue();
        }
    }

    public void processModelUpdateEvent(ModelUpdateEvent modelUpdateEvent) {
        AbstractWidget.logChannelEvent.log(10000000, "ListWidget#processModelUpdateEvent received: updateEventType: %1 ", modelUpdateEvent.getUpdateType());
        if (isVisible()) {
            switch (modelUpdateEvent.getModelType()) {
                case 4:
                case 10:
                case 12:
                    switch (modelUpdateEvent.getUpdateType()) {
                        case 1:
                            selectionChanged(modelUpdateEvent.getHints());
                            break;
                        case 8:
                        case 10:
                            if (!isScrollAnimationRunning()) {
                                if (this.currentRows != getListModelLength()) {
                                    listLogCh.log(1000000, "ListWidget#processModelUpdateEvent currentRows != actualListRowLength - calling contentChanged");
                                    contentChanged(modelUpdateEvent.getHints());
                                } else {
                                    setRow(modelUpdateEvent.getClientData1());
                                }
                            }
                            break;
                        case 7:
                            addRow(modelUpdateEvent.getClientData1());
                            break;
                        case 9:
                            removeRow(modelUpdateEvent.getClientData1());
                            break;
                        case 5:
                            dimensionChanged(modelUpdateEvent.getHints());
                            break;
                        case 6:
                        case 16:
                            contentChanged(modelUpdateEvent.getHints());
                            break;
                        case 2:
                        case 12:
                        case 15:
                            AbstractWidget.logChannelEvent.log(10000000, "ListWidget#processModelUpdateEvent event: %1 received - do nothing", modelUpdateEvent.getUpdateType());
                            break;
                        case 3:
                        case 4:
                        case 11:
                        case 13:
                        case 14:
                        default:
                            AbstractWidget.logChannelEvent.log(10000, "ListWidget#processModelUpdateEvent unknown updateType: %1", modelUpdateEvent.getUpdateType());
                            break;
                    }
                    break;
                default:
                    AbstractWidget.logChannelEvent.log(10000, "ListWidget#processModelUpdateEvent unknown model type: %1", modelUpdateEvent.getModelType());
                    break;
            }
        }
    }

    protected boolean isScrollAnimationRunning() {
        AnimationController animationController = this.terminal.getAnimationController();
        return animationController.isAnimationRunning(0) || animationController.isAnimationRunning(11);
    }

    protected void removeRow(int n) {
        if (0 <= n && n < this.currentRows) {
            if (this.isParentMenuManager()) {
                ((IMenuManager)((Object)this.parent)).sizeChanged(this, false, 0);
            } else {
                this.setInvalid(true);
            }
        }
    }

    public void render(RedrawContext redrawContext) {
        ListWidget.addRingBufferLog(renderStrng);
        listLogCh.log(10000000, "ListWidget#render called");
        int n = this.terminal.getLayout().getRowHeight();
        if (this.composites != null && this.composites.length >= this.visibleRows && this.compositeDirty != null && this.compositeDirty.length >= this.visibleRows) {
            LineEngine lineEngine;
            AbstractCellWidget[] abstractCellWidgetArray;
            AbstractCellWidget abstractCellWidget;
            int n2;
            lineEngine = LineEngine.getInstance();
            if (!this.isParentMenuManager()) {
                for (n2 = 0; n2 < this.composites.length; ++n2) {
                    if (this.composites[n2] != null) {
                        this.composites[n2].clearDrawables();
                    }
                }
                this.setPaintArea(this.x, this.y, this.width, this.height, this.lineOffset, this.visibleRows, 0);
            }
            for (n2 = 0; n2 < this.visibleRows; ++n2) {
                if (this.compositeDirty[n2] && this.composites[n2] != null) {
                    abstractCellWidgetArray = this.cellWidgetTable[n2];
                    listLogCh.log(10000000, "ListWidget#renderLine currentLineDescription: %1 numberOfCells: %2", (Object)this.lineDescriptions[this.lineDescriptionIndex[n2]], (Object)this.noOfCells);
                    if (this.lineDescriptions[this.lineDescriptionIndex[n2]] != null) {
                        if (this.noOfCells[n2] > 0) {
                            lineEngine.initializeEngine(this.lineDescriptions[this.lineDescriptionIndex[n2]], this.cellWidgetTable[n2], this.noOfCells[n2], this.width);
                            lineEngine.evaluatePositions();
                            this.composites[n2].clearDrawables();
                            for (int i = 0; i < this.noOfCells[n2]; ++i) {
                                abstractCellWidget = abstractCellWidgetArray[i];
                                if (abstractCellWidget != null) {
                                    abstractCellWidget.setBounds(abstractCellWidget.getLeftPosition(), 0, abstractCellWidget.getRightPosition() - abstractCellWidget.getLeftPosition() + 1, n);
                                }
                            }
                        } else {
                            listLogCh.log(100000, "ListWidget#renderLine composite is not cleared - maybe a problem - noOfCells[%1]: %2", (long)n2, (long)this.noOfCells[n2]);
                        }
                    }
                }
                if (!(this.moveCursor == null || this.currentUsedListRows.size() != 0)) {
                    if (this.moveCursorPosition == this.lineOffset + n2) {
                        this.setCellsOnScreen(n2, false);
                        continue;
                    }
                    this.setCellsOnScreen(n2, true);
                }
            }
        }
        if (this.moveCursor != null) {
            int n3 = this.moveCursorPosition - this.lineOffset;
            if (0 <= n3 && n3 < this.visibleRowsPerPage && this.currentUsedListRows.size() == 0) {
                this.moveCursor.setBounds(0, 0, this.width, n);
                this.moveCursor.setStandardComposite(this.composites, this.compositeDirty, n3);
                this.moveCursor.setInvalid(true);
                this.moveCursor.setHighlighted(true);
            } else {
                this.moveCursor.setInvalid(false);
            }
        }
    }

    protected void afterPaint(RedrawContext redrawContext) {
        listLogCh.log(10000000, "ListWidget#afterPaint isInvalid: %1 ", this.isInvalid());
        int n = this.toolTipLine - this.lineOffset;
        if (this.isInvalid() && this.toolTipLine != -1 && 0 <= n && n < this.cellWidgetTable.length) {
            this.toolTip.showListToolTip(this.model, this.cellWidgetTable[n], this.toolTipLine, this.toolTipCursorPos, this.visibleRowsPerPage, this.y + (this.toolTipCursorPos - this.pageLine) * this.terminal.getLayout().getRowOverall());
            this.toolTip.managePaint(redrawContext);
        }
        super.afterPaint(redrawContext);
    }

    public int renderNextLine(int n, int n2, int n3, int n4) {
            ListWidget.addRingBufferLog(renderNextLineString);
            listLogCh.log(10000000, "ListWidget#renderNextLine lineNumber: %1, yCoordinate: %2, currentUsedListRowsSize: %3", (long)n, (long)n2, (long)this.currentUsedListRows.size());
            try {
                this.width = n3;
                this.height = n4;
                this.visibleRows = 1;
                if (this.composites != null && this.composites.length > 0 && this.model != null) {
                HWGManager hWGManager = this.terminal.getHWGManager();
                this.composites[0] = hWGManager.getMenuLine();
                Composite composite = this.composites[0];
                AbstractCellWidget[] abstractCellWidgetArray2 = ListWidget.getRowBuffer();
                ListRowObject listRowObject = ListWidget.getListRowObject(composite, abstractCellWidgetArray2);
                this.currentUsedListRows.add(listRowObject);
                composite.setOpacity(this.opacity);
                composite.setPosition(0, n2);
                if (((ListModelGUI)super.model).getRow(n, this.listCells)) {
                    if (this.recordSetColumn != -1) {
                        this.setScrollLineDescription(((IntegerListCell)this.listCells[this.recordSetColumn]).getValue() + this.currentSDSLineDescriptionOffset);
                    } else {
                        this.setScrollLineDescription(0 + this.currentSDSLineDescriptionOffset);
                    }
                    this.readDataRow(0, this.listCells);
                    this.setCellsOnScreen(0, true);
                    this.setStandardComposite(0, this.composites, this.compositeDirty, 0);
                } else {
                    listLogCh.log(10000, "ListWidget#renderNextLine cannot read line number: %1 try to show nothing", (long)n);
                    if (this.cellWidgetTable != null && this.cellWidgetTable.length > 0) {
                        final AbstractCellWidget[] abstractCellWidgetArray = this.cellWidgetTable[0];
                        for (int n5 = 0; n5 < abstractCellWidgetArray.length; ++n5) {
                            abstractCellWidgetArray[n5] = null;
                        }
                        this.noOfCells[0] = 0;
                    }
                }
                final AbstractCellWidget[] abstractCellWidgetArray = this.cellWidgetTable[0];
                for (int n5 = 0; n5 < abstractCellWidgetArray.length; ++n5) {
                    abstractCellWidgetArray2[n5] = abstractCellWidgetArray[n5];
                }
                this.setOnScreen(true);
                this.setCompositeDirty(0);
                }
            }
            catch (Exception exception) {
                listLogCh.log(1000, "ListWidget#renderNextLine exception occured, lineNumber: %2 currentRows: %3 cellWidgetTable[0]: %1", (Object)this.cellWidgetTable[0], (long)n, (long)this.currentRows);
                listLogCh.log(1000, "ListWidget#renderNextLine exception occured, currentUsedListRows size: %1 ", (long)this.currentUsedListRows.size(), (Throwable)exception);
                listLogCh.log(1000, "ListWidget#renderNextLine dump current list state: %1", (Object)this.dumpCurrentState());
                listLogCh.log(1000, "ListWidget#renderNextLine dump current ring buffer state: %1", (Object)ListWidget.getCurrentRingBufferState());
                int n6 = this.currentUsedListRows.size();
                for (int i = 0; i < n6; ++i) {
                    ListRowObject listRowObject = (ListRowObject)this.currentUsedListRows.get(i);
                    if (listRowObject != null) {
                        Composite composite = listRowObject.getComposite();
                        AbstractCellWidget[] abstractCellWidgetArray = listRowObject.getCellRow();
                        if (composite != null) {
                            composite.clearDrawables();
                        } else {
                            listLogCh.log(1000, "ListWidget#renderNextLine exception occured, currentComposite in currentUsedListRows line: %1 is null", (long)i);
                        }
                        if (abstractCellWidgetArray == null) {
                            listLogCh.log(1000, "ListWidget#renderNextLine exception occured, currentCellRow in currentUsedListRows line: %1 is null", (long)i);
                        }
                    } else {
                        listLogCh.log(1000, "ListWidget#renderNextLine exception occured, currentListRowObject in line: %1 is null", (long)i);
                    }
                }
            }
        return 1;
    }

    public int renderPreviousLine(int n, int n2, int n3, int n4, int n5) {
            ListWidget.addRingBufferLog(renderPrevLineString);
            listLogCh.log(10000000, "ListWidget#renderPreviousLine - lineNumber: %1, width: %2, currentUsedListRowsSize: %3", (long)n, (long)n3, (long)this.currentUsedListRows.size());
            try {
                this.width = n3;
                this.height = n4;
                this.visibleRows = 1;
                if (this.composites != null && this.composites.length > 0 && this.model != null) {
                HWGManager hWGManager = this.terminal.getHWGManager();
                this.composites[0] = hWGManager.getMenuLine();
                Composite composite = this.composites[0];
                AbstractCellWidget[] abstractCellWidgetArray2 = ListWidget.getRowBuffer();
                ListRowObject listRowObject = ListWidget.getListRowObject(composite, abstractCellWidgetArray2);
                this.currentUsedListRows.add(0, listRowObject);
                composite.setOpacity(this.opacity);
                composite.setPosition(0, n2 - n5);
                this.lineOffset = n;
                if (((ListModelGUI)super.model).getRow(n, this.listCells)) {
                    if (this.recordSetColumn != -1) {
                        IntegerListCell integerListCell = (IntegerListCell)this.listCells[this.recordSetColumn];
                        if (integerListCell != null) {
                            this.setScrollLineDescription(integerListCell.getValue() + this.currentSDSLineDescriptionOffset);
                        } else {
                            listLogCh.log(10000, "ListWidget#renderPreviousLine recordSetColumn configured, but cell is null for line: %1 and column: %2", (long)n, (long)this.recordSetColumn);
                            this.setScrollLineDescription(0 + this.currentSDSLineDescriptionOffset);
                        }
                    } else {
                        this.setScrollLineDescription(0 + this.currentSDSLineDescriptionOffset);
                    }
                    this.readDataRow(0, this.listCells);
                    this.setCellsOnScreen(0, true);
                    this.setStandardComposite(0, this.composites, this.compositeDirty, 0);
                } else {
                    listLogCh.log(10000, "ListWidget#renderPreviousLine cannot read line number: %1 try to show nothing", (long)n);
                    if (this.cellWidgetTable != null && this.cellWidgetTable.length > 0) {
                        final AbstractCellWidget[] abstractCellWidgetArray = this.cellWidgetTable[0];
                        for (int n6 = 0; n6 < abstractCellWidgetArray.length; ++n6) {
                            abstractCellWidgetArray[n6] = null;
                        }
                        this.noOfCells[0] = 0;
                    }
                }
                final AbstractCellWidget[] abstractCellWidgetArray = this.cellWidgetTable[0];
                for (int n6 = 0; n6 < abstractCellWidgetArray.length; ++n6) {
                    abstractCellWidgetArray2[n6] = abstractCellWidgetArray[n6];
                }
                this.setOnScreen(true);
                this.setCompositeDirty(0);
                }
            }
            catch (Exception exception) {
                listLogCh.log(1000, "ListWidget#renderPreviousLine exception occured, lineNumber: %2 currentRows: %3 cellWidgetTable[0]: %1", (Object)this.cellWidgetTable[0], (long)n, (long)this.currentRows);
                listLogCh.log(1000, "ListWidget#renderPreviousLine exception occured, currentUsedRowsListRows size: %1 ", (long)this.currentUsedListRows.size(), (Throwable)exception);
                listLogCh.log(1000, "ListWidget#renderPreviousLine dump current list state: %1", (Object)this.dumpCurrentState());
                listLogCh.log(1000, "ListWidget#renderPreviousLine dump current ring buffer state: %1", (Object)ListWidget.getCurrentRingBufferState());
                final int n7 = this.currentUsedListRows.size();
                for (int i = 0; i < n7; ++i) {
                    ListRowObject listRowObject = (ListRowObject)this.currentUsedListRows.get(i);
                    if (listRowObject != null) {
                        Composite composite = listRowObject.getComposite();
                        AbstractCellWidget[] abstractCellWidgetArray = listRowObject.getCellRow();
                        if (composite != null) {
                            composite.clearDrawables();
                        } else {
                            listLogCh.log(1000, "ListWidget#renderPreviousLine exception occured, currentComposite in currentUsedListRows line: %1 is null", (long)i);
                        }
                        if (abstractCellWidgetArray == null) {
                            listLogCh.log(1000, "ListWidget#renderPreviousLine exception occured, currentCellRow in currentUsedListRows line: %1 is null", (long)i);
                        }
                    } else {
                        listLogCh.log(1000, "ListWidget#renderPreviousLine exception occured, currentListRowObject in line: %1 is null", (long)i);
                    }
                }
            }
        return 1;
    }

    private void setScrollLineDescription(int n) {
        listLogCh.log(10000000, "ListWidget#setScrollLineDescription called: row 0 index: %1 ", (long)n);
        int n2 = -1;
        if (this.lineDescriptions != null && n < this.lineDescriptions.length && n2 != n) {
            this.lineDescriptionIndex[0] = n;
            if (this.cellWidgetTable != null && this.cellWidgetTable.length > 0) {
                AbstractCellWidget[] abstractCellWidgetArray = this.cellWidgetTable[0];
                for (int i = 0; i < abstractCellWidgetArray.length; ++i) {
                    abstractCellWidgetArray[i] = null;
                }
            }
            this.assignCells(0);
        } else {
            listLogCh.log(10000, "ListWidget#setScrollLineDescription index out of range %1", (long)n);
        }
    }

    public void releaseStaticComposites() {
        super.releaseStaticComposites();
        for (int i = 0; i < this.visibleRowsPerPage; ++i) {
            this.releaseCells(i);
        }
    }

    public int releasePreviousLine(int n) {
            ListWidget.addRingBufferLog(releasePrevLineString);
            listLogCh.log(10000000, "ListWidget#releasePreviousLine lineNumber: %1", (long)n);
            ListRowObject listRowObject = null;
            try {
                if (this.composites != null && this.composites.length > 0) {
                if (this.currentUsedListRows.size() > 0) {
                    listRowObject = (ListRowObject)this.currentUsedListRows.remove(0);
                    if (this.terminal.getHWGManager().releaseMenuLine(listRowObject.getComposite())) {
                        listLogCh.log(1000, "ListWidget#releasePreviousLine dump current list state: %1", (Object)this.dumpCurrentState());
                        listLogCh.log(1000, "ListWidget#releasePreviousLine error occured while release line - dumping ringbuffer: %1", (Object)ListWidget.getCurrentRingBufferState());
                    }
                    ++this.lineOffset;
                    final AbstractCellWidget[] abstractCellWidgetArray = listRowObject.getCellRow();
                    if (abstractCellWidgetArray != null) {
                        this.releaseCellRowBuffer(abstractCellWidgetArray);
                    } else {
                        listLogCh.log(10000, "ListWidget#releasePreviousLine current cell row was null - problems may occur");
                    }
                    ListWidget.releaseListRowObject(listRowObject);
                } else {
                    listLogCh.log(10000, "ListWidget#releasePreviousLine exception would have been thrown - currentUsedListRows is null");
                }
                }
            }
            catch (Exception exception) {
                listLogCh.log(1000, "ListWidget#releasePreviousLine exception occured, lineNumber: %2 currentRows: %3 cellWidgetTable[0]: %1", (Object)this.cellWidgetTable[0], (long)n, (long)this.currentRows);
                listLogCh.log(1000, "ListWidget#releasePreviousLine exception occured, currentUsedRowsListRows size: %1 ", (long)this.currentUsedListRows.size(), (Throwable)exception);
                listLogCh.log(1000, "ListWidget#releasePreviousLine dump current list state: %1", (Object)this.dumpCurrentState());
                listLogCh.log(1000, "ListWidget#releasePreviousLine dump current ring buffer state: %1", (Object)ListWidget.getCurrentRingBufferState());
                final int n2 = this.currentUsedListRows.size();
                int n4;
                for (n4 = 0; n4 < n2; ++n4) {
                    ListRowObject listRowObject2 = (ListRowObject)this.currentUsedListRows.get(n4);
                    this.cleanUpAfterException(listRowObject2);
                }
                if (this.composites[0] != null) {
                    this.composites[0].clearDrawables();
                }
                listLogCh.log(10000, "ListWidget#releasePreviousLine exception occured, currentListRow: %1 ", (Object)listRowObject);
                this.cleanUpAfterException(listRowObject);
                n4 = this.children.size();
                int n3;
                for (n3 = 0; n3 < n4; ++n3) {
                    AbstractWidget abstractWidget = (AbstractWidget)this.children.get(0);
                    if (!(abstractWidget == null || abstractWidget == this.moveCursor || !(abstractWidget instanceof AbstractCellWidget))) {
                        listLogCh.log(10000, "ListWidget#releasePreviousLine after cleanUp there are still cells as children present: %1 ", (Object)abstractWidget);
                        this.remove(abstractWidget);
                    }
                }
                for (n3 = 0; n3 < this.cellWidgetTable.length; ++n3) {
                    for (int i = 0; i < this.cellWidgetTable[0].length; ++i) {
                        this.cellWidgetTable[n3][i] = null;
                    }
                }
            }
        final AbstractCellWidget[] abstractCellWidgetArray = this.cellWidgetTable[0];
        for (int n2 = 0; n2 < abstractCellWidgetArray.length; ++n2) {
            abstractCellWidgetArray[n2] = null;
        }
        this.noOfCells[0] = 0;
        return 1;
    }

    public int releaseNextLine(int n) {
        {
            ListWidget.addRingBufferLog(releaseNextLineString);
            listLogCh.log(10000000, "ListWidget#releaseNextLine - lineNumber: %1, currentUsedListRowsSize: %2", (long)n, (long)this.currentUsedListRows.size());
            int n2 = -1;
            ListRowObject listRowObject = null;
            try {
                if (this.composites != null && this.composites.length > 0) {
                    n2 = this.currentUsedListRows.size() - 1;
                    listRowObject = (ListRowObject)this.currentUsedListRows.remove(n2);
                    if (this.terminal.getHWGManager().releaseMenuLine(listRowObject.getComposite())) {
                        listLogCh.log(1000, "ListWidget#releaseNextLine dump current list state: %1", (Object)this.dumpCurrentState());
                        listLogCh.log(1000, "ListWidget#releaseNextLine error occured while release line - dumping ringbuffer: %1", (Object)ListWidget.getCurrentRingBufferState());
                    }
                    final AbstractCellWidget[] abstractCellWidgetArray = listRowObject.getCellRow();
                    if (abstractCellWidgetArray != null) {
                        this.releaseCellRowBuffer(abstractCellWidgetArray);
                    } else {
                        listLogCh.log(10000, "ListWidget#releaseNextLine current cell row was null - problems may occur");
                    }
                    ListWidget.releaseListRowObject(listRowObject);
                }
            }
            catch (Exception exception) {
                listLogCh.log(1000, "ListWidget#releaseNextLine exception occured, lineNumber: %2 currentRows: %3 cellWidgetTable[0]: %1", (Object)this.cellWidgetTable[0], (long)n, (long)this.currentRows);
                listLogCh.log(1000, "ListWidget#releaseNextLine exception occured, currentUsedRowsListRows size: %1 ", (long)this.currentUsedListRows.size(), (Throwable)exception);
                listLogCh.log(1000, "ListWidget#releaseNextLine dump current list state: %1", (Object)this.dumpCurrentState());
                listLogCh.log(1000, "ListWidget#releaseNextLine dump current ring buffer state: %1", (Object)ListWidget.getCurrentRingBufferState());
                int n4 = this.currentUsedListRows.size();
                int n3;
                for (n3 = 0; n3 < n4; ++n3) {
                    ListRowObject listRowObject2 = (ListRowObject)this.currentUsedListRows.get(n3);
                    this.cleanUpAfterException(listRowObject2);
                }
                if (this.composites[0] != null) {
                    this.composites[0].clearDrawables();
                }
                listLogCh.log(10000, "ListWidget#releaseNextLine exception occured, currentListRow: %1 ", (Object)listRowObject);
                this.cleanUpAfterException(listRowObject);
                n3 = this.children.size();
                for (int i = 0; i < n3; ++i) {
                    AbstractWidget abstractWidget = (AbstractWidget)this.children.get(i);
                    if (!(abstractWidget == this.moveCursor || !(abstractWidget instanceof AbstractCellWidget))) {
                        listLogCh.log(10000, "ListWidget#releaseNextLine after cleanUp there are still cells as children present: %1 ", (Object)abstractWidget);
                        this.remove(abstractWidget);
                    }
                }
            }
        }
        return 1;
    }

    private void cleanUpAfterException(ListRowObject listRowObject) {
        if (listRowObject != null) {
            Composite composite = listRowObject.getComposite();
            AbstractCellWidget[] abstractCellWidgetArray = listRowObject.getCellRow();
            if (composite != null) {
                composite.clearDrawables();
            } else {
                listLogCh.log(1000, "ListWidget#cleanUpAfterException exception occured, currentComposite in currentUsedListRows is null");
            }
            listLogCh.log(1000, "ListWidget#cleanUpAfterException exception occured, currentCellRow is: %1", (Object)abstractCellWidgetArray);
            if (abstractCellWidgetArray != null) {
                AbstractCellWidget abstractCellWidget;
                for (int i = 0; i < abstractCellWidgetArray.length; ++i) {
                    if (!(abstractCellWidgetArray[i] == null || (abstractCellWidget = abstractCellWidgetArray[i]) == null)) {
                        this.remove(abstractCellWidget);
                        abstractCellWidgetArray[i] = null;
                    }
                }
            } else {
                listLogCh.log(1000, "ListWidget#cleanUpAfterException exception occured, currentCellRow in currentUsedListRows is null");
            }
        } else {
            listLogCh.log(1000, "ListWidget#cleanUpAfterException exception occured, currentListRowObject is null");
        }
    }

    private void releaseCellRowBuffer(AbstractCellWidget[] abstractCellWidgetArr) {
        AbstractCellFactory cellFactory;
        AbstractCellWidget abstractCellWidget;
        cellFactory = this.terminal.getCellFactory();
        for (int i = 0; i < abstractCellWidgetArr.length; i++) {
            if (abstractCellWidgetArr[i] != null && (abstractCellWidget = abstractCellWidgetArr[i]) != null) {
                remove(abstractCellWidget);
                cellFactory.releaseCell(abstractCellWidget);
                abstractCellWidgetArr[i] = null;
            }
        }
        releaseRowBuffer(abstractCellWidgetArr);
    }

    protected void setLineDescriptions(LineDescription[] lineDescriptionArray) {
        listLogCh.log(10000, "ListWidget#setLineDescriptions called with normal LineDescription. It must be called with a ListLineDescription[]");
    }

    protected void contentChanged(int n) {
        if (this.model != null) {
            boolean bl = false;
            int n2 = this.getListModelMaxRows();
            if (n2 != this.maxRows) {
                bl = true;
                this.maxRows = n2;
            }
            this.readSelection();
            if (this.isParentMenuManager()) {
                ((IMenuManager)((Object)this.parent)).sizeChanged(this, bl, n);
            } else if (this.parent instanceof ISpellerRenderer) {
                ((ISpellerRenderer)((Object)this.parent)).listSizeChanged(this);
            } else {
                this.setInvalid(true);
            }
        }
    }

    private void dimensionChanged(int n) {
        this.maxRows = this.getListModelMaxRows();
        this.readSelection();
        if (this.isParentMenuManager()) {
            ((IMenuManager)((Object)this.parent)).sizeChanged(this, true, n);
        } else {
            this.setInvalid(true);
        }
    }

    private int getListModelMaxRows() {
        if (this.model != null) {
            return ((ListModelGUI)((Object)this.model)).getMaxRows();
        }
        listLogCh.log(10000, "ListWidget#getListModelMaxRows no model present, cannot get current length, returning 0");
        return 0;
    }

    private void readData() {
        if (this.visibleRows > 0) {
            int n = this.getListModelLength();
            if (n != this.currentRows) {
                listLogCh.log(100000, "ListWidget#readData currentRows: %1 is not equal actual list model length: %2 - errors could occur", (long)this.currentRows, (long)n);
            }
            for (int i = 0; i < this.visibleRows; ++i) {
                if (n > this.lineOffset + i) {
                    if (((ListModelGUI)((Object)this.model)).getRow(this.lineOffset + i, this.listCells)) {
                        this.readDataRow(i, this.listCells);
                        continue;
                    }
                    listLogCh.log(10000, "ListWidget#readData cannot read line number: %1 try to show nothing", (long)(this.lineOffset + i));
                    continue;
                }
                listLogCh.log(10000, "ListWidget#readData There's no line %1 in the model", (long)(this.lineOffset + i));
            }
        }
    }

    protected void readDataRow(int n, ListCell[] listCellArray) {
        if (listCellArray != null) {
            AbstractCellWidget abstractCellWidget = null;
            ListLineDescription listLineDescription = (ListLineDescription)this.lineDescriptions[this.lineDescriptionIndex[n]];
            try {
                int[] nArray = null;
                int n2 = -1;
                int n3 = 0;
                int n4 = 0;
                int n5 = 0;
                int n6 = 0;
                if (this.noOfCells[n] == 0) {
                    listLogCh.log(100000, "ListWidget#readDataRow row: %1; noOfCells[%1]: %2 ", (long)n, (long)this.noOfCells[n]);
                }
                for (int i = 0; i < this.noOfCells[n]; ++i) {
                    abstractCellWidget = this.cellWidgetTable[n][i];
                    abstractCellWidget.screenFactory = this.screenFactory;
                    abstractCellWidget.terminal = this.terminal;
                    if (this.enabledColumn != -1) {
                        boolean bl = ((IntegerListCell)listCellArray[this.enabledColumn]).getValue() > 0;
                        this.rowEnabled[n] = bl;
                        abstractCellWidget.setEnabled(bl);
                    }
                    n2 = listLineDescription.columnMapping[i];
                    ChoiceLabelCellWidget choiceLabelCellWidget;
                    switch (listLineDescription.cellTypes[i]) {
                        case 1: {
                            if (n2 != -1) {
                                if (((ListModelGUI)((Object)this.model)).getColumnType(n2).equals(de.audi.atip.hmi.model.TextListCell.class)) {
                                    ((LabelCellWidget)abstractCellWidget).setText(((TextListCell)listCellArray[n2]).getText());
                                    break;
                                }
                                ((LabelCellWidget)abstractCellWidget).setText(Integer.toString(((IntegerListCell)listCellArray[n2]).getValue()));
                                break;
                            }
                            if (n3 < listLineDescription.labelIndices.length) {
                                n5 = listLineDescription.labelIndices[n3];
                                if (this.labelData != null && n5 < this.labelData.length) {
                                    ((LabelCellWidget)abstractCellWidget).setTextId(this.labelData[n5]);
                                    ++n3;
                                    break;
                                }
                                if (this.labelData != null) {
                                    listLogCh.log(10000, "ListWidget#readDataRow index out of bounds, currentIndex: %2  labelData.length: %3\n%1", (Object)listLineDescription.toString(), (long)n5, (long)this.labelData.length);
                                    break;
                                }
                                listLogCh.log(10000, "ListWidget#readDataRow no labelData, currentIndex: %2  \n%1", (Object)listLineDescription.toString(), (long)n5);
                                break;
                            }
                            listLogCh.log(10000, "ListWidget#readDataRow index out of bounds, labelCellCounter: %2  currentLineDescription.labelIndices.length: %3\n%1", (Object)listLineDescription.toString(), (long)n3, (long)listLineDescription.labelIndices.length);
                            break;
                        }
                        case 2: {
                            choiceLabelCellWidget = (ChoiceLabelCellWidget)abstractCellWidget;
                            choiceLabelCellWidget.setContent(this.labelData);
                            choiceLabelCellWidget.setWidthBehaviour(true);
                            if (!(n2 == -1)) {
                                n6 = listLineDescription.labelIndices[n3];
                                choiceLabelCellWidget.setRange(n6, listLineDescription.bitmapIndicesLLD[n4]);
                                choiceLabelCellWidget.setValue(((IntegerListCell)listCellArray[n2]).getValue() + n6);
                                ++n3;
                                ++n4;
                            }
                            break;
                        }
                        case 9: {
                            ((ImageCellWidget)abstractCellWidget).setProcessStateChange(true);
                        }
                        case 3: {
                            ImageCellWidget imageCellWidget;
                            if (n2 != -1) {
                                if (((ListModelGUI)((Object)this.model)).getColumnType(n2).equals(de.audi.atip.hmi.model.TextListCell.class)) {
                                    ((ImageCellWidget)abstractCellWidget).setBitmapPath(((TextListCell)listCellArray[n2]).getText());
                                    break;
                                }
                                ((ImageCellWidget)abstractCellWidget).setBitmapID(((IntegerListCell)listCellArray[n2]).getValue());
                                break;
                            }
                            if (n4 < listLineDescription.bitmapIndicesLLD.length) {
                                n5 = listLineDescription.bitmapIndicesLLD[n4];
                                if (this.bitmapIndices != null && n5 < this.bitmapIndices.length) {
                                    imageCellWidget = (ImageCellWidget)abstractCellWidget;
                                    imageCellWidget.setBitmaps(this.bitmapIndices);
                                    imageCellWidget.setValue(n5);
                                    ++n4;
                                    break;
                                }
                                listLogCh.log(10000, "ListWidget#readDataRow index out of bounds, currentIndex: %2\n%1", (Object)listLineDescription.toString(), (long)n5);
                                break;
                            }
                            listLogCh.log(10000, "ListWidget#readDataRow index out of bounds, bitmapCellCounter: %2 currentLineDescription.bitmapIndices.length: %3\n%1", (Object)listLineDescription.toString(), (long)n4, (long)listLineDescription.bitmapIndicesLLD.length);
                            break;
                        }
                        case 12:
                            ChoiceImageCellWidget choiceImageCellWidget2 = (ChoiceImageCellWidget)abstractCellWidget;
                            choiceImageCellWidget2.setProcessStateChange(true);
                            choiceImageCellWidget2.setBitmaps(this.bitmapIndices);
                            choiceImageCellWidget2.setWidthBehaviour(true);
                            if (!(n2 == -1)) {
                                n6 = listLineDescription.bitmapIndicesLLD[n4];
                                choiceImageCellWidget2.setRange(n6, listLineDescription.labelIndices[n3] << 2);
                                choiceImageCellWidget2.setValue((((IntegerListCell)listCellArray[n2]).getValue() << 2) + n6);
                                ++n4;
                                ++n3;
                            }
                            break;
                        case 4:
                            ChoiceImageCellWidget choiceImageCellWidget = (ChoiceImageCellWidget)abstractCellWidget;
                            choiceImageCellWidget.setBitmaps(this.bitmapIndices);
                            choiceImageCellWidget.setWidthBehaviour(true);
                            if (!(n2 == -1)) {
                                n6 = listLineDescription.bitmapIndicesLLD[n4];
                                choiceImageCellWidget.setRange(n6, listLineDescription.labelIndices[n3]);
                                choiceImageCellWidget.setValue(((IntegerListCell)listCellArray[n2]).getValue() + n6);
                                ++n4;
                                ++n3;
                            }
                            break;
                        case 10: {
                            if (n2 != -1) {
                                final IconCell iconCell = (IconCell)listCellArray[n2];
                                if (iconCell != null) {
                                    ((ImageLabelCellWidget)abstractCellWidget).initializeFromIconCell(iconCell);
                                }
                            }
                            break;
                        }
                        case 5: {
                            if (!(n2 == -1)) {
                                ((AbstractCheckBoxCellWidget)abstractCellWidget).setValue(((IntegerListCell)listCellArray[n2]).getValue());
                            }
                            break;
                        }
                        default: {
                            listLogCh.log(10000, "ListWidget#readDataRow cell type not supported by ListWidget, type: %1 ", (long)listLineDescription.cellTypes[i]);
                        }
                    }
                    nArray = listLineDescription.alignment[i];
                    abstractCellWidget.setAlignment(nArray[0], nArray[1], nArray[2], nArray[3]);
                }
                this.setRowDirty(n);
            }
            catch (Exception exception) {
                if (listLineDescription == null) {
                    listLogCh.log(1000, "ListWidget#readDataRow current line description is null, recordSetColumn: %2, row: %3\n%1", (Object)this.model.toString(), (long)this.recordSetColumn, (long)n);
                }
                else {
                    listLogCh.log(1000, "ListWidget#readDataRow line description: %1  row: %3\nListModel: %2", (Object)listLineDescription, (Object)this.model.toString(), (long)n, (Throwable)exception);
                }
            }
        }
    }

    protected void selectionChanged(int n) {
        int n2 = this.selectedLine;
        this.readSelection();
        listLogCh.log(10000000, "ListWidget#selectionChanged previousSelection: %1 currentSelection: %2 ", (long)n2, (long)this.selectedLine);
        if (this.isParentMenuManager()) {
            ((IMenuManager)((Object)this.parent)).selectionChanged(this, this.selectedLine, n);
        }
    }

    public int getSelected() {
        return this.selectedLine;
    }

    protected void readSelection() {
        if (this.model != null) {
            this.selectedLine = ((ListModelGUI)((Object)this.model)).getSelected();
        } else {
            listLogCh.log(10000, "ListWidget#getSelected no model present, cannot get current selection, returning NONE");
            this.selectedLine = -1;
        }
    }

    public void setOpacity(final float opacity) {
        super.setOpacity(opacity);
        if (this.currentUsedListRows != null) {
            for (int size = this.currentUsedListRows.size(), i = 0; i < size; ++i) {
                ((ListRowObject)this.currentUsedListRows.get(i)).getComposite().setOpacity(opacity);
            }
        }
        if (this.toolTip != null) {
            this.toolTip.setOpacity(opacity);
        }
    }

    private static AbstractCellWidget[] getRowBuffer() {
        AbstractCellWidget[] array = null;
        final int size = ListWidget.cellRowPool.size();
        if (size > 0) {
            array = (AbstractCellWidget[])(Object)ListWidget.cellRowPool.remove(size - 1);
        }
        else {
            array = new AbstractCellWidget[12];
        }
        return array;
    }

    private static void releaseRowBuffer(AbstractCellWidget[] abstractCellWidgetArray) {
        cellRowPool.add(abstractCellWidgetArray);
    }

    public void showToolTip(final int toolTipLine, final int toolTipCursorPos, final boolean b) {
        ListWidget.listLogCh.log(10000000, "ListWidget#showTooltip itemline: %1, cursorPos: %2 ", toolTipLine, toolTipCursorPos);
        ListWidget.listLogCh.log(10000000, "ListWidget#showTooltip show: %1, isInvalid: %2 ", b, this.isInvalid());
        if (this.toolTip != null) {
            if (b) {
                this.toolTipLine = toolTipLine;
                this.toolTipCursorPos = toolTipCursorPos;
                if (!this.isInvalid()) {
                    final int n = this.toolTipLine - super.lineOffset;
                    if (0 <= n && n < super.cellWidgetTable.length) {
                        this.toolTip.showListToolTip(super.model, super.cellWidgetTable[n], this.toolTipLine, this.toolTipCursorPos, super.visibleRowsPerPage, super.y + (this.toolTipCursorPos - super.pageLine) * super.terminal.getLayout().getRowOverall());
                    }
                }
            }
            else {
                this.toolTipLine = this.toolTipCursorPos = -1;
                this.toolTip.hide(super.model);
            }
        }
    }

    public boolean supportsToolTip() {
        return this.toolTip != null;
    }

    public void setToolTip(ToolTipWidget toolTipWidget) {
        this.toolTip = toolTipWidget;
        this.add(toolTipWidget);
    }

    public void setSDSMode(boolean bl) {
        this.currentSDSLineDescriptionOffset = bl ? this.sdsLineDescriptionOffset : 0;
    }

    public void setSDSLineDescriptionOffset(int n) {
        this.sdsLineDescriptionOffset = n;
    }

    public boolean isEnumerable(int n) {
        return true;
    }

    public String dumpCurrentState() {
        StringBuffer stringBuffer = new StringBuffer(50);
        stringBuffer.append("CurrentState of list:\n");
        int n = this.currentUsedListRows.size();
        stringBuffer.append("  number of currentUsedListRowsSize: ").append(n).append('\n');
        for (int i = 0; i < n; ++i) {
            ListRowObject listRowObject = (ListRowObject)this.currentUsedListRows.get(i);
            AbstractCellWidget[] abstractCellWidgetArray = listRowObject.getCellRow();
            Composite composite = listRowObject.getComposite();
            stringBuffer.append("  ").append(i).append(" composite: ").append(composite).append(" ; rowBuffer: ").append(abstractCellWidgetArray).append('\n');
            Drawable[] drawableArray = composite.getAllDrawables();
            int n2;
            for (n2 = 0; n2 < drawableArray.length; ++n2) {
                stringBuffer.append("     composite content: ").append(drawableArray[n2]).append('\n');
            }
            for (n2 = 0; n2 < abstractCellWidgetArray.length; ++n2) {
                if (abstractCellWidgetArray[n2] != null) {
                    stringBuffer.append("     currentRowBuffer content: ").append(abstractCellWidgetArray[n2]).append('\n');
                }
            }
        }
        return stringBuffer.toString();
    }

    private static ListRowObject getListRowObject(final Composite composite, final AbstractCellWidget[] array) {
        ListRowObject listRowObject = null;
        final int size = ListWidget.rowObjects.size();
        if (size > 0) {
            listRowObject = (ListRowObject)ListWidget.rowObjects.remove(size - 1);
        }
        else {
            listRowObject = new ListRowObject();
        }
        listRowObject.setRowContent(composite, array);
        return listRowObject;
    }

    private static void releaseListRowObject(ListRowObject listRowObject) {
        listRowObject.setRowContent(null, null);
        rowObjects.add(listRowObject);
    }

    protected static void addRingBufferLog(String string) {
        if (ringBuffer.size() >= 50) {
            ringBuffer.remove(0);
        }
        ringBuffer.add(string);
    }

    private static String getCurrentRingBufferState() {
        final StringBuffer sb = new StringBuffer(150);
        sb.append(" (last 50 pageflip related method calls):\n");
        for (int size = ListWidget.ringBuffer.size(), i = 0; i < size; ++i) {
            sb.append("  ").append(i).append(". ").append((String)ListWidget.ringBuffer.get(i)).append('\n');
        }
        return sb.toString();
    }

    public void cellChanged(AbstractCellWidget abstractCellWidget) {
        if (abstractCellWidget == this.moveCursor && !this.isScrollAnimationRunning()) {
            int n = this.moveCursorPosition - this.lineOffset;
            if (n >= 0) {
                this.setCompositeDirty(n);
            }
        } else {
            listLogCh.log(10000000, "ListWidget#cellChanged is not called by the move cursor but by: %1", (Object)abstractCellWidget);
        }
    }

    public int[] getTextMaxDimension() {
        int[] nArray = new int[4];
        Layout layout = this.terminal.getLayout();
        int n = layout.getDistance(26);
        int n2 = layout.getDistance(27);
        int n3 = layout.getDistance(30);
        nArray[0] = -1;
        nArray[1] = this.width;
        nArray[2] = -1;
        nArray[3] = this.height;
        if (this.parent != null && this.parent instanceof IMenuManager) {
            nArray[0] = n;
            nArray[1] = this.parent.getWidth() - n2 + n3;
        }
        return nArray;
    }

    private static class ListRowObject {
        private Composite composite = null;
        private AbstractCellWidget[] cellRow = null;

        private ListRowObject() {
        }

        public void setRowContent(Composite composite, AbstractCellWidget[] abstractCellWidgetArray) {
            this.composite = composite;
            this.cellRow = abstractCellWidgetArray;
        }

        public Composite getComposite() {
            return this.composite;
        }

        public AbstractCellWidget[] getCellRow() {
            return this.cellRow;
        }
    }
}

