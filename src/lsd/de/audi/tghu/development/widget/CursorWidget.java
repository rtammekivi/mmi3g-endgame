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
import fi.hybrid.hwg.Bitmap;
import fi.hybrid.hwg.Composite;
import fi.hybrid.hwg.Graphics;

public class CursorWidget
extends Widget {
    protected Path cursorPath;
    protected float[] cursorPoly;
    protected byte[] cursorCmds;
    protected int line;
    protected Bitmap bmpCursor;

    public CursorWidget(int n, RendererConfigIFC rendererConfigIFC, int n2) {
        super(null, n, rendererConfigIFC, n2);
        if (this.cursorPath == null || this.cursorCmds == null || this.cursorPoly == null) {
            this.cursorPath = ResMan.getInstance().newPath(n2, 6, 8, true);
            this.cursorCmds = new byte[]{2, 4, 4, 4, 0};
            this.cursorPoly = rendererConfigIFC.getCursorPoly();
            this.cursorPath.append(this.cursorCmds, this.cursorPoly);
        }
    }

    public void setPosition(int n) {
        this.line = n;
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
        if (this.bmpCursor == null) {
            this.bmpCursor = ResMan.getInstance().newBitmap(this.screenId, 20, 20, true);
            graphics2D.bindTarget(this.bmpCursor);
            graphics2D.clear(this.rendererConfig.getCOLOR_TRANSPARENT());
            graphics2D.setFill(this.rendererConfig.getPntLightGreen());
            graphics2D.setStroke(this.rendererConfig.getPntLightGreen());
            graphics2D.setStrokeWidth(1.0f);
            graphics2D.strokePath(this.cursorPath);
            graphics2D.fillPath(this.cursorPath);
            graphics2D.releaseTarget();
        }
        this.bmpCursor.setPosition(this.rendererConfig.getCURSOR_X(), this.rendererConfig.getCURSOR_TOP() + this.line * this.rendererConfig.getLINE_HEIGHT());
        composite.addDrawable(this.bmpCursor, 0);
    }

    public void cleanup(HMITerminalImpl hMITerminalImpl) {
        super.cleanup(hMITerminalImpl);
    }
}

