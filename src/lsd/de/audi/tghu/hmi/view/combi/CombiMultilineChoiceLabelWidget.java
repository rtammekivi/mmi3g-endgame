/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view.combi;

import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.HWGManager;
import de.audi.tghu.hmi.view.RedrawContext;
import de.audi.tghu.hmi.view.combi.CombiMultilineChoiceLabel;
import de.audi.tghu.hmi.view.combi.CombiUtil;
import fi.hybrid.hwg.Composite;
import fi.hybrid.hwg.Font;
import fi.hybrid.hwg.TextElement;

public class CombiMultilineChoiceLabelWidget
extends CombiMultilineChoiceLabel {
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
            CombiUtil.getLogChannel().log(10000, "CombiMultilineWidget#setPaintArea no composites assigned or composite array too short. composites: %1", (Object)this.composites);
        }
    }

    public void releaseStaticComposites() {
        if (this.composites != null) {
            for (int i = 0; i < this.composites.length; ++i) {
                if (this.composites[i] != null) {
                    this.terminal.getHWGManager().releaseMenuLine(this.composites[i]);
                    this.composites[i] = null;
                }
            }
        }
    }

    public void render(RedrawContext redrawContext) {
        if (this.textElements != null) {
            HWGManager hWGManager = this.terminal.getHWGManager();
            Font font = redrawContext.getCurrentFont();
            int n = (int)(((float)hWGManager.getLayout().getRowHeight() + (float)font.getAscent() / 1.4f + 0.5f) / 2.0f);
            int n2 = redrawContext.getColor(this.getCurrentVisState());
            TextElement textElement;
            int n3 = 0;
            String string = this.text;
            for (int i = this.lineOffset; i < this.textElements.length && i < this.lineOffset + this.visibleRows; ++i) {
                this.composites[n3].clearDrawables();
                if (this.multiLineParts != null) {
                    string = this.multiLineParts[i];
                }
                if (string == null) {
                    string = "";
                }
                if (this.textElements[i] == null) {
                    textElement = this.textElements[i] = hWGManager.getTextElement(font, string, n2);
                } else {
                    textElement = this.textElements[i];
                    if (textElement.getFont() != font) {
                        textElement.setFont(font);
                    }
                    textElement.setString(string);
                    textElement.setColor(n2);
                }
                if (textElement.getWidth() > this.width) {
                    this.terminal.getStringUtility().abbreviateText(string, textElement, this.width);
                } else {
                    textElement.enableFade(false);
                }
                textElement.setPosition(0, n);
                this.composites[n3].addDrawable(textElement, 0);
                ++n3;
            }
        }
    }

    public void disconnecting() {
        this.propagateDisconnecting();
        this.resetComposites();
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

