/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.development.widget;

import de.audi.tghu.development.config.RendererConfigIFC;
import de.audi.tghu.development.manager.ResMan;
import de.audi.tghu.development.widget.Widget;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import fi.hybrid.a2dg.Graphics2D;
import fi.hybrid.a2dg.Path;
import fi.hybrid.a2dg.SolidPaint;
import fi.hybrid.hwg.Bitmap;
import fi.hybrid.hwg.Composite;
import fi.hybrid.hwg.Graphics;

public class PathWidget
extends Widget {
    protected Path p;
    protected SolidPaint stroke;
    protected SolidPaint fill;
    protected int strokeWidth;
    protected Bitmap bmpPath;

    public PathWidget(int n, Path path, SolidPaint solidPaint, SolidPaint solidPaint2, int n2, RendererConfigIFC rendererConfigIFC, int n3) {
        super(null, n, rendererConfigIFC, n3);
        this.p = path;
        this.stroke = solidPaint;
        this.fill = solidPaint2;
        this.strokeWidth = n2;
    }

    protected PathWidget(int n, RendererConfigIFC rendererConfigIFC, int n2) {
        super(null, n, rendererConfigIFC, n2);
    }

    protected void _set(Path path, SolidPaint solidPaint, SolidPaint solidPaint2, int n) {
        this.p = path;
        this.stroke = solidPaint;
        this.fill = solidPaint2;
        this.strokeWidth = n;
    }

    public void setPos(int n, int n2) {
        this.x = n;
        this.y = n2;
    }

    public boolean processKey(int n) {
        return false;
    }

    public boolean processEncoder(int n, int n2) {
        return false;
    }

    public void render(Graphics graphics, Graphics2D graphics2D, Composite composite) {
        super.render(graphics, graphics2D, composite);
        if (!this.isVisible()) {
            return;
        }
        if (this.bmpPath == null) {
            float[] fArray = new float[4];
            this.p.getBoundingBox(fArray);
            int n = Math.round(fArray[2]);
            int n2 = Math.round(fArray[3]);
            if (this.bmpPath == null) {
                this.bmpPath = ResMan.getInstance().newBitmap(this.screenId, n, n2, true);
            }
            graphics2D.bindTarget(this.bmpPath);
            graphics2D.clear(this.rendererConfig.getCOLOR_TRANSPARENT());
            graphics2D.setStroke(this.stroke);
            graphics2D.setFill(this.fill);
            graphics2D.setStrokeWidth(this.strokeWidth);
            graphics2D.fillPath(this.p);
            graphics2D.releaseTarget();
        }
        this.bmpPath.setPosition(this.x, this.y);
        composite.addDrawable(this.bmpPath, 0);
    }

    public void cleanup(HMITerminalImpl hMITerminalImpl) {
        super.cleanup(hMITerminalImpl);
    }
}

