/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view.combi;

import de.audi.tghu.hmi.view.HWGManager;
import de.audi.tghu.hmi.view.RedrawContext;
import de.audi.tghu.hmi.view.combi.CombiAction;
import fi.hybrid.hwg.TextElement;

public class CombiActionWidget
extends CombiAction {
    private TextElement textElement;

    public void setHighlighted(int n) {
        super.setHighlighted(n);
        this.setCompositeDirty(0);
    }

    protected int getCompositeCount() {
        return 1;
    }

    public void setPaintArea(int n, int n2, int n3, int n4, int n5, int n6, int n7) {
        super.setPaintArea(n, n2, n3, n4, n5, n6, n7);
        if (this.isOnScreen()) {
            HWGManager hWGManager = this.terminal.getHWGManager();
            this.setBounds(n, n2, n3, n4);
            if (this.composites != null && this.composites.length > 0) {
                this.composites[0] = hWGManager.getMenuLine();
                this.composites[0].setPosition(0, n2 - hWGManager.getMenuClippingY());
                this.setCompositeDirty(0);
            }
        }
    }

    public void render(RedrawContext redrawContext) {
        if (this.compositeDirty[0] && this.isOnScreen()) {
            HWGManager hWGManager = this.terminal.getHWGManager();
            if (this.textElement == null) {
                this.textElement = hWGManager.getTextElement(this.getFont(0), this.text, this.terminal.getRedrawContext().getColor(this.getCurrentVisState()));
            }
            this.composites[0].addDrawable(this.textElement, 0);
            int n = this.terminal.getLayout().getRowHeight();
            int n2 = redrawContext.getCurrentFont().getAscent();
            int n3 = (n - n2) / 2 + n2;
            this.textElement.setString(this.text);
            this.textElement.setPosition(0, n3);
            this.textElement.setFont(redrawContext.getCurrentFont());
            this.textElement.setColor(redrawContext.getColor(this.getCurrentVisState()));
        }
    }

    public void releaseStaticComposites() {
        if (this.composites != null && this.composites[0] != null) {
            this.terminal.getHWGManager().releaseMenuLine(this.composites[0]);
            this.composites[0] = null;
        }
    }

    public void disconnecting() {
        super.disconnecting();
        if (this.textElement != null) {
            HWGManager hWGManager = this.terminal.getHWGManager();
            hWGManager.destroyDrawable(this.textElement);
            this.textElement = null;
        }
    }
}

