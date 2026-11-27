/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view.combi;

import de.audi.atip.hmi.combi.CombiElementBank;
import de.audi.atip.hmi.combi.CombiTextElement;
import de.audi.atip.hmi.event.KeyEvent;
import de.audi.atip.hmi.event.ModelUpdateEvent;
import de.audi.atip.hmi.event.WheelButtonEvent;
import de.audi.atip.hmi.model.HMIModel;
import de.audi.atip.hmi.modelaccess.ButtonModelGUI;
import de.audi.atip.hmi.modelaccess.SlidingListModelGUI;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.MenuItem;
import de.audi.tghu.hmi.view.combi.AbstractCombiMenu;
import de.audi.tghu.hmi.view.combi.CombiList;
import de.audi.tghu.hmi.view.combi.CombiUtil;
import de.audi.tghu.hmi.view.combi.CombiWidget;
import de.audi.tghu.hmi.view.combi.FastScrollManager;

public class CombiMenuInfinite
extends AbstractCombiMenu {
    private int firstListLine = 0;
    private int listMenuItemIndex = 0;
    private int separatorIndex = -1;
    private boolean separatorVisible = false;
    private boolean locked = false;
    private int clicksToProcess = 0;
    private int directionToProcess = 0;
    private FastScrollManager fastScrollManager = null;
    private int fastScrollModelID = -1;
    private int prevCtxRows;
    private int currentCtxRows;
    private int nextCtxRows;
    private boolean prevCtxEOL;
    private boolean currentCtxEOL;
    private boolean nextCtxEOL;
    private int modelCursorPosition;
    private int selectedModelLine;

    public CombiMenuInfinite() {
        this.notifyFocusedLine = true;
    }

    public void connected(HMITerminalImpl hMITerminalImpl, AbstractScreenFactory abstractScreenFactory, boolean bl) {
        CombiUtil.getLogChannel().log(10000000, "CombiMenuInfinite#connected menu items size: %2, reinit: %1", bl, (long)this.menuItems.size());
        this.initConnect(hMITerminalImpl, abstractScreenFactory);
        if (this.model == null) {
            CombiUtil.getLogChannel().log(10000, "MenuWidgetInfinite#connected no model present model is: %1", (Object)this.model);
            this.separator.connected(hMITerminalImpl, abstractScreenFactory, bl);
            return;
        }
        if (this.fastScrollModelID != -1 && this.fastScrollManager == null) {
            HMIModel hMIModel = AbstractWidget.hmiService.getModel(this.fastScrollModelID);
            if (hMIModel != null && hMIModel.getModelType() == 1) {
                this.fastScrollManager = new FastScrollManager(CombiUtil.getLogChannel(), (SlidingListModelGUI)((Object)this.model), (ButtonModelGUI)((Object)hMIModel), 3, 25);
            } else {
                CombiUtil.getLogChannel().log(10000000, "CombiMenuInfinite#connected() - fastScrollTriggerModel %1 (id: %2) could not be resolved!", (Object)hMIModel, (long)this.fastScrollModelID);
            }
        }
        this.refreshModelData();
        this.resetMenuItemsHighlighting();
        int n2 = this.menuItems.size();
        int n;
        for (n = 0; n < n2; ++n) {
            ((MenuItem)this.menuItems.get(n)).setVisibleRowsPerPage(4);
            ((MenuItem)this.menuItems.get(n)).connected(hMITerminalImpl, abstractScreenFactory, bl);
        }
        if (this.separator != null) {
            this.separator.connected(hMITerminalImpl, abstractScreenFactory, bl);
        }
        if (this.cursorBar != null) {
            this.cursorBar.setLineNumbers(4);
            this.cursorBar.connected(hMITerminalImpl, abstractScreenFactory, bl);
            this.cursorBarWidth = this.cursorBar.getCursorWidth();
            hMITerminalImpl.getHWGManager().setMenuClipping(this.x + this.cursorBarWidth, 100.0f, 365.0f, 250, this.getParentContainerCompositeID());
            this.initializeArrays();
            this.refreshDisplayLineList();
            if (this.noOfDisplayLines > 0) {
                if (bl) {
                    this.arrayStart = 0;
                    this.currPos = 0;
                } else {
                    this.currPos = this.modelCursorPosition;
                }
                if (this.prevCtxRows == 0 && this.prevCtxEOL) {
                    this.arrayStart = 0;
                } else {
                    this.setArrayStartOnListStart();
                }
                this.keepCursorPosValid();
                if (this.cursorMode == 1) {
                    this.getMenuItem(this.arrayStart + this.currPos).setHighlighted(this.getMenuItemLine(this.arrayStart + this.currPos));
                } else {
                    n = this.selectedModelLine;
                    if (0 <= n && n < this.arrayStart - this.firstListLine + 4) {
                        this.getMenuItem(this.firstListLine).setHighlighted(n);
                    }
                }
                this.updateFocusedDisplayLine();
            } else {
                this.focusedDisplayLine = 0;
                this.arrayStart = 0;
                this.currPos = 0;
            }
            this.updateCursorBar();
            this.setPaintArea();
            this.setInvalid(true);
            this.locked = false;
            this.setConnected(true);
        }
    }

    private void initializeArrays() {
        super.maxNumberOfRows = 1;
        for (int size = super.menuItems.size(), i = 0; i < size; ++i) {
            super.maxNumberOfRows += ((MenuItem)super.menuItems.get(i)).getMaxNumberOfRows();
        }
        if (super.displayLines == null || super.displayLines.length < super.maxNumberOfRows) {
            super.displayLines = new int[super.maxNumberOfRows];
        }
    }

    private void refreshDisplayLineList() {
        if (this.separatorAdded) {
            this.menuItems.remove(this.separator);
            this.separatorAdded = false;
            this.separatorIndex = -1;
        }
        this.noOfDisplayLines = 0;
        int n = 0;
        int n2 = this.menuItems.size();
        for (int i = n; i < n2; ++i) {
            MenuItem menuItem = (MenuItem)this.menuItems.get(i);
            boolean bl = menuItem instanceof CombiList;
            int n4 = menuItem.getNumberOfRows();
            int n3 = menuItem.getMaxNumberOfRows();
            if (n4 > n3) {
                AbstractWidget.logChannel.log(10000, "CombiMenu#refreshDisplayLineList maxRows: %1 are smaller than current length of list: %2", (long)n3, (long)n4);
                n4 = n3;
            }
            if (menuItem.isVisible()) {
                if (bl) {
                    this.firstListLine = this.noOfDisplayLines;
                    this.listMenuItemIndex = i;
                }
                for (int j = 0; j < n4; ++j) {
                    this.displayLines[this.noOfDisplayLines] = i * 10000 + j;
                    ++this.noOfDisplayLines;
                }
            }
        }
        this.menuItems.add(this.separator);
        this.separatorAdded = true;
        this.displayLines[this.noOfDisplayLines] = n2 * 10000;
        this.separatorIndex = n2;
        ++this.noOfDisplayLines;
    }

    private void setArrayStartOnListStart() {
        int n = this.currentCtxRows;
        if (n > 0) {
            this.arrayStart = this.firstListLine;
        } else {
            this.arrayStart = 0;
        }
    }

    private void keepCursorPosValid() {
        int n = this.currentCtxRows;
        if (this.arrayStart == this.firstListLine) {
            if (n == 0) {
                this.arrayStart = 0;
                this.currPos = 0;
            } else if (this.currPos > n - 1) {
                this.currPos = n - 1;
            }
        } else if (this.currPos > this.firstListLine + n - 1) {
            this.currPos = this.firstListLine + n - 1;
        }
        if (this.currPos < 0) {
            CombiUtil.getLogChannel().log(1000000, "CombiMenuWidgetInfinite#keepCursorPosValid availableRows on current page is %1, firstListLine is %2", (long)n, (long)this.firstListLine);
            this.currPos = 0;
        }
    }

    protected void setPaintArea() {
        MenuItem menuItem = null;
        int n2 = 0;
        int n3 = -1;
        this.separatorVisible = false;
        int n4 = this.menuItems.size();
        int n;
        for (n = 0; n < n4; ++n) {
            menuItem = (MenuItem)this.menuItems.get(n);
            menuItem.setOnScreen(false);
            menuItem.releaseStaticComposites();
        }
        n = 0;
        if (this.arrayStart + 4 > this.noOfDisplayLines) {
            n = this.noOfDisplayLines - this.arrayStart;
        }
        else {
            n = 4;
        }
        int i = n;
        int n5 = 0;
        int n6 = 0;
        int n7 = 0;
        int n8 = 0;
        int n9 = 0;
        int n10 = this.x + this.cursorBarWidth;
        for (; i > 0 && !this.separatorVisible; i -= n8) {
            n2 = this.displayLines[this.arrayStart + n - i] / 10000;
            if (n3 >= 0 && n2 == n3) {
                if (!this.isListShort()) {
                    n2 = this.separatorIndex;
                } else {
                    break;
                }
            }
            menuItem = (MenuItem)this.menuItems.get(n2);
            if (n2 == this.listMenuItemIndex) {
                n5 = 0;
                n6 = this.currentCtxRows;
            } else if (n2 == this.separatorIndex) {
                n5 = 0;
                n6 = 1;
                this.separatorVisible = true;
            } else {
                n5 = this.getMenuItemLine(this.arrayStart + n - i);
                n6 = menuItem.getNumberOfRows();
            }
            n7 = n6 - n5;
            if (n7 > i) {
                n8 = i;
            } else {
                n8 = n7;
            }
            n9 = n8 * this.rowHeight + (n8 - 1) * (this.rowOverall - this.rowHeight);
            menuItem.setPaintArea(n10, this.y + (n - i) * this.rowOverall, this.width - this.cursorBarWidth, n9, n5, n8, n - i);
            n3 = n2;
        }
        this.setDirtyFlag(true);
    }

    private void updateFocusedDisplayLine() {
        this.focusedDisplayLine = this.arrayStart + this.currPos;
        if (this.notifyFocusedLine) {
            this.notifyFocusedLine();
        }
    }

    public void selectionChanged(MenuItem menuItem, int n, int n2) {
        if (!this.isConnected()) {
            return;
        }
        CombiUtil.getLogChannel().log(10000000, "CombiMenuInfinite#selectionChanged called widget: %1 selectionIndex: %1 ", (Object)menuItem, (long)n);
        this.resetMenuItemsHighlighting();
        if (menuItem == this.menuItems.get(this.listMenuItemIndex)) {
            this.selectedModelLine = ((SlidingListModelGUI)((Object)this.model)).getSelected();
        }
        if (0 <= n && n < this.getMaxCurrentlyVisibleListRows()) {
            this.getMenuItem(this.firstListLine).setHighlighted(this.getMenuItemLine(this.firstListLine + n));
        }
    }

    public void sizeChanged(MenuItem menuItem, boolean bl, int n) {
        if (!this.isConnected()) {
            return;
        }
        this.updateCursorBar();
    }

    public void visibilityChanged(MenuItem menuItem) {
    }

    private void updateCursorBar() {
        CombiUtil.getLogChannel().log(1000000, "CombiMenuInfinite#updateCursorBar - prevCtx: %1, currentCtx: %2, nextCtx: %3", (long)this.prevCtxRows, (long)this.currentCtxRows, (long)this.nextCtxRows);
        if (this.cursorBar == null) {
            CombiUtil.getLogChannel().log(10000, "CombiMenuInfinite#updateCursorBar - cursorBar is null!");
            return;
        }
        if (this.arrayStart > 0 || this.prevCtxRows > 0) {
            this.cursorBar.setArrowUp(true);
        } else {
            this.cursorBar.setArrowUp(false);
        }
        if (this.nextCtxRows > 0 || this.arrayStart == 0 && this.currentCtxRows + this.firstListLine > 4) {
            this.cursorBar.setArrowDown(true);
        } else {
            this.cursorBar.setArrowDown(false);
        }
        boolean bl = this.currentCtxRows > 0 || this.firstListLine > 0;
        this.cursorBar.setPosition(this.currPos, false);
        this.cursorBar.showCursor(bl);
    }

    private int getListRowsAvailable(int n) {
        int n2;
        if (this.model == null) {
            CombiUtil.getLogChannel().log(100000, "CombiMenuInfinite#getListRowsAvailable - no model set! Returning 0.");
            n2 = 0;
        } else {
            n2 = ((SlidingListModelGUI)((Object)this.model)).getRowsAvailable(n);
        }
        return n2;
    }

    private boolean isListShort() {
        CombiUtil.getLogChannel().log(10000000, "CombiMenuInfinite#isListShort() - previousContextRows: %1, currentContextRows: %2, nextContextRows: %3", (long)this.prevCtxRows, (long)this.currentCtxRows, (long)this.nextCtxRows);
        int n = this.prevCtxRows + this.currentCtxRows + this.nextCtxRows;
        boolean bl = this.prevCtxRows == 0 && this.prevCtxEOL;
        boolean bl2 = this.nextCtxRows == 0 && this.nextCtxEOL;
        return this.firstListLine + n <= 4 && bl && bl2;
    }

    private int getMaxCurrentlyVisibleListRows() {
        return 4 - (this.firstListLine - this.arrayStart);
    }

    private int getCurrentPageSize() {
        int n;
        if (this.firstListLine == super.arrayStart) {
            n = this.currentCtxRows;
        }
        else {
            n = Math.min(4, this.firstListLine + this.currentCtxRows);
        }
        return n;
    }

    public void keyPressed(KeyEvent keyEvent) {
        if (this.locked) {
            CombiUtil.getLogChannel().log(1000000, "CombiMenuInfinite#keyPressed - menu locked! Key pressed ignored.");
            return;
        }
        CombiUtil.getLogChannel().log(1000000, "CombiMenuInfinite#keyPressed");
        int n = keyEvent.getKeyCode();
        MenuItem menuItem;
        if (!keyEvent.isConsumed() && n == 20 && (menuItem = this.getMenuItem(this.focusedDisplayLine)) != null) {
            menuItem.keyPressed(keyEvent, this.getMenuItemLine(this.focusedDisplayLine));
        }
    }

    public void keyReleased(KeyEvent keyEvent) {
        if (this.locked) {
            CombiUtil.getLogChannel().log(1000000, "CombiMenuInfinite#keyReleased - menu locked! Key released ignored.");
            return;
        }
        CombiUtil.getLogChannel().log(1000000, "CombiMenuInfinite#keyReleased");
        int n = keyEvent.getKeyCode();
        MenuItem menuItem;
        if (!keyEvent.isConsumed() && n == 20 && (menuItem = this.getMenuItem(this.focusedDisplayLine)) != null) {
            menuItem.keyReleased(keyEvent, this.getMenuItemLine(this.focusedDisplayLine));
        }
    }

    public void keyTurned(WheelButtonEvent wheelButtonEvent) {
        if (this.locked) {
            CombiUtil.getLogChannel().log(1000000, "CombiMenuInfinite#keyTurned - menu locked! Ignoring clicks.");
            return;
        }
        super.keyTurned(wheelButtonEvent);
        this.resetMenuItemsHighlighting();
        int n = wheelButtonEvent.getDirection();
        int n2 = wheelButtonEvent.getClickCount();
        CombiUtil.getLogChannel().log(1000000, "CombiMenuInfinite#keyTurned - Direction: %1, ClickCount: %2", (long)n, (long)n2);
        boolean bl = false;
        if (this.fastScrollManager != null) {
            bl = this.fastScrollManager.handleFastScroll(n, n2);
        }
        if (!bl) {
            if (this.fastScrollManager == null && n2 > 1) {
                if (n == 0) {
                    this.doFastScrollingDec(n2);
                } else if (n == 1) {
                    this.doFastScrollingInc(n2);
                }
            } else if (n == 0) {
                this.decMenuPosition(n2);
            } else if (n == 1) {
                this.incMenuPosition(n2);
            }
            this.updateFocusedDisplayLine();
            if (this.cursorMode == 1 && this.cursorBar.isCursorVisible()) {
                this.getMenuItem(this.arrayStart + this.currPos).setHighlighted(this.getMenuItemLine(this.arrayStart + this.currPos));
            } else {
                int n3 = this.selectedModelLine;
                if (0 <= n3 && n3 < this.arrayStart - this.firstListLine + 4) {
                    this.getMenuItem(this.firstListLine).setHighlighted(n3);
                }
            }
            this.updateCursorBar();
        } else {
            CombiUtil.getLogChannel().log(10000000, "CombiMenuInfinite#keyTurned() - fast scroll triggered -> menu locked!");
            this.locked = true;
        }
        wheelButtonEvent.consume();
    }

    private void incMenuPosition(int n) {
        if (n < 0) {
            CombiUtil.getLogChannel().log(10000, "CombiMenuInfinite#incMenuPosition - invalid number of clicks: %1!", (long)n);
            this.keepCursorPosValid();
            return;
        }
        SlidingListModelGUI slidingListModelGUI = (SlidingListModelGUI)((Object)this.model);
        boolean bl = this.currentCtxEOL && this.nextCtxRows == 0 && this.nextCtxEOL;
        int n2 = this.getCurrentPageSize();
        CombiUtil.getLogChannel().log(1000000, "CombiMenuInfinite#incMenuPosition - positions: %1, currentCtx: %2, nextCtx: %3", (long)n, (long)this.currentCtxRows, (long)this.nextCtxRows);
        CombiUtil.getLogChannel().log(1000000, "CombiMenuInfinite#incMenuPosition - EOF: %1, currentPage: %2", bl, (long)n2);
        if (n2 <= 0) {
            CombiUtil.getLogChannel().log(100000, "CombiMenuInfinite#incMenuPosition - invalid currentPageSize: %1. scrolling aborted!", (long)n2);
            return;
        }
        if (this.currPos + n < n2) {
            this.currPos += n;
        } else {
            int n3 = n2 - (this.currPos + 1);
            n3 = n3 >= 0 ? n3 : 0;
            this.currPos += n3;
            int n4 = n - n3;
            int n5 = this.getMaxCurrentlyVisibleListRows();
            if (bl && this.currentCtxRows <= n5) {
                boolean bl2;
                bl2 = this.firstListLine + this.prevCtxRows + this.currentCtxRows > 4;
                if (bl2) {
                    if (slidingListModelGUI.isJumpingToStartOfListSupported()) {
                        CombiUtil.getLogChannel().log(10000000, "CombiMenuInfinite#incMenuPosition() - performing jump to start. menu locked!");
                        this.locked = true;
                        slidingListModelGUI.jumpToStartOfList();
                        this.clicksToProcess = n4;
                        this.directionToProcess = 1;
                    } else {
                        CombiUtil.getLogChannel().log(10000, "CombiMenuInfinite#incMenuPosition - EOF reached! Need to perform wrap around but jump to start is not supported by model: %1", (long)this.model.getID());
                    }
                } else {
                    CombiUtil.getLogChannel().log(1000000, "CombiMenuInfinite#incMenuPosition - jump to start not necessary.");
                    this.currPos = 0;
                    --n4;
                    this.incMenuPosition(n4);
                }
            } else if (this.nextCtxRows > 0 || n5 < this.currentCtxRows) {
                if (n5 == 0) {
                    CombiUtil.getLogChannel().log(10000, "CombiMenuInfinite#incMenuPosition - Currently visible list rows should never be 0!");
                }
                slidingListModelGUI.moveContext(n5);
                this.arrayStart = this.firstListLine;
                this.currPos = 0;
                --n4;
                this.refreshModelData();
                this.incMenuPosition(n4);
                this.setPaintArea();
            } else {
                CombiUtil.getLogChannel().log(100000, "CombiMenuInfinite#incMenuPosition - Remaining %1 clicks dropped! No data available in next context.", (long)n4);
            }
        }
    }

    private void decMenuPosition(int n) {
        if (n < 0) {
            CombiUtil.getLogChannel().log(10000, "CombiMenuInfinite#decMenuPosition - invalid number of clicks: %1!", (long)n);
            this.keepCursorPosValid();
            return;
        }
        SlidingListModelGUI slidingListModelGUI = (SlidingListModelGUI)((Object)this.model);
        boolean bl = this.currentCtxEOL && this.prevCtxRows == 0 && this.prevCtxEOL;
        int n2 = this.getCurrentPageSize();
        CombiUtil.getLogChannel().log(1000000, "CombiMenuInfinite#decMenuPosition - positions: %1, currentCtx: %2, prevCtx: %3", (long)n, (long)this.currentCtxRows, (long)this.prevCtxRows);
        CombiUtil.getLogChannel().log(1000000, "CombiMenuInfinite#decMenuPosition - EOF: %1, currentPage: %2", bl, (long)n2);
        if (n2 <= 0) {
            CombiUtil.getLogChannel().log(100000, "CombiMenuInfinite#decMenuPosition - invalid currentPageSize: %1. scrolling aborted!", (long)n2);
            return;
        }
        if (this.currPos - n >= 0) {
            this.currPos -= n;
        } else {
            int n3 = this.currPos;
            this.currPos = 0;
            int n4 = n - n3;
            if (bl && this.arrayStart == 0) {
                boolean bl2;
                bl2 = this.firstListLine + this.nextCtxRows + this.currentCtxRows > 4;
                if (bl2) {
                    if (slidingListModelGUI.isJumpingToEndOfListSupported()) {
                        CombiUtil.getLogChannel().log(10000000, "CombiMenuInfinite#decMenuPosition() - performing jump to end. menu locked!");
                        this.locked = true;
                        slidingListModelGUI.jumpToEndOfList();
                        this.clicksToProcess = n4;
                        this.directionToProcess = 0;
                    } else {
                        CombiUtil.getLogChannel().log(10000, "CombiMenuInfinite#decMenuPosition - EOF reached! Need to perform wrap around but jump to end is not supported by model: %1", (long)this.model.getID());
                    }
                } else {
                    CombiUtil.getLogChannel().log(1000000, "CombiMenuInfinite#decMenuPosition - jump to end not necessary.");
                    this.currPos = n2 - 1;
                    --n4;
                    this.decMenuPosition(n4);
                }
            } else if (this.prevCtxRows > 0 || this.arrayStart != 0) {
                slidingListModelGUI.moveContext(-this.prevCtxRows);
                if (this.prevCtxRows < 4) {
                    this.arrayStart = 0;
                    this.currPos = this.firstListLine + this.prevCtxRows - 1;
                } else {
                    this.currPos = 3;
                }
                --n4;
                this.refreshModelData();
                this.decMenuPosition(n4);
                this.setPaintArea();
            } else {
                CombiUtil.getLogChannel().log(100000, "CombiMenuInfinite#decMenuPosition - Remaining %1 clicks dropped! No data available in previous context.", (long)n4);
            }
        }
    }

    private void doFastScrollingInc(int n) {
        boolean bl = this.currentCtxEOL && this.nextCtxRows == 0 && this.nextCtxEOL;
        int n2 = this.getCurrentPageSize();
        CombiUtil.getLogChannel().log(1000000, "CombiMenuInfinite#doFastScrollingInc - positions: %1, currentCtx: %2, nextCtx: %3", (long)n, (long)this.currentCtxRows, (long)this.nextCtxRows);
        CombiUtil.getLogChannel().log(1000000, "CombiMenuInfinite#doFastScrollingInc - EOF: %1, currentPage: %2", bl, (long)n2);
        if (n2 <= 0) {
            CombiUtil.getLogChannel().log(100000, "CombiMenuInfinite#doFastScrollingInc - invalid currentPageSize: %1. scrolling aborted!", (long)n2);
            return;
        }
        if (bl) {
            CombiUtil.getLogChannel().log(10000000, "CombiMenuInfinite#doFastScrollingInc() - near end of list. perform incMenuPosition( %1 )", (long)n);
            this.incMenuPosition(n);
        } else {
            CombiUtil.getLogChannel().log(10000000, "CombiMenuInfinite#doFastScrollingInc() - performing fastScrolling( DOWN ). menu locked!");
            this.locked = true;
            ((SlidingListModelGUI)((Object)this.model)).fastScrolling((byte)1);
            this.clicksToProcess = 1;
            this.directionToProcess = 1;
        }
    }

    private void doFastScrollingDec(int n) {
        boolean bl = this.currentCtxEOL && this.prevCtxRows == 0 && this.prevCtxEOL;
        int n2 = this.getCurrentPageSize();
        CombiUtil.getLogChannel().log(1000000, "CombiMenuInfinite#doFastScrollingDec - positions: %1, currentCtx: %2, prevCtx: %3", (long)n, (long)this.currentCtxRows, (long)this.prevCtxRows);
        CombiUtil.getLogChannel().log(1000000, "CombiMenuInfinite#doFastScrollingDec - EOF: %1, currentPage: %2", bl, (long)n2);
        if (n2 <= 0) {
            CombiUtil.getLogChannel().log(100000, "CombiMenuInfinite#doFastScrollingDec - invalid currentPageSize: %1. scrolling aborted!", (long)n2);
            return;
        }
        if (bl) {
            CombiUtil.getLogChannel().log(10000000, "CombiMenuInfinite#doFastScrollingDec() - near end of list. perform decMenuPosition( %1 )", (long)n);
            this.decMenuPosition(n);
        } else {
            CombiUtil.getLogChannel().log(10000000, "CombiMenuInfinite#doFastScrollingDec() - performing fastScrolling( UP ). menu locked!");
            this.locked = true;
            ((SlidingListModelGUI)((Object)this.model)).fastScrolling((byte)0);
            this.clicksToProcess = 1;
            this.directionToProcess = 0;
        }
    }

    private void refreshViewPort() {
        this.keepCursorPosValid();
        this.updateFocusedDisplayLine();
        this.setPaintArea();
    }

    private int fetchCursorPosition() {
        int n = ((SlidingListModelGUI)((Object)this.model)).getFocusedCursorPosition();
        if (n < 0 || n >= 4) {
            CombiUtil.getLogChannel().log(10000000, "CombiMenuInfinite#fetchCursorPosition() - invalid cursor position %1", (long)n);
            n = this.currPos;
        }
        return n;
    }

    private void refreshModelData() {
        this.prevCtxRows = this.getListRowsAvailable(-1);
        this.currentCtxRows = this.getListRowsAvailable(0);
        this.nextCtxRows = this.getListRowsAvailable(1);
        this.prevCtxEOL = ((SlidingListModelGUI)((Object)this.model)).isEndOfList(-1);
        this.currentCtxEOL = ((SlidingListModelGUI)((Object)this.model)).isEndOfList(0);
        this.nextCtxEOL = ((SlidingListModelGUI)((Object)this.model)).isEndOfList(1);
        this.modelCursorPosition = this.fetchCursorPosition();
        this.selectedModelLine = ((SlidingListModelGUI)((Object)this.model)).getSelected();
        CombiUtil.getLogChannel().log(1000000, "CombiMenuInfinite#refreshModelData - prevCtx: %1, currentCtx: %2, nextCtx: %3", (long)this.prevCtxRows, (long)this.currentCtxRows, (long)this.nextCtxRows);
        CombiUtil.getLogChannel().log(1000000, "CombiMenuInfinite#refreshModelData - prevEOL: %1, currentEOL: %2, nextEOL: %3", this.prevCtxEOL, this.currentCtxEOL, this.nextCtxEOL);
        CombiUtil.getLogChannel().log(1000000, "CombiMenuInfinite#refreshModelData - modelCursorPosition: %1, selectedModelLine: %2", (long)this.modelCursorPosition, (long)this.selectedModelLine);
    }

    public void processModelUpdateEvent(ModelUpdateEvent modelUpdateEvent) {
        int n = modelUpdateEvent.getHints();
        CombiUtil.getLogChannel().log(10000000, "CombiMenuInfinite#processModelUpdateEvent updateType: %1, hints: %2", (long)modelUpdateEvent.getUpdateType(), (long)n);
        if (modelUpdateEvent.getModelType() == 10 || modelUpdateEvent.getModelType() == 12) {
            switch (modelUpdateEvent.getUpdateType()) {
                case 12:
                case 15: {
                this.refreshModelData();
                MenuItem menuItem = this.getMenuItem(this.arrayStart + this.currPos);
                if (this.locked) {
                    CombiUtil.getLogChannel().log(1000000, "CombiMenuInfinite#processModelUpdateEvent - New data (%1) available. Unlocking menu after lock mode. Clicks: %2, direction: %3", (long)this.currentCtxRows, (long)this.clicksToProcess, (long)this.directionToProcess);
                    if (this.directionToProcess == 0) {
                        this.arrayStart = this.firstListLine;
                        this.currPos = this.currentCtxRows - 1;
                        --this.clicksToProcess;
                        this.decMenuPosition(this.clicksToProcess);
                    } else if (this.directionToProcess == 1) {
                        this.arrayStart = 0;
                        --this.clicksToProcess;
                        this.currPos = 0;
                        this.incMenuPosition(this.clicksToProcess);
                    }
                    this.locked = false;
                } else if (this.cursorMode == 2) {
                    this.currPos = this.modelCursorPosition;
                } else if (this.cursorMode == 1 && this.isHintSet(n, 16)) {
                    this.arrayStart = 0;
                    this.currPos = 0;
                }
                    this.refreshViewPort();
                    this.updateCursorBar();
                    if (this.cursorMode == 1 && this.cursorBar.isCursorVisible()) {
                        MenuItem menuItem2 = this.getMenuItem(this.arrayStart + this.currPos);
                        if (menuItem != null && menuItem != menuItem2) {
                            menuItem.setHighlighted(-1);
                        }
                        if (menuItem2 != null) {
                            menuItem2.setHighlighted(this.getMenuItemLine(this.arrayStart + this.currPos));
                        }
                    } else {
                        this.resetMenuItemsHighlighting();
                        int n2 = this.selectedModelLine;
                        if (0 <= n2 && n2 < this.arrayStart - this.firstListLine + 4) {
                            this.getMenuItem(this.firstListLine).setHighlighted(n2);
                        }
                    }
                    break;
                }
                case 1:
                case 5:
                case 6:
                case 7:
                case 8:
                case 9:
                case 10:
                case 16: {
                    AbstractWidget.logChannel.log(10000000, "MenuWidgetInfinite#processModelUpdateEvent updateType: %1 received - no action necessary", (long)modelUpdateEvent.getUpdateType());
                    break;
                }
                case 2: {
                    this.setStatus(modelUpdateEvent.getClientData1());
                    break;
                }
                default: {
                    AbstractWidget.logChannel.log(10000, "MenuWidgetInfinite#processModelUpdateEvent unknown updateType: %1", (long)modelUpdateEvent.getUpdateType());
                    break;
                }
            }
        } else {
            AbstractWidget.logChannel.log(10000, "MenuWidgetInfinite#processModelUpdateEvent event received, unknown model type: %1", (long)modelUpdateEvent.getModelType());
        }
    }

    public void addDirtyCombiElements(CombiElementBank combiElementBank, boolean bl) {
        if (bl) {
            return;
        }
        if (this.children != null) {
            CombiWidget combiWidget = null;
            int n2 = this.children.size();
            for (int n = 0; n < n2; ++n) {
                combiWidget = (CombiWidget)this.children.get(n);
                combiWidget.addDirtyCombiElements(combiElementBank, bl);
                combiWidget.setDirtyFlag(false);
            }
        }
        if (this.dirtyFlag) {
            int n3 = this.getCurrentPageSize();
            if (this.separatorVisible) {
                ++n3;
            }
            if (n3 < this.currentVisibleRows) {
                int n2 = this.currentVisibleRows - n3;
                for (int n = 0; n < n2; ++n) {
                    CombiTextElement combiTextElement = combiElementBank.getTextElementAt(1 + (this.currentVisibleRows - 1) - n);
                    combiTextElement.setText("");
                    combiTextElement.setHighlighted(false);
                }
            }
            this.currentVisibleRows = n3;
        }
    }

    public void setFastScrollModelID(int n) {
        this.fastScrollModelID = n;
    }

    public int getVisibleRows() {
        return 0;
    }
}

