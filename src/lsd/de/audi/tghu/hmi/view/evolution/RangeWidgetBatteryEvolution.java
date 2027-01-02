/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view.evolution;

import de.audi.atip.base.Framework;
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

public class RangeWidgetBatteryEvolution
extends AbstractRangeWidget {
    private static final String ZERO_PER_CENT = "0%";
    private static final String FIFTY_PER_CENT = "50%";
    private static final String HUNDRED_PER_CENT = "100%";
    private static TextElement zeroPerCentTextElement = null;
    private static TextElement fiftyPerCentTextElement = null;
    private static TextElement oneHundredPerCentTextElement = null;
    private static Path ruler;
    private static Bitmap rulerTexture;
    private static Path roundedRect;
    private boolean basicSkin;
    private static int rulerX0;
    private static int rulerY0;
    private static int rulerXmiddle;
    private static int rulerXright;
    private static int rectX0;
    private static int rectY0;
    private static int rectDeltaX;
    private static int rectXwidth;
    private static int rectYheight;
    private static int textY0;

    public RangeWidgetBatteryEvolution() {
        if (Framework.getSysApp().getCurrentSkinChoice().getValue() == 1) {
            this.basicSkin = true;
        }
        if (this.basicSkin) {
            rulerX0 = 25;
            rulerY0 = 26;
            rulerXmiddle = 99;
            rulerXright = 202;
            rectX0 = 27;
            rectY0 = 10;
            rectDeltaX = 20;
            rectXwidth = 15;
            rectYheight = 15;
            textY0 = 23;
        } else {
            rulerX0 = 50;
            rulerY0 = 51;
            rulerXmiddle = 205;
            rulerXright = 410;
            rectX0 = 55;
            rectY0 = 20;
            rectDeltaX = 41;
            rectXwidth = 30;
            rectYheight = 30;
            textY0 = 47;
        }
        this.setLimits(0, 100, 10);
        this.currentValue = 70;
    }

    public RangeWidgetBatteryEvolution(int n, int n2, int n3, int n4) {
        this();
        if (this.basicSkin) {
            n = n / 2 + 40;
            n2 = n2 / 2 + 60;
        }
        this.setBounds(n, n2, n3, n4);
        this.setLimits(0, 100, 10);
        this.currentValue = 70;
    }

    protected int getCompositeCount() {
        return 1;
    }

    public void connected(HMITerminalImpl hMITerminalImpl, AbstractScreenFactory abstractScreenFactory, boolean bl) {
        super.connected(hMITerminalImpl, abstractScreenFactory, bl);
        this.initializePaths();
        this.setCompositesDirty(true);
    }

    public void disconnecting() {
        this.freeComposites();
        HWGManager hWGManager = this.terminal.getHWGManager();
        if (rulerTexture != null) {
            hWGManager.destroyDrawable(rulerTexture);
            rulerTexture = null;
        }
        if (zeroPerCentTextElement != null) {
            hWGManager.destroyDrawable(zeroPerCentTextElement);
            zeroPerCentTextElement = null;
        }
        if (fiftyPerCentTextElement != null) {
            hWGManager.destroyDrawable(fiftyPerCentTextElement);
            fiftyPerCentTextElement = null;
        }
        if (oneHundredPerCentTextElement != null) {
            hWGManager.destroyDrawable(oneHundredPerCentTextElement);
            oneHundredPerCentTextElement = null;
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
            int n = 6;
            int n2 = 0;
            Graphics2D graphics2D = Graphics2D.getInstance();
            graphics2D.bindTarget(rulerTexture);
            graphics2D.clear(0);
            graphics2D.setStroke(Theme.graphics(RedrawContext.redPaint));
            int n3 = rulerX0 + n;
            int n4 = rulerY0 + n2;
            ruler.clear();
            ruler.appendLine(n3, n4, n3, n4 + 11);
            ruler.appendLine(n3 + rulerXmiddle, n4, n3 + rulerXmiddle, n4 + 11);
            ruler.appendLine(n3 + rulerXright, n4, n3 + rulerXright, n4 + 11);
            graphics2D.setStrokeWidth(1.0f);
            graphics2D.strokePath(ruler);
            graphics2D.setFill(Theme.graphics(RedrawContext.redPaint));
            int n5 = rectX0 + n;
            int n6 = rectY0 + n2;
            int n7 = rectDeltaX;
            int n8 = (this.currentValue + 5) / 10;
            roundedRect.clear();
            for (int i = 1; i <= 10; ++i) {
                if (this.basicSkin) {
                    roundedRect.appendRectangle(n5 + (i - 1) * n7, n6, rectXwidth, rectYheight);
                } else {
                    roundedRect.appendRoundedRectangle(n5 + (i - 1) * n7, n6, rectXwidth, rectYheight, 6.5f, 6.5f);
                }
                graphics2D.setStrokeWidth(1.0f);
                if (i == n8) {
                    graphics2D.fillPath(roundedRect);
                }
            }
            graphics2D.strokePath(roundedRect);
            graphics2D.releaseTarget();
            Font font = redrawContext.getCurrentFont();
            if (this.composites[0] == null) {
                HWGManager hWGManager = this.terminal.getHWGManager();
                this.composites[0] = hWGManager.getComposite(this.width, this.height);
                Composite composite = this.composites[0];
                composite.setPosition(this.x, this.y);
                hWGManager.addDrawable(composite, this.compositeID);
                if (zeroPerCentTextElement == null) {
                    zeroPerCentTextElement = hWGManager.getTextElement(font, ZERO_PER_CENT, redrawContext.getColor(1));
                }
                if (fiftyPerCentTextElement == null) {
                    fiftyPerCentTextElement = hWGManager.getTextElement(font, FIFTY_PER_CENT, redrawContext.getColor(1));
                }
                if (oneHundredPerCentTextElement == null) {
                    oneHundredPerCentTextElement = hWGManager.getTextElement(font, HUNDRED_PER_CENT, redrawContext.getColor(1));
                }
                composite.addDrawable(rulerTexture, 0);
                composite.addDrawable(zeroPerCentTextElement, 0);
                composite.addDrawable(fiftyPerCentTextElement, 0);
                composite.addDrawable(oneHundredPerCentTextElement, 0);
            }
            this.composites[0].setOpacity(this.opacity);
            zeroPerCentTextElement.setPosition(n3 - zeroPerCentTextElement.getWidth() / 2, n4 + textY0);
            fiftyPerCentTextElement.setPosition(n3 + rulerXmiddle - fiftyPerCentTextElement.getWidth() / 2, n4 + textY0);
            oneHundredPerCentTextElement.setPosition(n3 + rulerXright - oneHundredPerCentTextElement.getWidth() / 2, n4 + textY0);
        }
    }

    protected void updateValue() {
        super.updateValue();
        this.setCompositeDirty(0);
    }
}

