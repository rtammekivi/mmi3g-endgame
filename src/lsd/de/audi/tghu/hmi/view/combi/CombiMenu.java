/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view.combi;

import de.audi.atip.hmi.combi.AbstractCombiElement;
import de.audi.atip.hmi.combi.CombiCursorBarElement;
import de.audi.atip.hmi.combi.CombiElementBank;
import de.audi.atip.hmi.combi.CombiTextElement;
import de.audi.atip.hmi.event.KeyEvent;
import de.audi.atip.hmi.event.ModelUpdateEvent;
import de.audi.atip.hmi.event.TimerSyncer;
import de.audi.atip.hmi.event.WheelButtonEvent;
import de.audi.atip.hmi.modelaccess.ChoiceModelGUI;
import de.audi.atip.hmi.modelaccess.HMIModelGUI;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.atip.timer.Timer;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.MenuItem;
import de.audi.tghu.hmi.view.RedrawContext;
import de.audi.tghu.hmi.view.combi.AbstractCombiMenu;
import de.audi.tghu.hmi.view.combi.CombiUtil;
import de.audi.tghu.hmi.view.combi.CombiWidget;
import de.audi.atip.log.LogChannel;
import de.audi.atip.timer.TimerListener;

public class CombiMenu
extends AbstractCombiMenu {
    private boolean focusSelectedMenuItemLine;
    private boolean cursorMergingAllowed;
    protected boolean pressed = false;

    public void connected(HMITerminalImpl hMITerminalImpl, AbstractScreenFactory abstractScreenFactory, boolean bl) {
        CombiUtil.getLogChannel().log(10000000, "CombiMenu#connected menu items size: %1", (long)this.menuItems.size());
        this.initConnect(hMITerminalImpl, abstractScreenFactory);
        this.refreshStatus();
        this.resetMenuItemsHighlighting();
        int n2 = this.menuItems.size();
        if (this.menuItemRows == null || this.menuItemRows.length != n2) {
            this.menuItemRows = new int[n2 + 1];
        }
        int n;
        MenuItem menuItem;
        for (n = 0; n < n2; ++n) {
            menuItem = (MenuItem)this.menuItems.get(n);
            menuItem.setVisibleRowsPerPage(4);
            menuItem.connected(hMITerminalImpl, abstractScreenFactory, bl);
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
                this.selectedDisplayLine = this.getSelectedDisplayLine();
                n = this.calculateLineToFocus();
                if (this.cursorMode == 1) {
                    if (n != -1) {
                        this.focusedDisplayLine = n;
                        this.arrayStart = this.focusedDisplayLine / 4 << 2;
                        this.currPos = this.focusedDisplayLine % 4;
                    } else if (this.selectedDisplayLine == -1) {
                        if (bl) {
                            this.arrayStart = 0;
                            this.searchAndFocusClosestLineOnCurrentPage(0);
                        } else {
                            if (this.focusedDisplayLine >= this.noOfDisplayLines) {
                                this.focusedDisplayLine = this.noOfDisplayLines - 1;
                            }
                            this.currPos = this.focusedDisplayLine % 4;
                            this.arrayStart = this.focusedDisplayLine / 4 << 2;
                            if (!this.isFocusable(this.focusedDisplayLine)) {
                                CombiUtil.getLogChannel().log(10000000, "CombiMenu#connected() - focusedDisplayLine %1 is no longer focusable! Starting new search..", (long)this.focusedDisplayLine);
                                this.searchAndFocusClosestLineOnCurrentPage(this.focusedDisplayLine);
                            }
                        }
                    } else {
                        this.setFocusedAndSelectedPos(this.currPos);
                    }
                    this.selectedDisplayLine = this.focusedDisplayLine;
                    this.cursorBar.showCursor(this.isFocusable(this.focusedDisplayLine));
                    if (this.cursorBar.isCursorVisible()) {
                        this.getMenuItem(this.focusedDisplayLine).setHighlighted(this.getMenuItemLine(this.focusedDisplayLine));
                    }
                } else if (this.cursorMode == 2) {
                    if (n != -1) {
                        this.focusedDisplayLine = n;
                        this.arrayStart = this.focusedDisplayLine / 4 << 2;
                        this.currPos = this.focusedDisplayLine % 4;
                    } else if (this.selectedDisplayLine == -1) {
                        this.arrayStart = 0;
                        this.searchAndFocusClosestLineOnCurrentPage(0);
                    } else {
                        this.focusedDisplayLine = this.selectedDisplayLine;
                        this.arrayStart = this.focusedDisplayLine / 4 << 2;
                        this.currPos = this.focusedDisplayLine % 4;
                    }
                    this.cursorBar.showCursor(this.isFocusable(this.focusedDisplayLine));
                    menuItem = this.getMenuItem(this.selectedDisplayLine);
                    if (menuItem != null) {
                        menuItem.setHighlighted(this.getMenuItemLine(this.selectedDisplayLine));
                    }
                }
                int n3;
                if (this.notifyFocusedLine) {
                    menuItem = this.getMenuItem(this.focusedDisplayLine);
                    n3 = this.menuItems.size();
                    for (int i = 0; i < n3; ++i) {
                        MenuItem menuItem2 = (MenuItem)this.menuItems.get(i);
                        if (menuItem2 != menuItem) {
                            menuItem2.notifyFocusedPosition(-1);
                        }
                    }
                    this.notifyFocusedLine();
                }
            } else {
                this.focusedDisplayLine = 0;
                this.arrayStart = 0;
                this.currPos = 0;
                this.cursorBar.showCursor(false);
            }
            this.cursorBar.setPosition(this.currPos, false);
            this.updateCursorBar();
            if (this.cursorMode == 2 && this.cursorReturnTimer == null) {
                this.cursorReturnTimer = new Timer(10000L, true, new TimerSyncer(this));
            }
            this.setPaintArea();
            this.setInvalid(true);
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
        this.noOfDisplayLines = 0;
        int n = 0;
        int n2 = this.menuItems.size();
        for (int i = n; i < n2; ++i) {
            MenuItem menuItem = (MenuItem)this.menuItems.get(i);
            int n4 = menuItem.getNumberOfRows();
            int n3 = menuItem.getMaxNumberOfRows();
            if (n4 > n3) {
                CombiUtil.getLogChannel().log(10000, "CombiMenu#refreshDisplayLineList maxRows: %1 are smaller than current length of list: %2", (long)n3, (long)n4);
                n4 = n3;
            }
            this.menuItemRows[i] = n4;
            if (menuItem.isVisible()) {
                for (int j = 0; j < n4; ++j) {
                    this.displayLines[this.noOfDisplayLines] = i * 10000 + j;
                    ++this.noOfDisplayLines;
                }
            }
        }
    }

    private int getSelectedDisplayLine() {
        int n = -1;
        int n2 = 0;
        int n3 = -1;
        MenuItem menuItem = null;
        int n4 = this.menuItems.size();
        for (int i = 0; i < n4; ++i) {
            menuItem = (MenuItem)this.menuItems.get(i);
            if (menuItem.isVisible()) {
                if (menuItem.getSelected() != -1) {
                    n3 = menuItem.getSelected();
                    break;
                }
                n2 += this.menuItemRows[i];
            }
        }
        if (n3 >= 0) {
            n = n2 + n3;
        }
        return n;
    }

    private boolean isFocusable(int n) {
        if (n < this.noOfDisplayLines) {
            return this.getMenuItem(n).isFocusable(this.getMenuItemLine(n));
        }
        CombiUtil.getLogChannel().log(10000, "CombiMenu#isFocusable: invalid displayLine: %1", (long)n);
        return false;
    }

    private void updateCursorBar() {
        if (this.arrayStart > 0) {
            this.cursorBar.setArrowUp(true);
        } else {
            this.cursorBar.setArrowUp(false);
        }
        if (this.noOfDisplayLines > this.arrayStart + 4) {
            this.cursorBar.setArrowDown(true);
        } else {
            this.cursorBar.setArrowDown(false);
        }
    }

    protected void setPaintArea() {
        MenuItem menuItem = null;
        MenuItem menuItem2 = null;
        int n2 = this.menuItems.size();
        int n;
        for (n = 0; n < n2; ++n) {
            menuItem = (MenuItem)this.menuItems.get(n);
            menuItem.setOnScreen(false);
            menuItem.releaseStaticComposites();
        }
        this.separator.setOnScreen(false);
        this.separator.releaseStaticComposites();
        n = 0;
        if (this.arrayStart + 4 > this.noOfDisplayLines) {
            n = this.noOfDisplayLines - this.arrayStart;
        }
        else {
            n = 4;
        }
        int i = n;
        int n3 = this.arrayStart + n;
        int n4 = 0;
        int n5 = 0;
        int n6 = 0;
        int n7 = 0;
        int n8 = 0;
        for (; i > 0; i -= n7) {
            int n9 = n3 - i;
            menuItem = this.getMenuItem(n9);
            if (menuItem2 != null && menuItem.equals(menuItem2)) {
                break;
            }
            n4 = this.getMenuItemLine(n9);
            n5 = this.menuItemRows[this.displayLines[n9] / 10000];
            n6 = n5 - n4;
            if (n6 > i) {
                n7 = i;
            }
            else {
                n7 = n6;
            }
            n8 = n7 * this.rowHeight + (n7 - 1) * (this.rowOverall - this.rowHeight);
            menuItem.setPaintArea(this.x + this.cursorBarWidth, this.y + (n - i) * this.rowOverall, this.width - this.cursorBarWidth, n8, n4, n7, n - i);
            menuItem2 = menuItem;
        }
        if (0 < n && n < 4 && this.arrayStart > 0) {
            this.separator.setOnScreen(true);
            this.separator.setPaintArea(this.x + this.cursorBarWidth, this.y + n * this.rowOverall, this.width - this.cursorBarWidth, this.rowHeight, 0, 1, n);
            this.separatorAdded = true;
        } else {
            this.separatorAdded = false;
        }
    }

    private boolean isEnabled(int n) {
        if (n < this.noOfDisplayLines) {
            return this.getMenuItem(n).isEnabled();
        }
        CombiUtil.getLogChannel().log(10000, "CombiMenu#isEnabled: invalid displayLine: %1", (long)n);
        return false;
    }

    public void sizeChanged(MenuItem menuItem, boolean bl, int n) {
        if (!this.isConnected()) {
            return;
        }
        this.sizeOrVisibilityChanged(menuItem, bl);
    }

    public void sizeChanged(final MenuItem menuItem, final boolean b, int n, final int n2, final int currPos, final int n3) {
        if (!this.isConnected()) {
            return;
        }
        CombiUtil.getLogChannel().log(10000000, "CombiMenu#sizeChanged() - referencedLine: %1, targetPageLine: %2, targetCursorPosition: %3", n, n2, currPos);
        final boolean b2 = super.focusedDisplayLine == super.selectedDisplayLine;
        if (b) {
            this.initializeArrays();
        }
        this.refreshDisplayLineList();
        if (super.noOfDisplayLines > 0) {
            super.selectedDisplayLine = this.getSelectedDisplayLine();
            if (super.cursorMode == 2 && this.isHintSet(n3, 1)) {
                CombiUtil.getLogChannel().log(10000000, "CombiMenu#sizeChanged() - DOUBLE_MODE and HINT_CURSOR_MUST_JOIN set!");
                if (n != -1) {
                    if (n > menuItem.getNumberOfRows()) {
                        n = menuItem.getNumberOfRows();
                    }
                    final int n5 = this.getFirstLineOfMenuItem(menuItem) + n;
                    super.arrayStart = n5 - n2;
                    if (super.arrayStart < 0) {
                        super.arrayStart = 0;
                    }
                }
                if (super.selectedDisplayLine == -1 || super.selectedDisplayLine >= super.noOfDisplayLines) {
                    CombiUtil.getLogChannel().log(10000, "CombiMenu#sizeChanged mergeCursor flag==1 but no selection available - cannot merge cursors. selecetedDisplayLine: %1 noOfDisplayLines: %2", super.selectedDisplayLine, super.noOfDisplayLines);
                    super.focusedDisplayLine = super.arrayStart;
                    super.currPos = 0;
                }
                else if (super.selectedDisplayLine >= super.arrayStart + 4) {
                    final int n6 = (super.selectedDisplayLine - super.arrayStart) / 4;
                    super.arrayStart += n6 << 2;
                    super.focusedDisplayLine = super.selectedDisplayLine;
                    super.currPos = super.focusedDisplayLine - super.arrayStart;
                }
                else if (super.selectedDisplayLine < super.arrayStart) {
                    int n4 = (super.arrayStart - super.selectedDisplayLine) / 4;
                    if ((super.arrayStart - super.selectedDisplayLine) % 4 > 0) {
                        ++n4;
                    }
                    super.arrayStart -= n4 << 2;
                    super.focusedDisplayLine = super.selectedDisplayLine;
                    super.currPos = super.focusedDisplayLine - super.arrayStart;
                }
                else {
                    super.focusedDisplayLine = super.selectedDisplayLine;
                    super.currPos = super.focusedDisplayLine - super.arrayStart;
                }
                this.refreshSelection();
            }
            else {
                if (n != -1) {
                    if (n > menuItem.getNumberOfRows()) {
                        n = menuItem.getNumberOfRows();
                    }
                    final int n7 = this.getFirstLineOfMenuItem(menuItem) + n;
                    super.arrayStart = n7 - n2;
                    if (super.arrayStart < 0) {
                        super.arrayStart = 0;
                    }
                }
                if (currPos != -1) {
                    super.currPos = currPos;
                }
                super.focusedDisplayLine = super.arrayStart + super.currPos;
                if (super.focusedDisplayLine >= super.noOfDisplayLines) {
                    if (b2 && super.selectedDisplayLine != -1 && super.focusedDisplayLine != super.selectedDisplayLine) {
                        CombiUtil.getLogChannel().log(1000000, "CombiMenu#sizeChanged() - assuring that our double cursor is merged after sizeChanged!");
                        super.focusedDisplayLine = super.selectedDisplayLine;
                        super.currPos = super.focusedDisplayLine - super.arrayStart;
                    }
                    else {
                        super.focusedDisplayLine = super.noOfDisplayLines - 1;
                    }
                    if (super.arrayStart <= super.focusedDisplayLine && super.focusedDisplayLine < super.arrayStart + 4) {
                        super.currPos = super.focusedDisplayLine - super.arrayStart;
                    }
                    else {
                        super.arrayStart = super.focusedDisplayLine / 4 << 2;
                        super.currPos = super.focusedDisplayLine % 4;
                    }
                }
                if (super.cursorMode == 1) {
                    this.resetMenuItemsHighlighting();
                    this.getMenuItem(super.focusedDisplayLine).setHighlighted(this.getMenuItemLine(super.focusedDisplayLine));
                }
                else {
                    this.refreshSelection();
                }
            }
            if (this.isFocusable(super.focusedDisplayLine)) {
                super.cursorBar.showCursor(true);
            }
            else {
                this.searchAndFocusClosestLineOnCurrentPage(super.focusedDisplayLine);
            }
            if (super.notifyFocusedLine) {
                this.notifyFocusedLine();
            }
        }
        else {
            super.cursorBar.showCursor(false);
        }
        this.checkReturnTimerRestart(false);
        this.setPaintArea();
        super.cursorBar.setPosition(super.currPos, false);
        this.updateCursorBar();
    }

    private void refreshSelection() {
        this.resetMenuItemsHighlighting();
        if (0 <= this.selectedDisplayLine && this.selectedDisplayLine < this.noOfDisplayLines) {
            this.getMenuItem(this.selectedDisplayLine).setHighlighted(this.getMenuItemLine(this.selectedDisplayLine));
        } else {
            CombiUtil.getLogChannel().log(1000000, "CombiMenu#refreshSelection selectedPosition %1 out of range number of display lines: %2", (long)this.selectedDisplayLine, (long)this.noOfDisplayLines);
        }
    }

    public void visibilityChanged(MenuItem menuItem) {
        if (!this.isConnected()) {
            return;
        }
        this.sizeOrVisibilityChanged(menuItem, false);
    }

    private void sizeOrVisibilityChanged(MenuItem menuItem, boolean bl) {
        if (bl) {
            this.initializeArrays();
        }
        this.refreshDisplayLineList();
        menuItem.setOnScreen(this.noOfDisplayLines > 0);
        this.setFocusedAndSelectedPos(this.currPos);
        this.checkReturnTimerRestart(false);
        this.setPaintArea();
        this.updateCursorBar();
        this.cursorBar.setPosition(this.currPos, false);
    }

    public void selectionChanged(MenuItem menuItem, int n, int n2) {
        if (!this.isConnected()) {
            return;
        }
        int n3 = this.selectedDisplayLine;
        if (n < 0) {
            if (this.selectedDisplayLine != -1) {
                menuItem.setHighlighted(-1);
                this.selectedDisplayLine = -1;
            }
        } else if (this.cursorMode == 2) {
            if (this.isHintSet(n2, 1)) {
                CombiUtil.getLogChannel().log(10000000, "CombiMenu#selectionChanged() - DOUBLE_MODE and HINT_CURSOR_MUST_JOIN set!");
                this.focusedDisplayLine = this.selectedDisplayLine;
            }
            int n4 = this.getFirstLineOfMenuItem(menuItem);
            this.setSelectedDisplayLine(n4 + n);
            MenuItem menuItem2;
            if (this.noOfDisplayLines > 0 && n3 >= 0 && (menuItem2 = this.getMenuItem(n3)) != null && !menuItem2.equals(menuItem)) {
                menuItem2.setHighlighted(-1);
            }
            if (this.selectedDisplayLine != -1) {
                menuItem.setHighlighted(n);
            }
        }
        this.checkReturnTimerRestart(false);
    }

    private void setSelectedDisplayLine(int n) {
        if (this.cursorMode == 2) {
            if (this.selectedDisplayLine == this.focusedDisplayLine || !this.cursorBar.isCursorVisible() && this.focusedDisplayLine == 0) {
                this.focusLine(n);
            }
            this.selectedDisplayLine = n;
        }
    }

    public void keyPressed(final KeyEvent keyEvent) {
        CombiUtil.getLogChannel().log(100000000, "CombiMenu#keyPressed on absolute line: %1 which is pageLine: %2", super.focusedDisplayLine, super.currPos);
        this.checkReturnTimerRestart(true);
        this.pressed = true;
        final int keyCode = keyEvent.getKeyCode();
        if (!keyEvent.isConsumed() && this.isEnabled(super.focusedDisplayLine) && keyCode == 20) {
            if (super.cursorBar.isCursorVisible()) {
                final MenuItem menuItem = this.getMenuItem(super.focusedDisplayLine);
                if (menuItem != null) {
                    menuItem.keyPressed(keyEvent, this.getMenuItemLine(super.focusedDisplayLine));
                }
            }
            else if (super.cursorMode == 0) {
                final MenuItem menuItem2 = this.getMenuItem(super.focusedDisplayLine);
                if (menuItem2 != null) {
                    menuItem2.keyPressed(keyEvent, this.getMenuItemLine(super.focusedDisplayLine));
                }
            }
        }
    }

    public void keyReleased(final KeyEvent keyEvent) {
        CombiUtil.getLogChannel().log(1000000, "CombiMenu#keyReleased");
        final int keyCode = keyEvent.getKeyCode();
        if (!keyEvent.isConsumed() && keyCode == 20) {
            final MenuItem menuItem = this.getMenuItem(super.focusedDisplayLine);
            if (menuItem != null) {
                menuItem.keyReleased(keyEvent, this.getMenuItemLine(super.focusedDisplayLine));
            }
        }
    }

    public void keyTurned(final WheelButtonEvent wheelButtonEvent) {
        CombiUtil.getLogChannel().log(100000000, "CombiMenu#keyTurned evt: %1", wheelButtonEvent);
        super.keyTurned(wheelButtonEvent);
        if (super.noOfDisplayLines > 0) {
            final int direction = wheelButtonEvent.getDirection();
            final int clickCount = wheelButtonEvent.getClickCount();
            final MenuItem menuItem = this.getMenuItem(super.focusedDisplayLine);
            if (menuItem != null) {
                menuItem.keyTurned(wheelButtonEvent);
                if (!wheelButtonEvent.isConsumed()) {
                    for (int i = 0; i < clickCount; ++i) {
                        if (direction == 0) {
                            this.decMenuPosition();
                        }
                        else if (direction == 1) {
                            this.incMenuPosition();
                        }
                    }
                    if (super.cursorMode == 1) {
                        final int selectedDisplayLine = super.selectedDisplayLine;
                        super.selectedDisplayLine = super.focusedDisplayLine;
                        final MenuItem menuItem2 = this.getMenuItem(super.selectedDisplayLine);
                        final int menuItemLine = this.getMenuItemLine(super.selectedDisplayLine);
                        if (super.selectedDisplayLine != selectedDisplayLine && selectedDisplayLine >= 0) {
                            final MenuItem menuItem3 = this.getMenuItem(selectedDisplayLine);
                            if (menuItem3.isHighlighted(this.getMenuItemLine(selectedDisplayLine))) {
                                menuItem3.setHighlighted(-1);
                            }
                        }
                        if (super.cursorBar.isCursorVisible() && super.selectedDisplayLine != selectedDisplayLine) {
                            menuItem2.setHighlighted(menuItemLine);
                        }
                    }
                    else if (super.cursorMode == 2) {
                        this.checkReturnTimerRestart(true);
                    }
                    wheelButtonEvent.consume();
                }
            }
        }
    }

    private void incMenuPosition() {
        int n3 = 0;
        boolean bl = this.arrayStart + 4 >= this.noOfDisplayLines;
        int n4 = this.noOfDisplayLines >= 4 ? 4 : this.noOfDisplayLines % 4;
        int n5 = this.noOfDisplayLines - this.focusedDisplayLine;
        if (bl && this.wrapAround) {
            n3 = n5 + n4;
        } else {
            n3 = 8 - this.currPos;
            if (n3 > n5) {
                n3 = n5;
            }
        }
        int n6 = -1;
        int n2;
        for (n2 = 1; n2 < n3; ++n2) {
            int n = (this.focusedDisplayLine + n2) % this.noOfDisplayLines;
            if (this.isFocusable(n)) {
                n6 = n;
                break;
            }
        }
        n2 = this.arrayStart;
        if (n6 >= 0) {
            this.focusedDisplayLine = n6;
            if (n6 < this.arrayStart) {
                this.arrayStart = 0;
            } else if (n6 - this.arrayStart >= 4) {
                this.arrayStart += 4;
            }
            this.currPos = this.focusedDisplayLine - this.arrayStart;
        } else if (bl) {
            if (this.wrapAround) {
                this.arrayStart = 0;
                this.focusedDisplayLine = 0;
                this.currPos = 0;
            }
        } else {
            this.arrayStart += 4;
            this.focusedDisplayLine = this.arrayStart;
            this.currPos = 0;
        }
        if (this.notifyFocusedLine) {
            this.notifyFocusedLine();
        }
        if (this.cursorBar != null) {
            this.updateCursorBar();
            this.cursorBar.showCursor(this.isFocusable(this.focusedDisplayLine));
            this.cursorBar.setPosition(this.currPos, false);
        }
        int n = n2 == this.arrayStart ? 1 : 0;
        if (n == 0) {
            this.setPaintArea();
        }
    }

    private void decMenuPosition() {
        int n4 = 0;
        boolean bl = this.arrayStart == 0;
        boolean bl2 = 0 < this.arrayStart && this.arrayStart < 4;
        int n3 = this.noOfDisplayLines % 4 == 0 ? 4 : this.noOfDisplayLines % 4;
        if (bl) {
            n4 = this.wrapAround ? this.currPos + n3 : this.currPos;
        }
        else if (bl2) {
            n4 = this.currPos + this.arrayStart;
        }
        else {
            n4 = this.currPos + 4;
        }
        int n6 = -1;
        int n2;
        for (n2 = 1; n2 <= n4; ++n2) {
            int n = this.focusedDisplayLine - n2;
            if (n < 0) {
                n += this.noOfDisplayLines;
            }
            if (this.isFocusable(n)) {
                n6 = n;
                break;
            }
        }
        n2 = this.arrayStart;
        if (n6 >= 0) {
            this.focusedDisplayLine = n6;
            if (n6 >= this.arrayStart + 4) {
                this.arrayStart = this.noOfDisplayLines - n3;
            } else if (n6 < this.arrayStart) {
                if (bl2) {
                    this.arrayStart = 0;
                } else {
                    this.arrayStart -= 4;
                }
            }
            this.currPos = this.focusedDisplayLine - this.arrayStart;
        } else if (bl) {
            if (this.wrapAround) {
                this.arrayStart = this.noOfDisplayLines - n3;
                this.currPos = 0;
                this.focusedDisplayLine = this.arrayStart;
            }
        } else if (bl2) {
            this.arrayStart = 0;
            this.currPos = 0;
            this.focusedDisplayLine = this.arrayStart;
        } else {
            this.arrayStart -= 4;
            this.currPos = 0;
            this.focusedDisplayLine = this.arrayStart;
        }
        if (this.notifyFocusedLine) {
            this.notifyFocusedLine();
        }
        if (this.cursorBar != null) {
            this.updateCursorBar();
            this.cursorBar.showCursor(this.isFocusable(this.focusedDisplayLine));
            this.cursorBar.setPosition(this.currPos, false);
        }
        int n = n2 == this.arrayStart ? 1 : 0;
        if (n == 0) {
            this.setPaintArea();
        }
    }

    private int getFirstLineOfMenuItem(MenuItem menuItem) {
        int n = 0;
        int n2 = this.menuItems.size();
        for (int i = 0; i < n2; ++i) {
            MenuItem menuItem2 = (MenuItem)this.menuItems.get(i);
            if (menuItem2.isVisible()) {
                if (menuItem.equals(menuItem2)) break;
                n += this.menuItemRows[i];
            }
        }
        return n;
    }

    private void setFocusedAndSelectedPos(int n) {
        if (this.focusedDisplayLine == 0 && !this.cursorBar.isCursorVisible()) {
            this.arrayStart = 0;
            this.searchAndFocusClosestLineOnCurrentPage(0);
        } else if (this.focusedDisplayLine >= this.noOfDisplayLines) {
            this.focusedDisplayLine = this.noOfDisplayLines - 1;
            this.currPos = this.focusedDisplayLine % 4;
            this.arrayStart = this.focusedDisplayLine / 4 << 2;
            this.searchAndFocusClosestLineOnCurrentPage(this.focusedDisplayLine);
        } else if (this.isFocusable(this.focusedDisplayLine)) {
            this.cursorBar.showCursor(true);
        } else {
            this.searchAndFocusClosestLineOnCurrentPage(this.focusedDisplayLine);
        }
        if (this.cursorMode == 1) {
            this.resetMenuItemsHighlighting();
            int n2 = this.getSelectedDisplayLine();
            if (0 <= n2 && n2 < this.noOfDisplayLines) {
                this.focusedDisplayLine = this.selectedDisplayLine = n2;
                this.currPos = this.focusedDisplayLine % 4;
                this.arrayStart = this.focusedDisplayLine / 4 << 2;
            } else {
                this.selectedDisplayLine = this.focusedDisplayLine;
            }
            if (this.cursorBar.isCursorVisible()) {
                this.getMenuItem(this.focusedDisplayLine).setHighlighted(this.getMenuItemLine(this.focusedDisplayLine));
            }
        } else if (this.cursorMode == 2) {
            int n3 = this.getSelectedDisplayLine();
            CombiUtil.getLogChannel().log(10000000, "CombiMenu#setFocusedAndSelectedPos selectedDisplayLine: %1 displayLineToSelect: %2 focusedDisplayLine: %3", (long)this.selectedDisplayLine, (long)n3, (long)this.focusedDisplayLine);
            if (0 <= n3 && n3 < this.noOfDisplayLines && this.selectedDisplayLine == this.focusedDisplayLine) {
                this.focusedDisplayLine = n3;
                this.arrayStart = this.focusedDisplayLine - n;
                if (this.arrayStart < 0) {
                    this.arrayStart = this.focusedDisplayLine / 4 << 2;
                    this.currPos = this.focusedDisplayLine % 4;
                } else {
                    this.currPos = n;
                }
                this.cursorBar.setPosition(this.currPos, false);
            }
            this.selectedDisplayLine = n3;
            this.refreshSelection();
        }
    }

    private void searchAndFocusClosestLineOnCurrentPage(int n) {
        int n2 = -1;
        int n3 = 4;
        for (int i = 0; i < 4 && this.arrayStart + i < this.noOfDisplayLines; ++i) {
            int n4 = this.arrayStart + i;
            int n5 = Math.abs(n - n4);
            if (!(!this.isFocusable(n4) || n5 >= n3)) {
                n2 = n4;
                n3 = n5;
            }
        }
        if (n2 >= 0) {
            this.focusedDisplayLine = n2;
            this.currPos = this.focusedDisplayLine % 4;
            this.cursorBar.showCursor(true);
        } else {
            this.focusedDisplayLine = this.arrayStart;
            this.currPos = 0;
            this.cursorBar.showCursor(false);
        }
        this.cursorBar.setPosition(this.currPos, false);
    }

    private int calculateLineToFocus() {
        boolean b = false;
        int n = -1;
        if (super.model != null) {
            if (super.model.getModelType() == 2) {
                final int value = ((ChoiceModelGUI)super.model).getValue();
                CombiUtil.getLogChannel().log(10000000, "CombiMenu#calculateLineToFocus - focusSelectedMenuItemLine: %1, widgetIDToFocus: %2", this.focusSelectedMenuItemLine, value);
                n = 0;
                if (value != -1) {
                    final int size = super.menuItems.size();
                    for (int i = 0; i < size; ++i) {
                        final MenuItem menuItem = (MenuItem)super.menuItems.get(i);
                        if (menuItem.isVisible()) {
                            if (menuItem.getWidgetID() == value) {
                                b = true;
                                if (this.focusSelectedMenuItemLine) {
                                    final int selected = menuItem.getSelected();
                                    if (selected != -1) {
                                        n += selected;
                                    }
                                }
                                break;
                            }
                            else {
                                n += super.menuItemRows[i];
                            }
                        }
                    }
                    if (b) {
                        CombiUtil.getLogChannel().log(10000000, "CombiMenu#calculateLineToFocus - focus line: %1", n);
                    }
                    else {
                        CombiUtil.getLogChannel().log(10000000, "CombiMenu#calculateLineToFocus - widgetIDToFocus not found. Focus default line!");
                        n = -1;
                    }
                }
                else {
                    CombiUtil.getLogChannel().log(10000000, "CombiMenu#calculateLineToFocus - widgetIDToFocus is NONE. Focus default line");
                    n = -1;
                }
            }
            else {
                CombiUtil.getLogChannel().log(10000, "CombiMenu#connected wrong model connected model: %1 type: %2", super.model, super.model.getModelType());
            }
        }
        return n;
    }

    private void refreshStatus() {
        if (this.model != null) {
            int n = this.model.getStatus();
            this.focusSelectedMenuItemLine = (n & 1) == 1;
            this.cursorMergingAllowed = (n & 2) == 2;
        } else {
            this.focusSelectedMenuItemLine = true;
            this.cursorMergingAllowed = true;
        }
        CombiUtil.getLogChannel().log(10000000, "CombiMenu#refreshStatus() - focusSelectedMenuItemLine: %1, cursorMergingAllowed: %2", this.focusSelectedMenuItemLine, this.cursorMergingAllowed);
    }

    public void processModelUpdateEvent(ModelUpdateEvent modelUpdateEvent) {
        switch (modelUpdateEvent.getUpdateType()) {
            case 1: {
                break;
            }
            case 2: {
                boolean bl = this.cursorMergingAllowed;
                boolean bl2 = this.focusSelectedMenuItemLine;
                this.refreshStatus();
                if (this.cursorMergingAllowed && !bl) {
                    CombiUtil.getLogChannel().log(10000000, "CombiMenu#processModelUpdateEvent() - allow cursor merging!");
                    this.checkReturnTimerRestart(false);
                }
                if (!(!this.focusSelectedMenuItemLine || bl2 || this.noOfDisplayLines <= 0 || 0 > this.selectedDisplayLine || this.selectedDisplayLine >= this.noOfDisplayLines)) {
                    CombiUtil.getLogChannel().log(10000000, "CombiMenu#processModelUpdateEvent() - focus selectedDisplayLine: %1!", (long)this.selectedDisplayLine);
                    this.focusLine(this.selectedDisplayLine);
                }
                break;
            }
            default: {
                CombiUtil.getLogChannel().log(10000, "CombiMenu#processModelUpdateEvent unknown updateType: %1 ", (long)modelUpdateEvent.getUpdateType());
            }
        }
    }

    public void render(RedrawContext redrawContext) {
    }

    public String toString(AbstractCombiElement[] abstractCombiElementArray) {
        StringBuffer stringBuffer = new StringBuffer("CombiMenu - visible rows #" + this.currentVisibleRows + "\n");
        for (int i = 0; i < 4; ++i) {
            CombiTextElement combiTextElement = (CombiTextElement)abstractCombiElementArray[1 + i];
            stringBuffer.append("\t #").append(i).append(" | ").append(combiTextElement.text).append(" | ").append(combiTextElement.dirty).append("\n");
        }
        return stringBuffer.toString();
    }

    private void focusLine(int n) {
        int n2 = this.arrayStart;
        if (this.arrayStart <= n && n < this.arrayStart + 4) {
            this.focusedDisplayLine = n;
            this.currPos = this.focusedDisplayLine - this.arrayStart;
        } else {
            if (n < this.arrayStart) {
                if (n < 0) {
                    CombiUtil.getLogChannel().log(100000, "CombiMenu#focusLine lineToFocus out of range: %1 set lineToFocus to 0", (long)n);
                    n = 0;
                }
                int n3 = (this.arrayStart - n) / 4;
                if ((this.arrayStart - n) % 4 > 0) {
                    ++n3;
                }
                this.arrayStart -= n3 << 2;
                if (this.arrayStart < 0) {
                    this.arrayStart = 0;
                }
            } else {
                if (n >= this.noOfDisplayLines) {
                    CombiUtil.getLogChannel().log(100000, "CombiMenu#focusLine lineToFocus out of range: %1 noOfDisplayLines: %2 set lineToFocus to last line: %3", (long)n, (long)this.noOfDisplayLines, (long)(this.noOfDisplayLines - 1));
                    n = this.noOfDisplayLines - 1;
                }
                int n4 = (n - this.arrayStart) / 4;
                this.arrayStart += n4 << 2;
            }
            this.focusedDisplayLine = n;
            this.currPos = this.focusedDisplayLine - this.arrayStart;
        }
        if (n2 != this.arrayStart) {
            this.setPaintArea();
        }
        this.updateCursorBar();
        this.cursorBar.setPosition(this.currPos, false);
        this.cursorBar.showCursor(true);
    }

    private void checkReturnTimerRestart(boolean bl) {
        if (this.cursorMode == 2 && this.cursorReturnTimer != null) {
            if (this.selectedDisplayLine == -1 || this.selectedDisplayLine == this.focusedDisplayLine) {
                CombiUtil.getLogChannel().log(100000000, "CombiMenu#checkReturnTimerRestart - cancel cursorReturnTimer");
                this.cursorReturnTimer.cancel();
            } else if (this.cursorMergingAllowed) {
                if (bl || !this.cursorReturnTimer.isRunning()) {
                    CombiUtil.getLogChannel().log(100000000, "CombiMenu#checkReturnTimerRestart( %1 ) - restart cursorReturnTimer", bl);
                    this.cursorReturnTimer.restart();
                }
            } else {
                CombiUtil.getLogChannel().log(100000000, "CombiMenu#checkReturnTimerRestart - cursorMergingAllowed not allowed. Canceling timer if running: %1", this.cursorReturnTimer.isRunning());
                if (this.cursorReturnTimer.isRunning()) {
                    this.cursorReturnTimer.cancel();
                }
            }
        }
    }

    public void fireTimer(Timer timer) {
        CombiUtil.getLogChannel().log(100000000, "CombiMenu#fireTimer timer: %1 cursorReturnTimer: %2", (Object)timer, (Object)this.cursorReturnTimer);
        if (timer == this.cursorReturnTimer) {
            CombiUtil.getLogChannel().log(100000000, "CombiMenu#fireTimer noOfDisplayLines: %1 selectedDisplayLine: %2", (long)this.noOfDisplayLines, (long)this.selectedDisplayLine);
            if (this.noOfDisplayLines > 0 && 0 <= this.selectedDisplayLine && this.selectedDisplayLine < this.noOfDisplayLines) {
                this.focusLine(this.selectedDisplayLine);
                this.triggerRepaint();
            } else {
                CombiUtil.getLogChannel().log(10000, "CombiMenu#fireTimer selectedDisplayLine %1 out of bounds!", (long)this.selectedDisplayLine);
            }
        } else {
            super.fireTimer(timer);
        }
    }

    public void addDirtyCombiElements(final CombiElementBank combiElementBank, final boolean b) {
        if (b) {
            return;
        }
        if (super.children != null) {
            CombiWidget combiWidget = null;
            for (int size = super.children.size(), i = 0; i < size; ++i) {
                combiWidget = (CombiWidget)super.children.get(i);
                combiWidget.addDirtyCombiElements(combiElementBank, b);
                combiWidget.setDirtyFlag(false);
            }
        }
        int currentVisibleRows = (super.noOfDisplayLines - super.arrayStart < 4) ? (super.noOfDisplayLines - super.arrayStart) : 4;
        if (currentVisibleRows < 4 && super.separatorAdded) {
            ++currentVisibleRows;
        }
        if (currentVisibleRows < super.currentVisibleRows) {
            for (int n = super.currentVisibleRows - currentVisibleRows, j = 0; j < n; ++j) {
                final CombiTextElement textElement = combiElementBank.getTextElementAt(1 + (super.currentVisibleRows - 1) - j);
                if (textElement != null) {
                    textElement.setText("");
                    textElement.setHighlighted(false);
                }
                else {
                    CombiUtil.getLogChannel().log(10000, "CombiMenu#addDirtyCombiElements - element is null; currentVisible: %1, newVisible: %2", super.currentVisibleRows, currentVisibleRows);
                }
            }
        }
        super.currentVisibleRows = currentVisibleRows;
        this.flushMenuContent(combiElementBank);
    }

    private void flushMenuContent(CombiElementBank combiElementBank) {
        CombiCursorBarElement combiCursorBarElement = combiElementBank.getCursorBarElement();
        String string = combiCursorBarElement.showArrowUp ? "+" : "-";
        String string2 = combiCursorBarElement.showArrowDown ? "+" : "-";
        String string3 = combiCursorBarElement.dirty ? "D" : "C";
        CombiUtil.getLogChannel().log(10000000, "CombiMenu#flushMenuContent pos: %4, up: %1, down: %2, dirty: %3", (Object)string, (Object)string2, (Object)string3, (long)combiCursorBarElement.position);
        for (int i = 0; i < 4; ++i) {
            CombiTextElement combiTextElement = combiElementBank.getTextElementAt(1 + i);
            String string4 = combiTextElement.text;
            String string5 = combiTextElement.highlighted ? "+" : "-";
            string3 = combiTextElement.dirty ? "D" : "C";
            CombiUtil.getLogChannel().log(10000000, "CombiMenu#flushMenuContent %4: %1 (%2) [%3]", (Object)string4, (Object)string5, (Object)string3, (long)i);
        }
    }
}

