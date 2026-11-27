/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.atip.base.Framework;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.atip.hmi.view.AnimationListener;
import de.audi.atip.log.LogChannel;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.Animation;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.IMenuManager;

public abstract class AbstractScrollBarWidget
extends AbstractWidget
implements AnimationListener {
    public static final LogChannel scrollBarLogCh = Framework.getLogChannel("Fw.Widgets.ScrollBar");
    public static final int WAIT_TYPE_PRESS = 0;
    public static final int WAIT_TYPE_SCROLL_UP = 1;
    public static final int WAIT_TYPE_SCROLL_DOWN = 2;
    protected int position;
    protected int oldPosition;
    protected int listLength = 7;
    private int minimumLength = 30;
    private int maximumLength = 200;
    protected int lineNumbers = 5;
    public Animation moveAnimation;
    public boolean animateNextStep;
    public boolean alwaysVisible = false;
    protected int scrollAreaHeight;
    protected float sliderHeight;
    protected int currentPosY;
    protected int currentPosYUpper;
    protected int currentPosYLower;
    protected IMenuManager menu;

    public void connected(HMITerminalImpl hMITerminalImpl, AbstractScreenFactory abstractScreenFactory, boolean bl) {
        this.sliderHeight = this.calculateSliderHeight();
    }

    public void setMaximumLength(int n) {
        this.maximumLength = n;
    }

    public void setMinimumLength(int n) {
        this.minimumLength = n;
    }

    public void setListLength(int n) {
        this.listLength = n;
    }

    public void setPosition(int n, boolean bl) {
        this.oldPosition = this.position;
        this.position = n;
        this.animateNextStep = bl;
        if (this.animateNextStep && this.position != this.oldPosition) {
            if (this.moveAnimation == null) {
                this.moveAnimation = this.terminal.getAnimationController().getAnimation();
                this.moveAnimation.addListener(this);
            }
            this.startMoveAnimation();
        } else {
            this.calculateSliderPosition(this.position);
            this.setCompositesDirty(true);
        }
        scrollBarLogCh.log(10000000, "AbstractScrollBarWidget#setPosition position %1/%2", (long)(this.position + 1), (long)this.listLength);
    }

    public void setLineNumbers(int n) {
        this.lineNumbers = n;
    }

    public void setAlwaysVisible(boolean bl) {
        this.alwaysVisible = bl;
    }

    public void setVisible(boolean bl) {
        if (this.alwaysVisible) {
            super.setVisible(true);
        } else {
            super.setVisible(bl);
        }
    }

    public void startMoveAnimation() {
        float f = this.calculateSliderPosition(this.oldPosition);
        float f2 = this.calculateSliderPosition(this.position);
        if (this.moveAnimation == null) {
            this.moveAnimation = this.terminal.getAnimationController().getAnimation();
            this.moveAnimation.addListener(this);
        }
        if (this.moveAnimation.isAnimating()) {
            this.moveAnimation.setTarget(f2);
        } else {
            this.moveAnimation.startDynamicAnimation(f, f2, 26, false, this);
        }
    }

    protected float calculateSliderHeight() {
        if (this.listLength == 0) {
            return this.minimumLength;
        }
        float f = this.scrollAreaHeight / this.listLength;
        if (f < (float)this.minimumLength) {
            f = this.minimumLength;
        } else if (f > (float)this.maximumLength) {
            f = this.maximumLength;
        }
        return f;
    }

    protected float calculateSliderPosition(int n) {
        float f = (float)this.scrollAreaHeight - this.sliderHeight;
        float f2 = this.sliderHeight / 2.0f + (float)n * f / (float)(this.listLength - 1) + 0.5f;
        this.currentPosY = (int)f2;
        this.currentPosYUpper = (int)((float)this.currentPosY - this.sliderHeight / 2.0f + 0.5f);
        this.currentPosYLower = (int)((float)this.currentPosY + this.sliderHeight / 2.0f + 0.5f);
        return f2;
    }

    public void calculateAnglePos(double d) {
    }

    public void animate(int n, float f) {
        if (n == 26) {
            this.currentPosY = (int)f;
            this.currentPosYUpper = (int)(f - this.sliderHeight / 2.0f);
            this.currentPosYLower = (int)(f + this.sliderHeight / 2.0f);
            this.setCompositesDirty(true);
        }
    }

    public void animationFinished(int n) {
        if (n == 26) {
            this.setCompositesDirty(true);
        }
    }

    public void setMenu(IMenuManager iMenuManager) {
        this.menu = iMenuManager;
    }
}

