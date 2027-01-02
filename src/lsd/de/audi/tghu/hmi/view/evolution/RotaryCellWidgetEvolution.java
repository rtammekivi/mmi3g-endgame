/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view.evolution;

import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.tghu.hmi.view.AbstractRangeCellWidget;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.RedrawContext;
import de.audi.tghu.hmi.view.Theme;
import fi.hybrid.a2dg.Graphics2D;
import fi.hybrid.a2dg.Path;
import fi.hybrid.a2dg.SolidPaint;
import fi.hybrid.hwg.Bitmap;

public class RotaryCellWidgetEvolution
extends AbstractRangeCellWidget {
    private static final float ANGLE_RANGE = 270.0f;
    private static final float MIN_ANGLE = 135.0f;
    private static final float RADIUS_ARROW_HEAD = 25.0f;
    private static final float RADIUS = 19.0f;
    private static final float ANGLE_OF_CORNERS_TO_LINE = 13.0f;
    private static byte[] arrowCmds = new byte[]{2, 4, 4, 0};
    private static Path arrowPath;
    private static Path circlePath;
    private static float[] arrowPoly;
    private float centerX = 0.0f;
    private float centerY = 0.0f;
    private float stepAngle = 0.0f;
    private Bitmap circleTexture = null;
    private boolean pathInitialized = false;
    private SolidPaint ringColorEnabled = RedrawContext.whitePaint;

    public int getContentWidth() {
        return 50;
    }

    public void setLimits(int n, int n2, int n3) {
        super.setLimits(n, n2, n3);
        if (n2 > n) {
            this.stepAngle = 270.0f / (float)(n2 - n);
        }
    }

    public void connected(HMITerminalImpl hMITerminalImpl, AbstractScreenFactory abstractScreenFactory, boolean bl) {
        super.connected(hMITerminalImpl, abstractScreenFactory, bl);
        this.pathInitialized = false;
    }

    public void render(RedrawContext redrawContext) {
        if (!this.checkComposites()) {
            return;
        }
        if (this.isCompositeDirty()) {
            if (!this.pathInitialized) {
                this.initializePaths();
            }
            if (this.circleTexture == null) {
                this.circleTexture = this.terminal.getHWGManager().getBitmap(3, 50, 50);
            }
            float f = 135.0f + (float)(this.currentValue - this.minimum) * this.stepAngle;
            double d = (double)f * (3.141592653589793 / 180);
            double d2 = (double)(f - 13.0f) * (3.141592653589793 / 180);
            double d3 = (double)(f + 13.0f) * (3.141592653589793 / 180);
            RotaryCellWidgetEvolution.arrowPoly[0] = this.centerX + (float)Math.cos(d2) * 19.0f;
            RotaryCellWidgetEvolution.arrowPoly[1] = this.centerY + (float)Math.sin(d2) * 19.0f;
            RotaryCellWidgetEvolution.arrowPoly[2] = this.centerX + (float)Math.cos(d3) * 19.0f;
            RotaryCellWidgetEvolution.arrowPoly[3] = this.centerY + (float)Math.sin(d3) * 19.0f;
            RotaryCellWidgetEvolution.arrowPoly[4] = this.centerX + (float)Math.cos(d) * 25.0f;
            RotaryCellWidgetEvolution.arrowPoly[5] = this.centerY + (float)Math.sin(d) * 25.0f;
            arrowPath.modify(0, 4, arrowPoly, 0);
            Graphics2D graphics2D = Graphics2D.getInstance();
            graphics2D.bindTarget(this.circleTexture);
            graphics2D.clear(0);
            if (!this.isEnabled()) {
                graphics2D.setFill(redrawContext.getPaint(2));
                graphics2D.setStroke(redrawContext.getPaint(2));
            } else {
                graphics2D.setFill(this.ringColorEnabled);
                graphics2D.setStroke(this.ringColorEnabled);
            }
            graphics2D.setStrokeWidth(1.5f);
            graphics2D.strokePath(circlePath);
            graphics2D.fillPath(arrowPath);
            graphics2D.releaseTarget();
            int n = this.calculateXOffset();
            Bitmap bitmap = this.getBitmap(this.getCurrentVisState());
            if (Theme.isLight()) {
                this.circleTexture.setModulateColor(this.isEnabled() ? Theme.lightColor(-1) : redrawContext.getColor(2));
            }
            this.circleTexture.setPosition(this.x + n, 0);
            bitmap.setPosition((int)((float)(this.x + n) + this.centerX - (float)bitmap.getWidth() / 2.0f + 0.5f), (int)(this.centerY - (float)bitmap.getHeight() / 2.0f + 0.5f));
            this.composites[this.compositeIndex].addDrawable(bitmap, 0);
            this.composites[this.compositeIndex].addDrawable(this.circleTexture, 0);
        }
    }

    private void initializePaths() {
        this.centerX = this.centerY = 25.0f;
        if (arrowPath == null || arrowPoly == null) {
            arrowPath = new Path(4, 8);
            arrowPoly = new float[6];
            arrowPath.append(arrowCmds, arrowPoly);
        }
        if (circlePath == null) {
            circlePath = new Path(4, 12);
        }
        circlePath.clear();
        circlePath.appendEllipse(this.centerX, this.centerY, 38.0f, 38.0f);
        this.pathInitialized = true;
    }

    public void setRingColorEnabled(SolidPaint solidPaint) {
        this.ringColorEnabled = solidPaint;
    }

    public void cleanUp(boolean bl) {
        this.ringColorEnabled = RedrawContext.whitePaint;
        if (bl) {
            this.destroyHWGElements();
        }
        super.cleanUp(bl);
    }

    protected void destroyHWGElements() {
        if (this.circleTexture != null) {
            this.terminal.getHWGManager().destroyDrawable(this.circleTexture);
            this.circleTexture = null;
        }
    }
}

