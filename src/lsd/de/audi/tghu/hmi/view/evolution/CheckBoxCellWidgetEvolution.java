/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view.evolution;

import de.audi.tghu.hmi.view.AbstractCheckBoxCellWidget;
import de.audi.tghu.hmi.view.RedrawContext;
import fi.hybrid.a2dg.Graphics2D;
import fi.hybrid.a2dg.Path;
import fi.hybrid.hwg.Bitmap;

public class CheckBoxCellWidgetEvolution
extends AbstractCheckBoxCellWidget {
    private static final int BOX_WIDTH = 32;
    private static Path hookPath = new Path(2, 30);
    private static Path boxPath = new Path(2, 6);
    private Bitmap boxTexture;

    public int getContentWidth() {
        return 32;
    }

    public void render(RedrawContext redrawContext) {
        if (!this.checkComposites()) {
            return;
        }
        if (this.isCompositeDirty()) {
            if (this.boxTexture == null) {
                this.boxTexture = this.terminal.getHWGManager().getBitmap(1, 32, 32);
            }
            Graphics2D graphics2D = Graphics2D.getInstance();
            int n = this.calculateXOffset();
            graphics2D.bindTarget(this.boxTexture);
            graphics2D.clear(0);
            graphics2D.setStroke(redrawContext.getPaint(this.getCurrentVisState()));
            graphics2D.setStrokeWidth(2.0f);
            graphics2D.strokePath(boxPath);
            if (this.checked) {
                graphics2D.setFill(redrawContext.getPaint(this.getCurrentVisState()));
                graphics2D.setStrokeWidth(1.0f);
                graphics2D.fillAndStrokePath(hookPath);
            }
            graphics2D.releaseTarget();
            this.boxTexture.setPosition(this.x + n, 8);
            this.composites[this.compositeIndex].addDrawable(this.boxTexture, 0);
        }
    }

    public void cleanUp(boolean bl) {
        this.mapping = null;
        if (bl) {
            this.destroyHWGElements();
        }
        super.cleanUp(bl);
    }

    protected void destroyHWGElements() {
        if (this.boxTexture != null) {
            this.terminal.getHWGManager().destroyDrawable(this.boxTexture);
            this.boxTexture = null;
        }
    }

    static {
        boxPath.appendRoundedRectangle(0.8f, 0.8f, 28.5f, 28.5f, 6.0f, 6.0f);
        hookPath.appendPolygon(new float[]{6.0f, 12.0f, 7.0f, 11.5f, 9.0f, 12.0f, 10.5f, 16.5f, 11.0f, 17.0f, 12.5f, 17.0f, 24.0f, 7.0f, 24.5f, 8.5f, 24.0f, 10.0f, 18.0f, 16.5f, 10.7f, 23.0f, 9.0f, 23.5f, 6.5f, 19.0f, 6.2f, 17.0f, 5.0f, 14.0f}, true);
    }
}

