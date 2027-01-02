/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view.evolution;

import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.tghu.hmi.view.AbstractTextRotaryWidget;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.HWGManager;
import de.audi.tghu.hmi.view.RedrawContext;
import de.audi.tghu.hmi.view.Theme;
import de.audi.tghu.hmi.view.evolution.RotaryWidgetArrowRendererEvolution;
import fi.hybrid.a2dg.Graphics2D;
import fi.hybrid.a2dg.Path;
import fi.hybrid.hwg.Bitmap;
import fi.hybrid.hwg.Composite;
import fi.hybrid.hwg.TextElement;

public class TextRotaryWidgetEvolution
extends AbstractTextRotaryWidget {
    private static final float ANGLE_OF_CORNERS_TO_LINE = 5.0f;
    private Path scalePath;
    private TextElement autoTextElement;
    private Bitmap scaleTexture;
    private TextElement[] textElements;
    private RotaryWidgetArrowRendererEvolution arrowRenderer;

    public TextRotaryWidgetEvolution() {
    }

    public TextRotaryWidgetEvolution(int n, int n2, int n3, int n4) {
        this.setBounds(n, n2, n3, n4);
    }

    protected int getCompositeCount() {
        return 4;
    }

    public void connected(HMITerminalImpl hMITerminalImpl, AbstractScreenFactory abstractScreenFactory, boolean bl) {
        super.connected(hMITerminalImpl, abstractScreenFactory, bl);
        this.initializePaths();
        this.setCompositesDirty(true);
        this.propagateConnected(hMITerminalImpl, abstractScreenFactory, bl);
        if (this.textElements == null) {
            this.textElements = new TextElement[this.textIds.length];
        }
    }

    public void disconnecting() {
        super.disconnecting();
        HWGManager hWGManager = this.terminal.getHWGManager();
        if (this.autoTextElement != null) {
            hWGManager.destroyDrawable(this.autoTextElement);
            this.autoTextElement = null;
        }
        if (this.scaleTexture != null) {
            hWGManager.destroyDrawable(this.scaleTexture);
            this.scaleTexture = null;
        }
        for (int i = 0; i < this.textElements.length; ++i) {
            if (this.textElements[i] != null) {
                hWGManager.destroyDrawable(this.textElements[i]);
                this.textElements[i] = null;
            }
        }
        if (this.arrowRenderer != null) {
            this.arrowRenderer.destroyDrawables();
            this.arrowRenderer = null;
        }
    }

    public void render(RedrawContext redrawContext) {
        if (this.arrowRenderer == null) {
            this.arrowRenderer = new RotaryWidgetArrowRendererEvolution(this.terminal, this.x, this.y, this.width, this.height, this.baseRadius, this.arrowHeadRadius);
            this.arrowRenderer.setAngleOfCornersToLine(5.0f);
            this.arrowRenderer.setCenterPostions(this.centerX - 1.0f, this.centerY - 1.0f);
        }
        if (this.compositeDirty != null && this.composites != null) {
            if (this.compositeDirty[2]) {
                this.prepareCompositeTexts();
                this.renderTexts(redrawContext);
            }
            if (this.compositeDirty[0]) {
                Composite composite = this.initializeDefaultComposite(redrawContext, 61);
                composite.clearDrawables();
                this.renderScale(redrawContext);
                this.renderCenterImage(redrawContext);
            }
            if (this.compositeDirty[1]) {
                this.calculateAngle();
                this.arrowRenderer.render(this.angle);
                this.composites[1] = this.arrowRenderer.getComposite();
                this.terminal.getHWGManager().addDrawable(this.composites[1], 58, redrawContext.getCompositeID());
                this.composites[1].setOpacity(this.opacity);
            }
        }
    }

    private void renderCenterImage(RedrawContext redrawContext) {
        Bitmap bitmap = this.getBitmap(0);
        if (this.composites[3] == null) {
            HWGManager hWGManager = this.terminal.getHWGManager();
            this.composites[3] = hWGManager.getComposite(bitmap.getWidth(), bitmap.getHeight());
            this.composites[3].setPosition((int)(this.centerX - (float)bitmap.getWidth() / 2.0f + 0.5f), (int)(this.centerY - (float)bitmap.getHeight() / 2.0f + 0.5f));
        }
        this.composites[0].addDrawable(this.composites[3], 60);
        this.composites[3].clearDrawables();
        this.composites[3].addDrawable(bitmap, 0);
    }

    private void renderScale(RedrawContext redrawContext) {
        Graphics2D graphics2D = Graphics2D.getInstance();
        if (this.scaleTexture == null) {
            this.scaleTexture = this.terminal.getHWGManager().getBitmap(1, this.width, this.height);
        }
        graphics2D.bindTarget(this.scaleTexture);
        graphics2D.clear(0);
        graphics2D.setStrokeWidth(4.0f);
        graphics2D.setStrokeCapStyle(5889);
        graphics2D.setStroke(redrawContext.getPaint(1));
        graphics2D.strokePath(this.scalePath);
        graphics2D.releaseTarget();
        this.composites[0].addDrawable(this.scaleTexture, 0);
    }

    private void renderTexts(RedrawContext redrawContext) {
        Composite composite = this.composites[2];
        for (int i = 0; i < this.textIds.length; ++i) {
            String string = this.screenFactory.getText(this.textIds[i]);
            if (this.textElements[i] == null) {
                this.textElements[i] = this.terminal.getHWGManager().getTextElement(redrawContext.getCurrentFont(), string, 0);
            }
            if (i == this.selectedIndex && this.enabled[i]) {
                this.textElements[i].setColor(Theme.lightColor(-1));
            } else if (this.enabled[i]) {
                this.textElements[i].setColor(redrawContext.getColor(1));
            } else {
                this.textElements[i].setColor(redrawContext.getColor(2));
            }
            this.textElements[i].setPosition(this.positions[2 * i], this.positions[2 * i + 1]);
            composite.addDrawable(this.textElements[i], 0);
        }
    }

    private void prepareCompositeTexts() {
        HWGManager hWGManager = this.terminal.getHWGManager();
        if (this.composites[2] == null) {
            this.composites[2] = hWGManager.getComposite(this.width, this.height);
            this.composites[2].setPosition(this.x, this.y);
        }
        hWGManager.addDrawable(this.composites[2], 61);
        Composite composite = this.composites[2];
        composite.setOpacity(this.opacity);
        composite.clearDrawables();
    }

    private void initializePaths() {
        if (this.scalePath == null) {
            this.scalePath = new Path(6, 16);
        }
        this.scalePath.clear();
        for (int i = 0; i < this.angles.length; ++i) {
            float f = this.angles[i];
            double d = (double)f * (3.141592653589793 / 180);
            float f2 = this.centerX + (float)Math.cos(d) * (this.arrowHeadRadius + 4.0f);
            float f3 = this.centerY + (float)Math.sin(d) * (this.arrowHeadRadius + 4.0f);
            float f4 = this.centerX + (float)Math.cos(d) * (this.arrowHeadRadius + 16.0f);
            float f5 = this.centerY + (float)Math.sin(d) * (this.arrowHeadRadius + 16.0f);
            this.scalePath.appendLine(f2, f3, f4, f5);
        }
    }

    private void calculateAngle() {
        if (this.animation == null || !this.animation.isAnimating()) {
            if (this.angles != null && this.focusedIndex < this.angles.length && this.focusedIndex >= 0) {
                this.angle = this.angles[this.focusedIndex];
            } else {
                this.angle = 225.0f + (float)this.focusedIndex * this.stepAngle;
            }
        }
    }
}

