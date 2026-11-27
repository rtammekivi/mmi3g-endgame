/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view.evolution;

import de.audi.tghu.hmi.view.AbstractSpellerCharacterSet2;
import de.audi.tghu.hmi.view.AbstractSpellerCharacterSetEurope;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.HWGManager;
import de.audi.tghu.hmi.view.ISpellerCharacterSetEurope;
import de.audi.tghu.hmi.view.RedrawContext;
import de.audi.tghu.hmi.view.evolution.SpellerRendererEuropeEvolution;
import fi.hybrid.hwg.Font;
import fi.hybrid.hwg.TextElement;
import fi.hybrid.hwg.Drawable;

public class SpellerCharacterSetEuropeEvolution
extends AbstractSpellerCharacterSetEurope
implements ISpellerCharacterSetEurope {
    private static final float CHAR_RADIUS_OFFSET = 39.0f;
    private static final int COMPOSITE_CHARACTER_WIDTH = 34;
    private static final int COMPOSITE_CHARACTER_HEIGHT = 28;
    private static final float MIN_ANGLE = 135.0f;
    protected int fontSize = 0;
    private float stepAngle = 0.0f;
    private TextElement[] charTextElements = null;
    private boolean[] charTextElementsDirty = null;
    private TextElement zoomedTextElement;
    private SpellerRendererEuropeEvolution renderer = null;

    public SpellerCharacterSetEuropeEvolution(SpellerRendererEuropeEvolution spellerRendererEuropeEvolution) {
        this.renderer = spellerRendererEuropeEvolution;
        AbstractSpellerCharacterSet2.validCharsArr = new char[128];
    }

    public float getAngle(int n) {
        return 135.0f + (float)n * this.stepAngle + this.characterSet.getDeltaW()[n];
    }

    public void setCharSet(int n) {
        if (this.characterSet != null && this.characterSet.hasBeenEdited()) {
            this.storeCharSet();
        }
        if (this.characterSet == null || this.characterSet.getType() != n) {
            this.renderer.setCompositeDirty(4);
            if (this.highlightedPosition != -1) {
                this.renderer.setCompositeDirty(2);
            }
            this.renderer.getComposite(4).clearDrawables();
            super.setCharSet(n);
            this.ensureMaintenanceArraysSize();
            for (int i = 0; i < this.currentCharacters.length; ++i) {
                this.renderer.getComposite(4).addDrawable(this.charTextElements[i], 0);
                this.charTextElementsDirty[i] = true;
            }
            if ((n & 0x20) != 0) {
                this.fontSize = 2;
            } else {
                this.fontSize = 0;
            }
            this.calculateAngles();
        }
    }

    private void ensureMaintenanceArraysSize() {
        if (this.charTextElements.length < this.currentCharacters.length) {
            TextElement[] textElementArray = new TextElement[this.currentCharacters.length];
            HWGManager hWGManager = this.terminal.getHWGManager();
            int n;
            for (n = 0; n < this.charTextElements.length; ++n) {
                if (this.charTextElements[n] != null) {
                    textElementArray[n] = this.charTextElements[n];
                    continue;
                }
                AbstractWidget.logChannel.log(1000000, "SpellerCharacterSetEvolution#ensureMaintenanceArraysSize - characterTextElement is null in source array");
                textElementArray[n] = hWGManager.getTextElement(this.renderer.getCurrentFont(0), "", 0);
            }
            for (n = this.charTextElements.length; n < textElementArray.length; ++n) {
                textElementArray[n] = hWGManager.getTextElement(this.renderer.getCurrentFont(0), "", 0);
            }
            this.charTextElements = textElementArray;
        }
        if (this.charTextElementsDirty.length < this.currentCharacters.length) {
            this.charTextElementsDirty = new boolean[this.currentCharacters.length];
        }
        if (this.enabled.length < this.currentCharacters.length) {
            this.enabled = new boolean[this.currentCharacters.length];
        }
    }

    public boolean[] processMatching(String string, int[] nArray) {
        for (int i = 0; i < this.charTextElementsDirty.length; ++i) {
            this.charTextElementsDirty[i] = true;
        }
        this.renderer.setCompositeDirty(4);
        return super.processMatching(string, nArray);
    }

    public void initialize(HMITerminalImpl hMITerminalImpl) {
        this.terminal = hMITerminalImpl;
        if (this.charTextElements == null) {
            this.charTextElements = new TextElement[35];
        }
        if (this.charTextElementsDirty == null) {
            this.charTextElementsDirty = new boolean[35];
        }
        if (this.enabled == null) {
            this.enabled = new boolean[35];
        }
        HWGManager hWGManager = hMITerminalImpl.getHWGManager();
        int n;
        for (n = 0; n < this.charTextElements.length; ++n) {
            if (this.charTextElements[n] != null) {
                hWGManager.destroyDrawable(this.charTextElements[n]);
            }
            this.charTextElements[n] = hWGManager.getTextElement(this.renderer.getCurrentFont(0), "", 0);
        }
        for (n = 0; n < this.charTextElementsDirty.length; ++n) {
            this.charTextElementsDirty[n] = true;
        }
        super.initialize(hMITerminalImpl);
    }

    public void uninitialize() {
        if (this.charTextElements != null) {
            HWGManager hWGManager = this.terminal.getHWGManager();
            for (int i = 0; i < this.charTextElements.length; ++i) {
                if (this.charTextElements[i] != null) {
                    hWGManager.destroyDrawable(this.charTextElements[i]);
                    this.charTextElements[i] = null;
                }
            }
            if (this.zoomedTextElement != null) {
                hWGManager.destroyDrawable(this.zoomedTextElement);
                this.zoomedTextElement = null;
            }
        }
        this.characterSet = null;
    }

    public void render(RedrawContext redrawContext) {
        for (int i = 0; i < this.currentCharacters.length; ++i) {
            if (this.charTextElementsDirty[i]) {
                this.charTextElements[i].setColor(redrawContext.getColor(this.getCurrentVisState(i)));
                this.charTextElementsDirty[i] = false;
            }
        }
    }

    public void renderPosition(RedrawContext redrawContext, int n) {
        Font font = this.renderer.getCurrentFont(4);
        int n2 = 80 - font.charWidth(this.currentCharacters[n]) / 2;
        int n3 = this.terminal.getLayout().getMappedFontSize(font.getSize(), 0);
        int n4 = 60 + n3 / 2;
        if (this.zoomedTextElement == null) {
            this.zoomedTextElement = this.terminal.getHWGManager().getTextElement(font, "", -1);
        }
        this.renderer.getComposite(2).addDrawable(this.zoomedTextElement, 0);
        this.zoomedTextElement.setString(this.currentCharacters, n, 1);
        this.zoomedTextElement.setPosition(n2, n4);
    }

    public void setHighlighted(int n) {
        if (-1 <= n && n < this.currentCharacters.length) {
            if (this.highlightedPosition != n) {
                if (this.highlightedPosition >= 0) {
                    this.charTextElementsDirty[this.highlightedPosition] = true;
                }
                this.highlightedPosition = n;
                if (n >= 0) {
                    this.charTextElementsDirty[n] = true;
                }
                this.renderer.setCompositeDirty(4);
            }
        } else {
            AbstractWidget.logChannel.log(10000, "AbstractSpellerCharacterSet#setHighlighted Highlight position %1 is invalid.", (long)this.highlightedPosition);
        }
    }

    private Font getCurrentFont() {
        if (this.currentCharacters.length < 15) {
            return this.renderer.getCurrentFont(2);
        }
        return this.renderer.getCurrentFont(0);
    }

    private void calculateAngles() {
        Font font = this.getCurrentFont();
        this.stepAngle = 270.0f / ((float)this.currentCharacters.length - 1.0f);
        int[] nArray = this.characterSet.getDeltaX();
        int[] nArray2 = this.characterSet.getDeltaY();
        float f2;
        double d;
        float f = this.renderer.getRadius() + 39.0f;
        TextElement textElement;
        for (int i = 0; i < this.currentCharacters.length; ++i) {
            f2 = 135.0f + (float)i * this.stepAngle;
            d = (double)f2 * (3.141592653589793 / 180);
            textElement = this.charTextElements[i];
            textElement.setFont(font);
            textElement.setString(this.currentCharacters, i, 1);
            int n = (int)(17.0f - (float)textElement.getWidth() / 2.0f + 0.5f);
            float f3 = 175.0f + (float)(Math.cos(d) * (double)f) - 17.0f;
            float f4 = 170.0f + (float)(Math.sin(d) * (double)f) - 14.0f;
            textElement.setPosition((int)(f3 + 0.5f) + nArray[i], (int)(f4 + 0.5f) + nArray2[i]);
            textElement.setBaselinePos(n, 22);
        }
    }

    public void disableAll(boolean bl) {
        if (this.charSetDisabled != bl) {
            this.charSetDisabled = bl;
            this.renderer.setCompositeDirty(4);
            int n = 35;
            if (this.currentCharacters != null) {
                n = this.currentCharacters.length;
            }
            for (int i = 0; i < n; ++i) {
                this.charTextElementsDirty[i] = true;
            }
        }
    }

    public void setCharPositionX(int n) {
        if (this.highlightedPosition != -1) {
            this.characterSet.getDeltaX()[this.highlightedPosition] += n;
            this.charTextElements[this.highlightedPosition].setPosition(this.charTextElements[this.highlightedPosition].getPosX() + n, this.charTextElements[this.highlightedPosition].getPosY());
            this.characterSet.setEdited(true);
        }
    }

    public void setCharPositionY(int n) {
        if (this.highlightedPosition != -1) {
            this.characterSet.getDeltaY()[this.highlightedPosition] += n;
            this.charTextElements[this.highlightedPosition].setPosition(this.charTextElements[this.highlightedPosition].getPosX(), this.charTextElements[this.highlightedPosition].getPosY() + n);
            this.characterSet.setEdited(true);
        }
    }

    public void setCharAngle(final float n) {
        if (super.highlightedPosition != -1) {
            super.characterSet.getDeltaW()[super.highlightedPosition] += n;
            super.characterSet.setEdited(true);
        }
    }
}

