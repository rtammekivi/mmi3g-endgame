/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view.evolution;

import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.tghu.hmi.view.AbstractRangeWidget;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.HWGManager;
import de.audi.tghu.hmi.view.RedrawContext;
import de.audi.tghu.hmi.view.Theme;
import fi.hybrid.a2dg.Graphics2D;
import fi.hybrid.a2dg.Path;
import fi.hybrid.hwg.Bitmap;
import fi.hybrid.hwg.Composite;
import fi.hybrid.hwg.Font;
import fi.hybrid.hwg.TextElement;

public class ProgressBarWidgetEvolution
extends AbstractRangeWidget {
    private String minText = "min";
    private String maxText = "max";
    private static TextElement beginTextElement = null;
    private static TextElement endTextElement = null;
    private static Path rulerPath;
    private static Bitmap rulerTexture;
    private static Path roundedRect;
    private final boolean horizontal;
    private final boolean discrete;
    private int[] textIds;

    public ProgressBarWidgetEvolution() {
        this.horizontal = true;
        this.discrete = true;
        this.setLimits(0, 100, 10);
    }

    public ProgressBarWidgetEvolution(int n, int n2, int n3, int n4) {
        this();
        this.setBounds(n, n2, n3, n4);
        this.setLimits(0, 100, 10);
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
        if (rulerPath == null) {
            rulerPath = new Path(16, 64);
        }
        rulerPath.clear();
        if (roundedRect == null) {
            roundedRect = new Path(16, 64);
        }
        roundedRect.clear();
    }

    public void render(RedrawContext redrawContext) {
        if (this.compositeDirty[0]) {
            if (rulerTexture == null) {
                rulerTexture = this.terminal.getHWGManager().getBitmap(1, this.width, this.height);
            }
            Graphics2D graphics2D = Graphics2D.getInstance();
            graphics2D.bindTarget(rulerTexture);
            graphics2D.clear(0);
            int n = 320;
            int n2 = 8;
            int n3 = 6;
            int n4 = 0;
            int n5 = 0;
            int n6 = 0;
            graphics2D.setStroke(Theme.graphics(RedrawContext.redPaint));
            rulerPath.clear();
            n5 = 55 + n3;
            n6 = 57 + n4;
            rulerPath.appendLine(n5, n6, n5, n6 + 11);
            rulerPath.appendLine(n5 + n - 4, n6, n5 + n - 4, n6 + 11);
            graphics2D.setStrokeWidth(1.0f);
            graphics2D.strokePath(rulerPath);
            int n7 = 55 + n3;
            int n8 = 20 + n4;
            int n9 = 30;
            graphics2D.setFill(Theme.graphics(RedrawContext.redPaint));
            graphics2D.setStrokeWidth(1.0f);
            int n10 = (this.currentValue + 5) / 10;
            roundedRect.clear();
            for (int i = 1; i <= n2; ++i) {
                int n11 = 41;
                roundedRect.appendRoundedRectangle(n7 + (i - 1) * n11, n8, 30.0f, 30.0f, 6.5f, 6.5f);
                if (i == n10) {
                    graphics2D.fillPath(roundedRect);
                }
            }
            graphics2D.strokePath(roundedRect);
            graphics2D.releaseTarget();
            this.renderTexts(redrawContext, n, n5, n6);
        }
    }

    private void renderTexts(RedrawContext redrawContext, int n, int n2, int n3) {
        if (this.textIds.length >= 1 && this.textIds[0] != -1) {
            this.minText = this.screenFactory.getText(this.textIds[0]);
        }
        if (this.textIds.length >= 2 && this.textIds[1] != -1) {
            this.maxText = this.screenFactory.getText(this.textIds[1]);
        }
        Font font = redrawContext.getCurrentFont();
        if (this.composites[0] == null) {
            HWGManager hWGManager = this.terminal.getHWGManager();
            this.composites[0] = hWGManager.getComposite(this.width, this.height);
            Composite composite = this.composites[0];
            composite.setPosition(this.x, this.y);
            hWGManager.addDrawable(composite, this.compositeID);
            if (beginTextElement == null) {
                beginTextElement = hWGManager.getTextElement(font, this.minText, redrawContext.getColor(1));
            }
            if (endTextElement == null) {
                endTextElement = hWGManager.getTextElement(font, this.maxText, redrawContext.getColor(1));
            }
            composite.addDrawable(rulerTexture, 0);
            composite.addDrawable(beginTextElement, 0);
            composite.addDrawable(endTextElement, 0);
        }
        this.composites[0].setOpacity(this.opacity);
        beginTextElement.setPosition(n2 - beginTextElement.getWidth() / 2, n3 + 47);
        endTextElement.setPosition(n2 + n - 4 - endTextElement.getWidth() / 2, n3 + 47);
    }

    public void setTextIds(int[] nArray) {
        this.textIds = nArray;
    }

    protected void updateValue() {
        super.updateValue();
        this.setCompositeDirty(0);
    }
}

