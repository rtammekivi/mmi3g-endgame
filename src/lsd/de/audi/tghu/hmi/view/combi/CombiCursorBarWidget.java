/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view.combi;

import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.HWGManager;
import de.audi.tghu.hmi.view.RedrawContext;
import de.audi.tghu.hmi.view.combi.CombiCursorBar;
import fi.hybrid.a2dg.Graphics2D;
import fi.hybrid.a2dg.Path;
import fi.hybrid.hwg.Bitmap;

public class CombiCursorBarWidget
extends CombiCursorBar {
    public static final int X = 0;
    public static final int Y = 0;
    public static final int WIDTH = 40;
    public static final int HEIGHT = 165;
    private static final int depth = 25;
    private static final float radius = 149.25f;
    private static final int centerX = 150;
    private static final int centerY = 83;
    private static final int CURSOR_RADIUS = 10;
    private static final double DEG_TO_RAD = 3.141592653589793 / 180;
    private static final int BITMAP_CURSOR = 0;
    private static final int BITMAP_ARROW_UP = 1;
    private static final int BITMAP_ARROW_DOWN = 2;
    private static final float[] CURSOR_POS_ANGLES = new float[]{199.8f, 186.6f, 173.4f, 160.2f};
    private static Path cursorPath;
    private static Path cursorLinePath;
    private static Path arrowUpPath;
    private static Path arrowDownPath;
    private float currentPosX = 0.0f;
    private float currentPosY = 0.0f;
    private Bitmap[] bitmaps = null;

    public CombiCursorBarWidget() {
        this.bitmaps = new Bitmap[3];
        this.compositeDirty = new boolean[3];
        this.setBounds(0, 0, 40, 165);
    }

    public void connected(HMITerminalImpl hMITerminalImpl, AbstractScreenFactory abstractScreenFactory, boolean bl) {
        super.connected(hMITerminalImpl, abstractScreenFactory, bl);
        this.initialize();
        this.initializePaths();
    }

    public void disconnecting() {
        super.disconnecting();
        if (this.bitmaps != null) {
            HWGManager hWGManager = this.terminal.getHWGManager();
            for (int i = 0; i < this.bitmaps.length; ++i) {
                Bitmap bitmap = this.bitmaps[i];
                if (bitmap != null) {
                    hWGManager.destroyDrawable(bitmap);
                    this.bitmaps[i] = null;
                }
            }
        }
    }

    public void setArrowDown(boolean bl) {
        if (this.arrowDown != bl) {
            super.setArrowDown(bl);
            this.setCompositeDirty(2);
            this.setDirtyFlag(true);
        }
    }

    public void setArrowUp(boolean bl) {
        if (this.arrowUp != bl) {
            super.setArrowUp(bl);
            this.setCompositeDirty(1);
            this.setDirtyFlag(true);
        }
    }

    public void setPosition(int n, boolean bl) {
        if (n != this.position) {
            super.setPosition(n, bl);
            this.setCompositeDirty(0);
            this.setDirtyFlag(true);
        }
    }

    public void showCursor(boolean bl) {
        if (bl != this.showCursor) {
            super.showCursor(bl);
            this.setCompositeDirty(0);
            this.setDirtyFlag(true);
        }
    }

    public void render(RedrawContext redrawContext) {
        this.calculateAnglePos(CURSOR_POS_ANGLES[this.position]);
        if (this.compositeDirty[0]) {
            this.renderCursor(redrawContext);
        }
        if (this.compositeDirty[1]) {
            this.renderArrowUp(redrawContext);
        }
        if (this.compositeDirty[2]) {
            this.renderArrowDown(redrawContext);
        }
    }

    private void calculateAnglePos(double d) {
        double d2 = d * (3.141592653589793 / 180);
        this.currentPosX = 150.0f + (float)Math.cos(d2) * 149.25f + 1.0f;
        this.currentPosY = 83.0f + (float)Math.sin(d2) * 149.25f;
    }

    private void renderCursor(RedrawContext redrawContext) {
        Graphics2D graphics2D = Graphics2D.getInstance();
        if (this.showCursor) {
            if (this.bitmaps[0] == null) {
                HWGManager hWGManager = this.terminal.getHWGManager();
                this.bitmaps[0] = hWGManager.getBitmap(1, 21, 21);
                this.bitmaps[0].setPosition(this.x + (int)this.currentPosX - 10, this.y + (int)this.currentPosY - 10);
                hWGManager.addDrawable(this.bitmaps[0], 25);
            }
            graphics2D.bindTarget(this.bitmaps[0]);
            graphics2D.clear(0);
            this.bitmaps[0].setPosition((int)((float)this.x + this.currentPosX - 10.0f + 0.5f), (int)((float)this.y + this.currentPosY - 10.0f + 0.5f));
            graphics2D.setFill(RedrawContext.whitePaint);
            graphics2D.fillPath(cursorPath);
            graphics2D.setStroke(redrawContext.getPaints()[1]);
            graphics2D.setStrokeWidth(1.5f);
            graphics2D.strokePath(cursorLinePath);
            graphics2D.releaseTarget();
        } else if (this.bitmaps[0] != null) {
            HWGManager hWGManager = this.terminal.getHWGManager();
            hWGManager.releaseDrawable(this.bitmaps[0]);
            hWGManager.destroyDrawable(this.bitmaps[0]);
            this.bitmaps[0] = null;
        }
    }

    private void renderArrowDown(RedrawContext redrawContext) {
        Graphics2D graphics2D = Graphics2D.getInstance();
        if (this.bitmaps[2] == null) {
            HWGManager hWGManager = this.terminal.getHWGManager();
            this.bitmaps[2] = hWGManager.getBitmap(1, 10, 10);
            this.bitmaps[2].setPosition(this.x + 28, this.y + 165 - 12);
            hWGManager.addDrawable(this.bitmaps[2], 25);
        }
        graphics2D.bindTarget(this.bitmaps[2]);
        graphics2D.clear(0);
        if (this.arrowDown) {
            graphics2D.setFill(redrawContext.getPaint(this.getCurrentVisState()));
            graphics2D.fillPath(arrowDownPath);
        }
        graphics2D.releaseTarget();
    }

    private void renderArrowUp(RedrawContext redrawContext) {
        Graphics2D graphics2D = Graphics2D.getInstance();
        if (this.bitmaps[1] == null) {
            HWGManager hWGManager = this.terminal.getHWGManager();
            this.bitmaps[1] = hWGManager.getBitmap(1, 10, 10);
            this.bitmaps[1].setPosition(this.x + 28, this.y + 2);
            hWGManager.addDrawable(this.bitmaps[1], 25);
        }
        graphics2D.bindTarget(this.bitmaps[1]);
        graphics2D.clear(0);
        if (this.arrowUp) {
            graphics2D.setFill(redrawContext.getPaint(this.getCurrentVisState()));
            graphics2D.fillPath(arrowUpPath);
        }
        graphics2D.releaseTarget();
    }

    private void initializePaths() {
        float[] fArray;
        if (cursorPath == null) {
            cursorPath = new Path(4, 12);
            cursorPath.appendEllipse(10.0f, 10.0f, 10.0f, 10.0f);
        }
        if (cursorLinePath == null) {
            cursorLinePath = new Path(4, 12);
            cursorLinePath.appendEllipse(10.0f, 10.0f, 14.0f, 14.0f);
        }
        if (arrowUpPath == null) {
            arrowUpPath = new Path(4, 8);
            fArray = new float[]{0.0f, 10.0f, 10.0f, 10.0f, 5.0f, 0.0f};
            arrowUpPath.appendPolygon(fArray, true);
        }
        if (arrowDownPath == null) {
            arrowDownPath = new Path(4, 8);
            fArray = new float[]{0.0f, 0.0f, 5.0f, 10.0f, 10.0f, 0.0f};
            arrowDownPath.appendPolygon(fArray, true);
        }
    }

    private void initialize() {
        this.compositeDirty[0] = true;
        if (this.arrowUp) {
            this.compositeDirty[1] = true;
        }
        if (this.arrowDown) {
            this.compositeDirty[2] = true;
        }
        this.setInvalid(true);
    }

    public int getCursorWidth() {
        return 40;
    }
}

