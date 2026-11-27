/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.tghu.hmi.view.AbstractWidget;

public abstract class AbstractCursorBarWidget
extends AbstractWidget {
    public static final int WAIT_TYPE_PRESS = 0;
    public static final int WAIT_TYPE_SCROLL_UP = 1;
    public static final int WAIT_TYPE_SCROLL_DOWN = 2;
    protected boolean arrowDown;
    protected boolean arrowUp;
    protected boolean showCursor;
    protected boolean cursorBarIsVisible;
    protected int arrowHeight;
    protected int lineNumbers = 5;
    protected int pos0 = 1;
    protected int position;
    protected boolean transparentBackground = false;
    protected boolean animateNextStep;

    public AbstractCursorBarWidget() {
        this.role |= 4;
        this.depth = 10;
    }

    public void setArrowDown(boolean bl) {
        this.arrowDown = bl;
    }

    public int getArrowHeight() {
        return this.arrowHeight;
    }

    public void setArrowUp(boolean bl) {
        this.arrowUp = bl;
    }

    public boolean isCursorVisible() {
        return this.showCursor;
    }

    public boolean isInstance(int n) {
        return (n & 4) != 0;
    }

    public void setLineNumbers(int n) {
        this.lineNumbers = n;
    }

    public void setPosition(int n, boolean bl) {
        this.position = n;
        this.animateNextStep = bl;
    }

    public void setPosition(int n, int n2, boolean bl) {
        this.setPosition(n, bl);
    }

    public int getPosition() {
        return this.position;
    }

    public void showCursor(boolean bl) {
        AbstractWidget.logChannel.log(100000000, "CursorBar#showCursor is set to: %1 ", bl);
        this.showCursor = bl;
    }

    public void showCursorBar(boolean bl) {
        this.cursorBarIsVisible = bl;
    }

    public int getCursorWidth() {
        return this.width;
    }

    public void startWaitAnimation(int n) {
        AbstractWidget.logChannel.log(1000000, "AbstractCursorBarWidget#startWaitAnimation if animation wanted overwrite this method!");
    }

    public void setTransparentBackgroundEnabled(boolean bl) {
        this.transparentBackground = bl;
    }
}

