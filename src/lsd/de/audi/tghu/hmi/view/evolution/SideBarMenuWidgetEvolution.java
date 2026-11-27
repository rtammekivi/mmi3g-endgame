/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view.evolution;

import de.audi.atip.hmi.event.JoystickEvent;
import de.audi.atip.hmi.event.KeyEvent;
import de.audi.atip.hmi.event.ModelUpdateEvent;
import de.audi.atip.hmi.event.TimerSyncer;
import de.audi.atip.hmi.event.WheelButtonEvent;
import de.audi.atip.hmi.modelaccess.ChoiceModelGUI;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.atip.hmi.view.AnimationListener;
import de.audi.atip.timer.Timer;
import de.audi.atip.timer.TimerListener;
import de.audi.tghu.hmi.view.AbstractSideBarMenuWidget;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.Animation;
import de.audi.tghu.hmi.view.DropShadowRenderer;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.HWGManager;
import de.audi.tghu.hmi.view.RedrawContext;
import de.audi.tghu.hmi.view.SideBarItem;
import fi.hybrid.a2dg.Graphics2D;
import fi.hybrid.a2dg.Path;
import fi.hybrid.hwg.Bitmap;
import fi.hybrid.hwg.Composite;
import fi.hybrid.a2dg.Paint;
import fi.hybrid.hwg.Drawable;

public class SideBarMenuWidgetEvolution
extends AbstractSideBarMenuWidget
implements AnimationListener,
TimerListener {
    private static final int COMPOSITE_BACKGROUND = 0;
    private static final int BACKGROUND_TEXTURE = 1;
    private static final int BACKGROUND_TEXTURE_2 = 2;
    private static final int BACKGROUND_TEXTURE_1_X = 56;
    private static final int BACKGROUND_TEXTURE_1_WIDTH = 99;
    private static final int BACKGROUND_TEXTURE_2_WIDTH = 56;
    private static final int SEPARATOR_X = 47;
    private Path pathTopBottom = null;
    private Path pathLeftBorderClosed = null;
    private static byte[] leftBorderOpenedCmds = null;
    private float[] leftBorderOpenedPoly = null;
    protected Path pathLeftBorderOpened = null;
    private Bitmap backgroundTexture1 = null;
    private Bitmap backgroundTexture2 = null;
    private Bitmap separatorTexture = null;
    private DropShadowRenderer dropShadow = null;
    private Path separatorPath = null;
    private Animation openAnimation = null;
    private static final int ANIMATION_MORPHING_VALUE_OPENED = 590;
    private static final int ANIMATION_MORPHING_VALUE_CLOSED = 1500;
    private static final int ANIMATION_SLIDING_VALUE_OPENED = 645;
    private static final int ANIMATION_SLIDING_VALUE_CLOSED = 800;
    private static final int OPENING = 1;
    private static final int NOT_RUNNING = 0;
    private static final int CLOSING = -1;
    private int animationStatus = 0;
    private boolean animationDirectionOpening = true;
    private Composite[] separatorCompositesOpen = null;
    private Composite[] separatorCompositesClosed = null;
    private boolean[] separatorCompositesOpenDirty = null;
    private boolean[] separatorCompositesClosedDirty = null;
    private int selectedPosition = -1;
    private int parentCompositeID = 0;
    private boolean isConnected = false;
    private static final long TIME_LONG_PRESS = 600L;
    private Timer longPressTimer = null;
    private boolean longPressReceived = false;

    public SideBarMenuWidgetEvolution() {
        this.role |= 0x1000;
    }

    public SideBarMenuWidgetEvolution(int n, int n2, int n3, int n4) {
        this();
        this.setBounds(n, n2, n3, n4);
    }

    protected int getCompositeCount() {
        return 3;
    }

    public void connected(HMITerminalImpl hMITerminalImpl, AbstractScreenFactory abstractScreenFactory, boolean bl) {
        this.isConnected = true;
        this.initializePaths();
        super.connected(hMITerminalImpl, abstractScreenFactory, bl);
        this.selectedPosition = -1;
        if (this.openItems != null) {
            for (int i = 0; i < this.openItems.length; ++i) {
                if (this.openItems[i].isSelected()) {
                    this.selectedPosition = i;
                    break;
                }
            }
        }
        this.longPressTimer = new Timer(600L, true, new TimerSyncer(this));
        this.setCompositesDirty(true);
        this.notifyFocusedLine();
        AbstractWidget.logChannel.log(1000000, "SideBarMenuWidgetEvolution#connected visibile: %1", this.isVisible());
    }

    private void initializePaths() {
        if (this.pathTopBottom == null) {
            this.pathTopBottom = new Path(4, 8);
            this.pathTopBottom.appendLine(0.0f, 1.0f, 99.0f, 1.0f);
            this.pathTopBottom.appendLine(0.0f, (float)this.height - 1.0f, 99.0f, (float)this.height - 1.0f);
        }
        byte[] byArray = new byte[]{2, 20, 8, 20};
        float[] fArray = new float[13];
        fArray[0] = 56.0f;
        fArray[1] = (float)this.height - 1.0f;
        fArray[2] = 8.0f;
        fArray[3] = 8.0f;
        fArray[4] = 90.0f;
        fArray[5] = 48.0f;
        fArray[6] = (float)this.height - 9.0f;
        fArray[7] = 9.0f;
        fArray[8] = 8.0f;
        fArray[9] = 8.0f;
        fArray[10] = 90.0f;
        fArray[11] = 56.0f;
        fArray[12] = 1.0f;
        if (this.pathLeftBorderClosed == null) {
            this.pathLeftBorderClosed = new Path(4, 13);
            this.pathLeftBorderClosed.append(byArray, fArray);
        }
        if (leftBorderOpenedCmds == null) {
            leftBorderOpenedCmds = new byte[]{2, 20, 20, 20};
        }
        if (this.leftBorderOpenedPoly == null) {
            this.leftBorderOpenedPoly = new float[17];
            this.leftBorderOpenedPoly[0] = 56.0f;
            this.leftBorderOpenedPoly[1] = (float)this.height - 1.0f;
            this.leftBorderOpenedPoly[2] = 7.0f;
            this.leftBorderOpenedPoly[3] = 5.0f;
            this.leftBorderOpenedPoly[4] = 0.0f;
            this.leftBorderOpenedPoly[5] = 51.0f;
            this.leftBorderOpenedPoly[6] = (float)this.height - 5.0f;
            this.leftBorderOpenedPoly[7] = 590.0f;
            this.leftBorderOpenedPoly[8] = 590.0f;
            this.leftBorderOpenedPoly[9] = 0.0f;
            this.leftBorderOpenedPoly[10] = 51.0f;
            this.leftBorderOpenedPoly[11] = 4.0f;
            this.leftBorderOpenedPoly[12] = 7.0f;
            this.leftBorderOpenedPoly[13] = 5.0f;
            this.leftBorderOpenedPoly[14] = 0.0f;
            this.leftBorderOpenedPoly[15] = 56.0f;
            this.leftBorderOpenedPoly[16] = 1.0f;
        }
        if (this.pathLeftBorderOpened == null) {
            this.pathLeftBorderOpened = new Path(4, 17);
            this.pathLeftBorderOpened.append(leftBorderOpenedCmds, this.leftBorderOpenedPoly);
        }
    }

    public void disconnecting() {
        this.freeComposites();
        HWGManager hWGManager = this.terminal.getHWGManager();
        if (this.separatorTexture != null) {
            hWGManager.destroyDrawable(this.separatorTexture);
            this.separatorTexture = null;
        }
        if (this.backgroundTexture1 != null) {
            hWGManager.destroyDrawable(this.backgroundTexture1);
            this.backgroundTexture1 = null;
        }
        if (this.backgroundTexture2 != null) {
            hWGManager.destroyDrawable(this.backgroundTexture2);
            this.backgroundTexture2 = null;
        }
        if (this.dropShadow != null) {
            DropShadowRenderer.releaseDropShadow(this.dropShadow);
            this.dropShadow = null;
        }
        if (this.openAnimation != null) {
            this.terminal.getAnimationController().releaseAnimation(this.openAnimation);
            this.openAnimation = null;
        }
        if (this.separatorPath != null) {
            this.separatorPath.dispose();
            this.separatorPath = null;
        }
        if (this.pathLeftBorderOpened != null) {
            this.pathLeftBorderOpened.dispose();
            this.pathLeftBorderOpened = null;
        }
        if (this.pathLeftBorderClosed != null) {
            this.pathLeftBorderClosed.dispose();
            this.pathLeftBorderClosed = null;
        }
        if (this.pathTopBottom != null) {
            this.pathTopBottom.dispose();
            this.pathTopBottom = null;
        }
        this.selectedPosition = -1;
        this.previousFocusedPosition = -1;
        this.isConnected = false;
        this.propagateDisconnecting();
    }

    protected void freeComposites() {
        final HWGManager hwgManager = super.terminal.getHWGManager();
        if (super.composites[0] != null) {
            hwgManager.deRegisterContainerComposite(this.parentCompositeID, super.compositeID);
            super.composites[0].clearDrawables();
            hwgManager.destroyDrawable(super.composites[0]);
            super.composites[0] = null;
        }
        super.freeComposites();
        if (this.separatorCompositesOpen != null) {
            for (int i = 0; i < this.separatorCompositesOpen.length; ++i) {
                if (this.separatorCompositesOpen[i] != null) {
                    this.separatorCompositesOpen[i].clearDrawables();
                    hwgManager.destroyDrawable(this.separatorCompositesOpen[i]);
                    this.separatorCompositesOpen[i] = null;
                }
            }
        }
        if (this.separatorCompositesClosed != null) {
            for (int j = 0; j < this.separatorCompositesClosed.length; ++j) {
                if (this.separatorCompositesClosed[j] != null) {
                    this.separatorCompositesClosed[j].clearDrawables();
                    hwgManager.destroyDrawable(this.separatorCompositesClosed[j]);
                    this.separatorCompositesClosed[j] = null;
                }
            }
        }
    }

    public void render(RedrawContext redrawContext) {
        HWGManager hWGManager;
        this.parentCompositeID = redrawContext.getCompositeID();
        if (this.compositeDirty[0] && this.composites[0] == null) {
            hWGManager = this.terminal.getHWGManager();
            this.composites[0] = hWGManager.getComposite(this.width, this.height);
            this.composites[0].setPosition(this.x, this.y);
            this.compositeID = hWGManager.registerContainerComposite(this.parentCompositeID, this.composites[0], 40);
        }
        if (this.compositeDirty[1]) {
            hWGManager = this.terminal.getHWGManager();
            if (this.composites[1] == null) {
                this.composites[1] = hWGManager.getComposite(this.width, this.height);
                this.composites[0].addDrawable(this.composites[1], 40);
            }
            if (this.backgroundTexture1 == null) {
                this.backgroundTexture1 = hWGManager.getBitmap(1, 2, this.height);
                this.backgroundTexture1.setScale(this.width - 56, 1.0f);
                this.backgroundTexture1.setPosition(56, 0);
                this.composites[1].addDrawable(this.backgroundTexture1, 0);
                Graphics2D graphics2D = Graphics2D.getInstance();
                graphics2D.bindTarget(this.backgroundTexture1);
                graphics2D.clear(RedrawContext.PAINT_SHADE.getColor());
                graphics2D.setStroke(redrawContext.getPaint(1));
                graphics2D.setStrokeWidth(2.0f);
                graphics2D.strokePath(this.pathTopBottom);
                graphics2D.releaseTarget();
            }
        }
        if (this.opened) {
            this.renderOpened(redrawContext);
        } else {
            this.renderClosed(redrawContext);
        }
    }

    private void renderClosed(RedrawContext redrawContext) {
        switch (this.openAnimationStyle) {
            case 0: {
                this.renderAngledShape(redrawContext);
                break;
            }
            case 1: {
                this.renderRoundedShape(redrawContext);
                break;
            }
            default: {
                AbstractWidget.logChannel.log(10000000, "SideBarMenuWidgetEvolution#renderClosed unsupported animationStyle: %1", (long)this.openAnimationStyle);
            }
        }
        if (this.separatorCompositesClosed != null) {
            for (int i = 0; i < this.separatorCompositesClosed.length; ++i) {
                if (this.separatorCompositesClosedDirty[i]) {
                    this.renderSeparator(redrawContext, this.separatorCompositesClosed, i);
                    this.separatorCompositesClosed[i].setPosition(47, this.closedSeparatorPositions[i]);
                }
            }
        }
        if (this.dropShadow == null) {
            this.dropShadow = DropShadowRenderer.getDropShadow(0, this.terminal, this.x + 48, this.y, this.width, this.height, 10);
        } else {
            this.dropShadow.setParameters(0, this.terminal, this.x + 48, this.y, this.width, this.height, 10);
        }
        if (!this.dropShadow.isShown()) {
            this.dropShadow.show(this.parentCompositeID);
        }
    }

    private void renderOpened(RedrawContext redrawContext) {
        switch (this.openAnimationStyle) {
            case 0: {
                this.renderRoundedShape(redrawContext);
                break;
            }
            case 1: {
                this.renderRoundedShape(redrawContext);
                break;
            }
            default: {
                AbstractWidget.logChannel.log(10000000, "SideBarMenuWidgetEvolution#renderOpened unsupported animationStyle: %1", (long)this.openAnimationStyle);
            }
        }
        if (this.separatorCompositesOpen != null) {
            for (int i = 0; i < this.separatorCompositesOpen.length; ++i) {
                if (this.separatorCompositesOpenDirty[i]) {
                    this.renderSeparator(redrawContext, this.separatorCompositesOpen, i);
                    this.separatorCompositesOpen[i].setPosition(47, this.openSeparatorPositions[i]);
                }
            }
        }
        if (this.dropShadow == null) {
            this.dropShadow = DropShadowRenderer.getDropShadow(0, this.terminal, this.x + 50, this.y, this.width, this.height, 10);
        } else {
            this.dropShadow.setParameters(0, this.terminal, this.x + 50, this.y, this.width, this.height, 10);
        }
        if (!this.dropShadow.isShown()) {
            this.dropShadow.show(this.parentCompositeID);
        }
    }

    private void renderRoundedShape(RedrawContext redrawContext) {
        if (this.compositeDirty[2]) {
            Graphics2D graphics2D = Graphics2D.getInstance();
            if (this.backgroundTexture2 == null) {
                HWGManager hWGManager = this.terminal.getHWGManager();
                this.backgroundTexture2 = hWGManager.getBitmap(1, 56, this.height);
                this.composites[1].addDrawable(this.backgroundTexture2, 40);
            }
            graphics2D.bindTarget(this.backgroundTexture2);
            graphics2D.clear(0);
            graphics2D.setStrokeWidth(2.0f);
            graphics2D.setStroke(redrawContext.getPaint(1));
            graphics2D.setFill(RedrawContext.PAINT_SHADE);
            graphics2D.fillAndStrokePath(this.pathLeftBorderOpened);
            graphics2D.releaseTarget();
        }
    }

    private void renderAngledShape(RedrawContext redrawContext) {
        if (this.compositeDirty[2]) {
            Graphics2D graphics2D = Graphics2D.getInstance();
            if (this.backgroundTexture2 == null) {
                HWGManager hWGManager = this.terminal.getHWGManager();
                this.backgroundTexture2 = hWGManager.getBitmap(1, 56, this.height);
                this.composites[1].addDrawable(this.backgroundTexture2, 40);
            }
            graphics2D.bindTarget(this.backgroundTexture2);
            graphics2D.clear(0);
            graphics2D.setStrokeWidth(2.0f);
            graphics2D.setStroke(redrawContext.getPaint(1));
            graphics2D.setFill(RedrawContext.PAINT_SHADE);
            graphics2D.fillAndStrokePath(this.pathLeftBorderClosed);
            graphics2D.releaseTarget();
        }
    }

    private void renderSeparator(RedrawContext redrawContext, Composite[] compositeArray, int n) {
        HWGManager hWGManager = this.terminal.getHWGManager();
        int n2 = this.width - 47;
        if (this.separatorTexture == null) {
            this.separatorTexture = hWGManager.getBitmap(1, n2, 1);
            if (this.separatorPath == null) {
                this.separatorPath = new Path(2, 4);
                this.separatorPath.appendLine(0.5f, 0.5f, n2, 0.5f);
            }
            Graphics2D graphics2D = Graphics2D.getInstance();
            graphics2D.bindTarget(this.separatorTexture);
            graphics2D.clear(0);
            graphics2D.setStrokeWidth(1.0f);
            graphics2D.setStroke(redrawContext.getPaint(1));
            graphics2D.strokePath(this.separatorPath);
            graphics2D.releaseTarget();
        }
        if (compositeArray[n] == null) {
            compositeArray[n] = hWGManager.getComposite(n2, 1);
            compositeArray[n].addDrawable(this.separatorTexture, 0);
            this.composites[0].addDrawable(compositeArray[n], 39);
        }
    }

    public void animationFinished(int n) {
        switch (n) {
            case 14: {
                SideBarItem sideBarItem;
                if (this.cursorMode == 3 && this.selectedPosition != -1 && (sideBarItem = this.getItem(this.focusedPosition)) != null) {
                    sideBarItem.setActive(true);
                }
                this.notifyFocusedLine();
                break;
            }
            case 2: {
                if (this.animationDirectionOpening) {
                    this.barOpened();
                    if (this.model != null) {
                        ((ChoiceModelGUI)this.model).itemSelected(1, this.terminal.getTerminalID());
                    }
                    for (int i = 0; i < this.openItems.length; ++i) {
                        if (this.openItems[i] != null) {
                            ((AbstractWidget)((Object)this.openItems[i])).setOpacity(1.0f);
                        }
                    }
                } else {
                    this.barClosed();
                    if (this.model != null) {
                        ((ChoiceModelGUI)this.model).itemSelected(0, this.terminal.getTerminalID());
                    }
                    for (int i = 0; i < this.closedItems.length; ++i) {
                        if (this.closedItems[i] != null) {
                            ((AbstractWidget)((Object)this.closedItems[i])).setOpacity(1.0f);
                        }
                    }
                }
                this.animationStatus = 0;
                break;
            }
            case 17: {
                if (this.animationDirectionOpening) {
                    this.barOpened();
                    if (this.model != null) {
                        ((ChoiceModelGUI)this.model).itemSelected(1, this.terminal.getTerminalID());
                    }
                    for (int i = 0; i < this.openItems.length; ++i) {
                        if (this.openItems[i] != null) {
                            ((AbstractWidget)((Object)this.openItems[i])).setOpacity(1.0f);
                        }
                    }
                } else {
                    this.barClosed();
                    if (this.model != null) {
                        ((ChoiceModelGUI)this.model).itemSelected(0, this.terminal.getTerminalID());
                    }
                    for (int i = 0; i < this.closedItems.length; ++i) {
                        if (this.closedItems[i] != null) {
                            ((AbstractWidget)((Object)this.closedItems[i])).setOpacity(1.0f);
                        }
                    }
                }
                this.animationStatus = 0;
                break;
            }
            default: {
                AbstractWidget.logChannel.log(100000, "SideBarMenuWidgetEvolution#animationFinished unknown animation type: %1", (long)n);
            }
        }
    }

    private void notifyFocusedLine() {
        final SideBarItem item = this.getItem(super.focusedPosition);
        if (super.previousFocusedPosition >= 0) {
            final SideBarItem item2 = this.getItem(super.previousFocusedPosition);
            if (item2 != null && item != item2) {
                item2.itemFocused(-1);
            }
        }
        if (item != null) {
            item.itemFocused(super.focusedPosition);
        }
        super.previousFocusedPosition = super.focusedPosition;
    }

    protected void openStateValues() {
        this.leftBorderOpenedPoly[7] = 590.0f;
        this.leftBorderOpenedPoly[8] = 590.0f;
        this.setCompositeDirty(2);
        switch (this.openAnimationStyle) {
            case 0: {
                break;
            }
            case 1: {
                this.x = 645;
                break;
            }
            default: {
                AbstractWidget.logChannel.log(10000000, "SideBarMenuWidgetEvolution#closedState unsupported animationStyle: %1", (long)this.openAnimationStyle);
            }
        }
    }

    protected void closedStateValues() {
        this.setCompositeDirty(2);
        switch (this.openAnimationStyle) {
            case 0: {
                break;
            }
            case 1: {
                this.leftBorderOpenedPoly[7] = 590.0f;
                this.leftBorderOpenedPoly[8] = 590.0f;
                this.x = 800;
                break;
            }
            default: {
                AbstractWidget.logChannel.log(10000000, "SideBarMenuWidgetEvolution#closedState unsupported animationStyle: %1", (long)this.openAnimationStyle);
            }
        }
    }

    public void animate(int n, float f) {
        switch (n) {
            case 1: {
                break;
            }
            case 2: {
                this.setCompositeDirty(2);
                this.leftBorderOpenedPoly[7] = f;
                this.leftBorderOpenedPoly[8] = f;
                this.pathLeftBorderOpened.modify(2, 1, this.leftBorderOpenedPoly, 7);
                float f2 = 0.0f;
                float f3 = 0.0f;
                float f4 = this.openAnimation.getProgress();
                if (this.animationStatus == 1) {
                    if (this.animationDirectionOpening) {
                        f2 = f4;
                        f3 = 1.0f - f4;
                    } else {
                        f3 = f4;
                        f2 = 1.0f - f4;
                    }
                } else if (this.animationStatus == -1) {
                    if (this.animationDirectionOpening) {
                        f2 = f4;
                        f3 = 1.0f - f4;
                    } else {
                        f3 = f4;
                        f2 = 1.0f - f4;
                    }
                } else {
                    AbstractWidget.logChannel.log(100000, "SideBarMenuWidgetEvolution#animate animate called, but animationStatus is not defined. animationStatus: %1", (long)this.animationStatus);
                    return;
                }
                for (int n2 = 0; n2 < this.openItems.length; ++n2) {
                    if (!(this.openItems[n2] == null || this.openItems[n2].getVisibility() == 0)) {
                        this.openItems[n2].setOpacity(f2);
                    }
                }
                for (int n2 = 0; n2 < this.closedItems.length; ++n2) {
                    if (!(this.closedItems[n2] == null || this.closedItems[n2].getVisibility() == 0)) {
                        this.closedItems[n2].setOpacity(f3);
                    }
                }
                if (this.fadeOpenSeparatorPosition != null && this.separatorCompositesOpen != null) {
                    for (int n2 = 0; n2 < this.separatorCompositesOpen.length; ++n2) {
                        if (!(!this.fadeOpenSeparatorPosition[n2] || this.separatorCompositesOpen[n2] == null)) {
                            this.separatorCompositesOpen[n2].setOpacity(f2);
                        }
                    }
                }
                if (!(this.fadeClosedSeparatorPosition == null || this.separatorCompositesClosed == null)) {
                    for (int n2 = 0; n2 < this.separatorCompositesClosed.length; ++n2) {
                        if (!(!this.fadeClosedSeparatorPosition[n2] || this.separatorCompositesClosed[n2] == null)) {
                            this.separatorCompositesClosed[n2].setOpacity(f3);
                        }
                    }
                }
                break;
            }
            case 17: {
                this.composites[0].setPosition((int)f, this.y);
                if (this.dropShadow != null) {
                    this.dropShadow.setParameters(0, this.terminal, (int)f + 50, this.y, this.width, this.height, 10);
                    this.dropShadow.show(this.parentCompositeID);
                }
                break;
            }
            default:
        }
    }

    public void keyPressed(KeyEvent keyEvent) {
        if (!keyEvent.isConsumed() && this.hasState(37)) {
            switch (this.openCloseBehavior) {
                case 0: 
                case 4: {
                    if (this.animationRunning()) {
                        keyEvent.consume();
                        this.checkAnimationDirection(keyEvent.getKeyCode() == 17);
                    } else if (keyEvent.getKeyCode() == 17) {
                        if (this.opened) {
                            SideBarItem sideBarItem2 = this.getItem(this.focusedPosition);
                            if (sideBarItem2 != null) {
                                sideBarItem2.keyPressed(keyEvent);
                            }
                        } else {
                            keyEvent.consume();
                            this.startOpeningBar();
                        }
                    } else if (keyEvent.getKeyCode() == 15 && this.opened) {
                        SideBarItem sideBarItem;
                        if (this.selectedPosition != -1 && (sideBarItem = this.getItem(this.selectedPosition)) != null) {
                            sideBarItem.keyPressed(keyEvent);
                        }
                        if (!keyEvent.isConsumed()) {
                            keyEvent.consume();
                            this.startClosingBar();
                        }
                    }
                    break;
                }
                case 1: {
                    if (this.animationRunning() && this.animationDirectionOpening) {
                        keyEvent.consume();
                    } else if (this.opened) {
                        SideBarItem sideBarItem = this.getItem(this.focusedPosition);
                        if (sideBarItem != null) {
                            sideBarItem.keyPressed(keyEvent);
                        }
                    }
                    break;
                }
                case 5: {
                    if (this.animationRunning() && this.animationDirectionOpening) {
                        keyEvent.consume();
                    } else if (this.opened && keyEvent.getKeyCode() == 17 && !this.longPressTimer.isRunning()) {
                        this.longPressTimer.restart();
                        this.longPressReceived = false;
                    }
                    break;
                }
                case 3:
                    SideBarItem sideBarItem3 = this.getItem(this.focusedPosition);
                    if (sideBarItem3 != null) {
                        sideBarItem3.keyPressed(keyEvent);
                    }
                    break;
                case 2: {
                    if (this.model != null && keyEvent.getKeyCode() == 17) {
                        keyEvent.consume();
                        ChoiceModelGUI choiceModelGUI = (ChoiceModelGUI)this.model;
                        choiceModelGUI.keyPressed();
                        choiceModelGUI.keyTyped();
                    }
                    break;
                }
                default: {
                    AbstractWidget.logChannel.log(10000, "SideBarMenuWidgetEvolution#keyPressed event not consumed by widget, unknown openCloseBehavior: %1", (long)this.openCloseBehavior);
                }
            }
        }
    }

    private void checkAnimationDirection(boolean bl) {
        if (bl) {
            this.animationDirectionOpening = true;
            if (this.openAnimationStyle == 0) {
                this.openAnimation.setTarget(590.0f);
            } else if (this.openAnimationStyle == 1) {
                this.openAnimation.setTarget(645.0f);
            } else {
                AbstractWidget.logChannel.log(10000, "SideBarMenuWidgetEvolution#checkAnimationDirection unknown openAnimationStyle: %1", (long)this.openAnimationStyle);
            }
        } else {
            this.animationDirectionOpening = false;
            if (this.openAnimationStyle == 0) {
                this.openAnimation.setTarget(1500.0f);
            } else if (this.openAnimationStyle == 1) {
                this.openAnimation.setTarget(800.0f);
            } else {
                AbstractWidget.logChannel.log(10000, "SideBarMenuWidgetEvolution#checkAnimationDirection unknown openAnimationStyle: %1", (long)this.openAnimationStyle);
            }
        }
    }

    public void keyMoved(JoystickEvent joystickEvent) {
        if (!joystickEvent.isConsumed() && this.model != null && this.hasState(37) && this.openCloseBehavior != 1) {
            switch (joystickEvent.getDirection()) {
                case 2: {
                    joystickEvent.consume();
                    ((ChoiceModelGUI)this.model).joyN();
                    break;
                }
                case 1: {
                    joystickEvent.consume();
                    ((ChoiceModelGUI)this.model).joyNW();
                    break;
                }
                case 8: {
                    joystickEvent.consume();
                    ((ChoiceModelGUI)this.model).joyW();
                    break;
                }
                case 7: {
                    joystickEvent.consume();
                    ((ChoiceModelGUI)this.model).joySW();
                    break;
                }
                case 6: {
                    joystickEvent.consume();
                    ((ChoiceModelGUI)this.model).joyS();
                    break;
                }
                case 5: {
                    joystickEvent.consume();
                    ((ChoiceModelGUI)this.model).joySE();
                    break;
                }
                case 4: {
                    joystickEvent.consume();
                    ((ChoiceModelGUI)this.model).joyE();
                    break;
                }
                case 3: {
                    joystickEvent.consume();
                    ((ChoiceModelGUI)this.model).joyNE();
                    break;
                }
                case 0: {
                    joystickEvent.consume();
                    ((ChoiceModelGUI)this.model).joyIdle();
                    break;
                }
                default: {
                    AbstractWidget.logChannel.log(1000000, "SideBarMenuWidgetEvolution#keyMoved event not consumed by widget: %1", (long)joystickEvent.getKeyCode());
                }
            }
        }
    }

    private void startClosingBar() {
        this.showClosedItems();
        if (this.openAnimation == null) {
            this.openAnimation = this.terminal.getAnimationController().getAnimation();
            this.openAnimation.addListener(this);
        }
        if (this.cursorBar != null) {
            this.cursorBar.showCursor(false);
        }
        this.animationDirectionOpening = false;
        this.animationStatus = -1;
        if (this.separatorCompositesClosed != null) {
            for (int i = 0; i < this.separatorCompositesClosed.length; ++i) {
                this.separatorCompositesClosedDirty[i] = true;
            }
        }
        if (this.openAnimationStyle == 0) {
            this.openAnimation.startDynamicAnimation(590.0f, 1500.0f, 2, false, this);
        } else if (this.openAnimationStyle == 1) {
            this.openAnimation.startDynamicAnimation(645.0f, 800.0f, 17, false, this);
        }
    }

    private void startOpeningBar() {
        this.opened = true;
        this.showOpenedItems();
        if (this.openAnimation == null) {
            this.openAnimation = this.terminal.getAnimationController().getAnimation();
            this.openAnimation.addListener(this);
        }
        this.animationDirectionOpening = true;
        this.animationStatus = 1;
        if (this.separatorCompositesOpenDirty != null) {
            for (int i = 0; i < this.separatorCompositesOpenDirty.length; ++i) {
                this.separatorCompositesOpenDirty[i] = true;
            }
        }
        if (this.openAnimationStyle == 0) {
            this.openAnimation.startDynamicAnimation(1500.0f, 590.0f, 2, false, this);
        } else if (this.openAnimationStyle == 1) {
            this.openAnimation.startDynamicAnimation(800.0f, 645.0f, 17, false, this);
        }
    }

    public void keyReleased(final KeyEvent keyEvent) {
        if (super.openCloseBehavior == 5) {
            if (!keyEvent.isConsumed() && this.hasState(37)) {
                if (this.animationRunning() && this.animationDirectionOpening) {
                    keyEvent.consume();
                }
                else if (super.opened) {
                    this.longPressTimer.cancel();
                    if (this.longPressReceived) {
                        keyEvent.consume();
                        this.longPressReceived = false;
                        return;
                    }
                    if (keyEvent.getKeyCode() == 15) {
                        if (this.selectedPosition != -1) {
                            SideBarItem sideBarItem = this.getItem(this.selectedPosition);
                            if (super.redirectionSourceID != -1) {
                                sideBarItem = this.getItemByID(super.redirectionSourceID);
                            }
                            if (sideBarItem != null) {
                                sideBarItem.keyReleased(keyEvent);
                            }
                        }
                    }
                    else if (keyEvent.getKeyCode() == 17) {
                        final SideBarItem item = this.getItem(super.focusedPosition);
                        if (item != null) {
                            item.keyReleased(keyEvent);
                        }
                    }
                }
                else if (keyEvent.getKeyCode() == 17) {
                    keyEvent.consume();
                    final ChoiceModelGUI choiceModelGUI = (ChoiceModelGUI)super.model;
                    choiceModelGUI.keyPressed();
                    choiceModelGUI.keyTyped();
                }
            }
        }
        else {
            super.keyReleased(keyEvent);
        }
    }

    public void keyTurned(WheelButtonEvent wheelButtonEvent) {
        if (!wheelButtonEvent.isConsumed() && !this.animationRunning() && this.hasState(37)) {
            if (this.opened) {
                if (this.selectedPosition != -1) {
                    SideBarItem sideBarItem = this.getItem(this.selectedPosition);
                    if (this.redirectionSourceID != -1) {
                        sideBarItem = this.getItemByID(this.redirectionMapping[this.redirectionSourceID]);
                    }
                    if (sideBarItem != null) {
                        sideBarItem.keyTurned(wheelButtonEvent);
                    }
                }
                if (!wheelButtonEvent.isConsumed()) {
                    int n = wheelButtonEvent.getDirection();
                    int n2 = wheelButtonEvent.getClickCount();
                    SideBarItem sideBarItem = this.computeNewFocusedItem(n, n2);
                    if (this.cursorBar != null) {
                        if (sideBarItem != null && sideBarItem.isFocusable()) {
                            this.cursorBar.setPosition(this.focusedPosition, true);
                        } else {
                            this.focusedPosition = this.previousFocusedPosition;
                        }
                        wheelButtonEvent.consume();
                    }
                }
            } else if (this.closedConsumerItem != null) {
                this.closedConsumerItem.keyTurned(wheelButtonEvent);
            }
        }
    }

    private SideBarItem computeNewFocusedItem(final int n, final int n2) {
        SideBarItem sideBarItem = null;
        if (n == 1) {
            super.focusedPosition += n2;
            if (super.focusedPosition >= super.openItems.length) {
                super.focusedPosition = super.openItems.length - 1;
            }
            while (super.focusedPosition < super.openItems.length) {
                sideBarItem = this.getItem(super.focusedPosition);
                if (sideBarItem.isFocusable()) {
                    break;
                }
                ++super.focusedPosition;
            }
            if (super.focusedPosition == super.openItems.length) {
                super.focusedPosition = super.openItems.length - 1;
                while (super.focusedPosition >= 0) {
                    sideBarItem = this.getItem(super.focusedPosition);
                    if (sideBarItem.isFocusable()) {
                        break;
                    }
                    --super.focusedPosition;
                }
            }
        }
        else {
            super.focusedPosition -= n2;
            if (super.focusedPosition < 0) {
                super.focusedPosition = 0;
            }
            while (super.focusedPosition >= 0) {
                sideBarItem = this.getItem(super.focusedPosition);
                if (sideBarItem.isFocusable()) {
                    break;
                }
                --super.focusedPosition;
            }
            if (super.focusedPosition < 0) {
                super.focusedPosition = 0;
                while (super.focusedPosition < super.openItems.length) {
                    sideBarItem = this.getItem(super.focusedPosition);
                    if (sideBarItem.isFocusable()) {
                        break;
                    }
                    ++super.focusedPosition;
                }
            }
        }
        if (sideBarItem != null && sideBarItem.isFocusable()) {
            return sideBarItem;
        }
        return null;
    }

    private boolean animationRunning() {
        return this.openAnimation != null && this.openAnimation.isAnimating();
    }

    public void processModelUpdateEvent(ModelUpdateEvent modelUpdateEvent) {
        if (this.model != null && this.model.getModelType() == 2) {
            switch (modelUpdateEvent.getUpdateType()) {
                case 1: {
                    this.updateValue();
                    break;
                }
                case 2: {
                    AbstractWidget.logChannel.log(10000000, "SideBarMenuWidgetEvolution#processModelUpdateEvent status changed event received, do nothing");
                    break;
                }
                default: {
                    AbstractWidget.logChannel.log(100000, "SideBarMenuWidgetEvolution#processModelUpdateEvent unknown update type: %1", (long)modelUpdateEvent.getUpdateType());
                }
            }
        }
    }

    private void updateValue() {
        int n = ((ChoiceModelGUI)this.model).getValue();
        if (n == 11 && this.openCloseBehavior == 5) {
            AbstractWidget.logChannel.log(10000, "SideBarMenuWidget#processModelUpdateEvent longpress sent via model: %1", (long)n);
            return;
        }
        this.openState = n;
        if (this.openState == 1) {
            if (this.animationRunning()) {
                this.checkAnimationDirection(true);
            } else if (this.opened) {
                AbstractWidget.logChannel.log(1000000, "SideBarMenuWidget#processModelUpdateEvent bar opened called, but bar is already open, may occur if bar is open/close toggled rapidly");
                ((ChoiceModelGUI)this.model).itemSelected(1, this.terminal.getTerminalID());
            } else {
                this.startOpeningBar();
            }
        } else if (this.openState == 0) {
            if (this.animationRunning()) {
                this.checkAnimationDirection(false);
            } else if (!this.opened) {
                AbstractWidget.logChannel.log(1000000, "SideBarMenuWidget#processModelUpdateEvent bar closed called, but bar is already closed, may occur if bar open/close toggled rapidly");
                ((ChoiceModelGUI)this.model).itemSelected(0, this.terminal.getTerminalID());
            } else {
                this.startClosingBar();
            }
        } else {
            AbstractWidget.logChannel.log(10000, "SideBarMenuWidget#processModelUpdateEvent unknown bar state: %1 only 0 (closed) and 1(opened) is allowed", (long)this.openState);
        }
    }

    protected void showOpenedItems() {
        super.showOpenedItems();
        if (this.composites[0] != null && this.separatorCompositesOpen != null) {
            for (int i = 0; i < this.separatorCompositesOpen.length; ++i) {
                if (this.separatorCompositesOpen[i] != null) {
                    this.composites[0].addDrawable(this.separatorCompositesOpen[i], 39);
                }
            }
        }
    }

    protected void hideOpenedItems() {
        super.hideOpenedItems();
        if (this.composites[0] != null && this.separatorCompositesOpen != null) {
            for (int i = 0; i < this.separatorCompositesOpen.length; ++i) {
                if (this.separatorCompositesOpen[i] != null) {
                    this.composites[0].removeDrawable(this.separatorCompositesOpen[i]);
                }
            }
        }
    }

    protected void showClosedItems() {
        super.showClosedItems();
        if (this.composites[0] != null && this.separatorCompositesClosed != null) {
            for (int i = 0; i < this.separatorCompositesClosed.length; ++i) {
                if (this.separatorCompositesClosed[i] != null) {
                    this.composites[0].addDrawable(this.separatorCompositesClosed[i], 39);
                }
            }
        }
    }

    protected void hideClosedItems() {
        super.hideClosedItems();
        if (this.composites[0] != null && this.separatorCompositesClosed != null) {
            for (int i = 0; i < this.separatorCompositesClosed.length; ++i) {
                if (this.separatorCompositesClosed[i] != null) {
                    this.composites[0].removeDrawable(this.separatorCompositesClosed[i]);
                }
            }
        }
    }

    public void setSeparatorPositions(int[] nArray, int[] nArray2) {
        HWGManager hWGManager;
        int n;
        super.setSeparatorPositions(nArray, nArray2);
        if (this.separatorCompositesOpen != null) {
            if (this.composites[0] != null) {
                this.composites[0].clearDrawables();
            }
            if (this.terminal != null) {
                hWGManager = this.terminal.getHWGManager();
                for (n = 0; n < this.separatorCompositesOpen.length; ++n) {
                    if (this.separatorCompositesOpen[n] != null) {
                        hWGManager.releaseDrawable(this.separatorCompositesOpen[n]);
                    }
                }
            }
        }
        if (this.separatorCompositesClosed != null) {
            if (this.composites[0] != null) {
                this.composites[0].clearDrawables();
            }
            if (this.terminal != null) {
                hWGManager = this.terminal.getHWGManager();
                for (n = 0; n < this.separatorCompositesClosed.length; ++n) {
                    if (this.separatorCompositesClosed[n] != null) {
                        hWGManager.releaseDrawable(this.separatorCompositesClosed[n]);
                    }
                }
            }
        }
        if (nArray != null) {
            this.separatorCompositesOpen = new Composite[nArray.length];
            this.separatorCompositesOpenDirty = new boolean[this.separatorCompositesOpen.length];
        }
        if (nArray2 != null) {
            this.separatorCompositesClosed = new Composite[nArray2.length];
            this.separatorCompositesClosedDirty = new boolean[this.separatorCompositesClosed.length];
        }
    }

    public void setCompositesDirty(boolean bl) {
        int n;
        super.setCompositesDirty(bl);
        if (this.separatorCompositesOpenDirty != null) {
            for (n = 0; n < this.separatorCompositesOpenDirty.length; ++n) {
                this.separatorCompositesOpenDirty[n] = true;
            }
        }
        if (this.separatorCompositesClosed != null) {
            for (n = 0; n < this.separatorCompositesClosed.length; ++n) {
                this.separatorCompositesClosedDirty[n] = true;
            }
        }
    }

    public void itemChanged(SideBarItem sideBarItem) {
        SideBarItem sideBarItem2;
        if (this.opened && ((sideBarItem2 = this.getItem(this.focusedPosition)) == null || !sideBarItem2.isFocusable())) {
            SideBarItem sideBarItem3 = this.computeNewFocusedItem(1, 0);
            if (this.cursorBar != null) {
                if (sideBarItem3 != null && sideBarItem3.isFocusable()) {
                    if (this.previousFocusedPosition != this.focusedPosition) {
                        this.cursorBar.setPosition(this.focusedPosition, true);
                    }
                } else {
                    this.focusedPosition = this.previousFocusedPosition;
                }
            }
        }
    }

    public void setVisible(final boolean b) {
        super.setVisible(b);
        if (super.terminal != null) {
            final HWGManager hwgManager = super.terminal.getHWGManager();
            if (super.composites[0] != null && this.dropShadow != null) {
                if (b) {
                    hwgManager.addDrawable(super.composites[0], 40, this.parentCompositeID);
                    this.dropShadow.show(this.parentCompositeID);
                }
                else {
                    hwgManager.releaseDrawable(super.composites[0], this.parentCompositeID);
                    this.dropShadow.hide();
                }
            }
            else {
                AbstractWidget.logChannel.log(1000000, "SideBarMenuWidgetEvolution#setVisible composite or dropShadow is null");
            }
        }
        if (super.children != null) {
            for (int size = super.children.size(), i = 0; i < size; ++i) {
                ((AbstractWidget)super.children.get(i)).setVisible(b);
            }
        }
    }

    public void selectionChanged(SideBarItem itemByID) {
        if (super.redirectionSourceID != -1) {
            itemByID = this.getItemByID(super.redirectionSourceID);
            this.setCursorPosition(super.redirectionSourceID);
            this.getItemByID(super.redirectionMapping[super.redirectionSourceID]).setClosedConsumerActive(false);
            super.redirectionSourceID = -1;
        }
        final boolean selected = itemByID.isSelected();
        for (int i = 0; i < super.openItems.length; ++i) {
            if (super.openItems[i] != null) {
                if (selected) {
                    if (super.openItems[i] == itemByID) {
                        super.openItems[i].setActive(true);
                        this.selectedPosition = i;
                    }
                    else {
                        super.openItems[i].setActive(false);
                    }
                }
                else {
                    super.openItems[i].setActive(true);
                    this.selectedPosition = -1;
                }
            }
        }
        final int itemID = itemByID.getItemID();
        if (itemByID.isSelected() && super.redirectionMapping != null && itemID >= 0 && super.redirectionMapping.length > itemID) {
            if (selected && itemID != super.redirectionMapping[itemID]) {
                this.setCursorPosition(super.redirectionMapping[itemID]);
                final SideBarItem itemByID2 = this.getItemByID(super.redirectionMapping[itemID]);
                itemByID2.setClosedConsumerActive(true);
                itemByID2.setActive(true);
                super.redirectionSourceID = itemID;
            }
            else {
                this.setCursorPosition(itemID);
                super.redirectionSourceID = -1;
            }
        }
    }

    public void setCursorPosition(int n) {
        AbstractWidget.logChannel.log(10000000, "SideBarMenuWidgetEvolution#setCursorPosition widgetID to focus: %1", (long)n);
        if (n == -1) {
            return;
        }
        int n2 = 0;
        boolean bl = false;
        if (n >= 0 && this.openItems != null) {
            for (int i = 0; i < this.openItems.length; ++i) {
                SideBarItem sideBarItem = this.openItems[i];
                if (sideBarItem.getItemID() == n) {
                    bl = true;
                    break;
                }
                ++n2;
            }
        }
        if (!bl) {
            AbstractWidget.logChannel.log(100000, "MenuWidget#calculateFocusedLine line of widgetID: %1 not found", (long)n);
            n2 = 0;
        }
        if (this.cursorBar != null) {
            this.focusedPosition = n2;
            this.cursorBar.setPosition(this.focusedPosition, this.opened && this.isConnected);
        }
    }

    public void fireTimer(Timer timer) {
        if (timer == this.longPressTimer) {
            this.longPressReceived = true;
            ((ChoiceModelGUI)this.model).itemSelected(11, this.terminal.getTerminalID());
        }
    }

    public void cancelTimer(Timer timer) {
    }
}

