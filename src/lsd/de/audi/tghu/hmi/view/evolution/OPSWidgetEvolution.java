/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view.evolution;

import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.HWGManager;
import de.audi.tghu.hmi.view.RedrawContext;
import fi.hybrid.a2dg.Graphics2D;
import fi.hybrid.a2dg.Path;
import fi.hybrid.hwg.Bitmap;
import fi.hybrid.hwg.Composite;
import fi.hybrid.hwg.TextElement;

public class OPSWidgetEvolution
extends AbstractWidget {
    private static TextElement beginTextElement = null;
    private static TextElement endTextElement = null;
    private static Path ruler;
    private static Bitmap rulerTexture;
    private static Path roundedRect;

    public OPSWidgetEvolution() {
    }

    public OPSWidgetEvolution(int n, int n2, int n3, int n4) {
        this();
        this.setBounds(n, n2, n3, n4);
    }

    protected int getCompositeCount() {
        return 1;
    }

    public void connected(HMITerminalImpl hMITerminalImpl, AbstractScreenFactory abstractScreenFactory, boolean bl) {
        super.connected(hMITerminalImpl, abstractScreenFactory, bl);
        this.initializePaths();
        this.setCompositesDirty(true);
        super.connected(hMITerminalImpl, abstractScreenFactory, bl);
    }

    public void disconnecting() {
        this.freeComposites();
        HWGManager hWGManager = this.terminal.getHWGManager();
        if (rulerTexture != null) {
            hWGManager.destroyDrawable(rulerTexture);
            rulerTexture = null;
        }
        if (beginTextElement != null) {
            hWGManager.destroyDrawable(beginTextElement);
            beginTextElement = null;
        }
        if (endTextElement != null) {
            hWGManager.destroyDrawable(endTextElement);
            endTextElement = null;
        }
        this.propagateDisconnecting();
    }

    private void initializePaths() {
        if (ruler == null) {
            ruler = new Path(16, 64);
        }
        ruler.clear();
        if (roundedRect == null) {
            roundedRect = new Path(16, 64);
        }
        roundedRect.clear();
    }

    public void render(RedrawContext redrawContext) {
        if (this.compositeDirty != null && this.compositeDirty[0]) {
            if (rulerTexture == null) {
                rulerTexture = this.terminal.getHWGManager().getBitmap(1, this.width, this.height);
            }
            Graphics2D graphics2D = Graphics2D.getInstance();
            graphics2D.bindTarget(rulerTexture);
            graphics2D.clear(0);
            System.out.println("#####  OPSWidgetEvolution.render(): x = " + this.x + ", y = " + this.y + ", w = " + this.width + ", h = " + this.height);
            System.out.println("#####  OPSWidgetEvolution.render(): rendering ...");
            graphics2D.clear(-16711681);
            graphics2D.releaseTarget();
            if (this.composites[0] == null) {
                HWGManager hWGManager = this.terminal.getHWGManager();
                this.composites[0] = hWGManager.getComposite(this.width, this.height);
                Composite composite = this.composites[0];
                composite.setPosition(this.x, this.y);
                hWGManager.addDrawable(composite, 17);
                composite.addDrawable(rulerTexture, 0);
            }
            this.composites[0].setOpacity(this.opacity);
        }
    }

    protected void updateValue() {
        this.setCompositeDirty(0);
    }
}

