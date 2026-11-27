/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.tghu.hmi.view.AbstractButtonWidget;
import de.audi.tghu.hmi.view.HWGManager;
import de.audi.tghu.hmi.view.RedrawContext;
import fi.hybrid.hwg.Bitmap;

public class ButtonWidget
extends AbstractButtonWidget {
    public ButtonWidget() {
    }

    public ButtonWidget(int n, int n2, int n3, int n4) {
        this.setBounds(n, n2, n3, n4);
    }

    protected int getCompositeCount() {
        return 1;
    }

    public void setEnabled(boolean bl) {
        if (this.isEnabled() != bl) {
            super.setEnabled(bl);
            this.setCompositeDirty(0);
        }
    }

    public void setHighlighted(boolean bl) {
        if (this.isHighlighted() != bl) {
            super.setHighlighted(bl);
            this.setCompositeDirty(0);
        }
    }

    public void render(RedrawContext redrawContext) {
        if (this.compositeDirty[0]) {
            Bitmap bitmap = this.getBitmap(this.getCurrentVisState());
            if (this.composites[0] == null) {
                HWGManager hWGManager = this.terminal.getHWGManager();
                this.composites[0] = hWGManager.getComposite(bitmap.getWidth(), bitmap.getHeight());
                this.composites[0].setPosition(this.x, this.y);
                hWGManager.addDrawable(this.composites[0], 70, redrawContext.getCompositeID());
            } else {
                this.composites[0].clearDrawables();
            }
            this.composites[0].setOpacity(this.opacity);
            this.composites[0].addDrawable(bitmap, 0);
        }
    }

    protected void setPressed(boolean bl) {
        super.setPressed(bl);
        if (this.model != null) {
            this.setCompositeDirty(0);
        }
    }

    protected void updateValue() {
        super.updateValue();
        this.setCompositeDirty(0);
    }

    public void setVisible(boolean bl) {
        super.setVisible(bl);
        if (this.composites[0] != null) {
            if (bl) {
                this.terminal.getHWGManager().addDrawable(this.composites[0], 70);
            } else {
                this.terminal.getHWGManager().releaseDrawable(this.composites[0]);
            }
        }
    }
}

