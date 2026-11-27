// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.hmi.view;

import de.audi.atip.hmi.model.HMIModel;
import de.audi.atip.hmi.modelaccess.ButtonModelGUI;
import de.audi.atip.hmi.event.ModelUpdateEvent;
import de.audi.atip.hmi.event.WheelButtonEvent;
import de.audi.atip.hmi.event.KeyEvent;
import de.audi.atip.hmi.event.TimerSyncer;
import de.audi.atip.hmi.modelaccess.SlidingListModelGUI;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.atip.timer.Timer;
import java.util.ArrayList;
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
import de.audi.tghu.hmi.view.MenuWidget;
import de.audi.tghu.hmi.view.RedrawContext;

public class MenuWidgetInfinite extends AbstractWidget implements TimerListener, IMenuManagerAnimate
{
    private static final int MENU_ITEM_MULTIPLYER = 10000;
    private static final int CALL_VISIBILITY_CHANGED = 1;
    public static final int CONFIRM_MODE = 0;
    public static final int SINGLE_MODE = 1;
    public static final int DOUBLE_MODE = 2;
    protected static int[] currentTabulators;
    protected AbstractCursorBarWidget cursorBar;
    protected int[] defaultTabulators;
    protected boolean notifyFocusedLine;
    protected int rowsPerPage;
    protected ArrayList menuItems;
    private int[] displayLines;
    protected int noOfDisplayLines;
    private int previousFocusedDisplayLine;
    protected int arrayStart;
    protected int currPos;
    private int cursorMode;
    protected int firstListLine;
    private int listMenuItemIndex;
    private int visibleRowsOfIFLW;
    protected int paintAreaWidth;
    protected int rowOverall;
    protected int rowHeight;
    protected Animation animation;
    private int firstRenderedDisplayLine;
    private int firstRenderedListLine;
    private int lastRenderedDisplayLine;
    private int lastRenderedListLine;
    private int firstRenderedBlockLine;
    private int lastRenderedBlockLine;
    private int blockStart;
    private int blockEnd;
    protected int tempCurrPos;
    protected int tempAnimationTarget;
    protected boolean connected;
    private int callBuffer;
    protected boolean lockMenu;
    protected boolean alwaysLocked;
    private boolean hkReturnPressed;
    private int raster;
    protected Timer toolTipTimer;
    protected int toolTipTime;
    protected boolean waitForToolTipTimer;
    protected boolean toolTipVisible;
    private String debugString;
    private static final int DEFAULT_SCROLLER_PERIOD = 350;
    private int fastScrollModelID;
    private long[] ticks;
    private int tickCount;
    private int lastTickIndex;
    private final int scrollerTicks;
    private int direction;
    
    public MenuWidgetInfinite() {
        this.cursorBar = null;
        this.defaultTabulators = null;
        this.notifyFocusedLine = true;
        this.rowsPerPage = 5;
        this.menuItems = new ArrayList();
        this.displayLines = null;
        this.noOfDisplayLines = 0;
        this.previousFocusedDisplayLine = -1;
        this.arrayStart = 0;
        this.currPos = 0;
        this.cursorMode = 1;
        this.firstListLine = 0;
        this.listMenuItemIndex = 0;
        this.visibleRowsOfIFLW = 0;
        this.paintAreaWidth = 0;
        this.animation = null;
        this.firstRenderedDisplayLine = 0;
        this.firstRenderedListLine = 0;
        this.lastRenderedDisplayLine = 0;
        this.lastRenderedListLine = 0;
        this.firstRenderedBlockLine = 0;
        this.lastRenderedBlockLine = 0;
        this.blockStart = 0;
        this.blockEnd = 0;
        this.tempCurrPos = 0;
        this.tempAnimationTarget = 0;
        this.connected = false;
        this.callBuffer = 0;
        this.lockMenu = false;
        this.alwaysLocked = false;
        this.hkReturnPressed = false;
        this.raster = 1;
        this.toolTipTimer = null;
        this.toolTipTime = 0;
        this.waitForToolTipTimer = false;
        this.toolTipVisible = false;
        this.debugString = "";
        this.fastScrollModelID = -1;
        this.ticks = null;
        this.tickCount = 0;
        this.lastTickIndex = 0;
        this.scrollerTicks = 9;
        this.direction = -1;
        super.role |= 0x2;
    }
    
    public MenuWidgetInfinite(final int n, final int n2, final int n3, final int n4) {
        this();
        this.setBounds(n, n2, n3, n4);
    }
    
    public void setCursorMode(final int cursorMode) {
        this.cursorMode = cursorMode;
        if (this.cursorBar != null && this.cursorMode == 0) {
            this.cursorBar.showCursor(false);
        }
    }
    
    public int getCursorMode() {
        return this.cursorMode;
    }
    
    public void setDefaultTabulatorPosition(final int n, final int n2) {
        if (0 <= n && n < 5) {
            if (this.defaultTabulators == null) {
                this.defaultTabulators = new int[5];
            }
            this.defaultTabulators[n] = n2;
        }
    }
    
    public int getTabulatorPosition(final int n) {
        int n2 = 0;
        if (MenuWidgetInfinite.currentTabulators != null && 0 <= n && n < 5) {
            n2 = MenuWidgetInfinite.currentTabulators[n];
        }
        return n2;
    }
    
    public void setVisibleRows(final int rowsPerPage) {
        this.rowsPerPage = rowsPerPage;
    }
    
    public void add(final AbstractWidget abstractWidget) {
        if (abstractWidget.isInstance(1)) {
            this.menuItems.add(abstractWidget);
        }
        else if (abstractWidget.isInstance(4)) {
            if (this.cursorBar != null) {
                this.remove(this.cursorBar);
            }
            this.cursorBar = (AbstractCursorBarWidget)abstractWidget;
        }
        else {
            MenuWidget.menuLogCh.log(1000000, "MenuWidgetInfinite#add Trying to add invalid item to menu: %1", abstractWidget);
        }
        super.add(abstractWidget);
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
    
    public int getPaintAreaWidth() {
        return this.paintAreaWidth;
    }
    
    protected void initializePaintAreaWidth() {
        this.paintAreaWidth = super.width - this.cursorBar.getCursorWidth();
    }
    
    public void connected(final HMITerminalImpl hmiTerminalImpl, final AbstractScreenFactory abstractScreenFactory, final boolean b) {
        MenuWidget.menuLogCh.log(10000000, "MenuWidgetInfinite#connected menu items size: %1", this.menuItems.size());
        this.debugString = "";
        if (super.model == null) {
            MenuWidget.menuLogCh.log(10000, "MenuWidgetInfinite#connected no model present model is: %1", super.model);
            return;
        }
        this.initConnect(hmiTerminalImpl, abstractScreenFactory);
        final AnimationController animationController = hmiTerminalImpl.getAnimationController();
        animationController.registerWidget(this, 0);
        final SlidingListModelGUI slidingListModelGUI = (SlidingListModelGUI)super.model;
        this.resetHighlighting();
        final int size = this.menuItems.size();
        for (int i = 0; i < size; ++i) {
            final MenuItem menuItem = (MenuItem)this.menuItems.get(i);
            menuItem.setVisibleRowsPerPage(this.rowsPerPage);
            menuItem.connected(hmiTerminalImpl, abstractScreenFactory, b);
        }
        this.refreshDisplayLineList();
        slidingListModelGUI.setFirstScreenOffset(this.firstListLine);
        if (this.cursorBar != null) {
            this.initializePaintAreaWidth();
            if (b) {
                this.arrayStart = 0;
                this.tempCurrPos = this.currPos = 0;
                this.debugString += " (1)arrayStart = 0 set by reinit==true ";
            }
            else {
                this.getCursorPosition();
            }
            if (slidingListModelGUI.getRowsAvailable(-1) == 0 && slidingListModelGUI.isEndOfList(-1)) {
                this.arrayStart = 0;
                this.debugString += " (2)arrayStart = 0 set by getRowsAvailable=0 endOfList==true ";
            }
            else {
                this.setArrayStartOnListStart();
                this.debugString += " (3)arrayStart set by setArrayStartOnListStart() ";
            }
            this.keepCursorPosValid();
            this.cursorBar.setLineNumbers(this.rowsPerPage);
            this.cursorBar.connected(hmiTerminalImpl, abstractScreenFactory, b);
            animationController.prepareMenuClipping(this.getParentContainerCompositeID());
            this.setCursorBarPosition(false);
            if (this.firstListLine > 0 && this.arrayStart == 0 && this.cursorBar.arrowUp) {
                MenuWidget.menuLogCh.log(1000, "MenuWidgetInfinite#connected firstListLine: %1 arrayStart: %2 and arrow up is shown.", this.firstListLine, this.arrayStart);
                MenuWidget.menuLogCh.log(1000, "MenuWidgetInfinite#connected debugInfo: %1", this.debugString);
                MenuWidget.menuLogCh.log(1000, "MenuWidgetInfinite#connected model content: %1", super.model.toString());
            }
            if (this.noOfDisplayLines > 0) {
                this.refreshHighlighting();
            }
            if (this.notifyFocusedLine) {
                final MenuItem menuItem2 = this.getMenuItem(this.arrayStart + this.currPos);
                MenuItem menuItem3;
                for (int size2 = this.menuItems.size(), j = 0; j < size2; ++j) {
                    menuItem3 = (MenuItem)this.menuItems.get(j);
                    if (menuItem3 != menuItem2) {
                        menuItem3.notifyFocusedPosition(-1);
                    }
                }
                this.notifyFocusedLine();
            }
            this.setPaintArea();
            this.setCompositesDirty(true);
            this.handleCursorVisibility();
            this.connected = true;
            this.lockMenu = this.alwaysLocked;
            this.hkReturnPressed = false;
            if (this.toolTipTime > 0 && this.toolTipTimer == null) {
                this.toolTipTimer = new Timer(this.toolTipTime, true, new TimerSyncer(this));
            }
            this.restartToolTipTimer();
        }
    }
    
    protected void restartToolTipTimer() {
        final MenuItem menuItem = this.getMenuItem(this.arrayStart + this.currPos);
        if (menuItem != null && menuItem.supportsToolTip() && this.toolTipTimer != null) {
            this.toolTipTimer.restart();
            this.waitForToolTipTimer = true;
        }
    }
    
    private void setArrayStartOnListStart() {
        final int rowsAvailable = ((SlidingListModelGUI)super.model).getRowsAvailable(0);
        if (rowsAvailable > 0) {
            this.arrayStart = this.firstListLine;
        }
        else {
            this.arrayStart = 0;
        }
    }
    
    protected void initConnect(final HMITerminalImpl hmiTerminalImpl, final AbstractScreenFactory abstractScreenFactory) {
        super.initConnect(hmiTerminalImpl, abstractScreenFactory);
        final Layout layout = hmiTerminalImpl.getLayout();
        this.rowHeight = layout.getRowHeight();
        this.rowOverall = layout.getRowOverall();
    }
    
    private void keepCursorPosValid() {
        final int rowsAvailable = ((SlidingListModelGUI)super.model).getRowsAvailable(0);
        if (this.arrayStart == this.firstListLine) {
            if (rowsAvailable == 0) {
                this.arrayStart = 0;
                this.currPos = 0;
            }
            else if (this.currPos > rowsAvailable - this.raster) {
                this.currPos = rowsAvailable - this.raster;
            }
        }
        else if (this.currPos > this.firstListLine + rowsAvailable - this.raster) {
            this.currPos = this.firstListLine + rowsAvailable - this.raster;
        }
        if (this.currPos % this.raster != 0) {
            MenuWidget.menuLogCh.log(10000, "MenuWidgetInfinite#keepCursorPosValid currPos not on raster - error detected and avoided");
            this.currPos = this.currPos - this.currPos % this.raster;
        }
        if (this.currPos < 0) {
            MenuWidget.menuLogCh.log(1000000, "MenuWidgetInfinite#keepCursorPosValid availableRows on current page is %1, firstListLine is %2", rowsAvailable, this.firstListLine);
            this.currPos = 0;
        }
        this.tempCurrPos = this.currPos;
    }
    
    public void disconnecting() {
        MenuWidget.menuLogCh.log(10000000, "MenuWidgetInfinite#disconnecting menu items size: %1", this.menuItems.size());
        if (this.animation != null) {
            super.terminal.getAnimationController().releaseAnimation(this.animation);
            this.animation = null;
        }
        final MenuItem menuItem = this.getMenuItem(this.arrayStart + this.currPos);
        if (menuItem != null && menuItem.supportsToolTip()) {
            menuItem.showToolTip(0, 0, false);
        }
        if (this.toolTipTimer != null && !this.toolTipTimer.isCanceled()) {
            this.toolTipTimer.cancel();
        }
        this.waitForToolTipTimer = false;
        this.toolTipVisible = false;
        this.connected = false;
        this.propagateDisconnecting();
    }
    
    public void keyPressed(final KeyEvent keyEvent) {
        MenuWidget.menuLogCh.log(10000000, "MenuWidgetInfinite#keyPressed on pageLine: %2 lockMenu: %1", this.lockMenu, this.currPos);
        if (this.lockMenu) {
            return;
        }
        final int keyCode = keyEvent.getKeyCode();
        if (this.scrollAnimationRunning() && (keyCode == 17 || keyCode == 15)) {
            keyEvent.consume();
        }
        else if (!keyEvent.isConsumed() && (keyCode == 17 || keyCode == 15)) {
            this.getMenuItem(this.arrayStart + this.currPos).keyPressed(keyEvent, this.getMenuItemLine(this.arrayStart + this.currPos));
            this.handleKeyPressedJumpToStart(keyEvent);
        }
    }
    
    protected void handleKeyPressedJumpToStart(final KeyEvent keyEvent) {
        final int keyCode = keyEvent.getKeyCode();
        final SlidingListModelGUI slidingListModelGUI = (SlidingListModelGUI)super.model;
        if (slidingListModelGUI.isJumpingToStartOfListSupported() && !keyEvent.isConsumed() && keyCode == 15) {
            MenuWidget.menuLogCh.log(10000000, "MenuWidgetInfinite#handleKeyPressedJumpToStart called ");
            if (!slidingListModelGUI.isEndOfList(-1) || slidingListModelGUI.getRowsAvailable(-1) > 0) {
                this.hideToolTip(this.arrayStart + this.currPos);
                slidingListModelGUI.jumpToStartOfList();
                this.hkReturnPressed = true;
                this.lockMenu = true;
                keyEvent.consume();
                super.terminal.getAnimationController().startWaitAnimation();
            }
            else if (this.arrayStart > 0) {
                this.hideToolTip(this.arrayStart + this.currPos);
                this.arrayStart = 0;
                this.currPos = this.tempCurrPos = 0;
                this.refreshViewPort();
                this.setCursorBarPosition(false);
                if (this.cursorMode == 1) {
                    this.resetHighlighting();
                    this.getMenuItem(this.arrayStart + this.currPos).setHighlighted(this.getMenuItemLine(this.arrayStart + this.currPos));
                }
                keyEvent.consume();
            }
            else if (this.currPos > 0) {
                this.hideToolTip(this.arrayStart + this.currPos);
                this.currPos = this.tempCurrPos = 0;
                this.setCursorBarPosition(true);
                if (this.cursorMode == 1) {
                    this.resetHighlighting();
                    this.getMenuItem(this.arrayStart + this.currPos).setHighlighted(this.getMenuItemLine(this.arrayStart + this.currPos));
                }
                keyEvent.consume();
            }
        }
    }
    
    protected void hideToolTip(final int n) {
        final MenuItem menuItem = this.getMenuItem(n);
        if (menuItem != null && menuItem.supportsToolTip()) {
            menuItem.showToolTip(0, 0, false);
            if (this.toolTipTimer != null && this.toolTipTimer.isRunning()) {
                this.toolTipTimer.cancel();
            }
            this.waitForToolTipTimer = false;
            this.toolTipVisible = false;
        }
    }
    
    public void keyReleased(final KeyEvent keyEvent) {
        MenuWidget.menuLogCh.log(10000000, "MenuWidgetInfinite#keyPressed on pageLine: %2 lockMenu: %1", this.lockMenu, this.currPos);
        if (this.lockMenu) {
            return;
        }
        final int keyCode = keyEvent.getKeyCode();
        if (!keyEvent.isConsumed() && (keyCode == 17 || keyCode == 15)) {
            final MenuItem menuItem = this.getMenuItem(this.arrayStart + this.currPos);
            if (menuItem != null) {
                menuItem.keyReleased(keyEvent, this.getMenuItemLine(this.arrayStart + this.currPos));
            }
        }
    }
    
    public void keyTurned(final WheelButtonEvent wheelButtonEvent) {
        MenuWidget.menuLogCh.log(10000000, "MenuWidgetInfinite#keyTurned on pageLine: %2 lockMenu: %1", this.lockMenu, this.currPos);
        if (this.lockMenu) {
            return;
        }
        final int n = this.arrayStart + this.currPos;
        final int direction = wheelButtonEvent.getDirection();
        final int n2 = wheelButtonEvent.getClickCount() * this.raster;
        boolean handleFastScroll = false;
        if (this.fastScrollModelID != -1 && super.model != null && ((SlidingListModelGUI)super.model).isFastScrollingEnabled()) {
            handleFastScroll = this.handleFastScroll(direction, n2);
        }
        if (!handleFastScroll) {
            final int arrayStart = this.arrayStart;
            if (direction == 0) {
                this.decMenuPosition(n2);
            }
            else if (direction == 1) {
                this.incMenuPosition(n2);
            }
            this.hideToolTip(n);
            this.checkAnimationTarget();
            this.scrollAnimation(arrayStart);
            if (this.cursorMode == 1 && !this.scrollAnimationRunning() && this.arrayStart + this.currPos != n && n >= 0) {
                final MenuItem menuItem = this.getMenuItem(n);
                if (menuItem != null && menuItem.isHighlighted(this.getMenuItemLine(n))) {
                    menuItem.setHighlighted(-1);
                }
            }
        }
        wheelButtonEvent.consume();
    }
    
    protected void scrollAnimation(final int firstRenderedDisplayLine) {
        if (this.scrollAnimationRunning()) {
            if ((int)this.animation.getTarget() != this.tempAnimationTarget) {
                this.animation.setTarget((float)this.tempAnimationTarget);
            }
        }
        else if (this.tempAnimationTarget != 0) {
            final AnimationController animationController = super.terminal.getAnimationController();
            if (this.animation == null) {
                this.animation = animationController.getAnimation();
            }
            if (this.cursorMode == 1 && !animationController.isAnimationRunning(1)) {
                this.resetHighlighting();
                this.triggerRepaint();
            }
            animationController.prepareAnimation(11);
            this.preparePageFlipAnimation(firstRenderedDisplayLine);
            this.firstRenderedDisplayLine = firstRenderedDisplayLine;
            this.lastRenderedDisplayLine = ((firstRenderedDisplayLine + this.rowsPerPage < this.noOfDisplayLines) ? (firstRenderedDisplayLine + this.rowsPerPage - 1) : (this.noOfDisplayLines - 1));
            this.firstRenderedListLine = 0;
            this.lastRenderedListLine = ((SlidingListModelGUI)super.model).getRowsAvailable(0) - (this.firstListLine - this.arrayStart) - 1;
            this.animation.startDynamicAnimation(0.0f, (float)this.tempAnimationTarget, 11, false, this);
            if (this.cursorBar != null) {
                this.cursorBar.showCursor(false);
            }
        }
        else {
            this.currPos = this.tempCurrPos;
            this.setCursorBarPosition(true);
        }
    }
    
    private void checkAnimationTarget() {
        MenuWidget.menuLogCh.log(100000000, "MenuWidgetInfinite#checkAnimationTarget tempAnimationTarget: %1 blockStart: %2", this.tempAnimationTarget, this.blockStart);
        if (this.tempAnimationTarget == this.blockStart) {
            return;
        }
        final SlidingListModelGUI slidingListModelGUI = (SlidingListModelGUI)super.model;
        if (this.tempAnimationTarget < this.blockStart) {
            final int rowsAvailable = slidingListModelGUI.getRowsAvailable(1);
            final boolean endOfList = slidingListModelGUI.isEndOfList(1);
            final int rowsAvailable2 = slidingListModelGUI.getRowsAvailable(0);
            final int n = this.firstListLine - this.arrayStart + rowsAvailable2 + rowsAvailable;
            if (n < 2 * this.rowsPerPage) {
                if (n <= this.rowsPerPage) {
                    if (this.tempAnimationTarget < this.blockStart) {
                        this.tempCurrPos = this.firstListLine - this.arrayStart + rowsAvailable2 - 1;
                    }
                    this.tempAnimationTarget = this.blockStart;
                }
                else {
                    if (this.tempAnimationTarget < this.blockStart - this.rowsPerPage * this.rowOverall) {
                        this.tempCurrPos = n - this.rowsPerPage - 1;
                    }
                    if (endOfList) {
                        this.tempAnimationTarget = this.blockStart - this.rowsPerPage * this.rowOverall;
                    }
                    else {
                        this.tempAnimationTarget = this.blockStart;
                    }
                }
                if (this.tempCurrPos < 0) {
                    MenuWidget.menuLogCh.log(100000, "MenuWidgetInfinite#checkAnimationTarget tempCurrPos invalid: %1 - is set to 0 to maintain system stability.", this.tempCurrPos);
                    this.tempCurrPos = 0;
                }
            }
        }
        else {
            final int rowsAvailable3 = slidingListModelGUI.getRowsAvailable(-1);
            if (rowsAvailable3 < this.rowsPerPage) {
                if (slidingListModelGUI.isEndOfList(-1)) {
                    if (this.firstListLine == 0) {
                        if (this.tempAnimationTarget > this.blockStart + this.rowsPerPage * this.rowOverall) {
                            this.tempCurrPos = 0;
                        }
                        this.tempAnimationTarget = this.blockStart + rowsAvailable3 * this.rowOverall;
                    }
                    else {
                        final int n2 = this.rowsPerPage - rowsAvailable3;
                        if (n2 <= this.firstListLine) {
                            this.tempAnimationTarget = this.blockStart + this.rowsPerPage * this.rowOverall;
                        }
                        else {
                            this.tempAnimationTarget = this.blockStart + (rowsAvailable3 + this.arrayStart) * this.rowOverall;
                        }
                    }
                }
                else {
                    MenuWidget.menuLogCh.log(1000000, "MenuWidgetInfinite#checkAnimationTarget not endOfList in previousPage - probably buffer underrun. availableRowsPreviousContext: %1", rowsAvailable3);
                    this.tempAnimationTarget = this.blockStart;
                }
            }
        }
    }
    
    private boolean scrollAnimationRunning() {
        return this.animation != null && this.animation.isAnimating();
    }
    
    public void notifyFocused(final boolean notifyFocusedLine) {
        this.notifyFocusedLine = notifyFocusedLine;
    }
    
    protected void notifyFocusedLine() {
        if (this.noOfDisplayLines > 0) {
            final MenuItem menuItem = this.getMenuItem(this.arrayStart + this.currPos);
            if (this.previousFocusedDisplayLine >= 0) {
                final MenuItem menuItem2 = this.getMenuItem(this.previousFocusedDisplayLine);
                if (menuItem2 != null && menuItem != menuItem2) {
                    menuItem2.notifyFocusedPosition(-1);
                }
            }
            final SlidingListModelGUI slidingListModelGUI = (SlidingListModelGUI)super.model;
            slidingListModelGUI.setFocusOffset(this.firstListLine - this.arrayStart);
            slidingListModelGUI.itemFocused(this.arrayStart + this.currPos - this.firstListLine, super.terminal.getTerminalID());
            this.previousFocusedDisplayLine = this.arrayStart + this.currPos;
        }
    }
    
    public void remove(final AbstractWidget abstractWidget) {
        if (this.menuItems == null) {
            return;
        }
        if (abstractWidget.isInstance(1)) {
            this.menuItems.remove(abstractWidget);
        }
        else if (abstractWidget.isInstance(4)) {
            this.cursorBar = null;
        }
        super.remove(abstractWidget);
    }
    
    public void render(final RedrawContext redrawContext) {
        LineEngine.getInstance().setMenuManager(this);
        MenuWidget.menuLogCh.log(100000000, "MenuWidgetInfinite#render before updateTabulators call, ComboBoxTab: %1", MenuWidgetInfinite.currentTabulators[3]);
        this.updateTabulators(redrawContext);
        MenuWidget.menuLogCh.log(100000000, "MenuWidgetInfinite#render after updateTabulators call, ComboBoxTab: %1", MenuWidgetInfinite.currentTabulators[3]);
    }
    
    public void selectionChanged(final MenuItem menuItem, final int n, final int n2) {
        if (!this.connected) {
            return;
        }
        MenuWidget.menuLogCh.log(10000000, "MenuWidgetInfinite#selectionChanged called widget: %1 selectionIndex: %1 ", menuItem, n);
    }
    
    public void sizeChanged(final MenuItem menuItem, final boolean b, final int n) {
        if (!this.connected) {
            return;
        }
        this.updateCursorBar();
    }
    
    public void visibilityChanged(final MenuItem menuItem) {
        if (!this.connected) {
            return;
        }
        if (this.isScrollAnimationRunning()) {
            AbstractWidget.logChannel.log(1000000, "MenuWidgetInfinite#visibilityChanged visibility of MenuItem changed while pageFlip animation");
            this.callBuffer |= 0x1;
            return;
        }
        this.hideToolTip(this.arrayStart + this.currPos);
        this.refreshDisplayLineList();
        if (this.noOfDisplayLines > 0) {
            final int n = this.arrayStart + this.currPos;
            if (this.notifyFocusedLine) {
                this.notifyFocusedLine();
            }
            this.setPaintArea();
        }
        else {
            this.setPaintArea();
        }
        this.updateCursorBar();
        this.setInvalid(true);
    }
    
    protected void setPaintArea() {
        MenuItem menuItem = null;
        int n2 = 0;
        int n3 = -1;
        int n4 = this.menuItems.size();
        int n;
        for (n = 0; n < n4; ++n) {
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
        int n5 = 0;
        int n6 = 0;
        int n7 = 0;
        int n8 = 0;
        int n9 = 0;
        int n10 = this.x + this.cursorBar.getCursorWidth();
        for (; i > 0; i -= n8) {
            n2 = this.displayLines[this.arrayStart + n - i] / 10000;
            if (n3 >= 0 && n2 == n3) break;
            menuItem = (MenuItem)this.menuItems.get(n2);
            if (n2 == this.listMenuItemIndex) {
                n5 = 0;
                n6 = ((SlidingListModelGUI)super.model).getRowsAvailable(0);
            } else {
                n5 = this.getMenuItemLine(this.arrayStart + n - i);
                n6 = menuItem.getNumberOfRows();
            }
            n7 = n6 - n5;
            if (n7 > i) {
                n8 = i;
            }
            else {
                n8 = n7;
            }
            if (n2 == this.listMenuItemIndex) {
                this.visibleRowsOfIFLW = n8;
            }
            n9 = n8 * this.rowHeight + (n8 - 1) * (this.rowOverall - this.rowHeight);
            menuItem.setPaintArea(n10, this.y + (n - i) * this.rowOverall, this.paintAreaWidth, n9, n5, n8, n - i);
            n3 = n2;
        }
    }
    
    private void incMenuPosition(int n) {
        if (this.scrollAnimationRunning() || this.tempCurrPos + n >= this.rowsPerPage) {
            if (this.isPageFlipDownPossible()) {
                this.calculateIncMenuPosPageFlip(n);
            } else {
                SlidingListModelGUI slidingListModelGUI = (SlidingListModelGUI)((Object)this.model);
                if (slidingListModelGUI.getRowsAvailable(0) > this.tempCurrPos + n) {
                    this.calculateIncMenuPosNoPageFlip(n);
                } else {
                    this.calculateIncMenuPosNoPageFlip(this.rowsPerPage - 1 - this.tempCurrPos);
                }
            }
        } else {
            this.calculateIncMenuPosNoPageFlip(n);
        }
    }
    
    private boolean isPageFlipDownPossible() {
        final SlidingListModelGUI slidingListModelGUI = (SlidingListModelGUI)super.model;
        final int rowsAvailable = slidingListModelGUI.getRowsAvailable(1);
        return rowsAvailable == this.rowsPerPage || (rowsAvailable > 0 && slidingListModelGUI.isEndOfList(1)) || (this.rowsPerPage - (this.firstListLine - this.arrayStart) < slidingListModelGUI.getRowsAvailable(0) && slidingListModelGUI.isEndOfList(0));
    }
    
    private void calculateIncMenuPosPageFlip(final int n) {
        final int n2 = (this.tempCurrPos + n) / this.rowsPerPage;
        this.tempCurrPos = (this.tempCurrPos + n) % this.rowsPerPage;
        if (n2 != 0) {
            this.tempAnimationTarget -= n2 * this.rowsPerPage * this.rowOverall;
        }
    }
    
    private void calculateIncMenuPosNoPageFlip(int n) {
        boolean b = false;
        final SlidingListModelGUI slidingListModelGUI = (SlidingListModelGUI)super.model;
        for (int i = 0; i < n; ++i) {
            if (this.displayLines[this.arrayStart + this.tempCurrPos] / 10000 == this.listMenuItemIndex) {
                final int rowsAvailable = slidingListModelGUI.getRowsAvailable(0);
                final int n3 = this.firstListLine - this.arrayStart;
                if (this.tempCurrPos + this.raster >= n3 + rowsAvailable) {
                    n = 0;
                    break;
                }
            }
            else {
                final int n2 = this.arrayStart + this.tempCurrPos + 1;
                if (n2 < this.noOfDisplayLines) {
                    if (this.displayLines[n2] / 10000 == this.listMenuItemIndex) {
                        final int rowsAvailable4 = slidingListModelGUI.getRowsAvailable(0);
                        final int n4 = this.firstListLine - this.arrayStart;
                        if (this.tempCurrPos >= n4 + rowsAvailable4 - 1) {
                            n = 0;
                            break;
                        }
                    }
                }
                else {
                    MenuWidget.menuLogCh.log(10000, "MenuWidgetInfinite#calculateIncMenuPosNoPageFlip should not be called - accuracy problem possible");
                }
            }
            if (this.tempCurrPos + n - i >= this.rowsPerPage) {
                b = true;
                break;
            }
            if (this.getMenuItem(this.arrayStart + this.tempCurrPos + n - i).isFocusable(this.getMenuItemLine(this.arrayStart + this.tempCurrPos + n - i))) {
                ++this.tempCurrPos;
            }
        }
        if (b) {
            if (this.isPageFlipDownPossible()) {
                this.calculateIncMenuPosPageFlip(n);
            }
            else {
                final int n5 = this.firstListLine - this.arrayStart;
                this.tempCurrPos = n5 + slidingListModelGUI.getRowsAvailable(0) - 1;
                if (this.tempCurrPos >= this.rowsPerPage) {
                    this.tempCurrPos = this.rowsPerPage - 1;
                }
            }
        }
    }
    
    private void decMenuPosition(final int n) {
        if (this.scrollAnimationRunning() || this.tempCurrPos - n < 0) {
            final SlidingListModelGUI slidingListModelGUI = (SlidingListModelGUI)super.model;
            final int rowsAvailable = slidingListModelGUI.getRowsAvailable(-1);
            if (rowsAvailable > 0 || this.arrayStart > 0) {
                if (rowsAvailable + this.firstListLine < this.rowsPerPage) {
                    if (slidingListModelGUI.isEndOfList(-1)) {
                        this.calculateDecMenuPosPageFlip(n, false);
                    }
                    else {
                        MenuWidget.menuLogCh.log(1000000, "MenuWidgetInfinite#decMenuPosition probably buffer underrun, previous context has %1 lines but is not end of list", rowsAvailable);
                    }
                }
                else {
                    this.calculateDecMenuPosPageFlip(n, true);
                }
            }
            else {
                this.calculateDecMenuPosNoPageFlip(this.tempCurrPos, n);
            }
        }
        else {
            this.calculateDecMenuPosNoPageFlip(this.tempCurrPos, n);
        }
    }
    
    private void calculateDecMenuPosPageFlip(int n, boolean bl) {
        int n2 = 0;
        if (this.tempCurrPos - n < 0) {
            n2 = 1;
            if (n > this.rowsPerPage + this.tempCurrPos) {
                n2 -= (this.tempCurrPos - n) / this.rowsPerPage;
            }
            if (bl) {
                int n3 = Math.abs(this.tempCurrPos - n) % this.rowsPerPage;
                this.tempCurrPos = n3 == 0 ? 0 : this.rowsPerPage - n3;
            } else {
                int n4 = ((SlidingListModelGUI)((Object)this.model)).getRowsAvailable(-1);
                this.tempCurrPos = n4 + this.arrayStart - n;
                if (this.tempCurrPos < 0) {
                    this.tempCurrPos = 0;
                }
            }
        } else {
            this.tempCurrPos -= n;
        }
        if (n2 != 0) {
            this.tempAnimationTarget += n2 * this.rowsPerPage * this.rowOverall;
        }
    }
    
    private void calculateDecMenuPosNoPageFlip(final int tempCurrPos, final int n) {
        this.tempCurrPos = tempCurrPos;
        boolean b = false;
        for (int i = 0; i < n; ++i) {
            if (this.tempCurrPos - (n - i) < 0) {
                b = true;
                break;
            }
            --this.tempCurrPos;
        }
        if (b) {
            final SlidingListModelGUI slidingListModelGUI = (SlidingListModelGUI)super.model;
            final int rowsAvailable = slidingListModelGUI.getRowsAvailable(-1);
            if (rowsAvailable > 0 || this.arrayStart > 0) {
                if (rowsAvailable + this.firstListLine < this.rowsPerPage && slidingListModelGUI.isEndOfList(-1)) {
                    this.calculateDecMenuPosPageFlip(n, false);
                }
                else {
                    this.calculateDecMenuPosPageFlip(n, true);
                }
            }
            else {
                this.tempCurrPos = 0;
            }
        }
    }
    
    protected MenuItem getMenuItem(final int n) {
        if (0 <= n && n < this.displayLines.length) {
            return (MenuItem)this.menuItems.get(this.displayLines[n] / 10000);
        }
        MenuWidget.menuLogCh.log(10000, "MenuWidgetInfinite#getMenuItem: invalid displayLine: %1", n);
        return null;
    }
    
    protected int getMenuItemLine(final int n) {
        if (0 <= n && n < this.displayLines.length) {
            return this.displayLines[n] % 10000;
        }
        MenuWidget.menuLogCh.log(10000, "MenuWidgetInfinite#getMenuItemLine: invalid displayLine: %1", n);
        return -1;
    }
    
    private void setCursorBarPosition(boolean bl) {
        if (this.cursorBar != null) {
            this.updateCursorBar();
            if (this.scrollAnimationRunning()) {
                this.cursorBar.showCursor(false);
                this.cursorBar.setPosition(this.currPos, false);
            } else if (this.arrayStart >= this.firstListLine) {
                int n = ((SlidingListModelGUI)((Object)this.model)).getRowsAvailable(0);
                if (n > 0) {
                    this.cursorBar.showCursor(true);
                    this.cursorBar.setPosition(this.currPos, bl);
                } else {
                    this.cursorBar.showCursor(false);
                    this.cursorBar.setPosition(this.currPos, false);
                }
            } else {
                this.cursorBar.showCursor(true);
                this.cursorBar.setPosition(this.currPos, bl);
            }
        }
    }
    
    private void handleCursorVisibility() {
        if (this.cursorBar != null) {
            this.cursorBar.showCursorBar(this.noOfDisplayLines > 0 && this.isFocusable(this.arrayStart + this.currPos));
        }
    }
    
    private boolean isFocusable(final int n) {
        final MenuItem menuItem = this.getMenuItem(n);
        if (menuItem != null) {
            final int menuItemLine = this.getMenuItemLine(n);
            if (menuItemLine != -1) {
                return menuItem.isFocusable(menuItemLine);
            }
        }
        return false;
    }
    
    private void updateCursorBar() {
        final SlidingListModelGUI slidingListModelGUI = (SlidingListModelGUI)super.model;
        if (this.arrayStart > 0 || slidingListModelGUI.getRowsAvailable(-1) > 0) {
            this.cursorBar.setArrowUp(true);
        }
        else {
            this.cursorBar.setArrowUp(false);
        }
        if (slidingListModelGUI.getRowsAvailable(1) > 0 || (this.arrayStart == 0 && slidingListModelGUI.getRowsAvailable(0) + this.firstListLine > this.rowsPerPage)) {
            this.cursorBar.setArrowDown(true);
        }
        else {
            this.cursorBar.setArrowDown(false);
        }
    }
    
    public void processModelUpdateEvent(final ModelUpdateEvent modelUpdateEvent) {
        MenuWidget.menuLogCh.log(10000000, "MenuWidgetInfinite#processModelUpdateEvent updateType: %1", modelUpdateEvent.getUpdateType());
        if (modelUpdateEvent.getModelType() == 10 || modelUpdateEvent.getModelType() == 12) {
            switch (modelUpdateEvent.getUpdateType()) {
                case 12: {
                    if (!this.scrollAnimationRunning()) {
                        int n = this.arrayStart + this.currPos;
                        final boolean hintSet = this.isHintSet(modelUpdateEvent.getHints(), 12);
                        MenuWidget.menuLogCh.log(10000000, "MenuWidgetInfinite#processModelUpdateEvent event NEW_DATA_AVAILABLE received keepToolTipShown: %1 toolTipVisible: %2", hintSet, this.toolTipVisible);
                        if (!hintSet) {
                            this.hideToolTip(n);
                        }
                        if (!super.terminal.getAnimationController().isAnimationRunning(1)) {
                            this.getCursorPosition();
                            this.refreshViewPort();
                            this.setCursorBarPosition(false);
                            this.handleCursorVisibility();
                            n = this.arrayStart + this.currPos;
                            this.refreshHighlighting();
                            if (hintSet) {
                                if (this.toolTipVisible) {
                                    this.showToolTip(n);
                                }
                            }
                            else {
                                this.restartToolTipTimer();
                            }
                        }
                        else {
                            final int currPos = this.currPos;
                            this.keepCursorPosValid();
                            this.setPaintArea();
                            MenuWidget.menuLogCh.log(10000000, "MenuWidgetInfinite#processModelUpdateEvent event received while cursor animation is running. Cursor target position was: %1 cursor target position is: %2", currPos, this.currPos);
                            if (currPos != this.currPos) {
                                this.setCursorBarPosition(false);
                                this.handleCursorVisibility();
                            }
                            if (this.cursorMode == 2) {
                                this.refreshHighlighting();
                            }
                        }
                    }
                    break;
                }
                case 15: {
                    if (!this.scrollAnimationRunning()) {
                        this.hideToolTip(this.arrayStart + this.currPos);
                        MenuWidget.menuLogCh.log(10000000, "MenuWidgetInfinite#processModelUpdateEvent event SLIDINGLIST_FILLED_FROM_START received reset to start of list");
                        this.arrayStart = 0;
                        this.tempCurrPos = this.currPos = 0;
                        this.refreshViewPort();
                        this.setCursorBarPosition(false);
                        this.handleCursorVisibility();
                        if (this.firstListLine > 0 && this.arrayStart == 0 && this.cursorBar.arrowUp) {
                            MenuWidget.menuLogCh.log(1000, "MenuWidgetInfinite#processModelUpdateEvent firstListLine: %1 arrayStart: %2 and arrow up is shown. ", this.firstListLine, this.arrayStart);
                            MenuWidget.menuLogCh.log(1000, "MenuWidgetInfinite#processModelUpdateEvent debugInfo: %1", this.debugString);
                            MenuWidget.menuLogCh.log(1000, "MenuWidgetInfinite#processModelUpdateEvent model content: %1", super.model.toString());
                        }
                        this.refreshHighlighting();
                        this.restartToolTipTimer();
                        break;
                    }
                    break;
                }
                case 1: {
                    MenuWidget.menuLogCh.log(10000000, "MenuWidgetInfinite#processModelUpdateEvent VALUE_UPDATED called");
                    if (this.scrollAnimationRunning()) {
                        MenuWidget.menuLogCh.log(10000000, "MenuWidgetInfinite#processModelUpdateEvent VALUE_UPDATED selection of MenuItem changed while pageFlip animation - ignoring event");
                        return;
                    }
                    final boolean hintSet2 = this.isHintSet(modelUpdateEvent.getHints(), 12);
                    if (!hintSet2) {
                        this.hideToolTip(this.arrayStart + this.currPos);
                    }
                    this.refreshHighlighting();
                    if (hintSet2) {
                        if (this.toolTipVisible) {
                            this.showToolTip(this.arrayStart + this.currPos);
                        }
                    }
                    else {
                        this.restartToolTipTimer();
                    }
                    break;
                }
                case 5:
                case 6:
                case 7:
                case 8:
                case 9:
                case 10:
                case 16: {
                    MenuWidget.menuLogCh.log(10000000, "MenuWidgetInfinite#processModelUpdateEvent updateType: %1 received - no action necessary", modelUpdateEvent.getUpdateType());
                    break;
                }
                case 2: {
                    this.setStatus(modelUpdateEvent.getClientData1());
                    break;
                }
                default: {
                    MenuWidget.menuLogCh.log(10000, "MenuWidgetInfinite#processModelUpdateEvent unknown updateType: %1", modelUpdateEvent.getUpdateType());
                    break;
                }
            }
        }
        else {
            MenuWidget.menuLogCh.log(10000, "MenuWidgetInfinite#processModelUpdateEvent event received, unknown model type: %1", modelUpdateEvent.getModelType());
        }
    }
    
    private boolean isHintSet(final int n, final int n2) {
        return (n & n2) != 0x0;
    }
    
    public void setStatus(final int n) {
        if (this.hkReturnPressed && n == 1) {
            this.arrayStart = 0;
            this.currPos = this.tempCurrPos = 0;
            this.refreshViewPort();
            this.setCursorBarPosition(false);
            this.refreshHighlighting();
            this.lockMenu = false;
            this.hkReturnPressed = false;
            super.terminal.getAnimationController().stopWaitAnimation();
        }
    }
    
    private boolean isScrollAnimationRunning() {
        return this.animation != null && this.animation.isAnimating();
    }
    
    private void refreshHighlighting() {
        this.resetHighlighting();
        if (this.cursorMode == 1) {
            final MenuItem menuItem = this.getMenuItem(this.arrayStart + this.currPos);
            if (menuItem != null) {
                menuItem.setHighlighted(this.getMenuItemLine(this.arrayStart + this.currPos));
            }
        }
        else {
            final int checkSelectedBlockLine = this.checkSelectedBlockLine();
            MenuWidget.menuLogCh.log(10000000, "MenuWidgetInfinite#refreshHighlighting double cursor mode selected line: %1", checkSelectedBlockLine);
            if (0 <= checkSelectedBlockLine && checkSelectedBlockLine < this.arrayStart - this.firstListLine + this.rowsPerPage) {
                this.getMenuItem(this.firstListLine).setHighlighted(checkSelectedBlockLine);
            }
            else {
                this.getMenuItem(this.firstListLine).setHighlighted(-1);
            }
        }
    }
    
    private void getCursorPosition() {
        this.tempCurrPos = ((SlidingListModelGUI)super.model).getFocusedCursorPosition();
        if (this.tempCurrPos < 0 || this.tempCurrPos >= this.rowsPerPage) {
            this.tempCurrPos = this.currPos;
        }
        else {
            this.currPos = this.tempCurrPos;
        }
    }
    
    private void refreshViewPort() {
        this.keepCursorPosValid();
        this.setPaintArea();
        if (this.notifyFocusedLine) {
            this.notifyFocusedLine();
        }
    }
    
    private void refreshDisplayLineList() {
        MenuItem menuItem = null;
        int n2 = 0;
        int n3 = 0;
        int n4 = 0;
        int n5 = 0;
        int n6 = this.menuItems.size();
        int n;
        for (n = 0; n < n6; ++n) {
            menuItem = (MenuItem)this.menuItems.get(n);
            n2 += menuItem.getMaxNumberOfRows();
        }
        if (this.displayLines == null || this.displayLines.length < n2) {
            this.displayLines = new int[n2];
        }
        this.noOfDisplayLines = 0;
        for (n = n5; n < n6; ++n) {
            menuItem = (MenuItem)this.menuItems.get(n);
            n3 = menuItem.getNumberOfRows();
            n4 = menuItem.getMaxNumberOfRows();
            if (n3 > n4) {
                MenuWidget.menuLogCh.log(10000, "MenuWidget#refreshDisplayLineList maxRows: %1 are smaller than current length of list: %2", (long)n4, (long)n3);
                n3 = n4;
            }
            if (menuItem.isVisible()) {
                if (menuItem instanceof ListWidget) {
                    this.firstListLine = this.noOfDisplayLines;
                    this.listMenuItemIndex = n;
                }
                for (int i = 0; i < n3; ++i) {
                    this.displayLines[this.noOfDisplayLines] = n * 10000 + i;
                    ++this.noOfDisplayLines;
                }
            }
        }
    }
    
    private void updateTabulators(final RedrawContext redrawContext) {
        for (int i = 0; i < 5; ++i) {
            if (this.defaultTabulators != null && this.defaultTabulators[i] >= 0) {
                MenuWidgetInfinite.currentTabulators[i] = this.defaultTabulators[i];
            }
            else {
                MenuWidgetInfinite.currentTabulators[i] = this.calculateTabulator(i);
            }
        }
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
                AbstractWidget.logChannel.log(10000, "MenuWidgetInfinite#calculateTabulator unknown tabulatorID: %1 ", (long)n);
            }
        }
        return n2;
    }
    
    protected void preparePageFlipAnimation(final int n) {
        if (super.model != null) {
            ((SlidingListModelGUI)super.model).scrollingActive(true);
        }
        MenuItem menuItem;
        int n4 = -1;
        int n2 = -1;
        int rowsPerPage = 0;
        if (n + this.rowsPerPage > this.noOfDisplayLines) {
            rowsPerPage = this.noOfDisplayLines - n;
        }
        else {
            rowsPerPage = this.rowsPerPage;
        }
        int i = rowsPerPage;
        final int n3 = n + rowsPerPage;
        int menuItemLine = 0;
        int numberOfRows = 0;
        int n5 = 0;
        int n6 = 0;
        while (i > 0) {
            n4 = this.displayLines[n3 - i] / 10000;
            menuItem = (MenuItem)this.menuItems.get(n4);
            menuItemLine = this.getMenuItemLine(n3 - i);
            numberOfRows = menuItem.getNumberOfRows();
            n5 = numberOfRows - menuItemLine;
            if (n5 > i) {
                n6 = i;
            }
            else {
                n6 = n5;
            }
            menuItem.preparePageFlipAnimation(n6);
            if (n2 >= 0 && n4 == n2) {
                break;
            }
            n2 = n4;
            i -= n6;
        }
        this.firstRenderedBlockLine = 0;
        final int rowsAvailable3 = ((SlidingListModelGUI)super.model).getRowsAvailable(0);
        int rowsPerPage2 = this.firstListLine - this.arrayStart + rowsAvailable3;
        if (rowsPerPage2 > this.rowsPerPage) {
            rowsPerPage2 = this.rowsPerPage;
        }
        this.lastRenderedBlockLine = (-rowsPerPage2 + 1) * this.rowOverall;
        this.blockStart = 0;
        this.blockEnd = -this.rowsPerPage * this.rowOverall;
    }
    
    public float renderNextLine(final float n, final boolean b) {
        int n2 = 0;
        if (b) {
            final SlidingListModelGUI slidingListModelGUI = (SlidingListModelGUI)super.model;
            this.visibleRowsOfIFLW = this.rowsPerPage - (this.firstListLine - this.arrayStart);
            if (this.lastRenderedBlockLine <= this.blockEnd) {
                slidingListModelGUI.moveContext(this.visibleRowsOfIFLW);
                this.arrayStart = this.firstListLine;
                this.blockStart -= this.rowsPerPage * this.rowOverall;
            }
            if (this.checkPageFlipDown()) {
                this.checkAnimationTarget();
                if (this.lastRenderedDisplayLine >= this.firstListLine) {
                    if (slidingListModelGUI.getRowsAvailable(1) > 0 || slidingListModelGUI.getRowsAvailable(0) > this.visibleRowsOfIFLW) {
                        slidingListModelGUI.moveContext(this.visibleRowsOfIFLW);
                        this.arrayStart = this.firstListLine;
                        this.blockStart -= this.rowsPerPage * this.rowOverall;
                        this.checkSelectedBlockLine();
                        n2 = this.getMenuItem(this.firstListLine).renderNextLine(0, (int)(n + 0.5f), this.paintAreaWidth, this.rowHeight);
                        this.lastRenderedListLine = n2 - 1;
                    }
                    else {
                        MenuWidget.menuLogCh.log(1000000, "MenuWidgetInfinite#renderNextLine end of list reached - should not happen");
                    }
                }
                else {
                    n2 = this.getMenuItem(this.lastRenderedDisplayLine + 1).renderNextLine(this.getMenuItemLine(this.lastRenderedDisplayLine + 1), (int)(n + 0.5f), this.paintAreaWidth, this.rowHeight);
                }
            }
            else if (this.displayLines[this.lastRenderedDisplayLine] / 10000 == this.listMenuItemIndex) {
                if (slidingListModelGUI.getRowsAvailable(0) > this.lastRenderedListLine + 1) {
                    n2 = this.getMenuItem(this.firstListLine).renderNextLine(this.getMenuItemLine(this.firstListLine + this.lastRenderedListLine + 1), (int)(n + 0.5f), this.paintAreaWidth, this.rowHeight);
                    this.lastRenderedListLine += n2;
                }
            }
            else {
                n2 = this.getMenuItem(this.lastRenderedDisplayLine + 1).renderNextLine(this.getMenuItemLine(this.lastRenderedDisplayLine + 1), (int)(n + 0.5f), this.paintAreaWidth, this.rowHeight);
            }
            if (this.lastRenderedDisplayLine < this.noOfDisplayLines - 1) {
                this.lastRenderedDisplayLine += n2;
            }
            this.lastRenderedBlockLine -= n2 * this.rowOverall;
            this.blockEnd = this.blockStart - this.rowsPerPage * this.rowOverall;
        }
        else {
            MenuWidget.menuLogCh.log(10000, "MenuWidgetInfinite#renderNextLine called visibleArea is: %1", b);
            n2 = 1;
        }
        this.checkAnimationTarget();
        if ((int)this.animation.getTarget() != this.tempAnimationTarget) {
            this.animation.setTarget((float)this.tempAnimationTarget);
        }
        return (float)(n2 * this.rowOverall);
    }
    
    public float renderPreviousLine(final float n, final boolean b) {
        int n2 = 0;
        if (b) {
            final SlidingListModelGUI slidingListModelGUI = (SlidingListModelGUI)super.model;
            this.visibleRowsOfIFLW = this.rowsPerPage - (this.firstListLine - this.arrayStart);
            if (this.blockStart < this.firstRenderedBlockLine) {
                final int rowsAvailable = slidingListModelGUI.getRowsAvailable(-1);
                slidingListModelGUI.moveContext(-rowsAvailable);
                if (rowsAvailable < this.rowsPerPage && slidingListModelGUI.isEndOfList(-1)) {
                    final int n3 = this.rowsPerPage - rowsAvailable;
                    if (this.firstListLine >= n3) {
                        this.arrayStart -= n3;
                        this.blockStart += this.rowsPerPage * this.rowOverall;
                    }
                    else {
                        this.arrayStart = 0;
                        this.blockStart += (rowsAvailable + this.firstListLine) * this.rowOverall;
                    }
                }
                else {
                    this.arrayStart = this.firstListLine;
                    this.blockStart += rowsAvailable * this.rowOverall;
                }
                this.checkSelectedBlockLine();
            }
            if (this.checkPageFlipUp()) {
                if (this.firstRenderedListLine == 0) {
                    final int rowsAvailable2 = slidingListModelGUI.getRowsAvailable(-1);
                    if (rowsAvailable2 < this.rowsPerPage) {
                        if (this.firstListLine > 0) {
                            slidingListModelGUI.moveContext(-rowsAvailable2);
                            final int n4 = this.rowsPerPage - rowsAvailable2;
                            if (this.firstListLine >= n4) {
                                this.arrayStart -= n4;
                                this.blockStart += this.rowsPerPage * this.rowOverall;
                            }
                            else {
                                this.arrayStart = 0;
                                this.blockStart += (rowsAvailable2 + this.firstListLine) * this.rowOverall;
                            }
                            this.checkSelectedBlockLine();
                            n2 = this.getMenuItem(this.firstListLine).renderPreviousLine(this.rowsPerPage - n4 - 1, (int)n, this.paintAreaWidth, this.rowHeight, this.rowOverall);
                            this.firstRenderedListLine = this.rowsPerPage - n4 - n2;
                        }
                        else if (rowsAvailable2 > 0) {
                            if (slidingListModelGUI.isEndOfList(-1)) {
                                slidingListModelGUI.moveContext(-rowsAvailable2);
                                this.arrayStart = 0;
                                this.blockStart += rowsAvailable2 * this.rowOverall;
                                this.checkSelectedBlockLine();
                            }
                            else {
                                MenuWidget.menuLogCh.log(10000, "MenuWidgetInfinite#renderPreviousLine should not happen, animation target is set wrong probably");
                            }
                        }
                        else {
                            MenuWidget.menuLogCh.log(10000, "MenuWidgetInfinite#renderPreviousLine this should not happen - animationTarget is probably wrong - first line of MenuWidgetInfinite reached");
                        }
                    }
                    else {
                        slidingListModelGUI.moveContext(-rowsAvailable2);
                        this.arrayStart = this.firstListLine;
                        this.blockStart += rowsAvailable2 * this.rowOverall;
                        this.checkSelectedBlockLine();
                        n2 = this.getMenuItem(this.firstListLine).renderPreviousLine(this.rowsPerPage - 1, (int)n, this.paintAreaWidth, this.rowHeight, this.rowOverall);
                        if (this.firstRenderedListLine - n2 < 0) {
                            this.firstRenderedListLine = this.rowsPerPage - this.firstRenderedListLine - n2;
                        }
                        else {
                            this.firstRenderedListLine -= n2;
                        }
                    }
                }
                else {
                    if (this.arrayStart > this.rowsPerPage) {
                        this.arrayStart -= this.rowsPerPage;
                    }
                    else {
                        this.arrayStart = 0;
                    }
                    if (this.firstRenderedDisplayLine > 0) {
                        n2 = this.getMenuItem(this.firstRenderedDisplayLine - 1).renderPreviousLine(this.getMenuItemLine(this.firstRenderedDisplayLine - 1), (int)n, this.paintAreaWidth, this.rowHeight, this.rowOverall);
                        this.firstRenderedDisplayLine -= n2;
                    }
                }
            }
            else {
                this.checkAnimationTarget();
                if (this.displayLines[this.firstRenderedDisplayLine] / 10000 == this.listMenuItemIndex) {
                    if (this.firstRenderedListLine > 0) {
                        n2 = this.getMenuItem(this.firstListLine).renderPreviousLine(this.firstRenderedListLine - 1, (int)n, this.paintAreaWidth, this.rowHeight, this.rowOverall);
                        if (this.firstRenderedListLine - n2 < 0) {
                            this.firstRenderedListLine = this.rowsPerPage - this.firstRenderedListLine - n2;
                        }
                        else {
                            this.firstRenderedListLine -= n2;
                        }
                    }
                    else if (this.firstRenderedDisplayLine > 0) {
                        n2 = this.getMenuItem(this.firstRenderedDisplayLine - 1).renderPreviousLine(this.getMenuItemLine(this.firstRenderedDisplayLine - 1), (int)n, this.paintAreaWidth, this.rowHeight, this.rowOverall);
                        this.firstRenderedDisplayLine -= n2;
                    }
                }
                else if (this.firstRenderedDisplayLine > 0) {
                    n2 = this.getMenuItem(this.firstRenderedDisplayLine - 1).renderPreviousLine(this.getMenuItemLine(this.firstRenderedDisplayLine - 1), (int)n, this.paintAreaWidth, this.rowHeight, this.rowOverall);
                    this.firstRenderedDisplayLine -= n2;
                }
            }
            this.firstRenderedBlockLine += n2 * this.rowOverall;
            this.blockEnd = this.blockStart - this.rowsPerPage * this.rowOverall;
        }
        else {
            MenuWidget.menuLogCh.log(10000, "MenuWidgetInfinite#renderPreviousLine called visibleArea is: %1", b);
            n2 = 1;
        }
        if ((int)this.animation.getTarget() != this.tempAnimationTarget) {
            this.animation.setTarget((float)this.tempAnimationTarget);
        }
        return (float)(n2 * this.rowOverall);
    }
    
    private boolean checkPageFlipDown() {
        if (this.lastRenderedDisplayLine >= this.firstListLine) {
            int n = this.lastRenderedBlockLine - this.rowOverall;
            if (n == this.blockEnd) {
                return true;
            }
            if (n < this.blockEnd) {
                MenuWidget.menuLogCh.log(100000, "MenuWidgetInfinite#checkPageFlipDown context problem, context may be on wrong place lastRenderedBlockLine-rowOverall: %1 blockEnd: %2 ", (long)n, (long)this.blockEnd);
            }
            return false;
        }
        return this.lastRenderedDisplayLine % (this.rowsPerPage - 1) == 0;
    }
    
    private boolean checkPageFlipUp() {
        if (this.firstRenderedDisplayLine == this.firstListLine && this.firstRenderedListLine == 0 && ((SlidingListModelGUI)((Object)this.model)).getRowsAvailable(-1) > 0) {
            return true;
        }
        if (this.firstRenderedDisplayLine < this.firstListLine && this.firstRenderedDisplayLine % this.rowsPerPage == 0 && this.firstRenderedDisplayLine > 0) {
            return true;
        }
        return false;
    }
    
    public void releaseNextLine() {
        int releaseNextLine = 0;
        if (this.lastRenderedDisplayLine > this.firstListLine) {
            releaseNextLine = this.getMenuItem(this.firstListLine).releaseNextLine(this.getMenuItemLine(this.lastRenderedListLine));
            if (this.lastRenderedListLine > 0) {
                this.lastRenderedListLine -= releaseNextLine;
            }
            else {
                this.lastRenderedListLine = this.rowsPerPage - 1;
            }
        }
        if (this.arrayStart + this.rowsPerPage <= this.lastRenderedDisplayLine) {
            this.lastRenderedDisplayLine -= releaseNextLine;
        }
        this.lastRenderedBlockLine += releaseNextLine * this.rowOverall;
    }
    
    public void releasePreviousLine() {
        int n = 0;
        if (this.firstRenderedDisplayLine >= this.firstListLine) {
            n = this.getMenuItem(this.firstListLine).releasePreviousLine(this.getMenuItemLine(this.firstRenderedListLine));
            this.firstRenderedListLine = (this.firstRenderedListLine + n) % this.rowsPerPage;
        }
        else if (this.firstRenderedDisplayLine >= 0) {
            n = this.getMenuItem(this.firstRenderedDisplayLine).releasePreviousLine(this.getMenuItemLine(this.firstRenderedDisplayLine));
        }
        if (this.firstListLine > this.firstRenderedDisplayLine) {
            this.firstRenderedDisplayLine += n;
        }
        this.firstRenderedBlockLine -= n * this.rowOverall;
    }
    
    public int getVisibleRows() {
        return this.rowsPerPage;
    }
    
    public void animationStopped(final int n) {
        switch (n) {
            case 1: {
                if (!this.scrollAnimationRunning()) {
                    if (this.cursorMode == 1 && this.cursorBar.isCursorVisible()) {
                        this.getMenuItem(this.arrayStart + this.currPos).setHighlighted(this.getMenuItemLine(this.arrayStart + this.currPos));
                    }
                    if (this.notifyFocusedLine) {
                        this.notifyFocusedLine();
                        break;
                    }
                }
                break;
            }
            case 11: {
                final SlidingListModelGUI slidingListModelGUI = (SlidingListModelGUI)super.model;
                if (this.blockStart != this.tempAnimationTarget) {
                    this.visibleRowsOfIFLW = this.rowsPerPage - (this.firstListLine - this.arrayStart);
                    if (this.blockStart > this.tempAnimationTarget) {
                        this.arrayStart = this.firstListLine;
                        slidingListModelGUI.moveContext(this.visibleRowsOfIFLW);
                    }
                    else {
                        final int rowsAvailable = slidingListModelGUI.getRowsAvailable(-1);
                        slidingListModelGUI.moveContext(-rowsAvailable);
                        if (rowsAvailable < this.rowsPerPage && this.firstListLine > 0) {
                            final int n2 = this.rowsPerPage - rowsAvailable;
                            if (this.firstListLine >= n2) {
                                this.arrayStart -= n2;
                            }
                            else {
                                this.arrayStart = 0;
                            }
                        }
                        else {
                            this.arrayStart = this.firstListLine;
                        }
                    }
                }
                this.currPos = this.tempCurrPos;
                this.keepCursorPosValid();
                this.tempAnimationTarget = 0;
                this.blockStart = 0;
                this.blockEnd = -this.rowsPerPage * this.rowOverall;
                this.setCursorBarPosition(false);
                this.cursorBar.showCursor(true);
                for (int size = this.menuItems.size(), i = 0; i < size; ++i) {
                    ((MenuItem)this.menuItems.get(i)).pageFlipStopped();
                }
                this.refreshHighlighting();
                this.setPaintArea();
                if (this.notifyFocusedLine) {
                    this.notifyFocusedLine();
                }
                if (super.model != null) {
                    ((SlidingListModelGUI)super.model).scrollingActive(false);
                    break;
                }
                break;
            }
            default: {
                MenuWidget.menuLogCh.log(10000, "MenuWidgetInfinite#animationStopped unknown animation type: %1", n);
                break;
            }
        }
        this.restartToolTipTimer();
    }
    
    private int checkSelectedBlockLine() {
        int n = ((SlidingListModelGUI)((Object)this.model)).getSelected();
        return n;
    }
    
    private void resetHighlighting() {
        for (int size = this.menuItems.size(), i = 0; i < size; ++i) {
            ((MenuItem)this.menuItems.get(i)).setHighlighted(-1);
        }
    }
    
    public void setOpacity(final float opacity) {
        for (int size = this.menuItems.size(), i = 0; i < size; ++i) {
            ((MenuItem)this.menuItems.get(i)).setOpacity(opacity);
        }
    }
    
    public void setPageCount(final int n, final int n2) {
    }
    
    public void setFocusRaster(final int raster) {
        this.raster = raster;
    }
    
    public void setAlwaysLocked(final boolean alwaysLocked) {
        this.alwaysLocked = alwaysLocked;
    }
    
    public void setToolTipTime(final int toolTipTime) {
        this.toolTipTime = toolTipTime;
        if (toolTipTime > 0 && this.toolTipTimer != null) {
            this.toolTipTimer.setDelay(toolTipTime);
        }
    }
    
    public void fireTimer(final Timer timer) {
        if (!this.scrollAnimationRunning() && !super.terminal.getAnimationController().isAnimationRunning(8)) {
            if (timer == this.toolTipTimer && this.waitForToolTipTimer) {
                if (this.showToolTip(this.arrayStart + this.currPos)) {
                    this.triggerRepaint();
                }
            }
            else {
                MenuWidget.menuLogCh.log(10000, "MenuWidgetInfinite#fireTimer unknown timer fired: %1", timer);
            }
        }
    }
    
    private boolean showToolTip(final int n) {
        MenuWidget.menuLogCh.log(100000000, "MenuWidgetInfinite#showToolTip displayLine: %2 waitfading is running: %1", super.terminal.getAnimationController().isAnimationRunning(8), n);
        boolean b = false;
        final MenuItem menuItem = this.getMenuItem(n);
        if (menuItem != null && menuItem.supportsToolTip()) {
            menuItem.showToolTip(this.getMenuItemLine(n), this.currPos, true);
            this.waitForToolTipTimer = false;
            this.toolTipVisible = true;
            b = true;
        }
        return b;
    }
    
    public void cancelTimer(final Timer timer) {
        MenuWidget.menuLogCh.log(100000000, "MenuWidgetInfinite#cancelTimer timer: %1 toolTipTimer: %2", timer, timer);
    }
    
    public void sizeChanged(final MenuItem menuItem, final boolean b, final int n, final int n2, final int n3, final int n4) {
    }
    
    private boolean handleFastScroll(final int n, final int n2) {
        if (this.ticks == null) {
            this.ticks = new long[9];
        }
        switch (n) {
            default: {
                MenuWidget.menuLogCh.log(100000, "MenuWidgetInfinite#handleFastScroll unknown direction in turn event - direction: %1", this.direction);
            }
            case 1: {
                MenuWidget.menuLogCh.log(10000000, "MenuWidgetInfinite#handleFastScroll direction: LEFT_TURN clickCount: %1", n2);
                if (this.direction != 1) {
                    this.resetIncrement();
                    this.direction = 1;
                    break;
                }
                break;
            }
            case 0: {
                MenuWidget.menuLogCh.log(10000000, "MenuWidgetInfinite#handleFastScroll direction: RIGHT_TURN clickCount: %1", n2);
                if (this.direction != 0) {
                    this.resetIncrement();
                    this.direction = 0;
                    break;
                }
                break;
            }
        }
        if (n == 1 && ((SlidingListModelGUI)super.model).isEndOfList(1)) {
            return false;
        }
        if (n == 0 && ((SlidingListModelGUI)super.model).isEndOfList(-1)) {
            return false;
        }
        final long currentTimeMillis = System.currentTimeMillis();
        for (int i = 0; i < n2; ++i) {
            this.pushIncrement(currentTimeMillis);
        }
        final int calculateCurrentTicks = this.calculateCurrentTicks();
        final HMIModel model = AbstractWidget.hmiService.getModel(this.fastScrollModelID);
        if (model != null && model.getModelType() == 1) {
            MenuWidget.menuLogCh.log(10000000, "MenuWidgetInfinite#handleFastScroll currentTicks: %1, scrollerTicks: %2; currentTicks/scrollerTicks: %3 (==1 - fastScroll is triggered)", calculateCurrentTicks, 9L, calculateCurrentTicks / 9);
            if (calculateCurrentTicks / 9 >= 1) {
                final ButtonModelGUI buttonModelGUI = (ButtonModelGUI)model;
                buttonModelGUI.keyPressed();
                buttonModelGUI.keyTyped();
                return true;
            }
        }
        else {
            MenuWidget.menuLogCh.log(10000, "MenuWidgetInfinite#handleFastScroll modelID: %2 configured but model is null or has wrong model type: %1", model, this.fastScrollModelID);
        }
        return false;
    }
    
    private void pushIncrement(final long n) {
        this.lastTickIndex = (this.lastTickIndex + 1) % 9;
        this.ticks[this.lastTickIndex] = n;
        if (this.tickCount < 9) {
            ++this.tickCount;
        }
    }
    
    private int calculateCurrentTicks() {
        int n = this.lastTickIndex;
        long l = 0L;
        int n2 = 1;
        for (int i = 0; i < this.ticks.length - 1; ++i) {
            long l5 = this.ticks[n--];
            if (n < 0) {
                n = this.ticks.length - 1;
            }
            long l2 = this.ticks[n];
            long l3 = l5 - l2;
            long l4 = l + l3;
            if (0L <= l4 && l4 < 350L) {
                ++n2;
                l += l3;
            }
            else {
                break;
            }
        }
        return n2;
    }
    
    private void resetIncrement() {
        this.direction = -1;
        this.lastTickIndex = 0;
        this.tickCount = 0;
    }
    
    public void setFastScrollModelID(final int fastScrollModelID) {
        this.fastScrollModelID = fastScrollModelID;
    }
    
    public void moveViewport(final int n, final int n2) {
    }
    
    static {
        MenuWidgetInfinite.currentTabulators = new int[5];
    }
}
