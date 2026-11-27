/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.atip.hmi.event.ModelUpdateEvent;
import de.audi.atip.hmi.event.WheelButtonEvent;
import de.audi.atip.hmi.modelaccess.ChoiceModelGUI;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.atip.hmi.view.AnimationListener;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.Animation;
import de.audi.tghu.hmi.view.HMITerminalImpl;

public abstract class AbstractImageRotaryWidget
extends AbstractWidget
implements AnimationListener {
    protected static final float DEG_TO_RAD = (float)3.141592653589793 / 180;
    protected static final float MIN_ANGLE = 225.0f;
    protected static final int COMPOSITE_BACKGROUND = 0;
    protected static final int COMPOSITE_CENTER_IMAGE = 1;
    protected static final int COMPOSITE_ARROW = 2;
    protected static final int COMPOSITE_IMAGES = 3;
    protected static final int IMAGES_OFFSET = 3;
    protected float centerX = 150.0f;
    protected float centerY = 150.0f;
    private int[] mapping;
    protected int selectedIndex = 0;
    protected int[] positions;
    protected float[] angles;
    protected int choiceTextId = -1;
    protected float baseRadius = 104.0f;
    protected float arrowHeadRadius = 120.0f;
    protected float stepAngle = 45.0f;
    protected int direction = -1;
    protected float angle;
    protected int focusedPosition = 0;
    protected Animation animation = null;

    public void setBaseRadius(float f) {
        this.baseRadius = f;
    }

    public void setArrowHeadRadius(float f) {
        this.arrowHeadRadius = f;
    }

    public void setLayout(float f, float f2) {
        this.baseRadius = f;
        this.arrowHeadRadius = f2;
    }

    public void setChoiceTextId(int n) {
        this.choiceTextId = n;
    }

    public void setPositions(int[] nArray) {
        this.positions = nArray;
    }

    public void setAngles(float[] fArray) {
        this.angles = fArray;
    }

    public void connected(HMITerminalImpl hMITerminalImpl, AbstractScreenFactory abstractScreenFactory, boolean bl) {
        this.initConnect(hMITerminalImpl, abstractScreenFactory);
        this.centerX = (float)this.width / 2.0f;
        this.centerY = (float)this.height / 2.0f;
        if (this.model != null) {
            this.updateValue(this.model.getModelType());
        }
    }

    public void disconnecting() {
        if (this.animation != null) {
            this.terminal.getAnimationController().releaseAnimation(this.animation);
            this.animation = null;
        }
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
                this.setStatus(modelUpdateEvent.getClientData1());
                break;
            }
            default: {
                AbstractWidget.logChannel.log(10000, "AbstractImageRotaryWidget#processModelUpdateEvent unknown updateType: %1", (long)modelUpdateEvent.getUpdateType());
            }
        }
    }

    protected void updateValue(int n) {
        if (this.model != null) {
            int n2 = this.selectedIndex;
            if (n == 2) {
                this.setValue(((ChoiceModelGUI)this.model).getValue());
            } else {
                AbstractWidget.logChannel.log(10000, "AbstractImageRotaryWidget#updateValue unknown model type: %1 ", (long)n);
            }
            if (this.terminal.getHWGManager().screenWasPainted() && n2 != this.selectedIndex) {
                this.startCursorAnimation(n2);
                this.setCompositeDirty(3 + n2);
            }
        }
    }

    private void startCursorAnimation(int n) {
        if (this.animation == null) {
            this.animation = this.terminal.getAnimationController().getAnimation();
            this.animation.addListener(this);
        }
        float f = this.computeTargetAngle(n);
        if (this.animation.isAnimating()) {
            this.animation.setTarget(f);
        } else {
            if (n < 0 || n >= this.angles.length) {
                n = 0;
            }
            this.animation.startDynamicAnimation(this.angles[n], f, 6, false, this);
        }
    }

    private float computeTargetAngle(int n) {
        if (n < 0 || n >= this.angles.length) {
            n = 0;
        }
        System.out.println("old: " + n + ", new: " + this.selectedIndex);
        boolean b = false;
        if (this.selectedIndex >= this.angles.length || this.selectedIndex < 0) {
            this.selectedIndex = this.angles.length - 1;
        }
        float n2 = this.angles[this.selectedIndex];
        if (this.direction == -1) {
            b = true;
            final int n3 = this.selectedIndex - n;
            if (n3 >= 0) {
                this.direction = ((n3 > this.angles.length / 2) ? 1 : 0);
            }
            else {
                this.direction = ((n3 > -(this.angles.length / 2)) ? 1 : 0);
            }
        }
        if (this.animation.isAnimating()) {
            final float n5 = this.angles[n];
            float n4 = n2 - n5;
            if (this.direction == 0) {
                if (n4 < 0.0f) {
                    n4 += 360.0f;
                }
            }
            else if (n4 > 0.0f) {
                n4 -= 360.0f;
            }
            n2 = this.animation.getTarget() + n4;
        }
        else {
            final float n5 = this.angles[n];
            if (this.direction == 0) {
                if (n2 < n5) {
                    n2 = 360.0f + n2;
                }
            }
            else if (n2 > n5) {
                n2 -= 360.0f;
            }
        }
        if (b) {
            this.direction = -1;
        }
        return n2;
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
            } else {
                AbstractWidget.logChannel.log(100000000, "AbstractImageRotaryWidget#setValue invalid mapping index: %1 ", (long)n2);
            }
        } else {
            this.selectedIndex = n;
        }
    }

    public void keyTurned(WheelButtonEvent wheelButtonEvent) {
        if (this.hasState(36) && wheelButtonEvent.getKeyCode() == 42) {
            wheelButtonEvent.consume();
            if (this.bitmapIndices.length > 0) {
                this.direction = wheelButtonEvent.getDirection();
                int n = wheelButtonEvent.getClickCount();
                if (this.direction == 0) {
                    this.incWheelPosition(n);
                } else if (this.direction == 1) {
                    this.decWheelPosition(n);
                }
                if (n > 0 && this.model != null) {
                    ((ChoiceModelGUI)this.model).itemSelected(this.focusedPosition, this.terminal.getTerminalID());
                }
            }
        }
    }

    protected void decWheelPosition(int i) {
        AbstractWidget.logChannel.log(10000000, "AbstractImageRotaryWidget#decWheelPosition focusedPosition before: %1", this.focusedPosition);
        if (this.choiceTextId != -1) {
            final int n = this.positions.length / 2 - 1;
        }
        else {
            final int n2 = this.positions.length / 2;
        }
        final int n3 = this.positions.length / 2;
        int focusedPosition = this.focusedPosition;
        if (super.bitmapIndices != null && super.bitmapIndices.length > 0) {
            while (i > 0) {
                if (focusedPosition <= 0) {
                    focusedPosition = n3;
                }
                --i;
                --focusedPosition;
            }
            this.focusedPosition = focusedPosition;
        }
        AbstractWidget.logChannel.log(10000000, "AbstractImageRotaryWidget#decWheelPosition focusedPosition after: %1 ", this.focusedPosition);
    }

    protected void incWheelPosition(int i) {
        AbstractWidget.logChannel.log(10000000, "AbstractImageRotaryWidget#incWheelPosition focusedPosition before: %1", this.focusedPosition);
        if (this.choiceTextId != -1) {
            final int n = this.positions.length / 2 - 1;
        }
        else {
            final int n2 = this.positions.length / 2;
        }
        final int n3 = this.positions.length / 2;
        int focusedPosition = this.focusedPosition;
        if (super.bitmapIndices != null && super.bitmapIndices.length > 0) {
            while (i > 0) {
                if (++focusedPosition >= n3) {
                    focusedPosition %= n3;
                }
                --i;
            }
            this.focusedPosition = focusedPosition;
        }
        AbstractWidget.logChannel.log(100000000, "AbstractImageRotaryWidget#incWheelPosition focusedPosition after: %1 ", this.focusedPosition);
    }

    public void animate(int n, float f) {
        this.angle = f;
        if (this.angle < 0.0f) {
            this.angle = 360.0f - Math.abs(this.angle) % 360.0f;
        } else {
            this.angle %= 360.0f;
        }
        this.setCompositeDirty(2);
    }

    public void animationFinished(int n) {
        this.setCompositeDirty(2);
        this.setCompositeDirty(3);
        this.setCompositeDirty(3 + this.selectedIndex);
    }
}

