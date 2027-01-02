/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.tghu.hmi.view.AbstractLabelWidget;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.HWGManager;
import de.audi.tghu.hmi.view.RedrawContext;
import de.audi.tghu.hmi.view.TextToolExport;
import de.audi.tghu.hmi.view.Theme;
import fi.hybrid.hwg.Composite;
import fi.hybrid.hwg.Font;
import fi.hybrid.hwg.TextElement;
import fi.hybrid.hwg.Drawable;

public class LabelWidget
extends AbstractLabelWidget
implements TextToolExport {
    private int lineSpacing = 5;

    public LabelWidget() {
        this.role |= 0x80;
        this.depth = 50;
    }

    public LabelWidget(int n, int n2, int n3, int n4) {
        this();
        this.setBounds(Theme.softKeyLabelX(n, n3, n4), n2, n3, n4);
    }

    protected int getCompositeCount() {
        return 1;
    }

    public void render(RedrawContext redrawContext) {
        if (this.compositeDirty[0]) {
            Font font = redrawContext.getCurrentFont();
            if (this.multiLine && this.multiLineParts != null && this.multiLineParts.length > 1) {
                this.alignmentV = 4;
            }
            int n = this.terminal.getStringUtility().calculateBaselineY(this.height, font, this.alignmentV);
            Composite composite = this.initializeDefaultComposite(redrawContext, this.depth);
            composite.clearDrawables();
            if (this.textElements != null) {
                HWGManager hWGManager = this.terminal.getHWGManager();
                int n2 = redrawContext.getColor(this.getCurrentVisState());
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
                        textElement = this.textElements[i] = hWGManager.getTextElement(font, string, n2);
                    } else {
                        textElement = this.textElements[i];
                        if (textElement.getFont() != font) {
                            textElement.setFont(font);
                        }
                        textElement.setString(string);
                        textElement.setColor(n2);
                    }
                    boolean bl = false;
                    if (this.numberOfRows <= 1) {
                        if (textElement.getWidth() > this.width) {
                            this.terminal.getStringUtility().abbreviateText(string, textElement, this.width);
                            bl = true;
                        } else {
                            textElement.enableFade(false);
                        }
                    }
                    int n3 = this.terminal.getHWGManager().getLayout().getRowHeight();
                    textElement.setPosition(this.getAlignmentX(textElement, bl), n + i * (n3 + this.lineSpacing));
                    composite.addDrawable(textElement, 0);
                }
            } else {
                AbstractWidget.logChannel.log(10000, "LabelWidget#render textElements array is: %1, text is %2", (Object)this.textElements, (Object)this.text);
            }
        }
    }

    public int getAlignmentX(final TextElement textElement, final boolean b) {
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

    public void setEnabled(boolean bl) {
        super.setEnabled(bl);
        this.setCompositeDirty(0);
    }

    public void setHighlighted(boolean bl) {
        super.setHighlighted(bl);
        this.setCompositeDirty(0);
    }

    public void setVisible(boolean bl) {
        super.setVisible(bl);
        if (bl) {
            this.setCompositeDirty(0);
        } else if (this.composites.length > 0 && this.composites[0] != null) {
            this.composites[0].clearDrawables();
        }
    }

    protected void updateText() {
        super.updateText();
        this.setCompositeDirty(0);
    }

    public void setLineSpacing(int n) {
        this.lineSpacing = n;
        this.setCompositeDirty(0);
    }

    public int[] getTextMaxDimension() {
        int[] nArray = new int[4];
        nArray[0] = -1;
        nArray[1] = this.width;
        nArray[2] = -1;
        nArray[3] = this.height;
        return nArray;
    }
}

