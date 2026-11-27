/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view.combi;

import de.audi.atip.hmi.event.TimerSyncer;
import de.audi.atip.hmi.event.WheelButtonEvent;
import de.audi.atip.hmi.intercommunication.CombiMenuConstants;
import de.audi.atip.hmi.modelaccess.ButtonModelGUI;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.atip.timer.Timer;
import de.audi.atip.timer.TimerListener;
import de.audi.tghu.hmi.view.AbstractCursorBarWidget;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.IMenuManager;
import de.audi.tghu.hmi.view.Layout;
import de.audi.tghu.hmi.view.MenuItem;
import de.audi.tghu.hmi.view.RedrawContext;
import de.audi.tghu.hmi.view.combi.CombiUtil;
import de.audi.tghu.hmi.view.combi.CombiWidget;
import de.audi.tghu.hmi.view.combi.IDeferredExitManager;
import de.audi.tghu.hmi.view.combi.Separator;
import java.util.ArrayList;

public abstract class AbstractCombiMenu
extends AbstractWidget
implements CombiWidget,
IMenuManager,
TimerListener,
IDeferredExitManager,
CombiMenuConstants {
    public static final int X = 0;
    public static final int Y = 0;
    public static final int WIDTH = 300;
    public static final int HEIGHT = 165;
    public static final int MAX_ROWS = 4;
    public static final int CONFIRM_MODE = 0;
    public static final int SINGLE_MODE = 1;
    public static final int DOUBLE_MODE = 2;
    protected static final int MENU_ITEM_MULTIPLYER = 10000;
    protected static final int NONE_SELECTED = -1;
    protected static final long CURSOR_RETURN_TIME = 10000L;
    protected static final int FOCUS_DEFAULT_LINE = -1;
    protected int cursorBarWidth = 0;
    protected Timer cursorReturnTimer = null;
    protected int currentVisibleRows = 0;
    protected ArrayList menuItems = new ArrayList();
    protected int[] menuItemRows = null;
    protected AbstractCursorBarWidget cursorBar = null;
    protected Separator separator = null;
    protected boolean separatorAdded = false;
    protected int maxNumberOfRows = 0;
    protected int noOfDisplayLines = 0;
    protected int cursorMode = 1;
    protected int selectedDisplayLine = -1;
    protected int arrayStart = 0;
    protected int currPos = 0;
    protected int rowOverall;
    protected int rowHeight;
    protected int focusedDisplayLine = 0;
    protected boolean notifyFocusedLine = false;
    protected int previousFocusedDisplayLine = -1;
    protected int[] displayLines = null;
    protected Timer deferredAutoExitTimer = null;
    protected ButtonModelGUI deferredAutoExitModel = null;
    protected boolean dirtyFlag = false;
    protected boolean wrapAround = false;
    protected boolean connectedStatus = false;

    public AbstractCombiMenu() {
        this.role |= 2;
        this.role |= 0x400;
    }

    public void setCursorMode(int n) {
        this.cursorMode = n;
        if (this.cursorBar != null && this.cursorMode == 0) {
            this.cursorBar.showCursor(false);
        }
    }

    public void setSeparator(Separator separator) {
        if (this.separator != null) {
            super.remove(separator);
        }
        this.separator = separator;
        super.add(separator);
    }

    public void add(AbstractWidget abstractWidget) {
        if (abstractWidget.isInstance(1)) {
            this.menuItems.add(abstractWidget);
        } else if (abstractWidget.isInstance(4)) {
            if (this.cursorBar != null) {
                this.remove(this.cursorBar);
            }
            this.cursorBar = (AbstractCursorBarWidget)abstractWidget;
        } else {
            CombiUtil.getLogChannel().log(1000000, "CombiMenu#add Trying to add invalid item to menu: %1", (Object)abstractWidget);
        }
        super.add(abstractWidget);
    }

    public void remove(AbstractWidget abstractWidget) {
        if (this.menuItems == null) {
            return;
        }
        if (abstractWidget.isInstance(1)) {
            this.menuItems.remove(abstractWidget);
        } else if (abstractWidget.isInstance(4)) {
            this.cursorBar = null;
        }
        super.remove(abstractWidget);
    }

    protected void initConnect(HMITerminalImpl hMITerminalImpl, AbstractScreenFactory abstractScreenFactory) {
        super.initConnect(hMITerminalImpl, abstractScreenFactory);
        Layout layout = hMITerminalImpl.getLayout();
        this.rowHeight = layout.getRowHeight();
        this.rowOverall = layout.getRowOverall();
        this.currentVisibleRows = 4;
        this.deferredAutoExitModel = null;
    }

    public void disconnecting() {
        if (this.cursorReturnTimer != null && this.cursorReturnTimer.isRunning()) {
            this.cursorReturnTimer.cancel();
        }
        this.setConnected(false);
        super.disconnecting();
    }

    public void setWrapAround(boolean bl) {
        this.wrapAround = bl;
    }

    public void notifyFocused(boolean bl) {
        this.notifyFocusedLine = bl;
    }

    protected void notifyFocusedLine() {
        if (this.noOfDisplayLines > 0) {
            MenuItem menuItem2 = this.getMenuItem(this.focusedDisplayLine);
            MenuItem menuItem;
            if (this.previousFocusedDisplayLine >= 0 && (menuItem = this.getMenuItem(this.previousFocusedDisplayLine)) != null && menuItem2 != menuItem) {
                menuItem.notifyFocusedPosition(-1);
            }
            menuItem2.notifyFocusedPosition(this.getMenuItemLine(this.focusedDisplayLine));
            this.previousFocusedDisplayLine = this.focusedDisplayLine;
        }
    }

    protected MenuItem getMenuItem(int n) {
        if (0 <= n && n < this.noOfDisplayLines) {
            return (MenuItem)this.menuItems.get(this.displayLines[n] / 10000);
        }
        CombiUtil.getLogChannel().log(10000, "CombiMenu#getMenuItem: invalid displayLine: %1", (long)n);
        return null;
    }

    protected int getMenuItemLine(int n) {
        if (n < this.noOfDisplayLines) {
            return this.displayLines[n] % 10000;
        }
        CombiUtil.getLogChannel().log(10000, "CombiMenu#getMenuItemLine: invalid displayLine: %1", (long)n);
        return -1;
    }

    protected void resetMenuItemsHighlighting() {
        for (int size = this.menuItems.size(), i = 0; i < size; ++i) {
            ((MenuItem)this.menuItems.get(i)).setHighlighted(-1);
        }
    }

    protected boolean isHintSet(int n, int n2) {
        return (n & n2) != 0;
    }

    protected void setConnected(boolean bl) {
        this.connectedStatus = bl;
    }

    protected boolean isConnected() {
        return this.connectedStatus;
    }

    public int getTabulatorPosition(int n) {
        return 0;
    }

    public void comboBoxStateChanged(boolean bl) {
    }

    public void render(RedrawContext redrawContext) {
    }

    public int getPaintAreaWidth() {
        return this.width - this.cursorBar.getCursorWidth();
    }

    public void setPageCount(int n, int n2) {
    }

    public void keyTurned(WheelButtonEvent wheelButtonEvent) {
        if (this.deferredAutoExitTimer != null && this.deferredAutoExitTimer.isRunning()) {
            CombiUtil.getLogChannel().log(10000000, "AbstractCombiMenu#keyTurned() - cancel deferredAutoExitTimer");
            this.deferredAutoExitTimer.cancel();
        }
    }

    public void sizeChanged(MenuItem menuItem, boolean bl, int n, int n2, int n3, int n4) {
    }

    public void moveViewport(int n, int n2) {
    }

    public void cancelTimer(Timer timer) {
        CombiUtil.getLogChannel().log(100000000, "AbstractCombiMenu#cancelTimer timer: %1", (Object)timer);
    }

    public void fireTimer(Timer timer) {
        CombiUtil.getLogChannel().log(10000000, "AbstractCombiMenu#fireTimer timer: %1 deferredAutoExitTimer %2", (Object)timer, (Object)this.deferredAutoExitTimer);
        if (timer == this.deferredAutoExitTimer) {
            CombiUtil.getLogChannel().log(10000000, "AbstractCombiMenu#fireTimer - deferredAutoExitTimer expired. (deferredAutoExitModel: %1)", (Object)this.deferredAutoExitModel);
            if (this.deferredAutoExitModel != null) {
                this.deferredAutoExitModel.keyPressed();
                this.deferredAutoExitModel.keyTyped();
            }
        } else {
            CombiUtil.getLogChannel().log(100000, "AbstractCombiMenu#fireTimer unknown timer fired: %1", (Object)timer);
        }
    }

    public void triggerAutoExit(ButtonModelGUI buttonModelGUI) {
        CombiUtil.getLogChannel().log(10000000, "AbstractCombiMenu#triggerAutoExit() - deferredAutoExitModel: %1", (Object)buttonModelGUI);
        this.deferredAutoExitModel = buttonModelGUI;
        if (buttonModelGUI != null) {
            if (this.deferredAutoExitTimer == null) {
                this.deferredAutoExitTimer = new Timer(2000L, true, new TimerSyncer(this));
            }
            this.deferredAutoExitTimer.restart();
        }
    }

    public boolean isCell() {
        return false;
    }

    public boolean isFrame() {
        return false;
    }

    public void setLogicalWidgetID(int n) {
    }

    public void setDirtyFlag(boolean bl) {
        this.dirtyFlag = bl;
    }
}

