/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view.combi;

import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.HWGManager;
import de.audi.tghu.hmi.view.RedrawContext;
import de.audi.tghu.hmi.view.combi.CombiFolderList;
import de.audi.tghu.hmi.view.combi.CombiUtil;
import fi.hybrid.hwg.Composite;
import fi.hybrid.hwg.TextElement;
import fi.hybrid.hwg.Drawable;

public class CombiFolderListWidget
extends CombiFolderList {
    protected TextElement[] textElements = null;

    public void connected(HMITerminalImpl hMITerminalImpl, AbstractScreenFactory abstractScreenFactory, boolean bl) {
        super.connected(hMITerminalImpl, abstractScreenFactory, bl);
        if (this.composites == null || this.composites.length != this.visibleRowsPerPage) {
            this.composites = new Composite[this.visibleRowsPerPage];
            this.compositeDirty = new boolean[this.visibleRowsPerPage];
        }
        if (this.textElements == null || this.textElements.length != this.visibleRowsPerPage) {
            this.textElements = new TextElement[this.visibleRowsPerPage];
        }
    }

    public void setPaintArea(int n, int n2, int n3, int n4, int n5, int n6, int n7) {
        super.setPaintArea(n, n2, n3, n4, n5, n6, n7);
        this.setBounds(n, n2, n3, n4);
        if (this.composites != null && this.composites.length >= n6) {
            HWGManager hWGManager = this.terminal.getHWGManager();
            int n8 = hWGManager.getLayout().getRowOverall();
            for (int i = 0; i < n6; ++i) {
                this.composites[i] = hWGManager.getMenuLine();
                this.composites[i].setOpacity(this.opacity);
                this.composites[i].setPosition(0, n2 - hWGManager.getMenuClippingY() + i * n8);
                this.compositeDirty[i] = true;
            }
        } else {
            CombiUtil.getLogChannel().log(10000, "CombiFolderListWidget#setPaintArea no composites assigned or composite array too short. composites: %1", (Object)this.composites);
        }
    }

    protected void setRowDirty(int n) {
        super.setRowDirty(n);
        if (this.compositeDirty != null && this.compositeDirty.length > n) {
            this.compositeDirty[n] = true;
        } else {
            CombiUtil.getLogChannel().log(10000, "CombiFolderListWidget#setRowDirty no compositeDirty array or compositeDirty array too small compositeDirty: %1 compositeIndex: %2", (Object)this.compositeDirty, (long)n);
        }
    }

    public void render(final RedrawContext redrawContext) {
        for (int i = 0; i < super.visibleRows; ++i) {
            if (super.dirtyTable[i]) {
                final String formatCells = this.formatCells(super.cellTable[i]);
                final boolean highlighted = this.isHighlighted(super.lineOffset + i);
                final HWGManager hwgManager = super.terminal.getHWGManager();
                if (this.textElements[i] == null) {
                    this.textElements[i] = hwgManager.getTextElement(this.getFont(0), formatCells, super.terminal.getRedrawContext().getColor(this.getCurrentVisState()));
                }
                super.composites[i].addDrawable(this.textElements[i], 0);
                final int rowHeight = super.terminal.getLayout().getRowHeight();
                final int ascent = redrawContext.getCurrentFont().getAscent();
                final int n = (rowHeight - ascent) / 2 + ascent;
                this.textElements[i].setString(formatCells);
                this.textElements[i].setPosition(0, n);
                this.textElements[i].setFont(redrawContext.getCurrentFont());
                int color;
                if (highlighted) {
                    color = redrawContext.getColor(3);
                }
                else {
                    color = redrawContext.getColor(this.getCurrentVisState());
                }
                this.textElements[i].setColor(color);
            }
        }
    }

    public void disconnecting() {
        super.disconnecting();
        this.freeTextResources();
    }

    private void freeTextResources() {
        HWGManager hWGManager = this.terminal.getHWGManager();
        if (this.textElements != null) {
            for (int i = 0; i < this.textElements.length; ++i) {
                if (this.textElements[i] != null) {
                    hWGManager.destroyDrawable(this.textElements[i]);
                    this.textElements[i] = null;
                }
            }
        }
    }
}

