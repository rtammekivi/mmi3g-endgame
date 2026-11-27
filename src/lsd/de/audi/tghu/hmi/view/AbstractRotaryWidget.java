/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.atip.hmi.event.KeyEvent;
import de.audi.atip.hmi.event.ModelUpdateEvent;
import de.audi.atip.hmi.event.WheelButtonEvent;
import de.audi.atip.hmi.modelaccess.RangeModelGUI;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.atip.hmi.view.AnimationListener;
import de.audi.atip.timer.Timer;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.Animation;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.HWGManager;
import de.audi.tghu.hmi.view.RedrawContext;
import fi.hybrid.hwg.Font;
import fi.hybrid.hwg.TextElement;
import fi.hybrid.hwg.Drawable;

public abstract class AbstractRotaryWidget
extends AbstractWidget
implements AnimationListener {
    public static final int MODE_NORMAL = 0;
    public static final int MODE_NUMERATION = 1;
    protected static final float DEG_TO_RAD = (float)3.141592653589793 / 180;
    protected static final float MIN_ANGLE = 137.5f;
    private static final float ANGLE_RANGE = 265.0f;
    protected static final int COMPOSITE_BACKGROUND = 0;
    protected static final int COMPOSITE_ARROW = 1;
    protected static final int COMPOSITE_SCALE_NUMERATION = 2;
    protected static final int COMPOSITE_CENTER_IMAGE = 3;
    protected static final int COMPOSITE_CENTER_IMAGE_SHADOW = 4;
    protected float centerX = 150.0f;
    protected float centerY = 150.0f;
    protected float baseRadius = 112.0f;
    protected float arrowHeadRadius = 128.0f;
    protected float scaleInnerRadius = 130.0f;
    protected float scaleOuterRadius = 143.0f;
    protected float scaleNumerationRadius = 170.0f;
    protected float stepAngle = 26.5f;
    protected float angle;
    protected Animation animation;
    protected boolean isAnimating = false;
    protected int direction;
    protected int currentValue = 3;
    protected int oldValue = -1;
    protected int minimum = 0;
    protected int maximum = 10;
    protected boolean supportsMedPosition = false;
    protected int medialPosition = 0;
    protected int step = 1;
    protected int mode = 0;
    protected boolean supportsScaleColoring = false;
    protected int scaleColorMedialPosition = -1000;
    protected int[] scaleColors = new int[2];
    protected boolean numerationCountChanged = true;
    protected TextElement[] numerationTextElements = null;
    protected int noOfNumbers = 0;

    public void setCenter(int n, int n2) {
    }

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

    public void setScaleNumerationRadius(float f) {
        this.scaleNumerationRadius = f;
    }

    public void setLayout(float f, float f2, float f3, float f4) {
        this.baseRadius = f;
        this.arrowHeadRadius = f2;
        this.scaleInnerRadius = f3;
        this.scaleOuterRadius = f4;
    }

    public void cancelTimer(Timer timer) {
    }

    public void connected(final HMITerminalImpl hmiTerminalImpl, final AbstractScreenFactory abstractScreenFactory, final boolean b) {
        this.initConnect(hmiTerminalImpl, abstractScreenFactory);
        this.centerX = super.width / 2.0f;
        this.centerY = super.height / 2.0f;
        this.isAnimating = false;
        if (super.model != null) {
            this.updateValue();
            this.updateLimits();
            if (this.scaleColorMedialPosition == -1000) {
                this.scaleColorMedialPosition = this.medialPosition;
            }
            this.numerationCountChanged = true;
            if (super.multicolorBitmaps != null) {
                final int colorScheme = hmiTerminalImpl.getRedrawContext().getColorScheme();
                if (super.multicolorBitmaps.length > colorScheme) {
                    super.bitmapIndices = super.multicolorBitmaps[colorScheme];
                }
            }
        }
        else {
            AbstractWidget.logChannel.log(10000, "AbstractRotaryWidget#connected no model preset");
        }
    }

    public void disconnecting() {
        if (this.animation != null && this.animation.isAnimating()) {
            this.animation.stopAnimation();
            this.terminal.getAnimationController().releaseAnimation(this.animation);
            this.animation = null;
            this.isAnimating = false;
        }
        this.oldValue = -1;
        this.propagateDisconnecting();
        this.freeComposites();
        if (this.numerationTextElements != null) {
            HWGManager hWGManager = this.terminal.getHWGManager();
            for (int i = 0; i < this.numerationTextElements.length; ++i) {
                if (this.numerationTextElements[i] != null) {
                    hWGManager.destroyDrawable(this.numerationTextElements[i]);
                    this.numerationTextElements[i] = null;
                }
            }
            this.numerationTextElements = null;
        }
    }

    public void keyPressed(KeyEvent keyEvent) {
        if (keyEvent.getKeyCode() == 17 && !keyEvent.isConsumed() && this.hasState(36)) {
            keyEvent.consume();
            if (this.model != null) {
                ((RangeModelGUI)this.model).keyPressed();
                ((RangeModelGUI)this.model).keyTyped();
            } else if (this.event != 0) {
                this.fireSMEvent(0, this.event);
            }
        }
    }

    public void keyReleased(KeyEvent keyEvent) {
        if (keyEvent.getKeyCode() == 17 && !keyEvent.isConsumed() && this.hasState(36)) {
            keyEvent.consume();
            if (this.model != null) {
                ((RangeModelGUI)this.model).keyReleased();
            }
        }
    }

    public void keyTurned(WheelButtonEvent wheelButtonEvent) {
        if (!wheelButtonEvent.isConsumed() && this.hasState(36)) {
            wheelButtonEvent.consume();
            this.direction = wheelButtonEvent.getDirection();
            int n = wheelButtonEvent.getClickCount();
            n *= this.step;
            if (this.direction == 0) {
                if (this.currentValue + n > this.maximum) {
                    n = this.maximum - this.currentValue;
                }
                if (n > 0 && this.model != null) {
                    ((RangeModelGUI)this.model).increment(n);
                }
            } else if (this.direction == 1) {
                if (this.currentValue - n < this.minimum) {
                    n = this.currentValue - this.minimum;
                }
                if (n > 0 && this.model != null) {
                    ((RangeModelGUI)this.model).decrement(n);
                }
            }
        }
    }

    public void processModelUpdateEvent(ModelUpdateEvent modelUpdateEvent) {
        if (modelUpdateEvent.getModelType() == 5) {
            switch (modelUpdateEvent.getUpdateType()) {
                case 1: {
                    AbstractWidget.logChannel.log(10000000, "AbstractRotaryWidget#processModelUpdateEvent updateValue called");
                    this.updateValue();
                    break;
                }
                case 4: {
                    AbstractWidget.logChannel.log(10000000, "AbstractRotaryWidget#processModelUpdateEvent updateLimits called");
                    this.updateLimits();
                    break;
                }
                case 2: {
                    this.setStatus(modelUpdateEvent.getClientData1());
                    break;
                }
                default: {
                    AbstractWidget.logChannel.log(10000, "AbstractRotaryWidget#processModelUpdateEvent unknown updateType: %1", (long)modelUpdateEvent.getUpdateType());
                }
            }
        }
    }

    public void supportsMedialPosition(boolean bl) {
        this.supportsMedPosition = bl;
    }

    protected void updateValue() {
        if (this.model != null) {
            this.oldValue = this.currentValue;
            this.currentValue = ((RangeModelGUI)this.model).getValue();
            if (this.mode == 1) {
                this.setCompositeDirty(2);
            }
            if (this.terminal.getHWGManager().screenWasPainted() && this.oldValue != this.currentValue) {
                this.startCursorAnimation(this.direction);
            } else {
                this.setCompositeDirty(1);
            }
        }
    }

    protected void updateLimits() {
        if (super.model != null) {
            final RangeModelGUI rangeModelGUI = (RangeModelGUI)super.model;
            final int minimum = rangeModelGUI.getMinimum();
            final int maximum = rangeModelGUI.getMaximum();
            final int step = rangeModelGUI.getStep();
            if (this.minimum != minimum || this.maximum != maximum || this.step != step) {
                this.minimum = minimum;
                this.maximum = maximum;
                this.step = step;
                this.numerationCountChanged = true;
                this.setCompositeDirty(0);
                this.setCompositeDirty(1);
            }
            if (this.supportsMedPosition) {
                final int medialPosition = rangeModelGUI.getMedialPosition();
                if (this.medialPosition != medialPosition) {
                    this.medialPosition = medialPosition;
                    this.setCompositeDirty(0);
                    this.setCompositeDirty(1);
                }
            }
            if (this.step < 1) {
                this.step = 1;
            }
            if (this.maximum > this.minimum) {
                this.stepAngle = 265.0f / (this.maximum - this.minimum);
            }
            if (this.mode == 1) {
                this.setCompositeDirty(2);
            }
        }
    }

    public void animate(int n, float f) {
        this.angle = f;
        this.setCompositeDirty(1);
    }

    public void animationFinished(int n) {
        if (n == 6) {
            this.isAnimating = false;
            this.setCompositeDirty(1);
            if (this.mode == 1) {
                this.setCompositeDirty(2);
            }
        }
    }

    public void setScaleMode(int n) {
        this.mode = n;
    }

    public void setScaleColors(int[] nArray) {
        this.scaleColors = nArray;
        if (nArray.length >= 2) {
            this.supportsScaleColoring = true;
        }
    }

    public void setScaleColorMedialPosition(int n) {
        this.scaleColorMedialPosition = n;
    }

    protected void initializeNumeration(RedrawContext redrawContext) {
        this.noOfNumbers = this.maximum - this.minimum + 1;
        Font font = redrawContext.getCurrentFont();
        if (this.numerationTextElements == null || this.numerationTextElements.length < this.noOfNumbers) {
            HWGManager hWGManager = this.terminal.getHWGManager();
            int n;
            if (this.numerationTextElements != null) {
                for (n = 0; n < this.numerationTextElements.length; ++n) {
                    if (this.numerationTextElements[n] != null) {
                        hWGManager.destroyDrawable(this.numerationTextElements[n]);
                        this.numerationTextElements[n] = null;
                    }
                }
            }
            this.numerationTextElements = new TextElement[this.noOfNumbers];
            for (n = 0; n < this.numerationTextElements.length; ++n) {
                this.numerationTextElements[n] = hWGManager.getTextElement(font, "", 0);
            }
        }
        float f = 0.0f;
        float f2 = (float)(font.getAscent() - font.getDescent()) / 2.0f;
        float f3 = f2 - (float)font.getAscent();
        double d;
        for (int i = 0; i < this.noOfNumbers; ++i) {
            TextElement textElement = this.numerationTextElements[i];
            String string = Integer.toString(this.minimum + i);
            textElement.setString(string);
            this.angle = 137.5f + (float)i * this.stepAngle;
            d = this.angle * ((float)3.141592653589793 / 180);
            f = (float)textElement.getWidth() / 2.0f;
            textElement.setPosition((int)(this.centerX + (float)Math.cos(d) * this.scaleNumerationRadius - f + 0.5f), (int)(this.centerY + (float)Math.sin(d) * this.scaleNumerationRadius - f3 + 0.5f));
        }
    }

    protected int getCurrentForegroundColor(int n) {
        if (this.currentValue == this.minimum + n) {
            return 3;
        }
        return 1;
    }

    private void startCursorAnimation(int n) {
        float f = 137.5f + (float)(this.currentValue - this.minimum) * this.stepAngle;
        if (this.animation == null) {
            this.animation = this.terminal.getAnimationController().getAnimation();
            this.animation.addListener(this);
        }
        if (this.animation.isAnimating()) {
            this.animation.setTarget(f);
        } else {
            float f2 = 137.5f + (float)(this.oldValue - this.minimum) * this.stepAngle;
            this.isAnimating = true;
            this.animation.startDynamicAnimation(f2, f, 6, false, this);
        }
    }
}

