/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view.evolution;

import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.GeoPosWidget;
import de.audi.tghu.hmi.view.HWGManager;
import de.audi.tghu.hmi.view.RedrawContext;
import fi.hybrid.a2dg.Graphics2D;
import fi.hybrid.a2dg.Path;
import fi.hybrid.a2dg.SolidPaint;
import fi.hybrid.hwg.Bitmap;
import fi.hybrid.hwg.Composite;
import fi.hybrid.a2dg.Paint;
import fi.hybrid.hwg.Drawable;

public class GeoPosWidgetEvolution
extends GeoPosWidget {
    private static final int DISTANCE_TO_BORDER = 5;
    private Composite clippingBackgroundRow1 = null;
    private Composite clippingBackgroundRow2 = null;
    private Bitmap roundedBorder1 = null;
    private Bitmap roundedMasking1 = null;
    private Bitmap roundedMasking2 = null;
    private Path roundedBorderPath1 = null;
    private byte[] roundedBorderCmds = null;
    private float[] roundedBorderPoly1 = null;
    private Bitmap roundedBorder2 = null;
    private Path roundedBorderPath2 = null;
    private float[] roundedBorderPoly2 = null;
    private Composite clippingHighlighted1 = null;
    private Composite clippingHighlighted2 = null;

    public void render(final RedrawContext redrawContext) {
        if (super.composites == null || super.compositeDirty == null) {
            AbstractWidget.logChannel.log(10000000, "GeoPosWidgetEvolution#render composites = %1 compositeDirty = %2", super.composites, super.compositeDirty);
            return;
        }
        AbstractWidget.logChannel.log(100000000, "GeoPosWidgetEvolution#render this: %1 width: %2", this, super.width);
        final int n = super.terminal.getLayout().getRowHeight() - 1;
        if (super.visibleRows == 1 && super.lineOffset == 1) {
            this.evaluateRow(redrawContext, 1, n);
        }
        else {
            for (int i = 0; i < super.visibleRows; ++i) {
                this.evaluateRow(redrawContext, i, n);
            }
        }
        for (int j = 0; j < super.composites.length; ++j) {
            if (super.compositeDirty[j] && super.composites[j] != null) {
                super.composites[j].clearDrawables();
            }
        }
        this.renderBackgroundImage(n);
        this.renderBackgroundBorders(redrawContext);
        this.renderMaskingBorders();
        if (this.isHighlighted()) {
            this.renderHighlightedImage(n);
        }
    }

    private void renderBackgroundBorders(RedrawContext redrawContext) {
        if (this.compositeDirty[0] && this.composites[0] != null) {
            if (this.roundedBorderPath1 == null) {
                this.buildPath1();
            }
            if (this.roundedBorder1 == null) {
                this.buildBorder1(redrawContext);
            }
            this.composites[0].addDrawable(this.roundedBorder1, -1);
        }
        if (this.compositeDirty[1] && this.composites[1] != null) {
            if (this.roundedBorderPath2 == null) {
                this.buildPath2();
            }
            if (this.roundedBorder2 == null) {
                this.buildBorder2(redrawContext);
            }
            this.composites[1].addDrawable(this.roundedBorder2, -1);
        }
    }

    private void buildBorder1(RedrawContext redrawContext) {
        this.roundedBorder1 = this.terminal.getHWGManager().getBitmap(3, this.clippingBackgroundRow1.getWidth() + 1, this.clippingBackgroundRow1.getHeight() + 1);
        this.roundedBorder1.setPosition(this.cellWidgetTable[0][GeoPosWidget.valueCellMapping[0]].getLeftPosition() - 5, 0);
        this.renderBorder(redrawContext, this.roundedBorder1, this.roundedBorderPath1);
    }

    private void buildBorder2(RedrawContext redrawContext) {
        this.roundedBorder2 = this.terminal.getHWGManager().getBitmap(3, this.clippingBackgroundRow2.getWidth() + 1, this.clippingBackgroundRow2.getHeight() + 1);
        this.roundedBorder2.setPosition(this.cellWidgetTable[1][GeoPosWidget.valueCellMapping[0]].getLeftPosition() - 5, 0);
        this.renderBorder(redrawContext, this.roundedBorder2, this.roundedBorderPath2);
    }

    private void buildPath1() {
        this.roundedBorderPath1 = new Path(10, 30);
        if (this.roundedBorderCmds == null) {
            this.roundedBorderCmds = new byte[]{2, 4, 20, 4, 20, 4, 20, 4, 20, 0};
        }
        if (this.roundedBorderPoly1 == null) {
            this.roundedBorderPoly1 = new float[30];
        }
        this.roundedBorderPath1.append(this.roundedBorderCmds, this.roundedBorderPoly1);
        this.calculateRoundedPoly(this.roundedBorderPoly1, this.clippingBackgroundRow1.getWidth(), this.clippingBackgroundRow1.getHeight());
        this.roundedBorderPath1.modify(0, 10, this.roundedBorderPoly1, 0);
    }

    private void buildPath2() {
        this.roundedBorderPath2 = new Path(10, 30);
        if (this.roundedBorderCmds == null) {
            this.roundedBorderCmds = new byte[]{2, 4, 20, 4, 20, 4, 20, 4, 20, 0};
        }
        if (this.roundedBorderPoly2 == null) {
            this.roundedBorderPoly2 = new float[30];
        }
        this.roundedBorderPath2.append(this.roundedBorderCmds, this.roundedBorderPoly2);
        this.calculateRoundedPoly(this.roundedBorderPoly2, this.clippingBackgroundRow2.getWidth(), this.clippingBackgroundRow2.getHeight());
        this.roundedBorderPath2.modify(0, 10, this.roundedBorderPoly2, 0);
    }

    private void renderBorder(final RedrawContext redrawContext, final Bitmap bitmap, final Path path) {
        final Graphics2D instance = Graphics2D.getInstance();
        instance.getTransform().translate(0.5f, 0.5f);
        instance.bindTarget(bitmap);
        instance.clear(0);
        instance.setStroke(RedrawContext.whitePaint);
        instance.strokePath(path);
        instance.getTransform().setIdentity();
        instance.releaseTarget();
        SolidPaint solidPaint;
        final int currentVisState = this.getCurrentVisState();
        if (currentVisState == 3) {
            solidPaint = redrawContext.getPaint(1);
        }
        else {
            solidPaint = redrawContext.getPaint(currentVisState);
        }
        bitmap.setModulateColor(solidPaint.getColor() - 0xAE000000);
    }

    private void renderMaskingBorders() {
        if (this.compositeDirty[0] && this.composites[0] != null) {
            if (this.roundedMasking1 == null) {
                this.roundedMasking1 = this.terminal.getHWGManager().getBitmap(3, this.clippingBackgroundRow1.getWidth(), this.clippingBackgroundRow1.getHeight());
                this.renderMask(this.roundedMasking1, this.roundedBorderPath1);
            }
            this.clippingBackgroundRow1.setMask(this.roundedMasking1);
        }
        if (this.compositeDirty[1] && this.composites[1] != null) {
            if (this.roundedMasking2 == null) {
                this.roundedMasking2 = this.terminal.getHWGManager().getBitmap(3, this.clippingBackgroundRow2.getWidth(), this.clippingBackgroundRow2.getHeight());
                this.renderMask(this.roundedMasking2, this.roundedBorderPath2);
            }
            this.clippingBackgroundRow2.setMask(this.roundedMasking2);
        }
    }

    private void renderMask(Bitmap bitmap, Path path) {
        Graphics2D graphics2D = Graphics2D.getInstance();
        graphics2D.bindTarget(bitmap);
        graphics2D.clear(0);
        graphics2D.setFill(RedrawContext.whitePaint);
        graphics2D.fillPath(path);
        graphics2D.releaseTarget();
        bitmap.setPosition(0, 0);
    }

    private void calculateRoundedPoly(float[] fArray, int n, int n2) {
        fArray[0] = 5.0f;
        fArray[1] = 0.0f;
        fArray[2] = (float)n - 5.0f;
        fArray[3] = 0.0f;
        fArray[4] = 5.0f;
        fArray[5] = 5.0f;
        fArray[6] = 0.0f;
        fArray[7] = n;
        fArray[8] = 5.0f;
        fArray[9] = n;
        fArray[10] = (float)n2 - 5.0f;
        fArray[11] = 5.0f;
        fArray[12] = 5.0f;
        fArray[13] = 0.0f;
        fArray[14] = (float)n - 5.0f;
        fArray[15] = n2;
        fArray[16] = 5.0f;
        fArray[17] = n2;
        fArray[18] = 5.0f;
        fArray[19] = 5.0f;
        fArray[20] = 0.0f;
        fArray[21] = 0.0f;
        fArray[22] = (float)n2 - 5.0f;
        fArray[23] = 0.0f;
        fArray[24] = 5.0f;
        fArray[25] = 5.0f;
        fArray[26] = 5.0f;
        fArray[27] = 0.0f;
        fArray[28] = 5.0f;
        fArray[29] = 0.0f;
    }

    private void renderBackgroundImage(int n) {
        Bitmap bitmap;
        if (this.compositeDirty[0] && this.composites[0] != null) {
            bitmap = this.getCurrentBitmap(0);
            bitmap.setPosition(0, 0);
            if (this.clippingBackgroundRow1 == null) {
                this.clippingBackgroundRow1 = this.terminal.getHWGManager().getComposite(this.cellWidgetTable[0][GeoPosWidget.valueCellMapping[4]].getRightPosition() - this.cellWidgetTable[0][GeoPosWidget.valueCellMapping[0]].getLeftPosition() + 5, n);
            } else {
                this.clippingBackgroundRow1.clearDrawables();
            }
            this.clippingBackgroundRow1.setPosition(this.cellWidgetTable[0][GeoPosWidget.valueCellMapping[0]].getLeftPosition() - 5, 0);
            this.clippingBackgroundRow1.addDrawable(bitmap, 0);
            this.composites[0].addDrawable(this.clippingBackgroundRow1, 1);
        }
        if (this.compositeDirty[1] && this.composites[1] != null) {
            bitmap = this.getCurrentBitmap(0);
            bitmap.setPosition(0, 0);
            if (this.clippingBackgroundRow2 == null) {
                this.clippingBackgroundRow2 = this.terminal.getHWGManager().getComposite(this.cellWidgetTable[1][GeoPosWidget.valueCellMapping[4]].getRightPosition() - this.cellWidgetTable[1][GeoPosWidget.valueCellMapping[0]].getLeftPosition() + 5, n);
            } else {
                this.clippingBackgroundRow2.clearDrawables();
            }
            this.clippingBackgroundRow2.setPosition(this.cellWidgetTable[1][GeoPosWidget.valueCellMapping[0]].getLeftPosition() - 5, 0);
            this.clippingBackgroundRow2.addDrawable(bitmap, 0);
            this.composites[1].addDrawable(this.clippingBackgroundRow2, 1);
        }
    }

    private void renderHighlightedImage(int n) {
        Bitmap bitmap = this.getBitmap(2);
        bitmap.setPosition(-10, -2);
        if (this.inputField >= 0 && this.inputField <= 4) {
            int n2 = this.cellWidgetTable[this.inputType][GeoPosWidget.valueCellMapping[this.inputField]].getLeftPosition() - this.cellWidgetTable[this.inputType][GeoPosWidget.valueCellMapping[0]].getLeftPosition() + 5;
            int n3 = this.cellWidgetTable[this.inputType][GeoPosWidget.valueCellMapping[this.inputField]].getWidth();
            if (this.inputField == 0) {
                n2 -= 5;
                n3 += 5;
            }
            if (this.compositeDirty[0] && this.composites[0] != null && this.inputType == 0) {
                this.releaseAndDestroyClipping(this.clippingHighlighted1);
                this.clippingHighlighted1 = this.terminal.getHWGManager().getComposite(n3, n);
                this.clippingHighlighted1.setPosition(n2, 0);
                this.clippingHighlighted1.addDrawable(bitmap, 0);
                this.clippingBackgroundRow1.addDrawable(this.clippingHighlighted1, 0);
            }
            if (this.compositeDirty[1] && this.composites[1] != null && this.inputType == 1) {
                this.releaseAndDestroyClipping(this.clippingHighlighted2);
                this.clippingHighlighted2 = this.terminal.getHWGManager().getComposite(n3, n);
                this.clippingHighlighted2.setPosition(n2, 0);
                this.clippingHighlighted2.addDrawable(bitmap, 0);
                this.clippingBackgroundRow2.addDrawable(this.clippingHighlighted2, 0);
            }
        } else {
            if (this.compositeDirty[0] && this.composites[0] != null) {
                this.releaseAndDestroyClipping(this.clippingHighlighted1);
                this.clippingHighlighted1 = this.terminal.getHWGManager().getComposite(this.clippingBackgroundRow1.getWidth(), n);
                this.clippingHighlighted1.setPosition(0, 0);
                this.clippingHighlighted1.addDrawable(bitmap, 0);
                this.clippingBackgroundRow1.addDrawable(this.clippingHighlighted1, 0);
            }
            if (this.compositeDirty[1] && this.composites[1] != null) {
                this.releaseAndDestroyClipping(this.clippingHighlighted2);
                this.clippingHighlighted2 = this.terminal.getHWGManager().getComposite(this.clippingBackgroundRow2.getWidth(), n);
                this.clippingHighlighted2.setPosition(0, 0);
                this.clippingHighlighted2.addDrawable(bitmap, 0);
                this.clippingBackgroundRow2.addDrawable(this.clippingHighlighted2, 0);
            }
        }
    }

    protected int getWidthForDirectionChar() {
        return 45;
    }

    private void releaseAndDestroyClipping(Composite composite) {
        if (composite != null) {
            HWGManager hWGManager = this.terminal.getHWGManager();
            composite.clearDrawables();
            composite.setMask(null);
            hWGManager.releaseDrawable(composite);
            hWGManager.destroyDrawable(composite);
        }
    }

    public void disconnecting() {
        super.disconnecting();
        this.destroyHWGRessources();
    }

    private void destroyHWGRessources() {
        HWGManager hWGManager = this.terminal.getHWGManager();
        if (this.clippingBackgroundRow1 != null) {
            this.clippingBackgroundRow1.clearDrawables();
            this.clippingBackgroundRow1.setMask(null);
            hWGManager.destroyDrawable(this.clippingBackgroundRow1);
            this.clippingBackgroundRow1 = null;
        }
        if (this.clippingBackgroundRow2 != null) {
            this.clippingBackgroundRow2.clearDrawables();
            this.clippingBackgroundRow2.setMask(null);
            hWGManager.destroyDrawable(this.clippingBackgroundRow2);
            this.clippingBackgroundRow2 = null;
        }
        if (this.clippingHighlighted1 != null) {
            this.clippingHighlighted1.clearDrawables();
            this.clippingHighlighted1.setMask(null);
            hWGManager.destroyDrawable(this.clippingHighlighted1);
            this.clippingHighlighted1 = null;
        }
        if (this.clippingHighlighted2 != null) {
            this.clippingHighlighted2.clearDrawables();
            this.clippingHighlighted2.setMask(null);
            hWGManager.destroyDrawable(this.clippingHighlighted2);
            this.clippingHighlighted2 = null;
        }
        if (this.roundedBorder1 != null) {
            hWGManager.destroyDrawable(this.roundedBorder1);
            this.roundedBorder1 = null;
        }
        if (this.roundedBorder2 != null) {
            hWGManager.destroyDrawable(this.roundedBorder2);
            this.roundedBorder2 = null;
        }
        if (this.roundedMasking1 != null) {
            hWGManager.destroyDrawable(this.roundedMasking1);
            this.roundedMasking1 = null;
        }
        if (this.roundedMasking2 != null) {
            hWGManager.destroyDrawable(this.roundedMasking2);
            this.roundedMasking2 = null;
        }
        if (this.roundedBorderPath1 != null) {
            this.roundedBorderPath1.dispose();
            this.roundedBorderPath1 = null;
        }
        if (this.roundedBorderPath2 != null) {
            this.roundedBorderPath2.dispose();
            this.roundedBorderPath2 = null;
        }
    }

    private Bitmap getCurrentBitmap(int n) {
        int n2 = 2;
        if (this.isEnabled()) {
            n2 = 1;
        }
        return this.getBitmap(n2 + n - 1);
    }

    protected int getDistanceToBorder() {
        return 5;
    }

    public void setSDSMode(boolean bl) {
    }

    public boolean isEnumerable(int n) {
        return false;
    }
}

