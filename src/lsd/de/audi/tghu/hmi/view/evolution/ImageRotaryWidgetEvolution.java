/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view.evolution;

import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.tghu.hmi.view.AbstractImageRotaryWidget;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.HWGManager;
import de.audi.tghu.hmi.view.RedrawContext;
import de.audi.tghu.hmi.view.evolution.RotaryWidgetArrowRendererEvolution;
import fi.hybrid.hwg.Bitmap;
import fi.hybrid.hwg.Composite;
import fi.hybrid.hwg.TextElement;

public class ImageRotaryWidgetEvolution
extends AbstractImageRotaryWidget {
    private static final float ANGLE_OF_CORNERS_TO_LINE = 6.0f;
    private TextElement autoTextElement = null;
    private RotaryWidgetArrowRendererEvolution arrowRenderer;

    public ImageRotaryWidgetEvolution() {
    }

    public ImageRotaryWidgetEvolution(int n, int n2, int n3, int n4) {
        this();
        this.setBounds(n, n2, n3, n4);
    }

    public void connected(HMITerminalImpl hMITerminalImpl, AbstractScreenFactory abstractScreenFactory, boolean bl) {
        super.connected(hMITerminalImpl, abstractScreenFactory, bl);
        this.composites = new Composite[this.positions.length / 2 + 3 + 1];
        this.compositeDirty = new boolean[this.positions.length / 2 + 3 + 1];
        this.setCompositesDirty(true);
        this.propagateConnected(hMITerminalImpl, abstractScreenFactory, bl);
    }

    public void disconnecting() {
        super.disconnecting();
        HWGManager hWGManager = this.terminal.getHWGManager();
        if (this.autoTextElement != null) {
            hWGManager.destroyDrawable(this.autoTextElement);
            this.autoTextElement = null;
        }
        if (this.arrowRenderer != null) {
            this.arrowRenderer.destroyDrawables();
            this.arrowRenderer = null;
        }
    }

    public void render(RedrawContext redrawContext) {
        if (this.arrowRenderer == null) {
            this.arrowRenderer = new RotaryWidgetArrowRendererEvolution(this.terminal, this.x, this.y, this.width, this.height, this.baseRadius, this.arrowHeadRadius);
            this.arrowRenderer.setAngleOfCornersToLine(6.0f);
        }
        if (this.composites[0] == null) {
            Composite composite = this.initializeDefaultComposite(redrawContext, 60);
            composite.clearDrawables();
            this.renderCenterImage(redrawContext);
        }
        if (this.compositeDirty.length >= this.positions.length / 2 + 3) {
            this.renderImages(redrawContext);
        }
        if (this.compositeDirty[2]) {
            this.calculateAngle();
            this.arrowRenderer.render(this.angle);
            this.composites[2] = this.arrowRenderer.getComposite();
            this.terminal.getHWGManager().addDrawable(this.composites[2], 58, redrawContext.getCompositeID());
            this.composites[2].setOpacity(this.opacity);
        }
    }

    private void renderCenterImage(RedrawContext redrawContext) {
        Bitmap bitmap = this.getBitmap(1);
        bitmap.setPosition(0, 0);
        if (this.composites[1] == null) {
            HWGManager hWGManager = this.terminal.getHWGManager();
            this.composites[1] = hWGManager.getComposite(bitmap.getWidth(), bitmap.getHeight());
            this.composites[1].setPosition((int)(this.centerX - (float)bitmap.getWidth() / 2.0f + 0.5f), (int)(this.centerY - (float)bitmap.getHeight() / 2.0f + 0.5f));
        }
        this.composites[0].addDrawable(this.composites[1], 60);
        this.composites[1].clearDrawables();
        this.composites[1].addDrawable(bitmap, 0);
    }

    private void renderImages(RedrawContext redrawContext) {
        HWGManager hWGManager = this.terminal.getHWGManager();
        int n2;
        int n;
        if (this.choiceTextId != -1) {
            n2 = this.positions.length / 2 - 1;
            if (this.compositeDirty[3 + n2]) {
                n = this.positions.length - 2;
                int n3 = this.terminal.getStringUtility().calculateBaselineY(50, redrawContext.getCurrentFont(), 4);
                Composite composite = this.composites[3 + n2];
                if (composite == null) {
                    this.composites[3 + n2] = hWGManager.getComposite(150, 50);
                    composite = this.composites[3 + n2];
                    composite.setPosition(this.positions[n], this.positions[n + 1] - n3);
                    this.composites[0].addDrawable(composite, 60);
                }
                if (this.autoTextElement == null) {
                    String string = this.screenFactory.getText(this.choiceTextId);
                    this.autoTextElement = hWGManager.getTextElement(redrawContext.getCurrentFont(), string, 0);
                    composite.addDrawable(this.autoTextElement, 0);
                }
                if (this.selectedIndex == this.angles.length - 1) {
                    this.autoTextElement.setColor(redrawContext.getColor(3));
                } else {
                    this.autoTextElement.setColor(redrawContext.getColor(1));
                }
                this.autoTextElement.setPosition(0, n3);
            }
        } else {
            n2 = this.positions.length / 2;
        }
        for (n = 0; n < n2; ++n) {
            if (!(!this.compositeDirty[3 + n])) {
                Bitmap bitmap = this.getBitmap((n == this.selectedIndex ? n << 1 : (n << 1) + 1) + 3);
                if (this.composites[3 + n] == null) {
                    this.composites[3 + n] = hWGManager.getComposite(bitmap.getWidth(), bitmap.getHeight());
                    this.composites[3 + n].setPosition(this.positions[2 * n], this.positions[2 * n + 1]);
                    this.composites[0].addDrawable(this.composites[3 + n], 60);
                }
                this.composites[3 + n].clearDrawables();
                this.composites[3 + n].addDrawable(bitmap, 0);
            }
        }
    }

    public void setValue(int n) {
        if (this.model != null) {
            super.setValue(n);
        }
    }

    private void calculateAngle() {
        if (this.animation == null || !this.animation.isAnimating()) {
            if (this.angles != null && this.selectedIndex < this.angles.length) {
                this.angle = this.angles[this.selectedIndex];
            } else {
                this.angle = 225.0f + (float)this.selectedIndex * this.stepAngle;
            }
        }
    }
}

