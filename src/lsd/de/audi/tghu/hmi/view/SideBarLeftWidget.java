/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.atip.hmi.event.KeyEvent;
import de.audi.atip.hmi.event.WheelButtonEvent;
import de.audi.atip.hmi.modelaccess.RangeModelGUI;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.tghu.hmi.view.AbstractCursorBarWidget;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.DecoratorWidget;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.HWGManager;
import de.audi.tghu.hmi.view.ISideBarMenuManager;
import de.audi.tghu.hmi.view.RedrawContext;
import de.audi.tghu.hmi.view.SideBarItem;
import fi.hybrid.hwg.Bitmap;
import fi.hybrid.hwg.Composite;
import fi.hybrid.hwg.Drawable;
import java.util.ArrayList;

public class SideBarLeftWidget
extends DecoratorWidget
implements ISideBarMenuManager {
    private static final int LEFT_SIDE_BAR_MIN_X = -21;
    private static final int LEFT_SIDE_BAR_MAX_X = 0;
    private static final int LEFT_SIDE_BAR_MAX_WIDTH = 128;
    private ArrayList closedItemsArrayList = null;
    private SideBarItem[] closedItems = null;
    private int backgroundBitmapX = 0;
    private int value = 0;
    private int[] colors = null;

    public SideBarLeftWidget() {
        this.role |= 0x1000;
    }

    public SideBarLeftWidget(int n, int n2, int n3, int n4) {
        this();
        this.setBounds(n, n2, n3, n4);
    }

    public void connected(HMITerminalImpl hMITerminalImpl, AbstractScreenFactory abstractScreenFactory, boolean bl) {
        super.connected(hMITerminalImpl, abstractScreenFactory, bl);
        if (this.closedItemsArrayList != null && this.closedItemsArrayList.size() > 0) {
            this.closedItems = (SideBarItem[])(Object)this.closedItemsArrayList.toArray(new SideBarItem[this.closedItemsArrayList.size()]);
        }
        this.calculateBackgroundImagePosition();
    }

    public void disconnecting() {
        super.disconnecting();
    }

    public void render(RedrawContext redrawContext) {
        if (this.compositeDirty[0]) {
            this.compositeID = redrawContext.getCompositeID();
            if (this.composites[0] == null) {
                HWGManager hWGManager = this.terminal.getHWGManager();
                this.composites[0] = hWGManager.getComposite(this.width, this.height);
                hWGManager.addDrawable(this.composites[0], this.depth, this.compositeID);
            }
            Composite composite = this.composites[0];
            composite.setPosition(this.backgroundBitmapX, this.y);
            composite.setOpacity(this.opacity);
            composite.clearDrawables();
            Bitmap bitmap = getBitmap(0);
            composite.addDrawable(bitmap, 15);
            Bitmap bitmap2 = getBitmap(1);
            bitmap2.setModulateColor(getCurrentColor());
            composite.addDrawable(bitmap2, 10);
        }
    }

    public void setColors(int[] nArray) {
        this.colors = nArray;
    }

    private int getCurrentColor() {
        if (this.colors != null && 0 <= this.value && this.value < this.colors.length) {
            return this.colors[this.value];
        }
        return -13657089;
    }

    public void keyPressed(KeyEvent keyEvent) {
        if (!keyEvent.isConsumed() && keyEvent.getKeyCode() == 17 && this.hasState(37) && this.model != null) {
            keyEvent.consume();
            RangeModelGUI rangeModelGUI = (RangeModelGUI)this.model;
            rangeModelGUI.keyPressed();
            rangeModelGUI.keyTyped();
        }
    }

    public void keyReleased(KeyEvent keyEvent) {
    }

    public void keyTurned(WheelButtonEvent wheelButtonEvent) {
        if (!wheelButtonEvent.isConsumed() && this.hasState(37)) {
            int n = wheelButtonEvent.getDirection();
            int n2 = wheelButtonEvent.getClickCount();
            if (n == 0) {
                if (n2 > 0 && this.model != null) {
                    wheelButtonEvent.consume();
                    ((RangeModelGUI)this.model).increment(n2);
                }
            } else if (n == 1 && n2 > 0 && this.model != null) {
                wheelButtonEvent.consume();
                ((RangeModelGUI)this.model).decrement(n2);
            }
        }
    }

    public void itemChanged(SideBarItem sideBarItem) {
        this.calculateBackgroundImagePosition();
        this.setCompositeDirty(0);
    }

    private void calculateBackgroundImagePosition() {
        if (this.closedItems != null && this.closedItems.length > 0) {
            int n = 0;
            for (int i = 0; i < this.closedItems.length; ++i) {
                int n2 = this.closedItems[i].getRightEdge();
                if (!(n2 <= n)) {
                    n = n2;
                }
            }
            this.backgroundBitmapX = n - 128;
            if (this.backgroundBitmapX > 0) {
                AbstractWidget.logChannel.log(100000, "SideBarLeft#calculateBackgroundImagePosition background bitmap x adjusted calculated value: %1 maxValue = %2", (long)this.backgroundBitmapX, 0L);
                this.backgroundBitmapX = 0;
            } else if (this.backgroundBitmapX < -21) {
                AbstractWidget.logChannel.log(10000000, "SideBarLeft#calculateBackgroundImagePosition background bitmap x adjusted calculated value: %1 minValue = %2", (long)this.backgroundBitmapX, -21L);
                this.backgroundBitmapX = -21;
            }
        } else {
            AbstractWidget.logChannel.log(100000, "SideBarLeftWidget#caculateBackgroundImagePosition no side bar items available");
        }
    }

    public void setVisible(final boolean b) {
        super.setVisible(b);
        if (super.children != null) {
            for (int size = super.children.size(), i = 0; i < size; ++i) {
                ((AbstractWidget)super.children.get(i)).setVisible(b);
            }
        }
    }

    protected void updateValue() {
        if (this.model != null) {
            if (this.model.getModelType() == 5) {
                this.value = ((RangeModelGUI)this.model).getValue();
                this.setCompositeDirty(0);
            } else {
                AbstractWidget.logChannel.log(10000, "SideBarLeftWidget#updateValue unknown model type: %1 ", (long)this.model.getModelType());
            }
        }
    }

    public void setItems(AbstractCursorBarWidget abstractCursorBarWidget, SideBarItem[] sideBarItemArray, SideBarItem[] sideBarItemArray2) {
        this.closedItems = sideBarItemArray2;
    }

    public void setSeparatorPositions(int[] nArray, int[] nArray2) {
    }

    public void setOpenAnimationStyle(int n) {
    }

    public void setOpenCloseBehavior(int n) {
    }

    public void selectionChanged(SideBarItem sideBarItem) {
    }
}

