/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.atip.hmi.event.KeyEvent;
import de.audi.atip.hmi.event.ModelUpdateEvent;
import de.audi.atip.hmi.event.TimerSyncer;
import de.audi.atip.hmi.event.WheelButtonEvent;
import de.audi.atip.hmi.modelaccess.ChoiceModelGUI;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.atip.hmi.view.AnimationListener;
import de.audi.atip.timer.Timer;
import de.audi.atip.timer.TimerListener;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.Animation;
import de.audi.tghu.hmi.view.HMITerminalImpl;

public abstract class AbstractTextRotaryWidget
extends AbstractWidget
implements AnimationListener,
TimerListener {
    private static final long CURSOR_RETURN_TIME = 10000L;
    protected static final float MIN_ANGLE = 225.0f;
    protected static final int COMPOSITE_BACKGROUND = 0;
    protected static final int COMPOSITE_ARROW = 1;
    protected static final int COMPOSITE_TEXTS = 2;
    protected static final int COMPOSITE_CENTER_IMAGE = 3;
    protected float centerX = 170.0f;
    protected float centerY = 135.0f;
    private int[] mapping;
    protected int selectedIndex = 0;
    protected int focusedIndex = 0;
    protected int[] positions;
    protected float[] angles;
    protected boolean[] enabled = new boolean[5];
    protected float angle;
    protected int[] textIds;
    protected float baseRadius = 104.0f;
    protected float arrowHeadRadius = 120.0f;
    protected float scaleInnerRadius = 125.0f;
    protected float scaleOuterRadius = 135.0f;
    protected float stepAngle = 45.0f;
    protected Animation animation = null;
    protected Timer cursorReturnTimer = null;
    protected boolean acceptValueForFocusPosition;

    public void setBaseRadius(float f) {
        this.baseRadius = f;
    }

    public void setArrowHeadRadius(float f) {
        this.arrowHeadRadius = f;
    }

    public void setScaleInnerRadius(float f) {
        this.scaleInnerRadius = f;
    }

    public void setScaleOuterRadius(float f) {
        this.scaleOuterRadius = f;
    }

    public void setLayout(float f, float f2) {
        this.baseRadius = f;
        this.arrowHeadRadius = f2;
        this.scaleInnerRadius = f2 + 5.0f;
        this.scaleOuterRadius = f2 + 15.0f;
    }

    public void setLayout(float f, float f2, float f3, float f4) {
        this.baseRadius = f;
        this.arrowHeadRadius = f2;
        this.scaleInnerRadius = f3;
        this.scaleOuterRadius = f4;
    }

    public void setPositions(int[] nArray) {
        this.positions = nArray;
    }

    public void setCenterPositions(int n, int n2) {
        this.centerX = n;
        this.centerY = n2;
    }

    public void setAngles(float[] fArray) {
        this.angles = fArray;
    }

    public void setTexts(int[] nArray) {
        this.textIds = nArray;
    }

    public void connected(HMITerminalImpl hMITerminalImpl, AbstractScreenFactory abstractScreenFactory, boolean bl) {
        this.initConnect(hMITerminalImpl, abstractScreenFactory);
        this.focusedIndex = -1;
        this.acceptValueForFocusPosition = true;
        if (this.model != null) {
            this.updateValue(this.model.getModelType());
            this.updateStatus(this.model.getStatus());
        }
        if (this.cursorReturnTimer == null) {
            this.cursorReturnTimer = new Timer(10000L, true, new TimerSyncer(this));
        }
    }

    public void disconnecting() {
        if (this.cursorReturnTimer != null && !this.cursorReturnTimer.isCanceled()) {
            this.cursorReturnTimer.cancel();
        }
        if (this.animation != null) {
            this.terminal.getAnimationController().releaseAnimation(this.animation);
            this.animation = null;
        }
        this.selectedIndex = 0;
        this.propagateDisconnecting();
        this.freeComposites();
    }

    public void processModelUpdateEvent(ModelUpdateEvent modelUpdateEvent) {
        switch (modelUpdateEvent.getUpdateType()) {
            case 1: {
                this.updateValue(modelUpdateEvent.getModelType());
                break;
            }
            case 2: {
                this.updateStatus(modelUpdateEvent.getClientData1());
                this.setCompositeDirty(1);
                this.setCompositeDirty(2);
                break;
            }
            default: {
                AbstractWidget.logChannel.log(10000, "AbstractTextRotaryWidget.processModelUpdateEvent unknown updateType: %1", (long)modelUpdateEvent.getUpdateType());
            }
        }
    }

    protected void updateValue(int n) {
        if (this.model != null) {
            int n2 = this.selectedIndex;
            if (n == 2) {
                int n3 = ((ChoiceModelGUI)this.model).getValue();
                if (n3 == -1) {
                    this.setValue(0);
                } else {
                    this.setValue(n3);
                    this.acceptValueForFocusPosition = false;
                }
            } else {
                AbstractWidget.logChannel.log(10000, "AbstractTextRotaryWidget.updateValue unknown model type: %1 ", (long)n);
            }
            this.setCompositeDirty(1);
            this.setCompositeDirty(2);
        }
    }

    protected void updateStatus(int n) {
        for (int i = 0; i < this.enabled.length; ++i) {
            this.enabled[i] = (n & 1 << i) != 0;
        }
    }

    public void setMapping(int[] nArray) {
        this.mapping = nArray;
    }

    public void setValue(int n) {
        if (this.mapping != null) {
            int n2 = -1;
            for (int i = 0; i < this.mapping.length; ++i) {
                if (n == this.mapping[i]) {
                    n2 = i;
                    break;
                }
            }
            if (n2 >= 0) {
                this.selectedIndex = n2;
                if (this.acceptValueForFocusPosition) {
                    this.focusedIndex = n2;
                }
            } else {
                AbstractWidget.logChannel.log(100000000, "AbstractTextRotaryWidget.setValue invalid mapping index: %1 ", (long)n2);
            }
        } else {
            this.selectedIndex = n;
            if (this.acceptValueForFocusPosition) {
                this.focusedIndex = n;
            }
        }
    }

    private void startCursorAnimation(int n) {
        if (this.animation == null) {
            this.animation = this.terminal.getAnimationController().getAnimation();
            this.animation.addListener(this);
        }
        if (this.animation.isAnimating()) {
            this.animation.setTarget(this.angles[this.focusedIndex]);
        } else {
            this.animation.startDynamicAnimation(this.angles[n], this.angles[this.focusedIndex], 6, false, this);
        }
    }

    public void keyPressed(KeyEvent keyEvent) {
        if (this.cursorReturnTimer != null) {
            this.cursorReturnTimer.cancel();
        }
        if (keyEvent.getKeyCode() != 17) {
            return;
        }
        if (this.model != null && this.model instanceof ChoiceModelGUI && this.enabled[this.focusedIndex]) {
            ((ChoiceModelGUI)this.model).itemSelected(this.focusedIndex, this.terminal.getTerminalID());
            ((ChoiceModelGUI)this.model).keyPressed();
        }
    }

    public void keyTurned(WheelButtonEvent wheelButtonEvent) {
        if (this.hasState(36) && wheelButtonEvent.getKeyCode() == 17) {
            wheelButtonEvent.consume();
            if (this.bitmapIndices.length > 0) {
                int n = wheelButtonEvent.getDirection();
                int n2 = wheelButtonEvent.getClickCount();
                int n3 = 0;
                if (n == 0) {
                    n3 = this.incWheelPosition(n2);
                } else if (n == 1) {
                    n3 = this.decWheelPosition(n2);
                }
                if (n2 > 0) {
                    int n4 = this.focusedIndex;
                    this.focusedIndex = n3;
                    if (this.terminal.getHWGManager().screenWasPainted() && n4 != this.focusedIndex) {
                        this.startCursorAnimation(n4);
                        if (this.cursorReturnTimer != null) {
                            if (this.focusedIndex == this.selectedIndex) {
                                this.cursorReturnTimer.cancel();
                            } else {
                                this.cursorReturnTimer.restart();
                            }
                        }
                    } else {
                        this.setCompositeDirty(1);
                        this.setCompositeDirty(2);
                    }
                }
            }
        }
    }

    protected int decWheelPosition(final int n) {
        AbstractWidget.logChannel.log(100000000, "AbstractTextRotaryWidget.decWheelPosition focusedIndex before: %1", this.focusedIndex);
        int i = (n > this.focusedIndex) ? 0 : (this.focusedIndex - n);
        if (!this.enabled[i] && i > 0) {
            while (i > 0) {
                --i;
                if (this.enabled[i]) {
                    break;
                }
            }
        }
        if (!this.enabled[i]) {
            i = this.focusedIndex;
        }
        AbstractWidget.logChannel.log(100000000, "AbstractTextRotaryWidget.decWheelPosition focusedIndex after: %1 ", this.focusedIndex);
        return i;
    }

    protected int incWheelPosition(final int n) {
        AbstractWidget.logChannel.log(100000000, "AbstractTextRotaryWidget.incWheelPosition focusedIndex before: %1", this.focusedIndex);
        int i;
        final int n2 = this.positions.length / 2;
        i = (this.focusedIndex + n >= n2 - 1) ? (n2 - 1) : (this.focusedIndex + n);
        if (!this.enabled[i] && i < n2 - 1) {
            while (i < n2 - 1) {
                ++i;
                if (this.enabled[i]) {
                    break;
                }
            }
        }
        if (!this.enabled[i]) {
            i = this.focusedIndex;
        }
        AbstractWidget.logChannel.log(100000000, "AbstractTextRotaryWidget.incWheelPosition focusedIndex after: %1 ", this.focusedIndex);
        return i;
    }

    public void animate(int n, float f) {
        this.angle = f;
        this.setCompositeDirty(1);
    }

    public void animationFinished(int n) {
        this.setCompositeDirty(1);
        this.setCompositeDirty(2);
    }

    public void fireTimer(Timer timer) {
        AbstractWidget.logChannel.log(100000000, "AbstractTextRotaryWidget.fireTimer timer: %1 cursorReturnTimer: %2", (Object)timer, (Object)this.cursorReturnTimer);
        if (timer == this.cursorReturnTimer) {
            AbstractWidget.logChannel.log(100000000, "AbstractTextRotaryWidget.fireTimer focusedIndex: %1 selectedIndex: %2", (long)this.focusedIndex, (long)this.selectedIndex);
            if (this.focusedIndex != this.selectedIndex) {
                int n = this.focusedIndex;
                this.focusedIndex = this.selectedIndex;
                this.startCursorAnimation(n);
            }
        } else {
            AbstractWidget.logChannel.log(10000, "AbstractTextRotaryWidget.fireTimer unknown timer fired: %1", (Object)timer);
        }
    }

    public void cancelTimer(Timer timer) {
        AbstractWidget.logChannel.log(100000000, "AbstractTextRotaryWidget.cancelTimer timer: %1 cursorReturnTimer: %2", (Object)timer, (Object)this.cursorReturnTimer);
    }
}

