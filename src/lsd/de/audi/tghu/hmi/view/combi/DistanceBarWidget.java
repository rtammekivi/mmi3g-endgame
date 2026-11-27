/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view.combi;

import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.HWGManager;
import de.audi.tghu.hmi.view.RedrawContext;
import de.audi.tghu.hmi.view.combi.CombiBar;
import fi.hybrid.a2dg.Graphics2D;
import fi.hybrid.a2dg.Path;
import fi.hybrid.hwg.Bitmap;

public class DistanceBarWidget
extends CombiBar {
    public static final int X = 248;
    public static final int Y = -1;
    public static final int WIDTH = 52;
    public static final int HEIGHT = 165;
    private static final int cellHeight = 11;
    private static final int cellWidth = 25;
    private static final float radius = 149.25f;
    private static final int depth = 50;
    private static final int CELL_COUNT = 11;
    private static int centerX = 150;
    private static int centerY = 83;
    private static Path[] cells;
    private Bitmap[] bitmaps = null;

    public DistanceBarWidget() {
        this.bitmaps = new Bitmap[1];
        this.compositeDirty = new boolean[1];
        this.setBounds(248, -1, 52, 165);
        this.setLogicalWidgetID(18);
    }

    public void connected(HMITerminalImpl hMITerminalImpl, AbstractScreenFactory abstractScreenFactory, boolean bl) {
        super.connected(hMITerminalImpl, abstractScreenFactory, bl);
        this.initializePaths();
        this.setCompositesDirty(true);
    }

    public void render(RedrawContext redrawContext) {
        Graphics2D graphics2D = Graphics2D.getInstance();
        int n = -1;
        if (this.currentValue != -1) {
            n = this.currentValue * 11 / 100;
        }
        if (this.compositeDirty != null && this.compositeDirty[0]) {
            if (this.bitmaps[0] == null) {
                HWGManager hWGManager = this.terminal.getHWGManager();
                this.bitmaps[0] = hWGManager.getBitmap(1, this.width, this.height);
                this.bitmaps[0].setPosition(this.x, this.y);
                hWGManager.addDrawable(this.bitmaps[0], 50);
            }
            graphics2D.bindTarget(this.bitmaps[0]);
            graphics2D.getTransform().translate(-this.x, -this.y);
            graphics2D.clear(0);
            if (n != -1) {
                int n2;
                graphics2D.setFill(redrawContext.getPaints()[1]);
                for (n2 = 0; n2 < n; ++n2) {
                    this.renderCell(graphics2D, n2);
                }
                graphics2D.setFill(redrawContext.getPaints()[2]);
                for (n2 = n; n2 < 11; ++n2) {
                    this.renderCell(graphics2D, n2);
                }
            }
            graphics2D.getTransform().setIdentity();
            graphics2D.releaseTarget();
        }
    }

    private void renderCell(Graphics2D graphics2D, int n) {
        graphics2D.fillPath(cells[n]);
    }

    private void initializePaths() {
        if (cells == null) {
            centerX = this.x - 150 + 52;
            centerY = this.y + 82;
            cells = new Path[11];
            int n = 1;
            int n2 = 8;
            float[] fArray = new float[n2];
            for (int i = 0; i < 11; ++i) {
                DistanceBarWidget.cells[i] = new Path(n, n2);
                int n3 = this.y + 165 - i * 165 / 11;
                int n4 = this.computeXforY(n3);
                int n5 = n3 - 11;
                int n6 = this.computeXforY(n5);
                fArray[0] = n4;
                fArray[1] = n3;
                fArray[2] = n6;
                fArray[3] = n5;
                fArray[4] = n6 - 25;
                fArray[5] = n5;
                fArray[6] = n4 - 25;
                fArray[7] = n3;
                cells[i].appendPolygon(fArray, true);
            }
        }
    }

    private int computeXforY(int n) {
        return (int)((double)centerX + Math.sqrt(Math.pow(149.25, 2.0) - Math.pow(n - centerY, 2.0)));
    }

    public void setDirtyFlag(boolean bl) {
        super.setDirtyFlag(bl);
        this.setCompositesDirty(bl);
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
}

