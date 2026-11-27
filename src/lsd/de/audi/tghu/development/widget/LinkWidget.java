/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.development.widget;

import de.audi.tghu.development.config.RendererConfigIFC;
import de.audi.tghu.development.manager.ResMan;
import de.audi.tghu.development.model.LinkModel;
import de.audi.tghu.development.model.ScreenElementModel;
import de.audi.tghu.development.renderer.LinkListener;
import de.audi.tghu.development.widget.Widget;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import fi.hybrid.a2dg.Graphics2D;
import fi.hybrid.a2dg.Path;
import fi.hybrid.hwg.Bitmap;
import fi.hybrid.hwg.Composite;
import fi.hybrid.hwg.Graphics;

public class LinkWidget
extends Widget {
    protected Path pShape;
    protected LinkListener listener;
    protected Bitmap bmpLink;

    public LinkWidget(ScreenElementModel screenElementModel, int n, LinkListener linkListener, RendererConfigIFC rendererConfigIFC, int n2) {
        super(screenElementModel, n, rendererConfigIFC, n2);
        if (this.pShape == null) {
            this.pShape = rendererConfigIFC.getLinkSymbol();
        }
        this.listener = linkListener;
    }

    public boolean processKey(int n) {
        boolean bl = false;
        switch (n) {
            case 17: {
                if (this.listener != null) {
                    this.listener.linkClicked(((LinkModel)this.model).getScreenId());
                }
                bl = true;
            }
        }
        return bl;
    }

    public boolean processEncoder(int n, int n2) {
        return false;
    }

    public void render(Graphics graphics, Graphics2D graphics2D, Composite composite) {
        super.render(graphics, graphics2D, composite);
        if (!this.isVisible()) {
            return;
        }
        this.renderLabel(graphics, graphics2D, composite);
        if (this.bmpLink == null) {
            this.bmpLink = ResMan.getInstance().newBitmap(this.screenId, 20, 20, false);
            graphics2D.bindTarget(this.bmpLink);
            graphics2D.clear(this.rendererConfig.getCOLOR_TRANSPARENT());
            graphics2D.setStroke(this.rendererConfig.getPntLightGreen());
            graphics2D.setStrokeWidth(1.0f);
            graphics2D.strokePath(this.pShape);
            graphics2D.releaseTarget();
        }
        this.bmpLink.setPosition(this.rendererConfig.getLINK_LEFT(), this.y);
        composite.addDrawable(this.bmpLink, 0);
    }

    public void cleanup(HMITerminalImpl hMITerminalImpl) {
        super.cleanup(hMITerminalImpl);
    }
}

