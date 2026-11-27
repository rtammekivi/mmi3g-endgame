/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view.evolution;

import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.tghu.hmi.view.AbstractTimerWidget;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.HWGManager;
import de.audi.tghu.hmi.view.IMenuManager;
import de.audi.tghu.hmi.view.Layout;
import de.audi.tghu.hmi.view.RedrawContext;
import de.audi.tghu.hmi.view.SharedRessourcenStorage;
import de.audi.tghu.hmi.view.TextToolExport;
import de.audi.tghu.hmi.view.evolution.SharedStorageComboboxTimer;
import fi.hybrid.a2dg.Graphics2D;
import fi.hybrid.a2dg.Path;
import fi.hybrid.a2dg.SolidPaint;
import fi.hybrid.hwg.Bitmap;
import fi.hybrid.hwg.Composite;
import fi.hybrid.a2dg.Paint;
import fi.hybrid.hwg.Drawable;

public class TimerWidgetEvolution
extends AbstractTimerWidget
implements SharedStorageComboboxTimer,
TextToolExport {
    private static final int DISTANCE_TO_BORDER = 8;
    private Composite clippingBackgroundRow1 = null;
    private Composite clippingBackgroundRow2 = null;
    private Path roundedBorderPath = null;
    private byte[] roundedBorderCmds = null;
    private float[] roundedBorderPoly = null;
    private Composite clippingHighlighted1 = null;
    private Composite clippingHighlighted2 = null;
    int startX;
    int boxWidth;
    int boxHeight;
    private SharedRessourcenStorage sharedStorage;

    public void render(RedrawContext redrawContext) {
        if (this.composites == null || this.compositeDirty == null) {
            AbstractWidget.logChannel.log(10000000, "TimerWidgetEvolution#render composites = %1 compositeDirty = %2", (Object)this.composites, (Object)this.compositeDirty);
            return;
        }
        AbstractWidget.logChannel.log(100000000, "TimerWidgetEvolution#render this: %1 width: %2", (Object)this, (long)this.width);
        this.boxHeight = this.terminal.getLayout().getRowHeight() - 1;
        for (int i = 0; i < this.composites.length; ++i) {
            if (!(!this.compositeDirty[i] || this.composites[i] == null)) {
                this.evaluateRow(redrawContext, i, this.boxHeight);
                this.composites[i].clearDrawables();
                this.startX = this.cellWidgetTable[i][1].getLeftPosition() - 8;
            }
        }
        this.boxWidth = this.width - this.startX + 1;
        this.handleWidthChange();
        this.renderBackgroundImage();
        this.renderBackgroundBorders(redrawContext);
        this.renderMaskingBorders();
        if (this.isEnabled() && (this.isHighlighted() || this.editedTimerCell > -1)) {
            this.renderHighlighting();
        }
    }

    public void handleWidthChange() {
        if (this.clippingBackgroundRow1 != null && this.clippingBackgroundRow1.getWidth() != this.boxWidth) {
            this.clippingBackgroundRow1.clearDrawables();
            this.terminal.getHWGManager().destroyDrawable(this.clippingBackgroundRow1);
            this.clippingBackgroundRow1 = null;
        }
        if (this.clippingBackgroundRow2 != null && this.clippingBackgroundRow2.getWidth() != this.boxWidth) {
            this.clippingBackgroundRow2.clearDrawables();
            this.terminal.getHWGManager().destroyDrawable(this.clippingBackgroundRow2);
            this.clippingBackgroundRow2 = null;
        }
        Composite composite = this.sharedStorage.getComposite(2);
        Composite composite2 = this.sharedStorage.getComposite(0);
        Composite composite3 = this.sharedStorage.getComposite(1);
        if (composite != null && composite.getWidth() != this.boxWidth || composite2 != null && composite2.getWidth() != this.boxWidth || composite3 != null && composite3.getWidth() != this.boxWidth) {
            this.destroyClosedCompositeElements();
            this.sharedStorage.setBitmapDirty(4, true);
            this.sharedStorage.setBitmapDirty(3, true);
            this.sharedStorage.setBitmapDirty(1, true);
            this.sharedStorage.setBitmapDirty(2, true);
        }
    }

    private void destroyClosedCompositeElements() {
        this.sharedStorage.destroyComposite(0);
        this.sharedStorage.destroyComposite(2);
        this.sharedStorage.destroyComposite(1);
    }

    private void buildPath1() {
        this.roundedBorderPath = new Path(10, 30);
        if (this.roundedBorderCmds == null) {
            this.roundedBorderCmds = new byte[]{2, 4, 20, 4, 20, 4, 20, 4, 20, 0};
        }
        if (this.roundedBorderPoly == null) {
            this.roundedBorderPoly = new float[30];
        }
        this.roundedBorderPath.append(this.roundedBorderCmds, this.roundedBorderPoly);
    }

    private void renderBackgroundBorders(RedrawContext redrawContext) {
        Bitmap bitmap;
        if (this.roundedBorderPath == null) {
            this.buildPath1();
            this.calculateRoundedPoly(this.roundedBorderPoly, this.boxWidth, this.boxHeight);
            this.roundedBorderPath.modify(0, 10, this.roundedBorderPoly, 0);
        }
        int n = 1;
        if (!this.isEnabled()) {
            n = 2;
        }
        if ((bitmap = this.sharedStorage.getBitmap(n)) == null) {
            bitmap = this.terminal.getHWGManager().getBitmap(3, 450, 45);
            this.renderBorder(redrawContext, bitmap, this.roundedBorderPath);
            bitmap.setPosition(this.startX, 0);
            this.sharedStorage.storeBitmap(n, bitmap);
            this.sharedStorage.setBitmapDirty(n, false);
        } else if (this.sharedStorage.isBitmapDirty(n)) {
            this.calculateRoundedPoly(this.roundedBorderPoly, this.boxWidth, this.boxHeight);
            this.roundedBorderPath.modify(0, 10, this.roundedBorderPoly, 0);
            this.renderBorder(redrawContext, bitmap, this.roundedBorderPath);
            bitmap.setPosition(this.startX, 0);
            this.sharedStorage.setBitmapDirty(n, false);
        }
        if (this.compositeDirty[0] && this.composites[0] != null) {
            this.composites[0].addDrawable(bitmap, -1);
        }
        if (this.timerType == 2 && this.compositeDirty[1] && this.composites[1] != null) {
            this.composites[1].addDrawable(bitmap, -1);
        }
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

    private void renderMask(Bitmap bitmap, Path path) {
        Graphics2D graphics2D = Graphics2D.getInstance();
        graphics2D.bindTarget(bitmap);
        graphics2D.clear(0);
        graphics2D.setFill(RedrawContext.whitePaint);
        graphics2D.fillPath(path);
        graphics2D.releaseTarget();
        bitmap.setPosition(0, 0);
    }

    private void renderMaskingBorders() {
        Bitmap bitmap = this.sharedStorage.getBitmap(4);
        if (bitmap == null) {
            bitmap = this.terminal.getHWGManager().getBitmap(3, 450, 45);
            this.renderMask(bitmap, this.roundedBorderPath);
            this.sharedStorage.storeBitmap(4, bitmap);
            this.sharedStorage.setBitmapDirty(4, false);
        } else if (this.sharedStorage.isBitmapDirty(4)) {
            this.renderMask(bitmap, this.roundedBorderPath);
            this.sharedStorage.setBitmapDirty(4, false);
        }
        if (this.compositeDirty[0] && this.composites[0] != null) {
            this.clippingBackgroundRow1.setMask(bitmap);
        }
        if (this.timerType == 2 && this.compositeDirty[1] && this.composites[1] != null) {
            this.clippingBackgroundRow2.setMask(bitmap);
        }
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

    private void renderBackgroundImage() {
        Bitmap bitmap;
        if (this.compositeDirty[0] && this.composites[0] != null) {
            bitmap = this.getCurrentBitmap(0);
            bitmap.setPosition(0, 0);
            if (this.clippingBackgroundRow1 == null) {
                this.clippingBackgroundRow1 = this.terminal.getHWGManager().getComposite(this.boxWidth, this.boxHeight);
            }
            this.clippingBackgroundRow1.clearDrawables();
            this.clippingBackgroundRow1.setPosition(this.startX, 0);
            this.clippingBackgroundRow1.addDrawable(bitmap, 0);
            this.composites[0].addDrawable(this.clippingBackgroundRow1, 1);
        }
        if (this.timerType == 2 && this.compositeDirty[1] && this.composites[1] != null) {
            bitmap = this.getCurrentBitmap(3);
            bitmap.setPosition(0, 0);
            if (this.clippingBackgroundRow2 == null) {
                this.clippingBackgroundRow2 = this.terminal.getHWGManager().getComposite(this.boxWidth, this.boxHeight);
            }
            this.clippingBackgroundRow2.clearDrawables();
            this.clippingBackgroundRow2.setPosition(this.startX, 0);
            this.clippingBackgroundRow2.addDrawable(bitmap, 0);
            this.composites[1].addDrawable(this.clippingBackgroundRow2, 1);
        }
    }

    private void renderHighlighting() {
        Bitmap bitmap = this.getBitmap(2);
        bitmap.setPosition(-10, -2);
        if (this.editedTimerCell == -1) {
            this.doInitialHighlighting(bitmap);
        } else if (this.timerType == 2 && this.editedTimerCell >= 2) {
            if (this.compositeDirty[1] && this.composites[1] != null) {
                this.highlightLine(1, bitmap);
            }
        } else if (this.compositeDirty[0] && this.composites[0] != null && this.editedTimerCell >= 0) {
            int n = this.editableCells[this.editedTimerCell].getWidth();
            int n2 = this.editableCells[this.editedTimerCell].getLeftPosition() - this.editableCells[0].getLeftPosition() + 8;
            if (this.clippingHighlighted1 != null && this.clippingHighlighted1.getWidth() != n) {
                this.releaseAndDestroyClipping(this.clippingHighlighted1);
                this.clippingHighlighted1 = null;
            }
            if (this.clippingHighlighted1 == null) {
                this.clippingHighlighted1 = this.terminal.getHWGManager().getComposite(n, this.boxHeight);
            }
            this.clippingHighlighted1.setPosition(n2, 0);
            this.clippingHighlighted1.addDrawable(bitmap, 0);
            this.clippingBackgroundRow1.addDrawable(this.clippingHighlighted1, 0);
        }
    }

    private void doInitialHighlighting(Bitmap bitmap) {
        if (this.compositeDirty[0] && this.composites[0] != null) {
            this.highlightLine(0, bitmap);
        }
        if (this.timerType == 2 && this.compositeDirty[1] && this.composites[1] != null) {
            this.highlightLine(1, bitmap);
        }
    }

    private void highlightLine(int n, Bitmap bitmap) {
        if (n == 1) {
            int n2 = this.clippingBackgroundRow1.getWidth();
            if (this.clippingHighlighted2 != null && this.clippingHighlighted2.getWidth() != n2) {
                this.releaseAndDestroyClipping(this.clippingHighlighted2);
                this.clippingHighlighted2 = null;
            }
            if (this.clippingHighlighted2 == null) {
                this.clippingHighlighted2 = this.terminal.getHWGManager().getComposite(n2, this.boxHeight);
            }
            this.clippingHighlighted2.setPosition(0, 0);
            this.clippingHighlighted2.addDrawable(bitmap, 0);
            this.clippingBackgroundRow2.addDrawable(this.clippingHighlighted2, 0);
        } else {
            int n3 = this.clippingBackgroundRow1.getWidth();
            if (this.clippingHighlighted1 != null && this.clippingHighlighted1.getWidth() != n3) {
                this.releaseAndDestroyClipping(this.clippingHighlighted1);
                this.clippingHighlighted1 = null;
            }
            if (this.clippingHighlighted1 == null) {
                this.clippingHighlighted1 = this.terminal.getHWGManager().getComposite(n3, this.boxHeight);
            }
            this.clippingHighlighted1.setPosition(0, 0);
            this.clippingHighlighted1.addDrawable(bitmap, 0);
            this.clippingBackgroundRow1.addDrawable(this.clippingHighlighted1, 0);
        }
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

    public void connected(HMITerminalImpl hMITerminalImpl, AbstractScreenFactory abstractScreenFactory, boolean bl) {
        super.connected(hMITerminalImpl, abstractScreenFactory, bl);
        if (this.sharedStorage == null) {
            this.sharedStorage = hMITerminalImpl.getSharedRessourcenStorageManager().getStorage("SharedStorageComboboxTimer", 6, 9, 0);
        }
        this.sharedStorage.destroyComposite(0);
        this.sharedStorage.destroyComposite(2);
        this.sharedStorage.destroyComposite(1);
    }

    public void disconnecting() {
        super.disconnecting();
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
        if (this.roundedBorderPath != null) {
            this.roundedBorderPath.dispose();
            this.roundedBorderPath = null;
        }
        this.startX = -1;
    }

    private Bitmap getCurrentBitmap(int n) {
        int n2 = 2;
        if (this.isEnabled()) {
            n2 = 1;
        }
        return this.getBitmap(n2 + n - 1);
    }

    protected int getDistanceToBorder() {
        return 8;
    }

    public void setEnabled(boolean bl) {
        if (this.isEnabled() != bl && this.terminal != null && this.composites != null) {
            for (int i = 0; i < this.composites.length; ++i) {
                if (this.composites[i] != null) {
                    this.composites[i].clearDrawables();
                }
            }
        }
        super.setEnabled(bl);
    }

    public void setSDSMode(boolean bl) {
    }

    public boolean isEnumerable(int n) {
        return false;
    }

    public void setVisible(boolean bl) {
        if (!bl) {
            if (this.clippingBackgroundRow1 != null) {
                this.clippingBackgroundRow1.clearDrawables();
                this.clippingBackgroundRow1.setMask(null);
            }
            if (this.clippingBackgroundRow2 != null) {
                this.clippingBackgroundRow2.clearDrawables();
                this.clippingBackgroundRow2.setMask(null);
            }
        }
        super.setVisible(bl);
    }

    public int[] getTextMaxDimension() {
        int[] nArray = new int[4];
        Layout layout = this.terminal.getLayout();
        int n = layout.getDistance(26);
        int n2 = layout.getDistance(27);
        int n3 = layout.getDistance(30);
        int n4 = layout.getDistance(36);
        nArray[0] = n - n4;
        nArray[1] = nArray[0];
        nArray[2] = -1;
        nArray[3] = this.height;
        if (this.parent != null && this.parent instanceof IMenuManager) {
            nArray[1] = this.parent.getWidth() - n2 - n4 + n3;
        }
        return nArray;
    }
}

