/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view.combi;

import de.audi.tghu.hmi.view.HWGManager;
import de.audi.tghu.hmi.view.RedrawContext;
import de.audi.tghu.hmi.view.combi.CombiChoiceLabel;
import fi.hybrid.hwg.Composite;
import fi.hybrid.hwg.Font;
import fi.hybrid.hwg.TextElement;
import fi.hybrid.hwg.Drawable;

public class CombiChoiceLabelWidget
extends CombiChoiceLabel {
    protected int getCompositeCount() {
        return 1;
    }

    public void render(RedrawContext redrawContext) {
        if (this.dirtyFlag) {
            Font font = redrawContext.getCurrentFont();
            int n = this.getAlignmentY(font);
            Composite composite = this.initializeDefaultComposite(redrawContext, this.depth);
            composite.clearDrawables();
            this.initTextResources();
            HWGManager hWGManager = this.terminal.getHWGManager();
            int n2 = hWGManager.getLayout().getRowOverall();
            int n3 = redrawContext.getColor(this.getCurrentVisState());
            TextElement textElement;
            String string = this.text;
            for (int i = 0; i < this.textElements.length; ++i) {
                if (this.multiLineParts != null) {
                    string = this.multiLineParts[i];
                }
                if (string == null) {
                    string = "";
                }
                if (this.textElements[i] == null) {
                    textElement = this.textElements[i] = hWGManager.getTextElement(font, string, n3);
                } else {
                    textElement = this.textElements[i];
                    if (textElement.getFont() != font) {
                        textElement.setFont(font);
                    }
                    textElement.setString(string);
                    textElement.setColor(n3);
                }
                boolean bl = false;
                if (this.numberOfRows <= 1 && textElement.getWidth() > this.width) {
                    this.terminal.getStringUtility().abbreviateText(string, textElement, this.width);
                    bl = true;
                } else if (this.numberOfRows <= 1) {
                    textElement.enableFade(false);
                }
                textElement.setPosition(this.getAlignmentX(textElement, bl), n + i * n2);
                composite.addDrawable(textElement, 0);
            }
        }
    }

    private int getAlignmentX(final TextElement textElement, final boolean b) {
        int n;
        if (b) {
            n = super.width;
        }
        else {
            n = textElement.getWidth();
        }
        int n2 = 0;
        switch (super.alignmentH) {
            case 1: {
                break;
            }
            case 2: {
                n2 = (super.width - n) / 2;
                break;
            }
            case 3: {
                n2 = super.width - n;
                break;
            }
            default:
        }
        return n2;
    }

    private int getAlignmentY(Font font) {
        int n = 0;
        switch (this.alignmentV) {
            case 4: {
                n = font.getAscent();
                break;
            }
            case 5: {
                n = (int)(((float)this.height + (float)font.getAscent() / 1.4f + 0.5f) / 2.0f);
                break;
            }
            case 6: {
                n = this.height - font.getDescent();
                break;
            }
            default: {
                n = font.getAscent();
            }
        }
        return n;
    }

    private void initTextResources() {
        if (this.textElements == null) {
            this.textElements = new TextElement[this.getCompositeCount()];
        }
    }

    public void setVisible(boolean bl) {
        super.setVisible(bl);
        if (bl) {
            this.setCompositeDirty(0);
        } else if (this.composites.length > 0 && this.composites[0] != null) {
            this.composites[0].clearDrawables();
        }
    }
}

