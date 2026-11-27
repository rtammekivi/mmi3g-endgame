/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view.combi;

import de.audi.atip.hmi.combi.CombiElementBank;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.tghu.hmi.view.DecoratorWidget;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.HWGManager;
import de.audi.tghu.hmi.view.RedrawContext;
import de.audi.tghu.hmi.view.combi.CombiWidget;
import fi.hybrid.a2dg.Graphics2D;
import fi.hybrid.a2dg.Path;
import fi.hybrid.hwg.Bitmap;
import fi.hybrid.a2dg.Paint;
import fi.hybrid.hwg.Drawable;

public class CombiFishcanWidget
extends DecoratorWidget
implements CombiWidget {
    public static final int X = 50;
    public static final int Y = 100;
    public static final int WIDTH = 300;
    public static final int HEIGHT = 165;
    private static final int BITMAP_NORTH = 0;
    private static final int BITMAP_SOUTH = 1;
    private static final int BITMAP_EAST = 2;
    private static final int BITMAP_WEST = 3;
    private static final int BITMAP_STATUS = 4;
    private static final float STROKE_WIDTH = 1.5f;
    private static final int STATUS_LINE_DISTANCE = -50;
    private static final int STATUS_LINE_EXTENTION_LENGTH = 50;
    protected float radius;
    protected int centerX;
    protected int centerY;
    private int eastWestArcWidth;
    private Bitmap[] bitmaps;
    protected static Path fishcanEllipse;
    protected static Path fishcanLine;
    protected static Path fishcanStatusLine;

    public CombiFishcanWidget() {
        this.role |= 8;
        this.bitmaps = new Bitmap[5];
        this.compositeDirty = new boolean[5];
    }

    public CombiFishcanWidget(int n, int n2, int n3, int n4) {
        this.role |= 8;
        this.setBounds(n, n2, n3, n4);
        this.bitmaps = new Bitmap[5];
        this.compositeDirty = new boolean[5];
    }

    public void connected(HMITerminalImpl hMITerminalImpl, AbstractScreenFactory abstractScreenFactory, boolean bl) {
        this.terminal = hMITerminalImpl;
        this.centerX = this.x + this.width / 2;
        this.centerY = this.y + this.height / 2;
        this.initializePaths();
        this.resetComposites();
        this.compositeDirty[0] = true;
        this.compositeDirty[1] = true;
        this.compositeDirty[2] = true;
        this.compositeDirty[3] = true;
        this.compositeDirty[4] = true;
        this.setInvalid(true);
        this.propagateConnected(hMITerminalImpl, abstractScreenFactory, bl);
    }

    public void disconnecting() {
        this.propagateDisconnecting();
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

    private void initializePaths() {
        float f = this.height / 2.0f;
        this.radius = (this.width - STROKE_WIDTH) / 2.0f;
        float f2 = (float) Math.sqrt((this.radius * this.radius) - (f * f));
        this.eastWestArcWidth = (int) (((this.centerX - f2) - this.x) + 0.5f);
        if (fishcanEllipse == null) {
            fishcanEllipse = new Path(2, 8);
            fishcanEllipse.appendEllipse(this.centerX, this.centerY, this.width - STROKE_WIDTH, this.width - STROKE_WIDTH);
        }
        if (fishcanLine == null) {
            fishcanLine = new Path(2, 8);
            fishcanLine.appendLine(this.eastWestArcWidth, 0.0f, this.width - this.eastWestArcWidth, 0.0f);
        }
        if (fishcanStatusLine == null) {
            fishcanStatusLine = new Path(2, 8);
            fishcanStatusLine.appendLine(-50.0f, 0.0f, this.width + 100, 0.0f);
        }
    }

    public void render(RedrawContext redrawContext) {
        Graphics2D graphics2D = Graphics2D.getInstance();
        graphics2D.getTransform().setIdentity();
        graphics2D.setStroke(redrawContext.getPaints()[1]);
        graphics2D.setStrokeWidth(2.0f);
        if (this.compositeDirty[0]) {
            this.renderNorthLine(redrawContext);
        }
        if (this.compositeDirty[1]) {
            this.renderSouthLine(redrawContext);
        }
        if (this.compositeDirty[2]) {
            this.renderEastLine(redrawContext);
        }
        if (this.compositeDirty[3]) {
            this.renderWestLine(redrawContext);
        }
        if (this.compositeDirty[4]) {
            this.renderStatusLine(redrawContext);
        }
    }

    private void renderWestLine(RedrawContext redrawContext) {
        if (this.bitmaps[3] == null) {
            HWGManager hWGManager = this.terminal.getHWGManager();
            this.bitmaps[3] = hWGManager.getBitmap(1, this.eastWestArcWidth, this.height);
            this.bitmaps[3].setPosition(this.x, this.y);
            hWGManager.addDrawable(this.bitmaps[3], 30);
        }
        Graphics2D graphics2D = Graphics2D.getInstance();
        graphics2D.bindTarget(this.bitmaps[3]);
        graphics2D.clear(0);
        graphics2D.getTransform().translate(-this.x, -this.y);
        graphics2D.strokePath(fishcanEllipse);
        graphics2D.getTransform().setIdentity();
        graphics2D.releaseTarget();
    }

    private void renderEastLine(RedrawContext redrawContext) {
        if (this.bitmaps[2] == null) {
            HWGManager hWGManager = this.terminal.getHWGManager();
            this.bitmaps[2] = hWGManager.getBitmap(1, this.eastWestArcWidth, this.height);
            this.bitmaps[2].setPosition((this.x + this.width) - this.eastWestArcWidth, this.y);
            hWGManager.addDrawable(this.bitmaps[2], 30);
        }
        Graphics2D graphics2D = Graphics2D.getInstance();
        float fSqrt = (float) Math.sqrt((this.radius * this.radius) - (((this.height / 2) * this.height) / 2));
        graphics2D.bindTarget(this.bitmaps[2]);
        graphics2D.clear(0);
        graphics2D.getTransform().translate((-this.centerX) - fSqrt, -this.y);
        graphics2D.strokePath(fishcanEllipse);
        graphics2D.getTransform().setIdentity();
        graphics2D.releaseTarget();
    }

    private void renderSouthLine(RedrawContext redrawContext) {
        if (this.bitmaps[1] == null) {
            HWGManager hWGManager = this.terminal.getHWGManager();
            this.bitmaps[1] = hWGManager.getBitmap(1, this.width, 1);
            this.bitmaps[1].setPosition(this.x, (this.y + this.height) - 1);
            hWGManager.addDrawable(this.bitmaps[1], 30);
        }
        Graphics2D graphics2D = Graphics2D.getInstance();
        graphics2D.bindTarget(this.bitmaps[1]);
        graphics2D.clear(0);
        graphics2D.strokePath(fishcanLine);
        graphics2D.releaseTarget();
    }

    private void renderNorthLine(RedrawContext redrawContext) {
        if (this.bitmaps[0] == null) {
            HWGManager hWGManager = this.terminal.getHWGManager();
            this.bitmaps[0] = hWGManager.getBitmap(1, this.width, 1);
            this.bitmaps[0].setPosition(this.x, this.y);
            hWGManager.addDrawable(this.bitmaps[0], 30);
        }
        Graphics2D graphics2D = Graphics2D.getInstance();
        graphics2D.bindTarget(this.bitmaps[0]);
        graphics2D.clear(0);
        graphics2D.strokePath(fishcanLine);
        graphics2D.releaseTarget();
    }

    private void renderStatusLine(RedrawContext redrawContext) {
        if (this.bitmaps[4] == null) {
            HWGManager hWGManager = this.terminal.getHWGManager();
            this.bitmaps[4] = hWGManager.getBitmap(1, this.width + 100, 1);
            this.bitmaps[4].setPosition(this.x - 50, this.y + STATUS_LINE_DISTANCE);
            hWGManager.addDrawable(this.bitmaps[4], 30);
        }
        Graphics2D graphics2D = Graphics2D.getInstance();
        graphics2D.bindTarget(this.bitmaps[4]);
        graphics2D.clear(0);
        graphics2D.strokePath(fishcanStatusLine);
        graphics2D.releaseTarget();
    }

    public void addDirtyCombiElements(CombiElementBank combiElementBank, boolean bl) {
        if (this.children != null) {
            CombiWidget combiWidget = null;
            int n = this.children.size();
            for (int i = 0; i < n; ++i) {
                combiWidget = (CombiWidget)this.children.get(i);
                combiWidget.addDirtyCombiElements(combiElementBank, bl);
                combiWidget.setDirtyFlag(false);
            }
        }
    }

    public boolean isCell() {
        return false;
    }

    public boolean isFrame() {
        return false;
    }

    public void setLogicalWidgetID(int n) {
    }

    public void setDirtyFlag(boolean bl) {
    }
}

