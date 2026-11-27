/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view.evolution;

import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.tghu.hmi.view.AbstractFishcanWidget;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.HWGManager;
import de.audi.tghu.hmi.view.RedrawContext;
import fi.hybrid.hwg.Bitmap;
import fi.hybrid.hwg.Composite;
import fi.hybrid.hwg.Drawable;

public class FishcanWidgetEvolution
extends AbstractFishcanWidget {
    static final int COMPOSITE_TOP = 0;
    static final int COMPOSITE_BOTTOM = 1;
    private static final int COMPOSITE_SUBTITLE = 2;
    private int compositeSubtitleYOffset = 0;
    private int moveBorders = 0;

    public FishcanWidgetEvolution() {
    }

    public FishcanWidgetEvolution(int n, int n2, int n3, int n4, int n5) {
        this.type = n;
        this.setBounds(n2, n3, n4, n5);
    }

    protected int getCompositeCount() {
        return 3;
    }

    public void connected(final HMITerminalImpl hmiTerminalImpl, final AbstractScreenFactory abstractScreenFactory, final boolean b) {
        this.initConnect(hmiTerminalImpl, abstractScreenFactory);
        this.moveBorders = 0;
        hmiTerminalImpl.getAnimationController().registerWidget(this, 2);
        if (super.multicolorBitmaps != null) {
            final int colorScheme = hmiTerminalImpl.getRedrawContext().getColorScheme();
            if (super.multicolorBitmaps.length > colorScheme) {
                super.bitmapIndices = super.multicolorBitmaps[colorScheme];
            }
        }
        this.resetComposites();
        this.setCompositeDirty(0);
        this.setCompositeDirty(1);
        if (super.type == 1 || super.type == 2) {
            this.setCompositeDirty(2);
        }
        this.propagateConnected(hmiTerminalImpl, abstractScreenFactory, b);
    }

    public void disconnecting() {
        this.freeComposites();
        this.propagateDisconnecting();
    }

    public void render(RedrawContext redrawContext) {
        HWGManager hWGManager;
        Bitmap bitmap;
        hWGManager = this.terminal.getHWGManager();
        if (this.compositeDirty[0]) {
            bitmap = hWGManager.getPermanentBitmap(this.bitmapIndices[0], 1);
            if (this.composites[0] == null) {
                this.composites[0] = hWGManager.getComposite(bitmap.getWidth(), bitmap.getHeight());
                hWGManager.addDrawable(this.composites[0], 30);
            }
            Composite composite = this.composites[0];
            composite.clearDrawables();
            composite.addDrawable(bitmap, 0);
            composite.setPosition(this.x, this.y + this.moveBorders);
        }
        if (this.compositeDirty[1]) {
            bitmap = hWGManager.getPermanentBitmap(this.bitmapIndices[1], 1);
            if (this.composites[1] == null) {
                this.composites[1] = hWGManager.getComposite(bitmap.getWidth(), bitmap.getHeight());
                hWGManager.addDrawable(this.composites[1], 30);
            }
            Composite composite = this.composites[1];
            composite.clearDrawables();
            composite.addDrawable(bitmap, 0);
            composite.setPosition(this.x, this.y + this.height - composite.getHeight() - this.moveBorders);
        }
        if (this.type != 0 && this.compositeDirty[2]) {
            bitmap = null;
            int n = 0;
            Composite composite2;
            if (this.type == 1) {
                bitmap = hWGManager.getPermanentBitmap(this.bitmapIndices[2], 1);
                this.composites[2] = hWGManager.getComposite(this.width, 2);
                n = hWGManager.getLayout().getDistance(12);
                this.compositeSubtitleYOffset = hWGManager.getLayout().getDistance(13);
            } else if (this.type == 2) {
                bitmap = hWGManager.getBitmap(this.bitmapIndices[2], 1);
                this.composites[2] = hWGManager.getComposite(this.width, 49);
                n = hWGManager.getLayout().getDistance(14);
                this.compositeSubtitleYOffset = hWGManager.getLayout().getDistance(15);
            } else {
                AbstractWidget.logChannel.log(10000, "FishcanWidgetEvolution#render unknown fishcan type: %1", (long)this.type);
                bitmap = this.getBitmap(0);
            }
            if (this.composites[2] != null && this.composites[2].getHeight() < bitmap.getHeight()) {
                hWGManager.destroyDrawable(this.composites[2]);
                this.composites[2] = null;
            }
            if (this.composites[2] == null) {
                this.composites[2] = hWGManager.getComposite(bitmap.getWidth(), bitmap.getHeight());
            }
            this.composites[2].clearDrawables();
            this.composites[2].addDrawable(bitmap, 0);
            hWGManager.addDrawable(this.composites[2], 31);
            composite2 = this.composites[2];
            composite2.setOpacity(this.opacity);
            composite2.setPosition(this.x + n, this.y + this.compositeSubtitleYOffset);
        }
    }

    public int getPosSubtitleLine() {
        return this.y + this.compositeSubtitleYOffset;
    }

    public void setOpacity(float f) {
        super.setOpacity(f);
        this.setOpacityOnSubtitleLine(f);
    }

    public void setBorderOpacity(float f) {
        if (this.composites != null) {
            for (int i = 0; i < this.composites.length; ++i) {
                if (this.composites[i] != null) {
                    this.composites[i].setOpacity(f);
                }
            }
        }
    }

    private void setOpacityOnSubtitleLine(float f) {
        if ((this.type == 1 || this.type == 2) && this.composites[2] != null) {
            this.composites[2].setOpacity(f);
        }
    }

    public void moveBorderComposites(float f) {
        this.moveBorders = (int)(f + 0.5f);
        Composite composite = this.composites[0];
        if (composite != null) {
            composite.setPosition(this.x, this.y + this.moveBorders);
        }
        if ((composite = this.composites[1]) != null) {
            composite.setPosition(this.x, this.y + this.height - composite.getHeight() - this.moveBorders);
        }
    }
}

