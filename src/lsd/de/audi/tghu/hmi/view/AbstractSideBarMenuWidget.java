/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.atip.hmi.modelaccess.ChoiceModelGUI;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.tghu.hmi.view.AbstractCursorBarWidget;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.ISideBarMenuManager;
import de.audi.tghu.hmi.view.RedrawContext;
import de.audi.tghu.hmi.view.SideBarItem;

public abstract class AbstractSideBarMenuWidget
extends AbstractWidget
implements ISideBarMenuManager {
    public static final int STATE_CLOSED = 0;
    public static final int STATE_OPEN = 1;
    public static final int LONGPRESS = 11;
    public static final int SINGLE_MODE = 1;
    public static final int DOUBLE_MODE = 2;
    public static final int POI_HOPPING_MODE = 3;
    protected int openAnimationStyle = 0;
    protected AbstractCursorBarWidget cursorBar = null;
    protected SideBarItem closedConsumerItem = null;
    protected SideBarItem[] closedItems = null;
    protected SideBarItem[] openItems = null;
    protected int focusedPosition = 0;
    protected int previousFocusedPosition = -1;
    protected int closedConsumerPosition = 0;
    protected int openPosition = -1;
    protected boolean opened = false;
    protected int[] openSeparatorPositions = null;
    protected boolean[] fadeOpenSeparatorPosition = null;
    protected int[] closedSeparatorPositions = null;
    protected boolean[] fadeClosedSeparatorPosition = null;
    protected int openCloseBehavior = 0;
    protected int openState = 0;
    protected int cursorMode = 1;
    protected int[] redirectionMapping;
    protected int redirectionSourceID = -1;

    public void connected(HMITerminalImpl hMITerminalImpl, AbstractScreenFactory abstractScreenFactory, boolean bl) {
        super.connected(hMITerminalImpl, abstractScreenFactory, bl);
        this.closedConsumerPosition = 0;
        if (this.closedItems != null) {
            for (int i = 0; i < this.closedItems.length; ++i) {
                if (this.closedItems[i].isClosedConsumer()) {
                    this.closedConsumerItem = this.closedItems[i];
                    this.closedConsumerPosition = i;
                    break;
                }
            }
        }
        switch (this.openCloseBehavior) {
            case 0: {
                this.barClosed();
                break;
            }
            case 1: 
            case 4: 
            case 5: {
                if (this.model != null) {
                    this.openState = ((ChoiceModelGUI)this.model).getValue();
                }
                if (this.openState == 1) {
                    this.barOpened();
                    break;
                }
                if (this.openState == 0) {
                    this.barClosed();
                    break;
                }
                AbstractWidget.logChannel.log(10000, "AbstractSideBarMenuWidget#connected unknown bar state: %1 only 0 (closed) and 1(opened) is allowed", (long)this.openState);
                this.barClosed();
                break;
            }
            case 2: {
                this.barClosed();
                break;
            }
            case 3: {
                this.barOpened();
                if (this.cursorBar != null) {
                    this.cursorBar.setPosition(this.focusedPosition, false);
                    if (this.cursorBar.isCursorVisible()) {
                        this.cursorBar.showCursor(true);
                    }
                }
                break;
            }
            default: {
                AbstractWidget.logChannel.log(10000, "AbstractSideBarMenuWidget#connected unknown bar state: %1 only 0 (closed) and 1(opened) is allowed", (long)this.openState);
            }
        }
    }

    public void disconnecting() {
        super.disconnecting();
    }

    public void render(RedrawContext redrawContext) {
    }

    public void itemChanged(SideBarItem sideBarItem) {
    }

    public void selectionChanged(SideBarItem sideBarItem) {
    }

    protected SideBarItem getItem(int n) {
        if (this.opened && this.openItems != null) {
            if (n < this.openItems.length) {
                return this.openItems[n];
            }
            AbstractWidget.logChannel.log(10000, "SideBarMenuWidgetEvolution#getItem There is no item for position: %2 for the current state. opened: %1", this.opened, (long)n);
            return null;
        }
        if (this.closedItems != null) {
            if (n < this.closedItems.length) {
                return this.closedItems[n];
            }
            AbstractWidget.logChannel.log(10000, "SideBarMenuWidgetEvolution#getItem There is no item for position: %2 for the current state. opened: %1", this.opened, (long)n);
            return null;
        }
        return null;
    }

    protected SideBarItem getItemByID(final int n) {
        if (this.opened && this.openItems != null) {
            for (int i = 0; i < this.openItems.length; ++i) {
                final SideBarItem sideBarItem = this.openItems[i];
                if (sideBarItem.getItemID() == n) {
                    return sideBarItem;
                }
            }
        }
        else if (this.closedItems != null) {
            for (int j = 0; j < this.closedItems.length; ++j) {
                final SideBarItem sideBarItem2 = this.closedItems[j];
                if (sideBarItem2.getItemID() == n) {
                    return sideBarItem2;
                }
            }
        }
        return null;
    }

    protected void barOpened() {
        this.opened = true;
        this.hideClosedItems();
        this.showOpenedItems();
        if (this.openPosition != -1 && this.openItems != null && this.openPosition < this.openItems.length) {
            this.focusedPosition = this.openPosition;
        }
        if (this.cursorBar != null) {
            this.cursorBar.setPosition(this.focusedPosition, false);
            this.cursorBar.showCursor(true);
        }
        if (this.closedConsumerItem != null) {
            this.closedConsumerItem.setClosedConsumerActive(false);
        }
        this.manageOpenBarHighlighting();
        this.openStateValues();
    }

    protected void manageOpenBarHighlighting() {
        if (this.cursorMode == 1) {
            SideBarItem sideBarItem = this.getItem(this.focusedPosition);
            if (sideBarItem != null) {
                sideBarItem.setHighlighted(true);
            }
        } else if (this.openItems != null) {
            for (int i = 0; i < this.openItems.length; ++i) {
                SideBarItem sideBarItem = this.openItems[i];
                if (sideBarItem != null) {
                    sideBarItem.setHighlighted(sideBarItem.isSelected());
                }
            }
        }
    }

    protected abstract void openStateValues();

    protected void barClosed() {
        this.opened = false;
        this.hideOpenedItems();
        this.showClosedItems();
        if (this.closedConsumerItem != null) {
            this.closedConsumerItem.setClosedConsumerActive(true);
            SideBarItem sideBarItem = null;
            if (this.openItems != null) {
                for (int i = 0; i < this.openItems.length; ++i) {
                    sideBarItem = this.openItems[i];
                    if (this.openItems[i] != null) {
                        sideBarItem.setHighlighted(sideBarItem == this.closedConsumerItem);
                        this.openItems[i].setActive(true);
                    }
                }
            }
        } else if (this.closedItems != null) {
            for (int i = 0; i < this.closedItems.length; ++i) {
                if (this.closedItems[i] != null) {
                    this.closedItems[i].setHighlighted(false);
                }
            }
        }
        if (this.cursorBar != null) {
            this.cursorBar.setPosition(this.focusedPosition, false);
            if (this.cursorBar.isCursorVisible()) {
                this.cursorBar.showCursor(false);
            }
        }
        this.closedStateValues();
    }

    protected abstract void closedStateValues();

    protected void showOpenedItems() {
        if (this.openItems != null) {
            for (int i = 0; i < this.openItems.length; ++i) {
                SideBarItem sideBarItem = this.openItems[i];
                if (sideBarItem != null) {
                    sideBarItem.setOnScreen(true);
                }
            }
        }
    }

    protected void showClosedItems() {
        if (this.closedItems != null) {
            for (int i = 0; i < this.closedItems.length; ++i) {
                SideBarItem sideBarItem = this.closedItems[i];
                if (sideBarItem != null) {
                    sideBarItem.setOnScreen(true);
                }
            }
        }
    }

    protected void hideOpenedItems() {
        if (this.openItems != null) {
            for (int i = 0; i < this.openItems.length; ++i) {
                SideBarItem sideBarItem = this.openItems[i];
                if (sideBarItem != null) {
                    sideBarItem.setOnScreen(false);
                }
            }
        }
    }

    protected void hideClosedItems() {
        if (this.closedItems != null) {
            for (int i = 0; i < this.closedItems.length; ++i) {
                SideBarItem sideBarItem = this.closedItems[i];
                if (sideBarItem != null) {
                    sideBarItem.setOnScreen(false);
                }
            }
        }
    }

    public void setCursorInitPos(int n) {
        if (this.cursorMode == 1 || this.cursorMode == 3) {
            this.openPosition = n;
        } else {
            AbstractWidget.logChannel.log(1000000, "SidebarMenuWidget#setCursorInitPos works just in cursorMode==SINGLE_MODE and POI_HOPPING_MODE, current cursorMode is %1", (long)this.cursorMode);
        }
    }

    public void setCursorPosition(int n) {
    }

    public void setItems(AbstractCursorBarWidget abstractCursorBarWidget, SideBarItem[] sideBarItemArray, SideBarItem[] sideBarItemArray2) {
        this.cursorBar = abstractCursorBarWidget;
        this.openItems = sideBarItemArray;
        this.closedItems = sideBarItemArray2;
    }

    public void setSeparatorPositions(int[] nArray, int[] nArray2) {
        int n;
        this.openSeparatorPositions = nArray;
        this.closedSeparatorPositions = nArray2;
        if (nArray != null) {
            this.fadeOpenSeparatorPosition = new boolean[nArray.length];
            for (n = 0; n < this.fadeOpenSeparatorPosition.length; ++n) {
                this.fadeOpenSeparatorPosition[n] = true;
            }
        }
        if (nArray2 != null) {
            this.fadeClosedSeparatorPosition = new boolean[nArray2.length];
            for (n = 0; n < this.fadeClosedSeparatorPosition.length; ++n) {
                this.fadeClosedSeparatorPosition[n] = true;
            }
        }
        if (nArray != null && nArray2 != null) {
            for (n = 0; n < nArray.length; ++n) {
                int n2 = nArray[n];
                for (int i = 0; i < nArray2.length; ++i) {
                    if (n2 == nArray2[i]) {
                        this.fadeOpenSeparatorPosition[n] = false;
                        this.fadeClosedSeparatorPosition[i] = false;
                    }
                }
            }
        }
    }

    public void setRedirectionMapping(int[] nArray) {
        this.redirectionMapping = nArray;
    }

    public void setCursorMode(int n) {
        this.cursorMode = n;
    }

    public void setOpenAnimationStyle(int n) {
        this.openAnimationStyle = n;
    }

    public void setOpenCloseBehavior(int n) {
        this.openCloseBehavior = n;
    }

    public int getOpenCloseBehavior() {
        return this.openCloseBehavior;
    }

    public void setState(boolean bl) {
        this.openState = bl ? 1 : 0;
    }
}

