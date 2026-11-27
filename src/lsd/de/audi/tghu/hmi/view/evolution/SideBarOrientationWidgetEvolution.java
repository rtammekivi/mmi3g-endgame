/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view.evolution;

import de.audi.atip.hmi.event.KeyEvent;
import de.audi.atip.hmi.event.ModelUpdateEvent;
import de.audi.atip.hmi.modelaccess.ChoiceModelGUI;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.tghu.hmi.view.AbstractSideBarMenuWidget;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.HWGManager;
import de.audi.tghu.hmi.view.RedrawContext;
import de.audi.tghu.hmi.view.SideBarItem;
import fi.hybrid.a2dg.Graphics2D;
import fi.hybrid.a2dg.Path;
import fi.hybrid.a2dg.Transform;
import fi.hybrid.hwg.Bitmap;
import fi.hybrid.hwg.Font;
import fi.hybrid.hwg.Resource;
import fi.hybrid.hwg.TextElement;

public class SideBarOrientationWidgetEvolution
extends AbstractWidget
implements SideBarItem {
    private static final String NORTH = "N";
    private static final float CIRCLE_DIAMETER = 42.0f;
    private static final int CIRCLE_CENTER_OFFSET = 32;
    private static Path compassPath;
    private static Path arrowPath;
    private int orientation = 0;
    private int visibilityType = 2;
    private Bitmap compassTexture = null;
    private TextElement northTextElement = null;
    private int itemID = 0;

    public SideBarOrientationWidgetEvolution() {
        this.role |= 0x800;
    }

    public SideBarOrientationWidgetEvolution(int n, int n2, int n3, int n4) {
        this();
        this.setBounds(n, n2, n3, n4);
    }

    protected int getCompositeCount() {
        return 1;
    }

    public void connected(HMITerminalImpl hMITerminalImpl, AbstractScreenFactory abstractScreenFactory, boolean bl) {
        this.initializePaths();
        if (this.model != null) {
            this.updateValue(this.model.getModelType());
        }
        this.setCompositesDirty(true);
        super.connected(hMITerminalImpl, abstractScreenFactory, bl);
    }

    public void disconnecting() {
        this.freeComposites();
        HWGManager hWGManager = this.terminal.getHWGManager();
        if (this.compassTexture != null) {
            hWGManager.destroyDrawable(this.compassTexture);
            this.compassTexture = null;
        }
        if (this.northTextElement != null) {
            hWGManager.destroyDrawable(this.northTextElement);
            this.northTextElement = null;
        }
        this.propagateDisconnecting();
    }

    public int getRightEdge() {
        return 0;
    }

    private void initializePaths() {
        if (arrowPath == null) {
            arrowPath = new Path(4, 6);
            float[] fArray = new float[]{0.4f, -30.5f, 6.0f, -18.0f, 4.0f, -17.5f, -4.0f, -17.5f, -6.0f, -18.0f, -0.4f, -30.5f};
            arrowPath.appendPolygon(fArray, false);
        }
        if (compassPath == null) {
            compassPath = new Path(12, 28);
            compassPath.appendEllipse(0.0f, 0.0f, 42.0f, 42.0f);
            compassPath.appendLine(0.0f, -18.0f, 0.0f, -10.5f);
            compassPath.appendLine(-29.5f, 0.0f, -18.5f, 0.0f);
            compassPath.appendLine(0.0f, 18.5f, 0.0f, 29.5f);
            compassPath.appendLine(18.5f, 0.0f, 29.5f, 0.0f);
        }
    }

    public void render(RedrawContext redrawContext) {
        if (this.compositeDirty[0]) {
            this.compositeID = redrawContext.getCompositeID();
            HWGManager hWGManager = this.terminal.getHWGManager();
            if (this.composites[0] == null) {
                this.composites[0] = hWGManager.getComposite(64, 64);
                this.composites[0].setPosition(this.x, this.y);
                hWGManager.addDrawable(this.composites[0], 30, this.compositeID);
            }
            if (this.compassTexture == null) {
                this.compassTexture = hWGManager.getBitmap(1, 64, 64);
                this.composites[0].addDrawable(this.compassTexture, 0);
                Graphics2D graphics2D = Graphics2D.getInstance();
                graphics2D.bindTarget(this.compassTexture);
                graphics2D.clear(0);
                Transform transform = graphics2D.getTransform();
                transform.translate(32.0f, 32.0f);
                graphics2D.setStroke(RedrawContext.whitePaint);
                graphics2D.setStrokeWidth(2.0f);
                graphics2D.strokePath(compassPath);
                graphics2D.setStroke(RedrawContext.whitePaint);
                graphics2D.setFill(RedrawContext.whitePaint);
                graphics2D.setStrokeWidth(1.0f);
                graphics2D.fillAndStrokePath(arrowPath);
                graphics2D.getTransform().setIdentity();
                graphics2D.releaseTarget();
            }
            int n = this.getCurrentVisState();
            if (this.northTextElement == null) {
                Font font = redrawContext.getCurrentFont();
                this.northTextElement = hWGManager.getTextElement(font, NORTH, redrawContext.getColor(n));
                int n2 = 32 - this.northTextElement.getWidth() / 2;
                int n3 = 32 + (font).getAscent() / 2 - 2;
                this.northTextElement.setPosition(n2, n3);
                this.composites[0].addDrawable(this.northTextElement, 0);
            } else {
                this.northTextElement.setColor(redrawContext.getColor(n));
            }
            this.compassTexture.setModulateColor(redrawContext.getColor(n));
            this.compassTexture.setRotation(-this.orientation, 32, 32);
        }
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
            case 2: {
                this.setStatus(modelUpdateEvent.getClientData1());
                break;
            }
            default:
        }
    }

    protected void updateValue(int n) {
        if (this.model != null) {
            if (n == 2) {
                this.orientation = ((ChoiceModelGUI)this.model).getValue();
            }
            this.setCompositeDirty(0);
        }
    }

    public void keyPressed(KeyEvent keyEvent) {
        if (!keyEvent.isConsumed() && keyEvent.getKeyCode() == 17 && this.hasState(36)) {
            keyEvent.consume();
            if (this.model != null && this.model.getModelType() == 2) {
                ChoiceModelGUI choiceModelGUI = (ChoiceModelGUI)this.model;
                choiceModelGUI.keyPressed();
                choiceModelGUI.keyTyped();
            }
        }
    }

    public void keyReleased(KeyEvent keyEvent) {
        if (((AbstractSideBarMenuWidget)this.parent).getOpenCloseBehavior() == 5) {
            this.keyPressed(keyEvent);
        }
    }

    public void setVisible(boolean bl) {
        super.setVisible(bl);
        if (this.composites[0] != null) {
            if (bl) {
                this.terminal.getHWGManager().addDrawable(this.composites[0], 30, this.compositeID);
                this.setCompositeDirty(0);
            } else {
                this.terminal.getHWGManager().releaseDrawable(this.composites[0], this.compositeID);
            }
        }
    }

    public void setActive(boolean bl) {
        super.setActive(bl);
        if (this.hasState(3)) {
            this.setCompositeDirty(0);
        }
    }

    public void setOnScreen(boolean bl) {
        super.setOnScreen(bl);
    }

    public void setVisibility(int n) {
        this.visibilityType = n;
    }

    public int getVisibility() {
        return this.visibilityType;
    }

    public void setClosedConsumerActive(boolean bl) {
    }

    public void setClosedConsumer(boolean bl) {
    }

    public boolean isClosedConsumer() {
        return false;
    }

    public boolean isSelected() {
        return false;
    }

    public void setItemID(int n) {
        this.itemID = n;
    }

    public int getItemID() {
        return this.itemID;
    }

    public void itemFocused(int n) {
    }
}

