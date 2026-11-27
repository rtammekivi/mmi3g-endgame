/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view.evolution;

import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.atip.hmi.view.AnimationListener;
import de.audi.tghu.hmi.view.AbstractCursorBarWidget;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.Animation;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.HWGManager;
import de.audi.tghu.hmi.view.RedrawContext;
import de.audi.tghu.hmi.view.evolution.SideBarMenuWidgetEvolution;
import fi.hybrid.a2dg.Graphics2D;
import fi.hybrid.a2dg.Path;
import fi.hybrid.hwg.Bitmap;

public class SideBarCursorWidgetEvolution
extends AbstractCursorBarWidget
implements AnimationListener {
    private static final int COMPOSITE_CURSOR = 0;
    private static final int CURSOR_WIDTH = 60;
    private static final int CURSOR_HEIGHT = 25;
    private static Path cursorCirclePath = null;
    private static Path cursorCenterPath = null;
    private static Path cursorLinePath = null;
    private static final float CURSOR_CENTER_X = 11.5f;
    private static final float CURSOR_CENTER_Y = 11.5f;
    private static final float CURSOR_CIRCLE_DIAMETER = 21.0f;
    private static final float CURSOR_CENTER_DIAMETER = 11.0f;
    protected float[] cursorPositions = new float[]{369.0f, 270.0f, 182.0f, 112.0f, 40.0f};
    protected float[] pointOnPath = new float[2];
    protected float distanceOnPath = 0.0f;
    private Bitmap cursorTexture = null;
    private Path cursorWayPath = null;
    private Animation cursorAnimation = null;

    protected int getCompositeCount() {
        return 1;
    }

    public void connected(HMITerminalImpl hMITerminalImpl, AbstractScreenFactory abstractScreenFactory, boolean bl) {
        this.initializePaths();
        if (this.parent != null) {
            this.cursorWayPath = ((SideBarMenuWidgetEvolution)this.parent).pathLeftBorderOpened;
        }
        this.setCompositesDirty(true);
        super.connected(hMITerminalImpl, abstractScreenFactory, bl);
    }

    public void disconnecting() {
        this.freeComposites();
        this.cursorWayPath = null;
        if (this.cursorAnimation != null) {
            this.terminal.getAnimationController().releaseAnimation(this.cursorAnimation);
            this.cursorAnimation = null;
        }
        if (this.cursorTexture != null) {
            this.terminal.getHWGManager().destroyDrawable(this.cursorTexture);
            this.cursorTexture = null;
        }
        this.propagateDisconnecting();
    }

    private void initializePaths() {
        if (cursorCirclePath == null) {
            cursorCirclePath = new Path(4, 12);
            cursorCirclePath.appendEllipse(11.5f, 11.5f, 21.0f, 21.0f);
        }
        if (cursorCenterPath == null) {
            cursorCenterPath = new Path(4, 12);
            cursorCenterPath.appendEllipse(11.5f, 11.5f, 11.0f, 11.0f);
        }
        if (cursorLinePath == null) {
            cursorLinePath = new Path(4, 12);
            cursorLinePath.appendLine(11.5f, 11.5f, 32.5f, 11.5f);
        }
    }

    public void animate(int n, float f) {
        if (n == 14) {
            this.distanceOnPath = f;
            this.setCompositeDirty(0);
        } else {
            AbstractWidget.logChannel.log(10000, "SideBarCursorWidgetEvolution#animate unknown animation type: %1", (long)n);
        }
    }

    public void animationFinished(int n) {
        if (n == 14 && this.parent != null) {
            ((AnimationListener)((Object)this.parent)).animationFinished(n);
        }
    }

    public void render(RedrawContext redrawContext) {
        HWGManager hWGManager = this.terminal.getHWGManager();
        int n = redrawContext.getCompositeID();
        if (this.compositeDirty[0]) {
            if (this.composites[0] == null) {
                this.composites[0] = hWGManager.getComposite(60, 25);
                hWGManager.addDrawable(this.composites[0], 39, n);
            }
            if (this.cursorTexture == null) {
                this.cursorTexture = hWGManager.getBitmap(1, 60, 25);
                this.composites[0].addDrawable(this.cursorTexture, 0);
            }
            Graphics2D graphics2D = Graphics2D.getInstance();
            graphics2D.bindTarget(this.cursorTexture);
            graphics2D.clear(0);
            graphics2D.setStroke(redrawContext.getPaint(1));
            graphics2D.setStrokeWidth(1.0f);
            graphics2D.strokePath(cursorCirclePath);
            graphics2D.setStroke(RedrawContext.whitePaint);
            graphics2D.setFill(RedrawContext.whitePaint);
            graphics2D.fillPath(cursorCenterPath);
            graphics2D.strokePath(cursorLinePath);
            graphics2D.releaseTarget();
        }
        if (this.showCursor) {
            hWGManager.addDrawable(this.composites[0], 39, n);
        } else {
            hWGManager.releaseDrawable(this.composites[0], n);
        }
        if (this.cursorWayPath != null) {
            this.cursorWayPath.getPointAndTangentOnPath(this.distanceOnPath, this.pointOnPath, null);
            this.composites[0].setPosition(this.x + (int)(this.pointOnPath[0] - 11.5f + 0.5f), this.y + (int)(this.pointOnPath[1] - 11.5f));
        } else {
            AbstractWidget.logChannel.log(10000, "SideBarCursorWidgetEvolution#render path for cursor way is null cannot position cursor correctly");
        }
    }

    public void setCursorPositions(float[] fArray) {
        this.cursorPositions = fArray;
    }

    public void setPosition(int n, boolean bl) {
        this.setInvalid(true);
        if (bl) {
            this.startCursorAnimation(n);
        } else {
            this.distanceOnPath = this.cursorPositions[n];
        }
        super.setPosition(n, bl);
    }

    public void showCursor(boolean bl) {
        this.setCompositeDirty(0);
        super.showCursor(bl);
    }

    private void startCursorAnimation(int n) {
        if (this.cursorAnimation == null) {
            this.cursorAnimation = this.terminal.getAnimationController().getAnimation();
            this.cursorAnimation.addListener(this);
        }
        float f = this.cursorPositions[n];
        if (this.cursorAnimation.isAnimating()) {
            this.cursorAnimation.setTarget(f);
        } else {
            float f2 = this.cursorPositions[this.position];
            this.cursorAnimation.startDynamicAnimation(f2, f, 14, false, this);
        }
    }
}

