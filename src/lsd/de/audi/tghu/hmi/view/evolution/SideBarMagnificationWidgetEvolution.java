/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view.evolution;

import de.audi.atip.hmi.event.KeyEvent;
import de.audi.atip.hmi.event.ModelUpdateEvent;
import de.audi.atip.hmi.event.WheelButtonEvent;
import de.audi.atip.hmi.modelaccess.RangeModelGUI;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.tghu.hmi.view.AbstractSideBarMenuWidget;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.HWGManager;
import de.audi.tghu.hmi.view.ISideBarMenuManager;
import de.audi.tghu.hmi.view.RedrawContext;
import de.audi.tghu.hmi.view.SideBarItem;
import de.audi.tghu.hmi.view.evolution.RotaryCellWidgetEvolution;
import fi.hybrid.a2dg.Graphics2D;
import fi.hybrid.a2dg.Path;
import fi.hybrid.a2dg.SolidPaint;
import fi.hybrid.hwg.Bitmap;
import fi.hybrid.hwg.Composite;
import fi.hybrid.hwg.TextElement;
import fi.hybrid.a2dg.Paint;
import fi.hybrid.hwg.Drawable;

public class SideBarMagnificationWidgetEvolution
extends AbstractWidget
implements SideBarItem {
    public static final int EVENT_BEHAVIOUR_STANDARD_EU = 0;
    public static final int EVENT_BEHAVIOUR_ASIA = 1;
    private static final int WIDTH = 100;
    private static Path distanceLinePath = null;
    private RotaryCellWidgetEvolution rotaryCell = null;
    private boolean consumeTurnEvents = false;
    private int mMinimum = 0;
    private int mMaximum = 10;
    private int mCurrentValue = 5;
    private int mStep = 1;
    private Bitmap distanceLineTexture = null;
    private TextElement distanceTextElement = null;
    private boolean showScaleLine = true;
    private boolean closedConsumer = false;
    private int visibilityType = 2;
    private int itemID = 0;
    private int eventBehaviour = 0;

    public SideBarMagnificationWidgetEvolution() {
        this.role |= 0x800;
    }

    public SideBarMagnificationWidgetEvolution(int n, int n2, int n3, int n4) {
        this();
        this.setBounds(n, n2, n3, n4);
    }

    protected int getCompositeCount() {
        return 1;
    }

    public void connected(HMITerminalImpl hMITerminalImpl, AbstractScreenFactory abstractScreenFactory, boolean bl) {
        this.initConnect(hMITerminalImpl, abstractScreenFactory);
        this.consumeTurnEvents = false;
        this.initializePaths();
        this.initializeRotary();
        this.updateValue(5);
        this.updateLimits();
        this.setCompositesDirty(true);
        this.propagateConnected(hMITerminalImpl, abstractScreenFactory, bl);
    }

    public void disconnecting() {
        this.freeComposites();
        if (this.rotaryCell != null) {
            this.rotaryCell.cleanUp(true);
        }
        if (this.distanceLineTexture != null) {
            this.terminal.getHWGManager().destroyDrawable(this.distanceLineTexture);
            this.distanceLineTexture = null;
        }
        if (this.distanceTextElement != null) {
            this.terminal.getHWGManager().destroyDrawable(this.distanceTextElement);
            this.distanceTextElement = null;
        }
        this.propagateDisconnecting();
    }

    public int getRightEdge() {
        return 0;
    }

    private void initializePaths() {
        if (distanceLinePath == null) {
            distanceLinePath = new Path(6, 12);
            distanceLinePath.appendLine(6.4f, 9.5f, 6.4f, 0.5f);
            distanceLinePath.appendLine(7.0f, 3.2f, 91.0f, 3.2f);
            distanceLinePath.appendLine(91.6f, 9.5f, 91.6f, 0.5f);
        }
    }

    private void initializeRotary() {
        if (this.rotaryCell == null) {
            this.rotaryCell = new RotaryCellWidgetEvolution();
            this.add(this.rotaryCell);
        }
        int n = this.rotaryCell.getContentWidth();
        this.rotaryCell.setBounds(50 - n / 2, n + 1, n, n);
        this.rotaryCell.setBitmaps(this.bitmapIndices);
    }

    public void setMetricsModelID(int n) {
    }

    public void render(RedrawContext redrawContext) {
        if (this.compositeDirty[0]) {
            this.compositeID = redrawContext.getCompositeID();
            Composite composite = this.initializeDefaultComposite(redrawContext, 30);
            SolidPaint solidPaint = redrawContext.getPaint(this.getCurrentVisState());
            if (this.rotaryCell != null) {
                this.rotaryCell.setRingColorEnabled(solidPaint);
                this.rotaryCell.setStandardComposite(this.composites, this.compositeDirty, 0);
            } else {
                AbstractWidget.logChannel.log(10000, "SideBarMagnificationWidgetEvolution#render rotary is null - layer cannot be set, render errors will occur");
            }
            if (this.showScaleLine) {
                if (this.distanceLineTexture == null) {
                    this.renderDistanceLine();
                    this.distanceLineTexture.setPosition(0, 77);
                    composite.addDrawable(this.distanceLineTexture, 0);
                }
                this.distanceLineTexture.setModulateColor(solidPaint.getColor());
            }
        }
    }

    private void renderDistanceLine() {
        HWGManager hWGManager = this.terminal.getHWGManager();
        this.distanceLineTexture = hWGManager.getBitmap(3, 100, 10);
        Graphics2D graphics2D = Graphics2D.getInstance();
        graphics2D.bindTarget(this.distanceLineTexture);
        graphics2D.clear(0);
        graphics2D.setStroke(RedrawContext.whitePaint);
        graphics2D.setStrokeWidth(2.0f);
        graphics2D.strokePath(distanceLinePath);
        graphics2D.releaseTarget();
    }

    public boolean isFocusable() {
        return true;
    }

    public void setEnabled(boolean bl) {
        if (this.isEnabled() != bl) {
            this.setCompositeDirty(0);
        }
        super.setEnabled(bl);
    }

    public void setHighlighted(boolean bl) {
        if (this.isHighlighted() != bl) {
            this.setCompositeDirty(0);
        }
        super.setHighlighted(bl);
    }

    public void processModelUpdateEvent(ModelUpdateEvent modelUpdateEvent) {
        switch (modelUpdateEvent.getUpdateType()) {
            case 1: {
                this.updateValue(modelUpdateEvent.getModelType());
                break;
            }
            case 4: {
                this.updateLimits();
                break;
            }
            case 2: {
                this.setStatus(modelUpdateEvent.getClientData1());
                break;
            }
            default:
        }
    }

    protected void updateValue(int n) {
        if (this.model != null) {
            if (n == 5) {
                this.mCurrentValue = ((RangeModelGUI)this.model).getValue();
                if (this.rotaryCell != null) {
                    this.rotaryCell.setValue(this.mCurrentValue);
                }
            }
            this.setCompositeDirty(0);
        }
    }

    private void updateLimits() {
        if (this.model != null && this.rotaryCell != null) {
            RangeModelGUI rangeModelGUI = (RangeModelGUI)this.model;
            this.mMinimum = rangeModelGUI.getMinimum();
            this.mMaximum = rangeModelGUI.getMaximum();
            this.mStep = rangeModelGUI.getStep();
            this.rotaryCell.setLimits(this.mMinimum, this.mMaximum, this.mStep);
            if (this.mMaximum - this.mMinimum >= 0) {
                if (this.mCurrentValue < this.mMinimum || this.mCurrentValue > this.mMaximum) {
                    AbstractWidget.logChannel.log(100000, "SideBarMagnificationWidgetEvolution#updateLimits current value out of limits. minimum: %1, maximum: %2 currentValue: %3", (long)this.mMinimum, (long)this.mMaximum, (long)this.mCurrentValue);
                }
            } else {
                AbstractWidget.logChannel.log(10000, "SideBarMagnificationWidgetEvolution#updateLimits limits not valid. minimum: %1, maximum: %2", (long)this.mMinimum, (long)this.mMaximum);
            }
        } else {
            AbstractWidget.logChannel.log(10000, "SideBarMagnificationWidgetEvolution#updateLimits there is no model preset model is: %1", (Object)this.model);
        }
    }

    public void keyPressed(KeyEvent keyEvent) {
        if (!keyEvent.isConsumed() && this.hasState(36)) {
            int n = keyEvent.getKeyCode();
            switch (n) {
                case 17: {
                    keyEvent.consume();
                    this.consumeTurnEvents = !this.consumeTurnEvents;
                    if (this.parent != null && this.parent.isInstance(4096)) {
                        ((ISideBarMenuManager)((Object)this.parent)).selectionChanged(this);
                    }
                    if (!(this.eventBehaviour != 1 || this.model == null || this.model.getModelType() != 5)) {
                        ((RangeModelGUI)this.model).keyTyped();
                    }
                    break;
                }
                case 15: {
                    if (this.consumeTurnEvents) {
                        keyEvent.consume();
                        this.consumeTurnEvents = false;
                        if (!(this.parent == null || !this.parent.isInstance(4096))) {
                            ((ISideBarMenuManager)((Object)this.parent)).selectionChanged(this);
                        }
                    }
                    break;
                }
                default:
            }
        }
    }

    public void keyReleased(KeyEvent keyEvent) {
        if (((AbstractSideBarMenuWidget)this.parent).getOpenCloseBehavior() == 5) {
            this.keyPressed(keyEvent);
        }
    }

    public void keyTurned(WheelButtonEvent wheelButtonEvent) {
        if (this.consumeTurnEvents && this.hasState(36)) {
            wheelButtonEvent.consume();
            if (this.model != null && this.model.getModelType() == 5) {
                int n = wheelButtonEvent.getDirection();
                int n2 = wheelButtonEvent.getClickCount();
                n2 *= this.mStep;
                if (n == 0) {
                    if (this.mCurrentValue + n2 > this.mMaximum) {
                        n2 = this.mMaximum - this.mCurrentValue;
                    }
                    if (n2 > 0 && this.model != null) {
                        ((RangeModelGUI)this.model).increment(n2);
                    }
                } else if (n == 1) {
                    if (this.mCurrentValue - n2 < this.mMinimum) {
                        n2 = this.mCurrentValue - this.mMinimum;
                    }
                    if (n2 > 0 && this.model != null) {
                        ((RangeModelGUI)this.model).decrement(n2);
                    }
                }
            }
        }
    }

    public void setVisible(final boolean b) {
        super.setVisible(b);
        if (super.composites[0] != null) {
            if (b) {
                super.terminal.getHWGManager().addDrawable(super.composites[0], 30, super.compositeID);
                this.setCompositeDirty(0);
            }
            else {
                super.terminal.getHWGManager().releaseDrawable(super.composites[0], super.compositeID);
            }
        }
        if (super.children != null) {
            for (int size = super.children.size(), i = 0; i < size; ++i) {
                ((AbstractWidget)super.children.get(i)).setVisible(b);
            }
        }
    }

    public void setOnScreen(final boolean b) {
        super.setOnScreen(b);
        if (super.children != null) {
            for (int size = super.children.size(), i = 0; i < size; ++i) {
                ((AbstractWidget)super.children.get(i)).setOnScreen(b);
            }
        }
    }

    public void setInvalid(boolean bl) {
        super.setInvalid(bl);
        if (this.rotaryCell != null) {
            this.rotaryCell.setInvalid(bl);
        }
    }

    public void setActive(final boolean b) {
        super.setActive(b);
        if (super.children != null) {
            for (int size = super.children.size(), i = 0; i < size; ++i) {
                ((AbstractWidget)super.children.get(i)).setEnabled(b);
            }
        }
        this.setCompositeDirty(0);
    }

    public void setClosedConsumerActive(boolean bl) {
        this.consumeTurnEvents = bl;
    }

    public void showScaleLine(boolean bl) {
        this.showScaleLine = bl;
    }

    public void setVisibility(int n) {
        this.visibilityType = n;
    }

    public int getVisibility() {
        return this.visibilityType;
    }

    public void setClosedConsumer(boolean bl) {
        this.closedConsumer = bl;
    }

    public boolean isClosedConsumer() {
        return this.closedConsumer;
    }

    public boolean isSelected() {
        return this.consumeTurnEvents;
    }

    public void setItemID(int n) {
        this.itemID = n;
    }

    public int getItemID() {
        return this.itemID;
    }

    public void itemFocused(int n) {
    }

    public void setEventBehaviour(int n) {
        this.eventBehaviour = n;
    }
}

