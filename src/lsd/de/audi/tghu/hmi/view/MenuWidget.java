/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.atip.base.Framework;
import de.audi.atip.hmi.event.KeyEvent;
import de.audi.atip.hmi.event.ModelUpdateEvent;
import de.audi.atip.hmi.event.TimerSyncer;
import de.audi.atip.hmi.event.WheelButtonEvent;
import de.audi.atip.hmi.modelaccess.ChoiceModelGUI;
import de.audi.atip.hmi.modelaccess.HMIModelGUI;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.atip.log.LogChannel;
import de.audi.atip.timer.Timer;
import de.audi.atip.timer.TimerListener;
import de.audi.tghu.hmi.view.AbstractCursorBarWidget;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.Animation;
import de.audi.tghu.hmi.view.AnimationController;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.IMenuManagerAnimate;
import de.audi.tghu.hmi.view.Layout;
import de.audi.tghu.hmi.view.LineEngine;
import de.audi.tghu.hmi.view.ListWidget;
import de.audi.tghu.hmi.view.MenuItem;
import de.audi.tghu.hmi.view.RedrawContext;
import de.audi.tghu.hmi.view.WidgetPersistenceManager;
import de.audi.tghu.hmi.view.WidgetStorageObject;
import fi.hybrid.hwg.Bitmap;
import fi.hybrid.hwg.Composite;
import java.text.Collator;
import java.util.ArrayList;
import java.util.Collections;
import java.util.Comparator;
import java.util.Locale;
import java.util.List;
import fi.hybrid.hwg.Drawable;

public class MenuWidget
extends AbstractWidget
implements TimerListener,
IMenuManagerAnimate {
    private static final int BITMAP_INDEX_MOVE_CURSOR = 6;
    private static final int MENU_ITEM_MULTIPLYER = 10000;
    private static final int CALL_VISIBILITY_CHANGED = 1;
    private static final int CALL_SIZE_CHANGED = 2;
    private static final int CALL_SELECTION_CHANGED = 4;
    public static final int CONFIRM_MODE = 0;
    public static final int SINGLE_MODE = 1;
    public static final int DOUBLE_MODE = 2;
    public static final int MOVE_MODE = 3;
    protected static final int PAGE_FLIP_UP = 1;
    protected static final int PAGE_FLIP_DOWN = -1;
    protected static int[] currentTabulators = new int[5];
    protected AbstractCursorBarWidget cursorBar = null;
    protected Timer cursorReturnTimer = null;
    protected boolean waitForCursorReturnTimer = false;
    protected Timer toolTipTimer = null;
    protected int toolTipTime = 2000;
    protected boolean waitForToolTipTimer = false;
    protected boolean toolTipVisible = false;
    private long cursorMergeTime = 10000L;
    private boolean keepToolTipShown = false;
    protected int[] defaultTabulators = null;
    protected boolean notifyFocusedLine = false;
    protected int focusedDisplayLine = 0;
    protected int rowsPerPage = 5;
    protected ArrayList menuItems = new ArrayList();
    private int[] menuItemRows = null;
    private int[] displayLines = null;
    protected int arrayStart = 0;
    protected int currPos = 0;
    private int cursorMode = 1;
    private int maxNumberOfRows = 0;
    protected int noOfDisplayLines = 0;
    private int previousFocusedDisplayLine = -1;
    protected int selectedDisplayLine = -1;
    protected int rowOverall;
    protected int rowHeight;
    protected Animation animation = null;
    private int animationTarget = 0;
    protected int pageFlipped = 0;
    private int firstRenderedLine = 0;
    private int lastRenderedLine = 0;
    protected int paintAreaWidth = 0;
    protected int initialPosition = 0;
    private Composite moveCursorComposite = null;
    protected boolean connected = false;
    protected boolean cursorIsUserControlled = false;
    protected boolean cursorsAreMerged = false;
    private boolean jumpToFirstSelectionActive = true;
    private int callBuffer = 0;
    private int hintBuffer = 0;
    private boolean waitFadingStartedByMenu = false;
    private boolean sortItemsAlphabetically = false;
    private int hkReturnBehaviorModelID = -1;
    protected static final LogChannel menuLogCh = Framework.getLogChannel("Fw.Widgets.Menu");

    public MenuWidget() {
        this.role |= 2;
    }

    public MenuWidget(int n, int n2, int n3, int n4) {
        this();
        this.setBounds(n, n2, n3, n4);
    }

    protected int getCompositeCount() {
        return 2;
    }

    public void setCursorMode(int n) {
        this.cursorMode = n;
        if (this.cursorBar != null && this.cursorMode == 0) {
            this.cursorBar.showCursor(false);
        }
    }

    public int getCursorMode() {
        return this.cursorMode;
    }

    public void setDefaultTabulatorPosition(int n, int n2) {
        if (0 <= n && n < 5) {
            if (this.defaultTabulators == null) {
                this.defaultTabulators = new int[5];
            }
            this.defaultTabulators[n] = n2;
        }
    }

    public int getTabulatorPosition(int n) {
        int n2 = 0;
        if (currentTabulators != null && 0 <= n && n < 5) {
            n2 = currentTabulators[n];
        }
        return n2;
    }

    public int getPaintAreaWidth() {
        return this.paintAreaWidth;
    }

    protected void initializePaintAreaWidth() {
        this.paintAreaWidth = this.width - this.cursorBar.getCursorWidth();
    }

    public void setVisibleRows(int n) {
        this.rowsPerPage = n;
    }

    public int getVisibleRows() {
        return this.rowsPerPage;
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
            menuLogCh.log(1000000, "MenuWidget#add Trying to add invalid item to menu: %1", (Object)abstractWidget);
        }
        super.add(abstractWidget);
    }

    public void cancelTimer(Timer timer) {
        AbstractWidget.logChannel.log(100000000, "MenuWidget#cancelTimer timer: %1 cursorReturnTimer: %2", (Object)timer, (Object)this.cursorReturnTimer);
    }

    public void clearMenu() {
        this.menuItems.clear();
        if (this.children != null) {
            int n = this.children.size();
            for (int i = n - 1; i >= 0; --i) {
                this.children.remove(i);
            }
        }
    }

    public void comboBoxStateChanged(final boolean b) {
        for (int size = this.menuItems.size(), i = 0; i < size; ++i) {
            ((MenuItem)this.menuItems.get(i)).comboBoxOpened(b);
        }
    }

    public void connected(HMITerminalImpl hMITerminalImpl, AbstractScreenFactory abstractScreenFactory, boolean bl) {
        menuLogCh.log(10000000, "MenuWidget#connected menu items size: %1", (long)this.menuItems.size());
        this.initConnect(hMITerminalImpl, abstractScreenFactory);
        AnimationController animationController = hMITerminalImpl.getAnimationController();
        animationController.registerWidget(this, 0);
        this.resetHighlighting();
        this.callBuffer = 0;
        this.hintBuffer = 0;
        if (this.cursorBar != null) {
            this.initializePaintAreaWidth();
            int n = this.menuItems.size();
            if (this.menuItemRows == null || this.menuItemRows.length != n) {
                this.menuItemRows = new int[n];
            }
            for (int i = 0; i < n; ++i) {
                MenuItem menuItem = (MenuItem)this.menuItems.get(i);
                menuItem.setVisibleRowsPerPage(this.rowsPerPage);
                menuItem.connected(hMITerminalImpl, abstractScreenFactory, bl);
            }
            if (this.sortItemsAlphabetically) {
                MenuWidget.sortMenuItems(this.menuItems, abstractScreenFactory.getLanguage());
            }
            this.cursorBar.setLineNumbers(this.rowsPerPage);
            this.cursorBar.connected(hMITerminalImpl, abstractScreenFactory, bl);
            this.cursorIsUserControlled = false;
            animationController.prepareMenuClipping(this.getParentContainerCompositeID());
            this.initializeArrays();
            this.refreshDisplayLineList();
            this.restoreState();
            if (this.noOfDisplayLines > 0) {
                this.selectedDisplayLine = this.getSelectedDisplayLine();
                if (this.cursorMode == 1 || this.cursorMode == 3) {
                    if (this.selectedDisplayLine != -1) {
                        this.setFocusedAndSelectedPos(this.currPos, 0);
                    } else if (bl) {
                        if (this.initialPosition > 0) {
                            this.arrayStart = this.initialPosition / this.rowsPerPage * this.rowsPerPage;
                            this.currPos = this.initialPosition % this.rowsPerPage;
                            this.focusedDisplayLine = this.initialPosition;
                            this.setFocusedAndSelectedPos(this.currPos, 0);
                        } else {
                            this.arrayStart = 0;
                            this.focusedDisplayLine = 0;
                            this.searchAndFocusFirstLineOnThisPage();
                        }
                    } else {
                        if (this.focusedDisplayLine >= this.noOfDisplayLines) {
                            this.focusedDisplayLine = this.noOfDisplayLines - 1;
                        }
                        this.currPos = this.focusedDisplayLine % this.rowsPerPage;
                        this.arrayStart = this.focusedDisplayLine / this.rowsPerPage * this.rowsPerPage;
                        if (!this.isFocusable(this.focusedDisplayLine)) {
                            this.searchAndFocusFirstLineOnThisPage();
                        }
                    }
                    if (this.model != null) {
                        if (this.model.getModelType() == 2) {
                            this.focusedDisplayLine = this.calculateFocusedLine();
                            menuLogCh.log(10000000, "MenuWidget#connected focusedDisplayLine: %1 noOfDisplayLines: %2", (long)this.focusedDisplayLine, (long)this.noOfDisplayLines);
                            this.arrayStart = this.focusedDisplayLine / this.rowsPerPage * this.rowsPerPage;
                            this.currPos = this.focusedDisplayLine % this.rowsPerPage;
                            this.setFocusedAndSelectedPos(this.currPos, 0);
                        } else {
                            menuLogCh.log(10000, "MenuWidget#connected wrong model connected model: %1 type: %2", (Object)this.model, (long)this.model.getModelType());
                        }
                    }
                } else if (this.cursorMode == 2) {
                    if (this.selectedDisplayLine == -1) {
                        this.arrayStart = 0;
                        this.searchAndFocusFirstLineOnThisPage();
                        this.jumpToFirstSelectionActive = true;
                    } else {
                        this.focusedDisplayLine = this.selectedDisplayLine;
                        this.arrayStart = this.focusedDisplayLine / this.rowsPerPage * this.rowsPerPage;
                        this.currPos = this.focusedDisplayLine % this.rowsPerPage;
                        MenuItem menuItem = this.getMenuItem(this.focusedDisplayLine);
                        if (menuItem != null) {
                            int n2 = this.getMenuItemLine(this.focusedDisplayLine);
                            menuItem.setHighlighted(n2);
                        }
                        this.jumpToFirstSelectionActive = false;
                    }
                }
                if (this.notifyFocusedLine) {
                    MenuItem menuItem = this.getMenuItem(this.focusedDisplayLine);
                    MenuItem menuItem2;
                    for (int n3 = this.menuItems.size(), i = 0; i < n3; ++i) {
                        menuItem2 = (MenuItem)this.menuItems.get(i);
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
            }
            this.handleCursorVisibility(false);
            if (this.cursorMode == 2 && this.cursorReturnTimer == null) {
                this.cursorReturnTimer = new Timer(this.cursorMergeTime, true, new TimerSyncer(this));
            }
            this.restartToolTipTimer();
            this.setCursorPosition(this.currPos, false);
            this.updateCursorBarArrows();
            this.setPaintArea();
            this.setCompositesDirty(true);
            this.connected = true;
            if (this.model != null) {
                this.setStatus(this.model.getStatus());
            }
        }
    }

    protected void initConnect(HMITerminalImpl hMITerminalImpl, AbstractScreenFactory abstractScreenFactory) {
        super.initConnect(hMITerminalImpl, abstractScreenFactory);
        Layout layout = hMITerminalImpl.getLayout();
        this.rowHeight = layout.getRowHeight();
        this.rowOverall = layout.getRowOverall();
    }

    public void disconnecting() {
        menuLogCh.log(10000000, "MenuWidget#disconnecting menu items size: %1", (long)this.menuItems.size());
        if (this.cursorReturnTimer != null && !this.cursorReturnTimer.isCanceled()) {
            this.cursorReturnTimer.cancel();
        }
        this.waitForCursorReturnTimer = false;
        MenuItem menuItem = this.getMenuItem(this.focusedDisplayLine);
        if (menuItem != null && menuItem.supportsToolTip()) {
            menuItem.showToolTip(0, 0, false);
        }
        if (this.toolTipTimer != null && !this.toolTipTimer.isCanceled()) {
            this.toolTipTimer.cancel();
        }
        this.waitForToolTipTimer = false;
        this.toolTipVisible = false;
        if (this.animation != null) {
            this.terminal.getAnimationController().releaseAnimation(this.animation);
            this.animation = null;
        }
        if (this.moveCursorComposite != null) {
            this.moveCursorComposite.clearDrawables();
            this.terminal.getHWGManager().destroyDrawable(this.moveCursorComposite);
            this.moveCursorComposite = null;
        }
        this.connected = false;
        this.storeState();
        this.propagateDisconnecting();
    }

    private void storeState() {
        if (this.cursorMode == 1 || this.cursorMode == 3) {
            WidgetPersistenceManager widgetPersistenceManager = this.terminal.getWidgetPersistenceManager();
            WidgetStorageObject widgetStorageObject = widgetPersistenceManager.getStorageObject();
            if (widgetStorageObject == null) {
                widgetStorageObject = new WidgetStorageObject(this.focusedDisplayLine);
            } else {
                widgetStorageObject.setValue(this.focusedDisplayLine);
            }
            widgetPersistenceManager.store(widgetStorageObject);
        }
    }

    private void restoreState() {
        if (this.cursorMode == 1 || this.cursorMode == 3) {
            WidgetPersistenceManager widgetPersistenceManager = this.terminal.getWidgetPersistenceManager();
            WidgetStorageObject widgetStorageObject = widgetPersistenceManager.read();
            if (widgetStorageObject != null) {
                this.focusedDisplayLine = widgetStorageObject.getValue();
            } else {
                menuLogCh.log(1000000, "MenuWidget#restoreState trying to read storageObject but storage object is null (maybe a down transition problem ?)");
            }
        }
    }

    public void fireTimer(Timer timer) {
        menuLogCh.log(100000000, "MenuWidget#fireTimer timer: %1 cursorReturnTimer: %2", (Object)timer, (Object)this.cursorReturnTimer);
        if (timer == this.cursorReturnTimer && this.waitForCursorReturnTimer) {
            menuLogCh.log(100000000, "MenuWidget#fireTimer noOfDisplayLines: %1 selectedDisplayLine: %2", (long)this.noOfDisplayLines, (long)this.selectedDisplayLine);
            if (this.noOfDisplayLines > 0 && 0 <= this.selectedDisplayLine && this.selectedDisplayLine < this.noOfDisplayLines) {
                this.hideToolTip(this.focusedDisplayLine);
                this.focusLine(this.selectedDisplayLine, true);
                this.cursorIsUserControlled = false;
                this.restartToolTipTimer();
            }
        } else if (timer == this.toolTipTimer && this.waitForToolTipTimer && !this.terminal.getAnimationController().isAnimationRunning(8)) {
            MenuItem menuItem = this.getMenuItem(this.focusedDisplayLine);
            if (menuItem != null && this.showToolTip(this.focusedDisplayLine)) {
                this.triggerRepaint();
            }
        } else {
            menuLogCh.log(10000000, "MenuWidget#fireTimer timer ignored because menu doesn't wait for that timer anymore: %1", (Object)timer);
        }
        this.handleCursorVisibility(false);
    }

    private void focusLine(int n, boolean bl) {
        int n2 = this.arrayStart;
        if (this.arrayStart <= n && n < this.arrayStart + this.rowsPerPage) {
            this.focusedDisplayLine = n;
            this.currPos = this.focusedDisplayLine - this.arrayStart;
            this.updateCursorBarArrows();
            this.setCursorPosition(this.currPos, bl);
        } else {
            if (n < this.arrayStart) {
                if (n < 0) {
                    AbstractWidget.logChannel.log(10000, "MenuWidget#focusLine lineToFocus out of range: %1 set lineToFocus to 0", (long)n);
                    n = 0;
                }
                int n3 = (this.arrayStart - n) / this.rowsPerPage;
                if ((this.arrayStart - n) % this.rowsPerPage > 0) {
                    ++n3;
                }
                this.arrayStart -= n3 * this.rowsPerPage;
                if (this.arrayStart < 0) {
                    this.arrayStart = 0;
                }
            } else {
                if (n >= this.noOfDisplayLines) {
                    AbstractWidget.logChannel.log(10000, "MenuWidget#focusLine lineToFocus out of range: %1 noOfDisplayLines: %2 set lineToFocus to last line: %3", (long)n, (long)this.noOfDisplayLines, (long)(this.noOfDisplayLines - 1));
                    n = this.noOfDisplayLines - 1;
                }
                int n4 = (n - this.arrayStart) / this.rowsPerPage;
                this.arrayStart += n4 * this.rowsPerPage;
            }
            this.focusedDisplayLine = n;
            this.currPos = this.focusedDisplayLine - this.arrayStart;
            if (this.arrayStart < n2) {
                this.pageFlipped = n2 - this.arrayStart;
            } else {
                this.pageFlipped = (n2 - this.arrayStart) / this.rowsPerPage * this.rowsPerPage;
            }
            this.setCursorPosition(this.currPos, false);
            if (bl) {
                this.scrollAnimation(n2);
            }
            this.pageFlipped = 0;
        }
    }

    protected boolean showToolTip(int n) {
        boolean bl = false;
        MenuItem menuItem = this.getMenuItem(n);
        if (menuItem != null && menuItem.supportsToolTip()) {
            menuItem.showToolTip(this.getMenuItemLine(n), this.currPos, true);
            this.waitForToolTipTimer = false;
            this.toolTipVisible = true;
            bl = true;
        }
        return bl;
    }

    protected void hideToolTip(int n) {
        MenuItem menuItem = this.getMenuItem(n);
        if (menuItem != null && menuItem.supportsToolTip()) {
            menuItem.showToolTip(0, 0, false);
            if (this.toolTipTimer != null && this.toolTipTimer.isRunning()) {
                this.toolTipTimer.cancel();
            }
            this.waitForToolTipTimer = false;
            this.toolTipVisible = false;
        }
    }

    private void showMoveCursor() {
        if (this.moveCursorComposite != null) {
            this.terminal.getHWGManager().addDrawable(this.moveCursorComposite, 25, this.compositeID);
        }
    }

    private void hideMoveCursor() {
        if (this.moveCursorComposite != null) {
            this.terminal.getHWGManager().releaseDrawable(this.moveCursorComposite, this.compositeID);
        }
    }

    public void keyPressed(final KeyEvent keyEvent) {
        AbstractWidget.logChannel.log(100000000, "MenuWidget#keyPressed on absolute line: %1 which is pageLine: %2", this.focusedDisplayLine, this.currPos);
        this.cursorIsUserControlled = true;
        if (this.jumpToFirstSelectionActive && this.noOfDisplayLines > 0) {
            this.jumpToFirstSelectionActive = false;
        }
        this.checkReturnTimerRestart(true);
        final int keyCode = keyEvent.getKeyCode();
        if (super.model != null && super.model.getStatus() == 0) {
            AbstractWidget.logChannel.log(10000000, "MenuWidget#keyPressed model status is WAITING - ignoring press events");
        }
        else if (!keyEvent.isConsumed() && (keyCode == 17 || keyCode == 15)) {
            if (this.hkReturnBehaviorModelID != -1 && keyCode == 15) {
                this.handleHKReturn(keyEvent);
                if (this.cursorMode == 2) {
                    this.checkReturnTimerRestart(true);
                }
            }
            else if (this.cursorBar.isCursorVisible()) {
                final MenuItem menuItem = this.getMenuItem(this.focusedDisplayLine);
                if (menuItem != null) {
                    menuItem.keyPressed(keyEvent, this.getMenuItemLine(this.focusedDisplayLine));
                }
            }
            else if (this.cursorMode == 0) {
                final MenuItem menuItem2 = this.getMenuItem(this.focusedDisplayLine);
                if (menuItem2 != null) {
                    menuItem2.keyPressed(keyEvent, this.getMenuItemLine(this.focusedDisplayLine));
                }
            }
        }
    }

    public void keyReleased(final KeyEvent keyEvent) {
        AbstractWidget.logChannel.log(100000000, "MenuWidget#keyReleased event at menu - menu passes event to focused menu item");
        final int keyCode = keyEvent.getKeyCode();
        if (!keyEvent.isConsumed() && (keyCode == 17 || keyCode == 15)) {
            final MenuItem menuItem = this.getMenuItem(this.focusedDisplayLine);
            if (menuItem != null) {
                menuItem.keyReleased(keyEvent, this.getMenuItemLine(this.focusedDisplayLine));
            }
        }
    }

    public void keyTurned(final WheelButtonEvent wheelButtonEvent) {
        this.cursorIsUserControlled = true;
        if (this.jumpToFirstSelectionActive && this.noOfDisplayLines > 0) {
            this.jumpToFirstSelectionActive = false;
        }
        if (super.model != null && super.model.getStatus() == 0) {
            AbstractWidget.logChannel.log(10000000, "MenuWidget#keyTurned model status is WAITING - ignoring turn events");
        }
        else if (this.noOfDisplayLines > 0) {
            final int direction = wheelButtonEvent.getDirection();
            final int clickCount = wheelButtonEvent.getClickCount();
            final MenuItem menuItem = this.getMenuItem(this.focusedDisplayLine);
            if (menuItem != null) {
                menuItem.keyTurned(wheelButtonEvent);
                final int focusedDisplayLine = this.focusedDisplayLine;
                if (!wheelButtonEvent.isConsumed()) {
                    this.pageFlipped = 0;
                    final int arrayStart = this.arrayStart;
                    boolean b = true;
                    for (int i = 0; i < clickCount; ++i) {
                        if (direction == 0) {
                            b &= this.decMenuPosition(clickCount);
                        }
                        else if (direction == 1) {
                            b &= this.incMenuPosition(clickCount);
                        }
                    }
                    if (this.cursorBar != null) {
                        this.setCursorPosition(this.currPos, b);
                    }
                    if (focusedDisplayLine != this.focusedDisplayLine) {
                        this.keepToolTipShown = false;
                        this.hideToolTip(focusedDisplayLine);
                    }
                    if (this.pageFlipped != 0) {
                        this.scrollAnimation(arrayStart);
                        this.pageFlipped = 0;
                    }
                    if (this.cursorMode == 1) {
                        if (!this.isScrollAnimationRunning() && this.focusedDisplayLine != focusedDisplayLine && focusedDisplayLine >= 0) {
                            final MenuItem menuItem2 = this.getMenuItem(focusedDisplayLine);
                            if (menuItem2 != null && menuItem2.isHighlighted(this.getMenuItemLine(focusedDisplayLine))) {
                                menuItem2.setHighlighted(-1);
                            }
                        }
                    }
                    else if (this.cursorMode == 2) {
                        this.checkReturnTimerRestart(true);
                    }
                    wheelButtonEvent.consume();
                }
            }
        }
    }

    private void checkReturnTimerRestart(boolean bl) {
        if (this.cursorReturnTimer != null) {
            if (this.selectedDisplayLine == -1 || this.selectedDisplayLine == this.focusedDisplayLine) {
                this.cursorReturnTimer.cancel();
                this.waitForCursorReturnTimer = false;
            } else if (bl || !this.cursorReturnTimer.isRunning()) {
                this.cursorReturnTimer.restart();
                this.waitForCursorReturnTimer = true;
            }
        }
    }

    protected void scrollAnimation(int n) {
        AnimationController animationController = this.terminal.getAnimationController();
        if (this.animation == null) {
            this.animation = animationController.getAnimation();
        }
        if (this.animation.isAnimating()) {
            this.animationTarget += this.pageFlipped * this.rowOverall;
            this.animation.setTarget(this.animationTarget);
        } else {
            if (this.cursorMode == 1 && !this.isCursorAnimationRunning()) {
                this.resetHighlighting();
                this.triggerRepaint();
            }
            animationController.prepareAnimation(0);
            this.preparePageFlipAnimation(n);
            this.firstRenderedLine = n;
            this.lastRenderedLine = n + this.rowsPerPage < this.noOfDisplayLines ? n + this.rowsPerPage - 1 : this.noOfDisplayLines - 1;
            this.animationTarget = this.pageFlipped * this.rowOverall;
            this.animation.startDynamicAnimation(0.0f, this.animationTarget, 0, false, this);
        }
    }

    protected void preparePageFlipAnimation(int n) {
        MenuItem menuItem;
        int n2 = -1;
        int n3 = -1;
        int n4 = 0;
        if (n + this.rowsPerPage > this.noOfDisplayLines) {
            n4 = this.noOfDisplayLines - n;
        }
        else {
            n4 = this.rowsPerPage;
        }
        int i = n4;
        int n5 = n + n4;
        int n6 = 0;
        int n7 = 0;
        int n8 = 0;
        int n9 = 0;
        for (; i > 0; i -= n9) {
            int n10 = n5 - i;
            n2 = this.displayLines[n10] / 10000;
            menuItem = (MenuItem)this.menuItems.get(n2);
            if (n3 >= 0 && n2 == n3) break;
            n6 = this.getMenuItemLine(n10);
            n7 = this.menuItemRows[n2];
            n8 = n7 - n6;
            if (n8 > i) {
                n9 = i;
            }
            else {
                n9 = n8;
            }
            menuItem.preparePageFlipAnimation(n9);
            n3 = n2;
        }
        this.hideMoveCursor();
    }

    public void notifyFocused(boolean bl) {
        this.notifyFocusedLine = bl;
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

    public void render(RedrawContext redrawContext) {
        LineEngine.getInstance().setMenuManager(this);
        AbstractWidget.logChannel.log(100000000, "MenuWidget#paint before updateTabulators call, ComboBoxTab: %1", (long)currentTabulators[3]);
        this.updateTabulators(redrawContext);
        if (this.cursorMode == 3 && this.moveCursorComposite == null) {
            this.createMoveCursor(redrawContext);
        }
        AbstractWidget.logChannel.log(100000000, "MenuWidget#paint after updateTabulators call, ComboBoxTab: %1", (long)currentTabulators[3]);
    }

    private void createMoveCursor(RedrawContext redrawContext) {
        this.compositeID = redrawContext.getCompositeID();
        Bitmap bitmap = this.getBitmap(6);
        this.moveCursorComposite = this.terminal.getHWGManager().getComposite(bitmap.getWidth(), bitmap.getHeight());
        this.moveCursorComposite.addDrawable(bitmap, 10);
        this.adjustMoveCursorPosition();
        this.terminal.getHWGManager().addDrawable(this.moveCursorComposite, 25, this.compositeID);
    }

    public float renderNextLine(float f, boolean bl) {
        if (this.lastRenderedLine < this.noOfDisplayLines - 1) {
            if (bl) {
                int n = this.lastRenderedLine + 1;
                int n2 = this.getMenuItem(n).renderNextLine(this.getMenuItemLine(n), (int)f, this.paintAreaWidth, this.rowHeight);
                this.lastRenderedLine += n2;
                return n2 * this.rowOverall;
            }
            ++this.lastRenderedLine;
            ++this.firstRenderedLine;
            return this.rowOverall;
        }
        return 0.0f;
    }

    public float renderPreviousLine(float f, boolean bl) {
        if (0 < this.firstRenderedLine && this.firstRenderedLine < this.noOfDisplayLines) {
            if (bl) {
                int n = this.firstRenderedLine - 1;
                int n2 = this.getMenuItem(n).renderPreviousLine(this.getMenuItemLine(n), (int)f, this.paintAreaWidth, this.rowHeight, this.rowOverall);
                this.firstRenderedLine -= n2;
                return n2 * this.rowOverall;
            }
            --this.firstRenderedLine;
            --this.lastRenderedLine;
            return this.rowOverall;
        }
        return 0.0f;
    }

    public void releaseNextLine() {
        if (0 <= this.lastRenderedLine && this.lastRenderedLine < this.noOfDisplayLines) {
            this.lastRenderedLine -= this.getMenuItem(this.lastRenderedLine).releaseNextLine(this.getMenuItemLine(this.lastRenderedLine));
        }
    }

    public void releasePreviousLine() {
        if (0 <= this.firstRenderedLine && this.firstRenderedLine < this.noOfDisplayLines) {
            this.firstRenderedLine += this.getMenuItem(this.firstRenderedLine).releasePreviousLine(this.getMenuItemLine(this.firstRenderedLine));
        }
    }

    public void animationStopped(final int n) {
        switch (n) {
            case 1: {
                if (!this.isScrollAnimationRunning() && this.pageFlipped == 0) {
                    this.handleCursorVisibility(true);
                    this.adjustMoveCursorPosition();
                    break;
                }
                break;
            }
            case 0: {
                for (int size = this.menuItems.size(), i = 0; i < size; ++i) {
                    ((MenuItem)this.menuItems.get(i)).pageFlipStopped();
                }
                if ((this.callBuffer & 0x2) != 0x0) {
                    this.sizeChanged(null, true, this.hintBuffer);
                }
                else if ((this.callBuffer & 0x1) != 0x0) {
                    this.visibilityChanged(null);
                }
                else {
                    this.setPaintArea();
                }
                if (this.cursorMode == 2 && (this.callBuffer & 0x4) != 0x0) {
                    this.selectedDisplayLine = this.getSelectedDisplayLine();
                    this.refreshSelection();
                }
                if (this.cursorBar != null) {
                    this.updateCursorBarArrows();
                    this.handleCursorVisibility(false);
                }
                this.callBuffer = 0;
                this.hintBuffer = 0;
                if (this.cursorMode == 3 && this.getMenuItem(this.focusedDisplayLine).isFocusable(this.getMenuItemLine(this.focusedDisplayLine))) {
                    this.adjustMoveCursorPosition();
                    this.showMoveCursor();
                    break;
                }
                break;
            }
            default: {
                AbstractWidget.logChannel.log(10000, "MenuWidget#animationStopped unknown animation type: %1", n);
                break;
            }
        }
        if (this.notifyFocusedLine) {
            this.notifyFocusedLine();
        }
        if (this.keepToolTipShown) {
            this.showToolTip(this.focusedDisplayLine);
        }
        else {
            this.restartToolTipTimer();
        }
        if (this.focusedDisplayLine == this.selectedDisplayLine) {
            this.cursorIsUserControlled = false;
        }
    }

    protected void restartToolTipTimer() {
        MenuItem menuItem;
        if (this.toolTipTimer == null && this.toolTipTime > 0) {
            this.toolTipTimer = new Timer(this.toolTipTime, true, new TimerSyncer(this));
        }
        if ((menuItem = this.getMenuItem(this.focusedDisplayLine)) != null && menuItem.supportsToolTip() && this.toolTipTimer != null) {
            this.toolTipTimer.restart();
            this.waitForToolTipTimer = true;
        }
    }

    public void setMoveCursorActive(boolean bl) {
    }

    private void adjustMoveCursorPosition() {
        if (this.moveCursorComposite != null) {
            this.moveCursorComposite.setPosition(this.x + this.terminal.getLayout().getDistance(25), this.y + this.currPos * this.rowOverall);
        }
    }

    public void selectionChanged(MenuItem menuItem, int n, int n2) {
        if (!this.connected) {
            return;
        }
        if (this.isScrollAnimationRunning()) {
            AbstractWidget.logChannel.log(10000000, "MenuWidget#selectionChanged selection of MenuItem changed while pageFlip animation");
            this.callBuffer |= 4;
            if (this.keepToolTipShown) {
                this.keepToolTipShown = this.isHintSet(n2, 4);
            }
            return;
        }
        boolean bl = false;
        this.keepToolTipShown = this.isHintSet(n2, 4);
        if (!this.keepToolTipShown) {
            this.hideToolTip(this.focusedDisplayLine);
            bl = true;
        }
        if (n < 0) {
            if (this.cursorMode == 2 && this.selectedDisplayLine != -1) {
                menuItem.setHighlighted(-1);
                this.selectedDisplayLine = -1;
            }
        } else {
            int n3 = this.selectedDisplayLine;
            int n4 = this.getFirstLineOfMenuItem(menuItem);
            if (n4 + n < this.noOfDisplayLines) {
                MenuItem menuItem2;
                if (this.cursorMode == 2 && this.isHintSet(n2, 1) || !this.cursorIsUserControlled && this.isHintSet(n2, 2) || this.jumpToFirstSelectionActive) {
                    this.selectedDisplayLine = this.focusedDisplayLine;
                }
                this.setSelectedDisplayLine(n4 + n);
                if (this.noOfDisplayLines > 0 && n3 >= 0 && (menuItem2 = this.getMenuItem(n3)) != null && !menuItem2.equals(menuItem)) {
                    menuItem2.setHighlighted(-1);
                }
                if (this.selectedDisplayLine != -1) {
                    menuItem.setHighlighted(n);
                }
            } else {
                AbstractWidget.logChannel.log(1000000, "MenuWidget#selectionChanged data inconsistent, selected line doesn't exist anymore");
            }
        }
        this.jumpToFirstSelectionActive = false;
        this.checkReturnTimerRestart(false);
        if (this.focusedDisplayLine == this.selectedDisplayLine) {
            this.cursorIsUserControlled = false;
        }
        this.handleCursorVisibility(false);
        this.updateCursorBarArrows();
        if (bl) {
            this.restartToolTipTimer();
        }
    }

    private boolean isHintSet(int n, int n2) {
        return (n & n2) != 0;
    }

    public void sizeChanged(MenuItem menuItem, boolean bl, int n) {
        if (!this.connected) {
            return;
        }
        if (this.isScrollAnimationRunning()) {
            AbstractWidget.logChannel.log(1000000, "MenuWidget#sizeChanged size of MenuItem changed while pageFlip animation");
            this.callBuffer |= 2;
            this.hintBuffer = n | 8;
            if (this.keepToolTipShown) {
                this.keepToolTipShown = this.isHintSet(n, 12);
            }
            return;
        }
        boolean bl2 = this.isHintSet(n, 12);
        if (!bl2) {
            this.hideToolTip(this.focusedDisplayLine);
        }
        if (bl) {
            this.initializeArrays();
        }
        this.refreshDisplayLineList(menuItem);
        if (this.noOfDisplayLines > 0) {
            this.setFocusedAndSelectedPos(this.currPos, n);
            if (this.notifyFocusedLine) {
                this.notifyFocusedLine();
            }
            if (bl2) {
                if (this.toolTipVisible) {
                    this.showToolTip(this.focusedDisplayLine);
                }
            } else {
                this.restartToolTipTimer();
            }
            this.checkReturnTimerRestart(false);
        }
        this.setPaintArea();
        this.setCursorPosition(this.currPos, false);
        this.handleCursorVisibility(false);
        this.updateCursorBarArrows();
        if (this.focusedDisplayLine == this.selectedDisplayLine) {
            this.cursorIsUserControlled = false;
        }
    }

    public void sizeChanged(MenuItem menuItem, boolean bl, int n, int n2, int n3, int n4) {
        if (!this.connected) {
            return;
        }
        if (this.isScrollAnimationRunning()) {
            menuLogCh.log(10000000, "MenuWidget#sizeChanged size of MenuItem changed while pageFlip animation");
            this.callBuffer |= 2;
            this.hintBuffer = n4 | 8;
            if (this.keepToolTipShown) {
                this.keepToolTipShown = this.isHintSet(n4, 4);
            }
            return;
        }
        boolean bl2 = this.isHintSet(n4, 12);
        menuLogCh.log(10000000, "MenuWidget#sizeChanged repositionLine: %1 focusedRow: %2 highlightedLine: %3", (long)n, (long)n2, (long)n3);
        if (!bl2) {
            this.hideToolTip(this.focusedDisplayLine);
        }
        if (bl) {
            this.initializeArrays();
        }
        this.refreshDisplayLineList(menuItem);
        if (this.noOfDisplayLines > 0) {
            if (this.cursorMode == 2 && (this.isHintSet(n4, 1) || this.jumpToFirstSelectionActive || !this.cursorIsUserControlled)) {
                this.selectedDisplayLine = this.getSelectedDisplayLine();
                this.arrayStart = this.getFirstLineOfMenuItem(menuItem) + n;
                if (this.selectedDisplayLine == -1 || this.selectedDisplayLine >= this.noOfDisplayLines) {
                    AbstractWidget.logChannel.log(10000, "MenuWidget#sizeChanged mergeCursor flag==1 but no selection available - cannot merge cursors. selecetedDisplayLine: %1 noOfDisplayLines: %2", (long)this.selectedDisplayLine, (long)this.noOfDisplayLines);
                    this.focusedDisplayLine = this.arrayStart;
                    this.currPos = 0;
                } else if (this.selectedDisplayLine >= this.arrayStart + this.rowsPerPage) {
                    int n5 = (this.selectedDisplayLine - this.arrayStart) / this.rowsPerPage;
                    this.arrayStart += n5 * this.rowsPerPage;
                    this.focusedDisplayLine = this.selectedDisplayLine;
                    this.currPos = this.focusedDisplayLine - this.arrayStart;
                } else if (this.selectedDisplayLine < this.arrayStart) {
                    int n6 = (this.arrayStart - this.selectedDisplayLine) / this.rowsPerPage;
                    if ((this.arrayStart - this.selectedDisplayLine) % this.rowsPerPage > 0) {
                        ++n6;
                    }
                    this.arrayStart -= n6 * this.rowsPerPage;
                    if (this.arrayStart < 0) {
                        this.arrayStart = 0;
                    }
                    this.focusedDisplayLine = this.selectedDisplayLine;
                    this.currPos = this.focusedDisplayLine - this.arrayStart;
                } else {
                    this.focusedDisplayLine = this.selectedDisplayLine;
                    this.currPos = this.focusedDisplayLine - this.arrayStart;
                }
                this.refreshSelection();
                this.jumpToFirstSelectionActive = false;
            } else {
                if (n2 != -1) {
                    this.currPos = n2;
                }
                if (n != -1) {
                    this.arrayStart = this.getFirstLineOfMenuItem(menuItem) + n;
                }
                this.focusedDisplayLine = this.arrayStart + this.currPos;
                if (this.focusedDisplayLine >= this.noOfDisplayLines) {
                    this.focusedDisplayLine = this.noOfDisplayLines - 1;
                    if (this.arrayStart <= this.focusedDisplayLine && this.focusedDisplayLine < this.arrayStart + this.rowsPerPage) {
                        this.currPos = this.focusedDisplayLine - this.arrayStart;
                    } else {
                        this.arrayStart = this.focusedDisplayLine / this.rowsPerPage * this.rowsPerPage;
                        this.currPos = this.focusedDisplayLine % this.rowsPerPage;
                    }
                }
                if (this.cursorMode == 1 || this.cursorMode == 3) {
                    this.resetHighlighting();
                    this.getMenuItem(this.focusedDisplayLine).setHighlighted(this.getMenuItemLine(this.focusedDisplayLine));
                } else {
                    this.selectedDisplayLine = this.getSelectedDisplayLine();
                    this.refreshSelection();
                }
            }
            if (!this.isFocusable(this.focusedDisplayLine)) {
                this.searchAndFocusFirstLineOnThisPage();
            }
            if (this.notifyFocusedLine) {
                this.notifyFocusedLine();
            }
            this.checkReturnTimerRestart(false);
        }
        menuLogCh.log(10000000, "MenuWidget#sizeChanged after page calculations. arrayStart: %1 selectedDisplayLine: %2 noOfDisplayLines: %3", (long)this.arrayStart, (long)this.selectedDisplayLine, (long)this.noOfDisplayLines);
        this.setPaintArea();
        this.setCursorPosition(this.currPos, false);
        this.handleCursorVisibility(false);
        this.updateCursorBarArrows();
        if (bl2) {
            if (this.toolTipVisible) {
                this.showToolTip(this.focusedDisplayLine);
            }
        } else {
            this.restartToolTipTimer();
        }
        if (this.focusedDisplayLine == this.selectedDisplayLine) {
            this.cursorIsUserControlled = false;
        }
    }

    public void visibilityChanged(MenuItem menuItem) {
        if (!this.connected) {
            return;
        }
        if (this.isScrollAnimationRunning()) {
            AbstractWidget.logChannel.log(1000000, "MenuWidget#visibilityChanged visibility of MenuItem changed while pageFlip animation");
            this.callBuffer |= 1;
            return;
        }
        this.hideToolTip(this.focusedDisplayLine);
        this.refreshDisplayLineList();
        if (this.noOfDisplayLines > 0) {
            int n = this.focusedDisplayLine;
            this.setFocusedAndSelectedPos(this.currPos, 0);
            if (this.notifyFocusedLine) {
                this.notifyFocusedLine();
            }
            if (this.toolTipVisible && n == this.focusedDisplayLine) {
                this.showToolTip(this.focusedDisplayLine);
            } else {
                this.restartToolTipTimer();
            }
            this.setPaintArea();
        } else {
            this.setPaintArea();
        }
        this.setCursorPosition(this.currPos, false);
        this.handleCursorVisibility(false);
        this.updateCursorBarArrows();
        this.setInvalid(true);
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
        n = 0;
        if (this.arrayStart + this.rowsPerPage > this.noOfDisplayLines) {
            n = this.noOfDisplayLines - this.arrayStart;
        }
        else {
            n = this.rowsPerPage;
        }
        int i = n;
        int n3 = this.arrayStart + n;
        int n4 = 0;
        int n5 = 0;
        int n6 = 0;
        int n7 = 0;
        int n8 = 0;
        int n9 = this.x + this.cursorBar.getCursorWidth();
        for (; i > 0; i -= n7) {
            int n10 = n3 - i;
            menuItem = this.getMenuItem(n10);
            if (menuItem2 != null && menuItem.equals(menuItem2)) {
                break;
            }
            n4 = this.getMenuItemLine(n10);
            n5 = this.menuItemRows[this.displayLines[n10] / 10000];
            n6 = n5 - n4;
            if (n6 > i) {
                n7 = i;
            }
            else {
                n7 = n6;
            }
            n8 = n7 * this.rowHeight + (n7 - 1) * (this.rowOverall - this.rowHeight);
            menuItem.setPaintArea(n9, this.y + (n - i) * this.rowOverall, this.paintAreaWidth, n8, n4, n7, n - i);
            menuItem2 = menuItem;
        }
    }

    private int getFirstLineOfMenuItem(MenuItem menuItem) {
        int n = 0;
        int n2 = this.menuItems.size();
        MenuItem menuItem2 = null;
        for (int i = 0; i < n2; ++i) {
            menuItem2 = (MenuItem)this.menuItems.get(i);
            if (menuItem2.isVisible()) {
                if (menuItem.equals(menuItem2)) break;
                n += this.menuItemRows[i];
            }
        }
        return n;
    }

    private boolean isFocusable(final int n) {
        MenuWidget.menuLogCh.log(100000000, "MenuWidget#isFocusable displayLine: %1", n);
        final MenuItem menuItem = this.getMenuItem(n);
        if (menuItem != null) {
            final int menuItemLine = this.getMenuItemLine(n);
            if (menuItemLine != -1) {
                return menuItem.isFocusable(menuItemLine);
            }
        }
        return false;
    }

    public void setCursorInitPos(int n) {
        if (this.cursorMode == 1 || this.cursorMode == 3) {
            this.initialPosition = n;
        } else {
            AbstractWidget.logChannel.log(1000000, "MenuWidget#setCursorInitPos works just in cursorMode==SINGLE_MODE, current cursorMode is %1", (long)this.cursorMode);
        }
    }

    public void setSortItems(boolean bl) {
        this.sortItemsAlphabetically = bl;
    }

    protected void setCursorPosition(int n, boolean bl) {
        if (this.pageFlipped != 0 || this.isScrollAnimationRunning()) {
            this.cursorBar.showCursor(false);
            this.cursorBar.setPosition(n, false);
        } else {
            this.cursorBar.setPosition(n, bl);
        }
    }

    private void setFocusedAndSelectedPos(int n, int n2) {
        int n3 = this.getSelectedDisplayLine();
        if (this.cursorMode == 1 || this.cursorMode == 3) {
            this.resetHighlighting();
            if (0 <= n3 && n3 < this.noOfDisplayLines && !this.isHintSet(n2, 8)) {
                this.focusLine(n3, false);
            }
            this.keepFocusedLineValid();
        } else if (this.cursorMode == 2) {
            if (this.isHintSet(n2, 1) || this.jumpToFirstSelectionActive || !this.cursorIsUserControlled) {
                if (0 <= n3 && n3 < this.noOfDisplayLines) {
                    this.focusLine(n3, false);
                    this.jumpToFirstSelectionActive = false;
                }
            } else {
                AbstractWidget.logChannel.log(10000000, "MenuWidget#setFocusedAndSelectedPos selectedDisplayLine: %1 displayLineToSelect: %2 focusedDisplayLine: %3", (long)this.selectedDisplayLine, (long)n3, (long)this.focusedDisplayLine);
                if (0 <= n3 && n3 < this.noOfDisplayLines && this.selectedDisplayLine == this.focusedDisplayLine) {
                    this.focusedDisplayLine = n3;
                    this.arrayStart = this.focusedDisplayLine - n;
                    if (this.arrayStart < 0) {
                        this.arrayStart = this.focusedDisplayLine / this.rowsPerPage * this.rowsPerPage;
                        this.currPos = this.focusedDisplayLine % this.rowsPerPage;
                    } else {
                        this.currPos = n;
                    }
                }
            }
            this.keepFocusedLineValid();
            this.selectedDisplayLine = n3;
            this.refreshSelection();
        }
    }

    private void keepFocusedLineValid() {
        if (this.focusedDisplayLine == 0 && !this.cursorBar.isCursorVisible()) {
            this.arrayStart = 0;
            this.searchAndFocusFirstLineOnThisPage();
        } else if (this.focusedDisplayLine >= this.noOfDisplayLines) {
            this.focusedDisplayLine = this.noOfDisplayLines - 1;
            this.arrayStart = this.focusedDisplayLine / this.rowsPerPage * this.rowsPerPage;
            this.currPos = this.focusedDisplayLine % this.rowsPerPage;
            this.searchAndFocusLastLineOnThisPage();
        } else if (!this.isFocusable(this.focusedDisplayLine)) {
            this.searchAndFocusFirstLineOnThisPage();
        }
    }

    private void handleCursorVisibility(boolean bl) {
        if (this.cursorBar != null) {
            if (this.isFocusable(this.focusedDisplayLine) && this.noOfDisplayLines > 0) {
                this.cursorBar.showCursorBar(true);
                if (this.isScrollAnimationRunning()) {
                    this.cursorBar.showCursor(false);
                } else {
                    this.cursorBar.showCursor(true);
                    if (!this.isCursorAnimationRunning() || bl) {
                        if (this.cursorMode == 1) {
                            MenuItem menuItem = this.getMenuItem(this.focusedDisplayLine);
                            if (menuItem != null) {
                                int n = this.getMenuItemLine(this.focusedDisplayLine);
                                menuItem.setHighlighted(n);
                            } else {
                                menuLogCh.log(100000, "MenuWidget#handleCursorVisibility menuItem for focusedDisplayLine: %1 is null", (long)this.focusedDisplayLine);
                            }
                        } else if (this.cursorMode == 3) {
                            this.resetHighlighting();
                            MenuItem menuItem = this.getMenuItem(this.focusedDisplayLine);
                            if (menuItem != null) {
                                int n = this.getMenuItemLine(this.focusedDisplayLine);
                                menuItem.setHighlighted(n);
                            } else {
                                menuLogCh.log(100000, "MenuWidget#handleCursorVisibility menuItem for focusedDisplayLine: %1 is null", (long)this.focusedDisplayLine);
                            }
                        }
                    }
                }
            } else {
                this.cursorBar.showCursor(false);
                this.cursorBar.showCursorBar(false);
            }
        }
    }

    private void refreshSelection() {
        this.resetHighlighting();
        if (0 <= this.selectedDisplayLine && this.selectedDisplayLine < this.noOfDisplayLines) {
            this.getMenuItem(this.selectedDisplayLine).setHighlighted(this.getMenuItemLine(this.selectedDisplayLine));
        } else {
            menuLogCh.log(100000, "MenuWidget#refreshSelection selectedPosition %1 out of range number of display lines: %2", (long)this.selectedDisplayLine, (long)this.noOfDisplayLines);
        }
    }

    protected MenuItem getMenuItem(int n) {
        if (0 <= n && n < this.noOfDisplayLines) {
            return (MenuItem)this.menuItems.get(this.displayLines[n] / 10000);
        }
        if (this.noOfDisplayLines == 0) {
            AbstractWidget.logChannel.log(1000000, "MenuWidget#getMenuItem: list is empty displayLine: %1 there are: %2 displayLines available", (long)n, (long)this.noOfDisplayLines);
        } else {
            menuLogCh.log(100000, "MenuWidget#getMenuItem: invalid displayLine: %1 there are: %2 displayLines available", (long)n, (long)this.noOfDisplayLines);
        }
        return null;
    }

    protected int getMenuItemLine(int n) {
        if (0 <= n && n < this.noOfDisplayLines) {
            return this.displayLines[n] % 10000;
        }
        AbstractWidget.logChannel.log(100000, "MenuWidget#getMenuItemLine: invalid displayLine: %1 there are: %2 displayLines available", (long)n, (long)this.noOfDisplayLines);
        return -1;
    }

    private void setSelectedDisplayLine(int n) {
        if (this.selectedDisplayLine == this.focusedDisplayLine || !this.cursorBar.isCursorVisible() && this.focusedDisplayLine == 0) {
            this.focusLine(n, false);
            if (this.notifyFocusedLine) {
                this.notifyFocusedLine();
            }
            this.setPaintArea();
            if (this.toolTipVisible && this.keepToolTipShown) {
                this.showToolTip(this.focusedDisplayLine);
            }
        }
        this.selectedDisplayLine = n;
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
                n3 = menuItem.getSelected();
                if (n3 != -1) break;
                n2 += this.menuItemRows[i];
            }
        }
        if (n3 >= 0) {
            n = n2 + n3;
        }
        if (n >= this.noOfDisplayLines) {
            menuLogCh.log(10000, "MenuWidget#getSelectedDisplayLine invalid selected line index: %1 noOfDisplayLines: %2", (long)n, (long)this.noOfDisplayLines);
            n = -1;
        }
        return n;
    }

    private int calculateTabulator(int n) {
        int n3 = 0;
        int n4 = 0;
        MenuItem menuItem = null;
        int n5 = this.menuItems.size();
        int n2;
        for (n2 = 0; n2 < n5; ++n2) {
            menuItem = (MenuItem)this.menuItems.get(n2);
            if (!(!menuItem.isVisible() || (n4 = menuItem.getSizeForTabulator(n)) <= n3)) {
                n3 = n4;
            }
        }
        n2 = 0;
        switch (n) {
            case 0: {
                break;
            }
            case 1: 
            case 4: {
                n2 = n3;
                break;
            }
            case 2: 
            case 3: {
                n2 = this.paintAreaWidth - n3;
                break;
            }
            default: {
                AbstractWidget.logChannel.log(10000, "MenuWidget#calculateTabulator unknown tabulatorID: %1 ", (long)n);
            }
        }
        return n2;
    }

    private boolean decMenuPosition(int i) {
        boolean z = false;
        int i2 = 0;
        if (this.arrayStart > 0) {
            if (this.arrayStart > this.rowsPerPage) {
                i2 = this.rowsPerPage + this.currPos;
            }
            else {
                i2 = this.arrayStart + this.currPos;
            }
        }
        else {
            i2 = this.currPos;
        }
        int i3 = -1;
        for (int i4 = 1; i4 <= i2 && this.focusedDisplayLine - i4 >= 0; i4++) {
            if (isFocusable(this.focusedDisplayLine - i4)) {
                i3 = i4;
                break;
            }
        }
        if (i3 > 0) {
            if (i3 <= this.currPos) {
                this.currPos -= i3;
                this.focusedDisplayLine = this.arrayStart + this.currPos;
                z = true;
            } else {
                int i5 = this.arrayStart > this.rowsPerPage ? this.rowsPerPage : this.arrayStart;
                this.arrayStart -= i5;
                this.focusedDisplayLine -= i3;
                this.currPos = (this.focusedDisplayLine - this.arrayStart) % i5;
                this.pageFlipped += 1 * i5;
                z = false;
            }
        } else if (this.arrayStart > 0) {
            int i6 = this.arrayStart > this.rowsPerPage ? this.rowsPerPage : this.arrayStart;
            this.arrayStart -= i6;
            this.currPos = 0;
            this.focusedDisplayLine = this.arrayStart;
            this.pageFlipped += 1 * i6;
            z = false;
        } else {
            z = true;
        }
        return z;
    }

    private boolean incMenuPosition(int n) {
        boolean bl = false;
        int n2 = 2 * this.rowsPerPage - this.currPos;
        int n3 = -1;
        for (int i = 1; i < n2 && this.focusedDisplayLine + i < this.noOfDisplayLines; ++i) {
            if (this.isFocusable(this.focusedDisplayLine + i)) {
                n3 = i;
                break;
            }
        }
        if (n3 > 0) {
            if (n3 < this.rowsPerPage - this.currPos) {
                this.currPos += n3;
                this.focusedDisplayLine = this.arrayStart + this.currPos;
                bl = true;
            } else {
                this.arrayStart += this.rowsPerPage;
                this.focusedDisplayLine += n3;
                this.currPos = this.focusedDisplayLine - this.arrayStart;
                this.pageFlipped += -1 * this.rowsPerPage;
                bl = false;
            }
        } else if (this.arrayStart + this.rowsPerPage < this.noOfDisplayLines) {
            this.arrayStart += this.rowsPerPage;
            this.focusedDisplayLine = this.arrayStart;
            this.currPos = 0;
            this.pageFlipped += -1 * this.rowsPerPage;
            bl = false;
        } else {
            bl = true;
        }
        return bl;
    }

    private void initializeArrays() {
        this.maxNumberOfRows = 0;
        for (int size = this.menuItems.size(), i = 0; i < size; ++i) {
            this.maxNumberOfRows += ((MenuItem)this.menuItems.get(i)).getMaxNumberOfRows();
        }
        if (this.displayLines == null || this.displayLines.length < this.maxNumberOfRows) {
            this.displayLines = new int[this.maxNumberOfRows];
        }
    }

    protected void notifyFocusedLine() {
        if (this.noOfDisplayLines > 0) {
            final MenuItem menuItem = this.getMenuItem(this.focusedDisplayLine);
            if (this.previousFocusedDisplayLine >= 0) {
                final MenuItem menuItem2 = this.getMenuItem(this.previousFocusedDisplayLine);
                if (menuItem2 != null && menuItem != menuItem2) {
                    menuItem2.notifyFocusedPosition(-1);
                }
            }
            if (menuItem != null) {
                menuItem.notifyFocusedPosition(this.getMenuItemLine(this.focusedDisplayLine));
            }
            this.previousFocusedDisplayLine = this.focusedDisplayLine;
        }
    }

    private void refreshDisplayLineList() {
        this.refreshDisplayLineList(null);
    }

    private void refreshDisplayLineList(MenuItem menuItem) {
        menuLogCh.log(10000000, "MenuWidget#refreshDisplayLineList is called ");
        this.noOfDisplayLines = 0;
        MenuItem menuItem2 = null;
        int n = 0;
        int n2 = 0;
        int n3 = 0;
        int n4 = this.menuItems.size();
        for (int i = n3; i < n4; ++i) {
            menuItem2 = (MenuItem)this.menuItems.get(i);
            n = menuItem2.getNumberOfRows();
            n2 = menuItem2.getMaxNumberOfRows();
            if (n > n2) {
                menuLogCh.log(10000, "MenuWidget#refreshDisplayLineList maxRows: %1 are smaller than current length of list: %2", (long)n2, (long)n);
                n = n2;
            }
            this.menuItemRows[i] = n;
            if (menuItem2.isVisible()) {
                for (int j = 0; j < n; ++j) {
                    this.displayLines[this.noOfDisplayLines] = i * 10000 + j;
                    ++this.noOfDisplayLines;
                }
            }
        }
    }

    private void searchAndFocusFirstLineOnThisPage() {
        int n = -1;
        for (int i = 0; i < this.rowsPerPage && this.arrayStart + i < this.noOfDisplayLines; ++i) {
            if (this.isFocusable(this.arrayStart + i)) {
                n = this.arrayStart + i;
                break;
            }
        }
        this.focusFoundLine(n);
    }

    private void searchAndFocusLastLineOnThisPage() {
        int n = -1;
        for (int i = 0; i < this.rowsPerPage && this.arrayStart + i < this.noOfDisplayLines; ++i) {
            if (this.isFocusable(this.arrayStart + i)) {
                n = this.arrayStart + i;
            }
        }
        this.focusFoundLine(n);
    }

    private void focusFoundLine(int n) {
        if (n >= 0) {
            this.focusedDisplayLine = n;
            this.currPos = this.focusedDisplayLine - this.arrayStart;
        } else {
            this.focusedDisplayLine = this.arrayStart;
            this.currPos = 0;
        }
        this.setCursorPosition(this.currPos, false);
    }

    private void resetHighlighting() {
        for (int size = this.menuItems.size(), i = 0; i < size; ++i) {
            ((MenuItem)this.menuItems.get(i)).setHighlighted(-1);
        }
    }

    public void setOpacity(final float n) {
        super.opacity = n;
        for (int size = this.menuItems.size(), i = 0; i < size; ++i) {
            ((MenuItem)this.menuItems.get(i)).setOpacity(n);
        }
    }

    public void setLongPressTime(long l) {
    }

    private void updateCursorBarArrows() {
        if (this.noOfDisplayLines > 0 && this.arrayStart > 0) {
            this.cursorBar.setArrowUp(true);
        } else {
            this.cursorBar.setArrowUp(false);
        }
        if (this.noOfDisplayLines > this.arrayStart + this.rowsPerPage) {
            this.cursorBar.setArrowDown(true);
        } else {
            this.cursorBar.setArrowDown(false);
        }
    }

    private void updateTabulators(RedrawContext redrawContext) {
        for (int i = 0; i < 5; ++i) {
            if (this.defaultTabulators != null && this.defaultTabulators[i] >= 0) {
                MenuWidget.currentTabulators[i] = this.defaultTabulators[i];
            } else {
                MenuWidget.currentTabulators[i] = this.calculateTabulator(i);
            }
        }
    }

    public void setPageCount(int n, int n2) {
    }

    public void processModelUpdateEvent(ModelUpdateEvent modelUpdateEvent) {
        switch (modelUpdateEvent.getUpdateType()) {
            case 1: {
                if (!this.isScrollAnimationRunning()) {
                    this.updateValue();
                    break;
                }
                AbstractWidget.logChannelEvent.log(10000000, "MenuWidget#processModelUpdateEvent update event received while animation is running - ignoring cursor positioning event");
                break;
            }
            case 2: {
                this.setStatus(modelUpdateEvent.getClientData1());
                break;
            }
            default: {
                AbstractWidget.logChannel.log(10000, "AbstractButtonWidget#processModelUpdateEvent unknown updateType: %1 ", (long)modelUpdateEvent.getUpdateType());
            }
        }
    }

    private void updateValue() {
        if (this.model != null && this.model.getModelType() == 2) {
            AbstractWidget.logChannelEvent.log(10000000, "MenuWidget#updateValue event received");
            int n = this.calculateFocusedLine();
            AbstractWidget.logChannel.log(10000000, "MenuWidget#updateValue lineToFocus: %1 noOfDisplayLines: %2", (long)n);
            if (0 <= n && n < this.noOfDisplayLines) {
                MenuItem menuItem;
                if (this.focusedDisplayLine >= 0 && (menuItem = this.getMenuItem(this.focusedDisplayLine)) != null && !menuItem.equals(this.getMenuItem(n))) {
                    menuItem.setHighlighted(-1);
                }
                this.focusLine(n, true);
            } else {
                AbstractWidget.logChannel.log(10000, "MenuWidget#updateValue line to focus: %1 out of range: %2 don't change anything", (long)n, (long)this.noOfDisplayLines);
            }
        } else {
            AbstractWidget.logChannelEvent.log(10000, "MenuWidget#updateValue no model or wrong model type connected - model is %1", (Object)this.model);
        }
    }

    public void setStatus(int n) {
        AnimationController animationController = this.terminal.getAnimationController();
        switch (n) {
            case 0: {
                if (!animationController.isAnimationRunning(8)) {
                    animationController.startWaitAnimation();
                    this.waitFadingStartedByMenu = true;
                }
                break;
            }
            case 1: {
                if (this.waitFadingStartedByMenu) {
                    animationController.stopWaitAnimation();
                }
                break;
            }
            default: {
                AbstractWidget.logChannel.log(10000000, "MenuWidget#setStatus ignoring model status: %1", (long)n);
            }
        }
    }

    private int calculateFocusedLine() {
        final int value = ((ChoiceModelGUI)super.model).getValue();
        AbstractWidget.logChannel.log(10000000, "MenuWidget#calculateFocusedLine widgetID to focus: %1", value);
        int focusedDisplayLine = 0;
        boolean b = false;
        if (value >= 0) {
            for (int size = this.menuItems.size(), i = 0; i < size; ++i) {
                final MenuItem menuItem = (MenuItem)this.menuItems.get(i);
                if (menuItem.isVisible()) {
                    if (menuItem.getWidgetID() == value) {
                        b = true;
                        break;
                    }
                    focusedDisplayLine += this.menuItemRows[i];
                }
            }
        }
        else if (value == -1) {
            b = true;
            focusedDisplayLine = this.focusedDisplayLine;
        }
        if (!b) {
            AbstractWidget.logChannel.log(100000, "MenuWidget#calculateFocusedLine line of widgetID: %1 not found", value);
            focusedDisplayLine = 0;
        }
        return focusedDisplayLine;
    }

    private boolean isScrollAnimationRunning() {
        return this.animation != null && this.animation.isAnimating();
    }

    private boolean isCursorAnimationRunning() {
        return this.terminal.getAnimationController().isAnimationRunning(1);
    }

    public void setToolTipTime(int n) {
        this.toolTipTime = n;
        if (n > 0 && this.toolTipTimer != null) {
            this.toolTipTimer.setDelay(n);
        }
    }

    public void setCursorMergeTime(long l) {
        this.cursorMergeTime = l;
    }

    private static ArrayList sortMenuItems(ArrayList arrayList, int n) {
        Locale locale = Locale.GERMANY;
        switch (n) {
            case 1: {
                locale = Locale.UK;
                break;
            }
            case 8: {
                locale = Locale.US;
                break;
            }
            case 2: {
                locale = Locale.FRANCE;
                break;
            }
            default:
        }
        int n4 = arrayList.size();
        ArrayList arrayList2 = new ArrayList(3);
        ArrayList arrayList3 = new ArrayList(3);
        ArrayList arrayList4 = new ArrayList(n4);
        int n5 = arrayList4.size();
        block9: for (int i = 0; i < n5; ++i) {
            int n3 = 0;
            Object object = arrayList.get(i);
            switch (n3) {
                case 0: 
                default: {
                    arrayList4.add(object);
                    continue block9;
                }
                case 1: {
                    arrayList3.add(object);
                    continue block9;
                }
                case 2: {
                    arrayList2.add(object);
                }
            }
        }
        final Collator collator = Collator.getInstance(locale);
        Collections.sort(arrayList4, new Comparator(){

            public final int compare(Object object, Object object2) {
                menuLogCh.log(10000, "MenuWidget#sortMenuItems feature not finished and not working");
                return collator.compare("", "");
            }
        });
        int n3 = arrayList2.size();
        int n2;
        for (n2 = 0; n2 < n3; ++n2) {
            arrayList4.add(0, arrayList2.get(n2));
        }
        n2 = arrayList3.size();
        for (int i = 0; i < n2; ++i) {
            arrayList4.add(arrayList3.get(i));
        }
        return arrayList4;
    }

    public void moveViewport(int n, int n2) {
    }

    public void setHKReturnBehaviorModelID(int n) {
        this.hkReturnBehaviorModelID = n;
    }

    private void handleHKReturn(KeyEvent keyEvent) {
        ChoiceModelGUI choiceModelGUI = (ChoiceModelGUI)((Object)AbstractWidget.hmiService.getModel(this.hkReturnBehaviorModelID));
        if (choiceModelGUI != null) {
            switch (choiceModelGUI.getValue()) {
                case 1: {
                    keyEvent.consume();
                    choiceModelGUI.keyPressed();
                    choiceModelGUI.keyTyped();
                    break;
                }
                case 3: {
                    if (this.noOfDisplayLines > 0) {
                        keyEvent.consume();
                        this.hideToolTip(this.focusedDisplayLine);
                        int n = 0;
                        int n2 = this.menuItems.size();
                        for (int i = 0; i < n2; ++i) {
                            MenuItem menuItem = (MenuItem)this.menuItems.get(i);
                            if (menuItem.isVisible()) {
                                if (menuItem instanceof ListWidget) break;
                                n += this.menuItemRows[i];
                            }
                        }
                        this.focusLine(n, true);
                        this.restartToolTipTimer();
                        break;
                    }
                    menuLogCh.log(10000000, "MenuWidget#handleHKReturn noOfDisplayLines is 0 - no action necessary");
                    break;
                }
                case 2: {
                    keyEvent.consume();
                    this.hideToolTip(this.focusedDisplayLine);
                    this.focusLine(0, true);
                    this.restartToolTipTimer();
                    break;
                }
                case 4: {
                    if (this.noOfDisplayLines > 0) {
                        keyEvent.consume();
                        this.hideToolTip(this.focusedDisplayLine);
                        int n = 0;
                        int n3 = 0;
                        int n4 = this.menuItems.size();
                        for (int i = 0; i < n4; ++i) {
                            MenuItem menuItem = (MenuItem)this.menuItems.get(i);
                            if (menuItem.isVisible()) {
                                if (menuItem instanceof ListWidget) break;
                                n3 = n;
                                n += this.menuItemRows[i];
                            }
                        }
                        this.focusLine(n3, true);
                        this.restartToolTipTimer();
                        break;
                    }
                    menuLogCh.log(10000000, "MenuWidget#handleHKReturn noOfDisplayLines is 0 - no action necessary");
                    break;
                }
                case 0: 
            }
        }
    }
}

