/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.tghu.hmi.view.AbstractSoftKeyWidget;
import de.audi.tghu.hmi.view.HWGManager;
import de.audi.tghu.hmi.view.RedrawContext;
import fi.hybrid.hwg.Bitmap;
import fi.hybrid.hwg.Composite;

public class SoftKeyWidgetClimate
extends AbstractSoftKeyWidget {
    public SoftKeyWidgetClimate() {
        this.role |= 0xC0;
    }

    public SoftKeyWidgetClimate(int n, int n2, int n3, int n4) {
        this();
        this.setBounds(n, n2, n3, n4);
    }

    protected int getCompositeCount() {
        return 1;
    }

    public void render(RedrawContext redrawContext) {
        if (this.compositeDirty[0]) {
            HWGManager hWGManager = this.terminal.getHWGManager();
            Bitmap bitmap = hWGManager.getPermanentBitmap(this.bitmapIndices[this.getCurrentVisState()], 1);
            if (this.composites[0] == null) {
                this.composites[0] = hWGManager.getComposite(bitmap.getWidth(), bitmap.getHeight());
                hWGManager.addDrawable(this.composites[0], 20);
            }
            Composite composite = this.composites[0];
            composite.clearDrawables();
            composite.addDrawable(bitmap, 0);
            composite.setOpacity(this.opacity);
            composite.setPosition(this.x, this.y);
        }
    }
}

