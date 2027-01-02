/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.atip.hmi.event.KeyEvent;
import de.audi.atip.hmi.event.WheelButtonEvent;
import de.audi.atip.hmi.modelaccess.ButtonModelGUI;
import de.audi.atip.hmi.modelaccess.HMIModelGUI;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.atip.hmi.view.AnimationListener;
import de.audi.tghu.hmi.view.AbstractButtonWidget;
import de.audi.tghu.hmi.view.AbstractCursorBarWidget;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.Animation;
import de.audi.tghu.hmi.view.ChoiceLabelWidget;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.IButtonManager;
import de.audi.tghu.hmi.view.MenuWidget;
import de.audi.tghu.hmi.view.RedrawContext;
import de.audi.tghu.hmi.view.WidgetPersistenceManager;
import de.audi.tghu.hmi.view.WidgetStorageObject;
import de.audi.atip.hmi.event.ATIPEventListener;

public abstract class AbstractFunctionWheelWidget
extends AbstractWidget
implements IButtonManager,
AnimationListener {
    private static final int MENU_HIDDEN = 0;
    private static final int MENU_FADE_IN = 1;
    private static final int MENU_SHOWN = 2;
    private static final int MENU_FADE_OUT = 3;
    private static final float LIST_FRAME_OPACITY = 0.3f;
    private static final int CIRCLE_X = 400;
    private static final int CIRCLE_Y = 267;
    private static final int SAME_PLACE = 20;
    private static final int ROW_CENTER = 400;
    private static final int ROW_Y = 292;
    private static final int ROW_STEP = 78;
    private static final int ROW_GAP = 6;
    private static final int HIDDEN_Y = 800;
    protected int initPos = 0;
    protected AbstractButtonWidget[] buttons;
    protected int buttonCount = 0;
    protected int focusedPosition = this.initPos;
    protected int pressedOnPosition = -1;
    private Animation fadeAnimation = null;
    protected int menuState = 0;
    protected MenuWidget menu = null;
    protected boolean connected = false;
    protected ChoiceLabelWidget tooltip = null;

    public AbstractFunctionWheelWidget(int n) {
        this.role |= 0x200;
        this.buttons = new AbstractButtonWidget[n];
    }

    public void add(AbstractButtonWidget abstractButtonWidget) {
        if (this.buttons != null && this.buttonCount < this.buttons.length) {
            this.buttons[this.buttonCount++] = abstractButtonWidget;
            super.add(abstractButtonWidget);
        }
    }

    public void connected(HMITerminalImpl hMITerminalImpl, AbstractScreenFactory abstractScreenFactory, boolean bl) {
        super.connected(hMITerminalImpl, abstractScreenFactory, bl);
        if (this.menu != null) {
            this.setOpacity(1.0f);
            this.menu.setOpacity(0.0f);
            AbstractCursorBarWidget abstractCursorBarWidget = (AbstractCursorBarWidget)hMITerminalImpl.getAnimationController().getWidget(1);
            if (abstractCursorBarWidget != null) {
                abstractCursorBarWidget.setOpacity(0.0f);
                abstractCursorBarWidget.setVisible(false);
            }
            this.menuState = 0;
        }
        if (this.buttons != null && this.buttonCount > 0) {
            for (int i = 0; i < this.buttonCount; ++i) {
                if (this.buttons[i] != null) {
                    this.buttons[i].setHighlighted(false);
                }
            }
            if (bl) {
                this.focusFirstVisibleButton(this.initPos);
            } else {
                this.restoreState();
                if (!this.focusFirstVisibleButton(this.focusedPosition)) {
                    this.focusFirstVisibleButton(this.initPos);
                }
            }
        } else {
            AbstractWidget.logChannel.log(10000, "AbstractFunctionWheelWidget#connected FunctionWheel has no buttons ");
        }
        this.setCompositeDirty(0);
        this.connected = true;
        this.updateTooltip();
    }

    public void disconnecting() {
        this.releasePressedButton();
        this.storeState();
    }

    private void releasePressedButton() {
        if (0 <= this.pressedOnPosition && this.pressedOnPosition < this.buttonCount) {
            HMIModelGUI model = this.buttons[this.pressedOnPosition].model;
            if (model instanceof ButtonModelGUI) {
                ((ButtonModelGUI)model).keyReleased();
            }
        }
        this.pressedOnPosition = -1;
    }

    private boolean focusFirstVisibleButton(int n) {
        this.focusedPosition = this.initPos;
        boolean bl = false;
        for (int i = n; i < this.buttonCount; ++i) {
            if (!(!this.buttons[i].isVisible() || !this.buttons[i].isEnabled())) {
                this.focusedPosition = i;
                bl = true;
                break;
            }
        }
        if (this.buttons[this.focusedPosition].isEnabled()) {
            this.buttons[this.focusedPosition].setHighlighted(true);
        }
        return bl;
    }

    protected void decWheelPosition(int n) {
        AbstractWidget.logChannel.log(10000000, "FunctionWheel#decWheelPos focusedPosition before: %1 buttonsIndex: %2 ", (long)this.focusedPosition, (long)this.buttonCount);
        int n2 = this.focusedPosition;
        if (this.buttons != null && this.buttonCount > 0) {
            int n3 = 0;
            while (n > 0) {
                if (--n2 < 0) {
                    n2 = this.buttonCount - 1;
                }
                if (this.buttons[n2].isVisible() && this.buttons[n2].isEnabled()) {
                    --n;
                    n3 = 0;
                    continue;
                }
                if (!(++n3 < this.buttonCount)) {
                    AbstractWidget.logChannel.log(1000000, "AbstractFunctionWheelWidget#decWheelPosition there are no enabled and visible buttons in this functionWheel, break to avoid infinite loop");
                    break;
                }
            }
            this.focusedPosition = n2;
        }
        AbstractWidget.logChannel.log(10000000, "FunctionWheel#decWheelPos focusedPosition after: %1 ", (long)this.focusedPosition);
    }

    protected void incWheelPosition(int n) {
        AbstractWidget.logChannel.log(10000000, "FunctionWheel#incWheelPos focusedPosition before: %1 buttonsIndex: %2 ", (long)this.focusedPosition, (long)this.buttonCount);
        int n2 = this.focusedPosition;
        if (this.buttons != null && this.buttonCount > 0) {
            int n3 = 0;
            while (n > 0) {
                if (++n2 >= this.buttonCount) {
                    n2 %= this.buttonCount;
                }
                if (this.buttons[n2].isVisible() && this.buttons[n2].isEnabled()) {
                    --n;
                    n3 = 0;
                    continue;
                }
                if (!(++n3 < this.buttonCount)) {
                    AbstractWidget.logChannel.log(1000000, "AbstractFunctionWheelWidget#incWheelPosition there are no enabled and visible buttons in this functionWheel, break to avoid infinite loop");
                    break;
                }
            }
            this.focusedPosition = n2;
        }
        AbstractWidget.logChannel.log(10000000, "FunctionWheel#decWheelPos focusedPosition after: %1 ", (long)this.focusedPosition);
    }

    public void keyPressed(KeyEvent keyEvent) {
        if (this.menuState == 2) {
            if (keyEvent.getKeyCode() == 15) {
                this.menuState = 3;
                if (this.fadeAnimation == null) {
                    this.fadeAnimation = this.terminal.getAnimationController().getAnimation();
                    this.fadeAnimation.addListener(this);
                } else if (this.fadeAnimation.isAnimating()) {
                    this.fadeAnimation.setTarget(0.0f);
                } else {
                    this.fadeAnimation.startDynamicAnimation(1.0f, 0.0f, 18, false, this);
                }
                keyEvent.consume();
            } else {
                this.menu.keyPressed(keyEvent);
            }
        } else if (this.menuState == 0 && this.isActive()) {
            this.buttons[this.focusedPosition].keyPressed(keyEvent);
            this.pressedOnPosition = this.focusedPosition;
        }
    }

    public void keyReleased(KeyEvent keyEvent) {
        if (this.isActive() && 0 <= this.pressedOnPosition && this.pressedOnPosition < this.buttonCount) {
            this.buttons[this.pressedOnPosition].keyReleased(keyEvent);
            this.pressedOnPosition = -1;
        }
    }

    public void keyTurned(WheelButtonEvent wheelButtonEvent) {
        AbstractWidget.logChannel.log(10000000, "FunctionWheel#keyTyped receives event");
        if (this.menuState == 0) {
            if (this.buttons != null) {
                this.buttons[this.focusedPosition].keyTurned(wheelButtonEvent);
            }
            if (!wheelButtonEvent.isConsumed()) {
                int n = wheelButtonEvent.getDirection();
                int n2 = wheelButtonEvent.getClickCount();
                if (this.buttonCount > 0) {
                    int n3 = this.focusedPosition;
                    if (n == 0) {
                        this.incWheelPosition(n2);
                    } else if (n == 1) {
                        this.decWheelPosition(n2);
                    }
                    if (n3 >= 0 && n3 != this.focusedPosition) {
                        this.buttons[n3].setHighlighted(false);
                    }
                    if (this.buttons[this.focusedPosition].isEnabled()) {
                        this.buttons[this.focusedPosition].setHighlighted(true);
                    }
                    wheelButtonEvent.consume();
                }
            }
        } else if (this.menuState == 2) {
            this.menu.keyTurned(wheelButtonEvent);
        } else {
            AbstractWidget.logChannel.log(10000000, "AbstractFunctionWheelWidget#keyTyped menu is currently fading - ignoring turn events");
        }
        this.updateTooltip();
    }

    public void setOpacity(float opacity) {
        if (this.menu != null && this.menuState == 2) {
            super.opacity = opacity;
            final AbstractCursorBarWidget abstractCursorBarWidget = (AbstractCursorBarWidget)super.terminal.getAnimationController().getWidget(1);
            if (abstractCursorBarWidget != null) {
                abstractCursorBarWidget.setOpacity(opacity);
            }
            int size = super.children.size();
            for (int i = 0; i < size; ++i) {
                final AbstractWidget abstractWidget = (AbstractWidget)super.children.get(i);
                if (abstractWidget == this.menu) {
                    abstractWidget.setOpacity(opacity);
                }
                else if (opacity > 0.3f) {
                    opacity = 0.3f;
                }
                abstractWidget.setOpacity(opacity);
            }
            if (opacity > 0.3f) {
                opacity = 0.3f;
            }
            if (super.composites != null) {
                for (int j = 0; j < super.composites.length; ++j) {
                    if (super.composites[j] != null) {
                        super.composites[j].setOpacity(opacity);
                    }
                }
            }
        }
        else {
            super.setOpacity(opacity);
            if (super.children != null) {
                for (int size2 = super.children.size(), k = 0; k < size2; ++k) {
                    final AbstractWidget abstractWidget2 = (AbstractWidget)super.children.get(k);
                    if (abstractWidget2 != this.menu) {
                        abstractWidget2.setOpacity(opacity);
                    }
                }
            }
        }
    }

    public void setMenu(MenuWidget menuWidget) {
        if (this.menu != null) {
            this.remove(this.menu);
        }
        this.menu = menuWidget;
        this.add(this.menu);
    }

    public void pressed(AbstractButtonWidget abstractButtonWidget, boolean bl) {
        if (this.connected && this.menu != null && abstractButtonWidget.isMultiChoice()) {
            if (this.fadeAnimation == null) {
                this.fadeAnimation = this.terminal.getAnimationController().getAnimation();
                this.fadeAnimation.addListener(this);
            }
            if (!this.fadeAnimation.isAnimating()) {
                if (this.menuState == 2) {
                    this.menuState = 3;
                    this.fadeAnimation.startDynamicAnimation(1.0f, 0.0f, 18, false, this);
                } else if (this.menuState == 0) {
                    this.menuState = 1;
                    this.terminal.getAnimationController().getWidget(1).setVisible(true);
                    this.fadeAnimation.startDynamicAnimation(0.0f, 1.0f, 18, false, this);
                }
            } else {
                AbstractWidget.logChannel.log(1000000, "AbstractFunctionWheelWidget#pressed animation already running - method should not be called");
            }
        }
    }

    public void enabledStateChanged(AbstractButtonWidget abstractButtonWidget, boolean bl) {
        if (this.buttons[this.focusedPosition] == abstractButtonWidget) {
            if (bl) {
                this.updateTooltip();
                this.buttons[this.focusedPosition].setHighlighted(true);
            } else {
                WheelButtonEvent wheelButtonEvent = new WheelButtonEvent(null, -1, 0L, 17, 0, 1);
                this.keyTurned(wheelButtonEvent);
            }
        }
    }

    public void render(RedrawContext redrawContext) {
    }

    public void animate(int n, float f) {
        if (n == 18 && this.menu != null) {
            this.setOpacity(1.0f - f * 0.7f);
            this.menu.setOpacity(f);
            this.terminal.getAnimationController().getWidget(1).setOpacity(f);
        }
    }

    public void animationFinished(int n) {
        if (this.menuState == 1) {
            this.menuState = 2;
        } else if (this.menuState == 3) {
            this.menuState = 0;
            this.terminal.getAnimationController().getWidget(1).setVisible(false);
        } else {
            AbstractWidget.logChannel.log(1000000, "AbstractFunctionWheelWidget#animationFinished called but no animation is running - menuState: %1", (long)this.menuState);
        }
    }

    public void setTooltip(ChoiceLabelWidget choiceLabelWidget) {
        if (this.tooltip != null) {
            this.remove(this.tooltip);
        }
        this.tooltip = choiceLabelWidget;
        this.add(choiceLabelWidget);
    }

    protected abstract void updateTooltip();

    /**
     * The keys the screens place on a circle, in a row: clockwise from the bottom, so turning the knob moves along it.
     * Keys at one place take turns there; a place whose keys can do nothing is left out.
     */
    protected void layoutRow() {
        int[] angles = new int[this.buttonCount];
        int[] places = new int[this.buttonCount];
        int n = 0;
        for (int i = 0; i < this.buttonCount; ++i) {
            AbstractButtonWidget button = this.buttons[i];
            angles[i] = this.getAngle(button);
            if (angles[i] < 0 || button.modelID <= 0 && button.event == 0) {
                continue;
            }
            int j = 0;
            while (j < n && Math.abs(places[j] - angles[i]) >= SAME_PLACE) {
                ++j;
            }
            if (j == n) {
                for (j = n++; j > 0 && places[j - 1] > angles[i]; --j) {
                    places[j] = places[j - 1];
                }
                places[j] = angles[i];
            }
        }
        for (int i = 0; i < this.buttonCount; ++i) {
            if (angles[i] < 0) {
                continue;
            }
            int j = 0;
            while (j < n && Math.abs(places[j] - angles[i]) >= SAME_PLACE) {
                ++j;
            }
            this.buttons[i].setBounds(ROW_CENTER - (n * ROW_STEP - ROW_GAP) / 2 + j * ROW_STEP, j < n ? ROW_Y : HIDDEN_Y, ROW_STEP - ROW_GAP, ROW_STEP - ROW_GAP);
        }
    }

    /** Degrees clockwise from the bottom of the circle, the bottom itself last; -1 for a button that is not on it. */
    private int getAngle(AbstractButtonWidget button) {
        double x = button.getX() + button.getWidth() / 2 - CIRCLE_X;
        double y = button.getY() + Math.min(button.getHeight(), 96) / 2 - CIRCLE_Y;
        double distance = Math.sqrt(x * x + y * y);
        if (distance < 50 || distance > 150) {
            return -1;
        }
        int n = (int)(Math.atan2(-x, y) * 180 / Math.PI + 360) % 360;
        return n < 20 ? n + 360 : n;
    }

    private void storeState() {
        WidgetPersistenceManager widgetPersistenceManager = this.terminal.getWidgetPersistenceManager();
        WidgetStorageObject widgetStorageObject = widgetPersistenceManager.getStorageObject();
        if (widgetStorageObject == null) {
            widgetStorageObject = new WidgetStorageObject(this.focusedPosition);
        } else {
            widgetStorageObject.setValue(this.focusedPosition);
        }
        widgetPersistenceManager.store(widgetStorageObject);
    }

    private void restoreState() {
        WidgetPersistenceManager widgetPersistenceManager = this.terminal.getWidgetPersistenceManager();
        WidgetStorageObject widgetStorageObject = widgetPersistenceManager.read();
        if (widgetStorageObject != null) {
            this.focusedPosition = widgetStorageObject.getValue();
        } else {
            AbstractWidget.logChannel.log(1000000, "AbstractFunctionWheelWidget#restoreState trying to read storageObject but storage object is null (maybe a down transition problem ?)");
        }
    }
}

