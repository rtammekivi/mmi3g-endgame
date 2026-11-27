/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view.combi;

import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.HWGManager;
import de.audi.tghu.hmi.view.RedrawContext;
import de.audi.tghu.hmi.view.combi.CombiReceptionStrength;
import fi.hybrid.a2dg.Graphics2D;
import fi.hybrid.a2dg.Path;
import fi.hybrid.hwg.Bitmap;

public class CombiReceptionStrengthWidget
extends CombiReceptionStrength {
    public static final int X = 0;
    public static final int Y = 0;
    public static final int WIDTH = 34;
    public static final int HEIGHT = 30;
    private static final int CELL_MAX_HEIGHT = 26;
    private static final int CELL_MIN_HEIGHT = 6;
    private static final int CELL_WIDTH = 4;
    private static final int CELL_GAP = 3;
    private static final int STROKE_WIDTH = 1;
    private static final int DEPTH = 50;
    private static Path[] cells;
    private Bitmap[] bitmaps = null;

    public CombiReceptionStrengthWidget() {
        this.bitmaps = new Bitmap[1];
        this.compositeDirty = new boolean[1];
        this.setBounds(0, 0, 34, 30);
    }

    public void connected(HMITerminalImpl hMITerminalImpl, AbstractScreenFactory abstractScreenFactory, boolean bl) {
        super.connected(hMITerminalImpl, abstractScreenFactory, bl);
        this.initializePaths();
        this.setCompositesDirty(true);
    }

    private void initializePaths() {
        if (cells == null) {
            cells = new Path[6];
            int n = 1;
            int n2 = 8;
            float[] fArray = new float[n2];
            int n3 = 4;
            for (int i = 0; i < 6; ++i) {
                CombiReceptionStrengthWidget.cells[i] = new Path(n, n2);
                fArray[0] = i * 7 + 1;
                fArray[1] = 27.0f;
                fArray[2] = fArray[0] + 4.0f;
                fArray[3] = fArray[1];
                fArray[4] = fArray[2];
                fArray[5] = fArray[1] - 6.0f - (float)(n3 * i);
                fArray[6] = fArray[0];
                fArray[7] = fArray[5];
                cells[i].appendPolygon(fArray, true);
            }
        }
    }

    public void render(RedrawContext redrawContext) {
        Graphics2D graphics2D = Graphics2D.getInstance();
        if (this.compositeDirty != null && this.compositeDirty[0]) {
            if (this.bitmaps[0] == null) {
                HWGManager hWGManager = this.terminal.getHWGManager();
                this.bitmaps[0] = hWGManager.getBitmap(1, this.width, this.height);
                this.bitmaps[0].setPosition(this.x, this.y);
                hWGManager.addDrawable(this.bitmaps[0], 50);
            }
            graphics2D.bindTarget(this.bitmaps[0]);
            graphics2D.clear(0);
            graphics2D.setStrokeWidth(1.0f);
            graphics2D.setFill(redrawContext.getPaints()[1]);
            graphics2D.setStroke(redrawContext.getPaints()[1]);
            if (this.signalQuality != 0) {
                int n;
                for (n = 1; n < this.signalQuality; ++n) {
                    graphics2D.fillAndStrokePath(cells[n - 1]);
                }
                for (n = this.signalQuality; n < 6; ++n) {
                    graphics2D.strokePath(cells[n - 1]);
                }
            }
            graphics2D.releaseTarget();
        }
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

