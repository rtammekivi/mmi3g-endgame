/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.HWGManager;
import fi.hybrid.hwg.Bitmap;
import fi.hybrid.hwg.Composite;
import java.util.ArrayList;
import fi.hybrid.hwg.Drawable;

public class DropShadowRenderer {
    public static final int TYPE_BOTTOM = 0;
    public static final int TYPE_BOTTOM_RIGHT_STRAIGHT = 1;
    public static final int TYPE_BOTTOM_RIGHT_SMOOTH = 2;
    private static final int COMPOSITE_BOTTOM = 0;
    private static final int COMPOSITE_CORNER = 1;
    private static final int COMPOSITE_RIGHT = 2;
    private static final int COMPOSITE_RIGHT_TOP = 3;
    private static final int SHADOW_HEIGHT = 16;
    private static final int SHADOW_OFFSET = 7;
    private static ArrayList dropShadowPool;
    private static int[] bitmapIndices;
    private Composite[] composites;
    private HMITerminalImpl terminal;
    private int type = 0;
    private int x = 0;
    private int y = 0;
    private int width = 0;
    private int height = 0;
    private int depth = 0;
    private boolean shown = false;
    private int compositeID = 0;
    private boolean reinitializationNeeded = false;

    private DropShadowRenderer() {
        this.composites = new Composite[4];
    }

    public static void setBitmaps(int[] nArray) {
        bitmapIndices = nArray;
    }

    public static DropShadowRenderer getDropShadow(final int n, final HMITerminalImpl hmiTerminalImpl, final int n2, final int n3, final int n4, final int n5, final int n6) {
        if (DropShadowRenderer.dropShadowPool == null) {
            DropShadowRenderer.dropShadowPool = new ArrayList(8);
        }
        DropShadowRenderer dropShadowRenderer = null;
        final int size = DropShadowRenderer.dropShadowPool.size();
        if (size > 0) {
            dropShadowRenderer = (DropShadowRenderer)DropShadowRenderer.dropShadowPool.remove(size - 1);
        }
        else {
            dropShadowRenderer = new DropShadowRenderer();
        }
        dropShadowRenderer.setParameters(n, hmiTerminalImpl, n2, n3, n4, n5, n6);
        return dropShadowRenderer;
    }

    public static void releaseDropShadow(DropShadowRenderer dropShadowRenderer) {
        dropShadowRenderer.shown = false;
        dropShadowRenderer.clear();
        dropShadowPool.add(dropShadowRenderer);
    }

    public void setParameters(int n, HMITerminalImpl hMITerminalImpl, int n2, int n3, int n4, int n5, int n6) {
        if (this.type != n || this.width != n4 || this.height != n5) {
            this.reinitializationNeeded = true;
        }
        this.type = n;
        this.terminal = hMITerminalImpl;
        this.x = n2;
        this.y = n3;
        this.width = n4;
        this.height = n5;
        this.depth = n6;
    }

    private void clear() {
        HWGManager hWGManager = this.terminal.getHWGManager();
        for (int i = 0; i < this.composites.length; ++i) {
            if (this.composites[i] != null) {
                this.composites[i].clearDrawables();
                hWGManager.destroyDrawable(this.composites[i]);
                this.composites[i] = null;
            }
        }
    }

    public void hide() {
        this.shown = false;
        for (int i = 0; i < this.composites.length; ++i) {
            if (this.composites[i] != null) {
                this.terminal.getHWGManager().releaseDrawable(this.composites[i], this.compositeID);
            }
        }
    }

    public void show(int n) {
        this.compositeID = n;
        if (this.reinitializationNeeded) {
            this.hide();
            this.clear();
            this.reinitializationNeeded = false;
        }
        this.shown = true;
        switch (this.type) {
            case 0: {
                this.renderBottomShadow();
                break;
            }
            case 1: {
                this.renderBottomRightStraightShadow();
                break;
            }
            case 2: {
                this.renderBottomRightSmoothShadow();
                break;
            }
            default: {
                AbstractWidget.logChannel.log(10000, "DropShadowRenderer#show unknown shadow type: %1", (long)this.type);
            }
        }
        HWGManager hWGManager = this.terminal.getHWGManager();
        for (int i = 0; i < this.composites.length; ++i) {
            if (this.composites[i] != null) {
                hWGManager.addDrawable(this.composites[i], this.depth, n);
            }
        }
    }

    public boolean isShown() {
        return this.shown;
    }

    private void renderBottomShadow() {
        if (this.width < 1) {
            AbstractWidget.logChannel.log(10000, "DropShadowRenderer#renderBottomShadow dimensions too small width: %1 (>0)", (long)this.width);
            return;
        }
        HWGManager hWGManager = this.terminal.getHWGManager();
        if (this.composites[0] == null) {
            this.composites[0] = hWGManager.getComposite(this.width, 15);
            this.composites[0].addDrawable(this.getBitmap(0), 0);
        }
        this.composites[0].setPosition(this.x, this.y + this.height - 7);
    }

    private void renderBottomRightStraightShadow() {
        if (this.width < 10) {
            AbstractWidget.logChannel.log(10000, "DropShadowRenderer#renderBottomRightStraightShadow dimensions too small width: %1 (>9)", (long)this.width);
            return;
        }
        HWGManager hWGManager = this.terminal.getHWGManager();
        if (this.composites[0] == null) {
            this.composites[0] = hWGManager.getComposite(this.width - 9, 16);
            this.composites[0].addDrawable(this.getBitmap(0), 0);
        }
        this.composites[0].setPosition(this.x, this.y + this.height - 7);
        if (this.composites[1] == null) {
            this.composites[1] = hWGManager.getComposite(16, 16);
            this.composites[1].addDrawable(this.getBitmap(1), 0);
        }
        this.composites[1].setPosition(this.x + this.width - 9, this.y + this.height - 10);
        if (this.composites[2] == null) {
            this.composites[2] = hWGManager.getComposite(8, this.height - 10);
            this.composites[2].addDrawable(this.getBitmap(2), 0);
        }
        this.composites[2].setPosition(this.x + this.width - 1, this.y);
    }

    private void renderBottomRightSmoothShadow() {
        if (this.width < 10 || this.height < 27) {
            AbstractWidget.logChannel.log(10000, "DropShadowRenderer#renderBottomRightStraightShadow dimensions too small width: %1 (>9) height: %2(>26)", (long)this.width, (long)this.height);
            return;
        }
        HWGManager hWGManager = this.terminal.getHWGManager();
        if (this.composites[0] == null) {
            this.composites[0] = hWGManager.getComposite(this.width - 9, 16);
            this.composites[0].addDrawable(this.getBitmap(0), 0);
        }
        this.composites[0].setPosition(this.x, this.y + this.height - 7);
        if (this.composites[1] == null) {
            this.composites[1] = hWGManager.getComposite(16, 18);
            this.composites[1].addDrawable(this.getBitmap(1), 0);
        }
        this.composites[1].setPosition(this.x + this.width - 9, this.y + this.height - 10);
        if (this.composites[2] == null) {
            this.composites[2] = hWGManager.getComposite(8, this.height - 26);
            this.composites[2].addDrawable(this.getBitmap(2), 0);
        }
        this.composites[2].setPosition(this.x + this.width - 1, this.y + 16);
        if (this.composites[3] == null) {
            this.composites[3] = hWGManager.getComposite(16, 16);
            this.composites[3].addDrawable(this.getBitmap(3), 0);
        }
        this.composites[3].setPosition(this.x + this.width - 8, this.y);
    }

    private Bitmap getBitmap(int n) {
        Bitmap bitmap = null;
        int n2 = -1;
        if (bitmapIndices != null && bitmapIndices.length > n) {
            n2 = bitmapIndices[n];
        }
        if (n2 >= 0) {
            bitmap = this.terminal.getHWGManager().getBitmap(n2, 1);
        } else {
            bitmap = (Bitmap)this.terminal.getImageLoader().getEmptyImage();
            AbstractWidget.logChannel.log(10000, "DropShadowRenderer#getBitmap bitmapId is: %1", (long)n2);
        }
        return bitmap;
    }
}

