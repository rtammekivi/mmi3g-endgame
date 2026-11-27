/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view.evolution.asia;

import de.audi.tghu.hmi.view.AbstractSpellerCharacterSet2;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.CharSet;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.HWGManager;
import de.audi.tghu.hmi.view.RedrawContext;
import de.audi.tghu.hmi.view.asia.ISpellerCharacterSetChina;
import de.audi.tghu.hmi.view.asia.ISpellerControllerChina;
import de.audi.tghu.hmi.view.evolution.asia.SpellerRendererChinaEvolution;
import fi.hybrid.hwg.Font;
import fi.hybrid.hwg.TextElement;
import fi.hybrid.hwg.Drawable;

public class SpellerCharacterSetChinaEvolution
extends AbstractSpellerCharacterSet2
implements ISpellerCharacterSetChina {
    private static final float CHAR_RADIUS_OFFSET = 39.0f;
    private static final int COMPOSITE_CHARACTER_WIDTH = 34;
    private static final int COMPOSITE_CHARACTER_HEIGHT = 28;
    private static final float MIN_ANGLE = 135.0f;
    protected int fontSize = 0;
    private float stepAngle = 0.0f;
    private TextElement[] charTextElements = null;
    private boolean[] charTextElementsDirty = null;
    private TextElement zoomedTextElement;
    private SpellerRendererChinaEvolution renderer = null;
    protected boolean[] enabled = null;
    protected char[] currentCharacters = null;
    private static final int ENABLED_IN_SET_INDEX_PIN_YIN = 0;
    private static final int ENABLED_IN_SET_INDEX_LATIN = 1;
    private static final int ENABLED_IN_SET_INDEX_DIGITS_SMALL = 2;
    private static final int ENABLED_IN_SET_INDEX_DIGITS_ONLY = 3;
    private static final int ENABLED_IN_SET_INDEX_DIGITS_SMALL_HOUSE = 4;
    private static final int ENABLED_IN_SET_INDEX_DIGITS_LARGE = 5;
    private static final int ENABLED_IN_SET_INDEX_DIGITS_LARGE_SHIFT = 6;
    private static final int ENABLED_IN_SET_COUNT = 7;
    protected static final boolean[] matchFoundOnSet = new boolean[7];
    protected static final boolean[][] enabledInSet = new boolean[7][35];
    protected int[] currentMatchedSets = null;

    public SpellerCharacterSetChinaEvolution(SpellerRendererChinaEvolution spellerRendererChinaEvolution) {
        this.renderer = spellerRendererChinaEvolution;
        AbstractSpellerCharacterSet2.validCharsArr = new char[128];
    }

    public float getAngle(int n) {
        return 135.0f + (float)n * this.stepAngle + this.characterSet.getDeltaW()[n];
    }

    public void setController(ISpellerControllerChina iSpellerControllerChina) {
        this.spellerController = iSpellerControllerChina;
    }

    public void setCharSet(int n) {
        if (this.characterSet != null && this.characterSet.hasBeenEdited()) {
            this.storeCharSet();
        }
        if (this.characterSet == null || this.characterSet.getType() != n) {
            this.renderer.setCompositeDirty(5);
            this.renderer.getComposite(5).clearDrawables();
            this.determineCharacterSet(n);
            this.ensureMaintenanceArraysSize();
            for (int i = 0; i < this.currentCharacters.length; ++i) {
                this.renderer.getComposite(5).addDrawable(this.charTextElements[i], 0);
                this.charTextElementsDirty[i] = true;
            }
            if ((n & 0x10) != 0) {
                this.fontSize = 2;
            } else {
                this.fontSize = 0;
            }
            this.calculateAngles();
        }
    }

    private void determineCharacterSet(int n) {
        switch (n) {
            case 2: {
                this.characterSet = this.getUpperCaseCS();
                this.enabled = enabledInSet[1];
                break;
            }
            case 4: {
                this.characterSet = this.getLowerCaseCS();
                this.enabled = enabledInSet[1];
                break;
            }
            case 16: {
                this.characterSet = this.getDigitsSmallCS();
                this.enabled = enabledInSet[2];
                break;
            }
            case 32: {
                this.characterSet = this.getDigitsOnlyCS();
                this.enabled = enabledInSet[3];
                break;
            }
            case 64: {
                this.characterSet = this.getDigitsSmallHouseCS();
                this.enabled = enabledInSet[4];
                break;
            }
            case 8: {
                this.characterSet = this.getDigitsLargeCS();
                this.enabled = enabledInSet[5];
                break;
            }
            case 1: {
                this.characterSet = this.getUpperCaseCS();
                this.enabled = enabledInSet[0];
                break;
            }
            case 128: {
                this.characterSet = this.getDigitsLargeShiftCS();
                this.enabled = enabledInSet[5];
                break;
            }
            default: {
                AbstractWidget.logChannel.log(10000, "SpellerCharacterSetChinaEvolution#determineCharacterSet charset: %1 not supported", (Object)this.characterSet);
            }
        }
        if (this.characterSet != null) {
            this.characterSet.setType(n);
            this.currentCharacters = this.characterSet.getCharacters();
        } else {
            AbstractWidget.logChannel.log(10000, "SpellerCharacterSetChinaEvolution#setCharSet character set is null ");
        }
    }

    public void setCharAngle(final float n) {
        if (super.highlightedPosition != -1) {
            super.characterSet.getDeltaW()[super.highlightedPosition] += n;
            super.characterSet.setEdited(true);
        }
    }

    private CharSet getUpperCaseCS() {
        switch (this.language) {
            default: 
        }
        return AbstractSpellerCharacterSet2.getSet(AbstractSpellerCharacterSet2.charSetPath + "UCLDefault.scs");
    }

    private CharSet getLowerCaseCS() {
        switch (this.language) {
            default: 
        }
        return AbstractSpellerCharacterSet2.getSet(AbstractSpellerCharacterSet2.charSetPath + "LCLDefault.scs");
    }

    private CharSet getDigitsSmallCS() {
        return AbstractSpellerCharacterSet2.getSet(AbstractSpellerCharacterSet2.charSetPath + "DSPhoneAsia.scs");
    }

    private CharSet getDigitsOnlyCS() {
        return AbstractSpellerCharacterSet2.getSet(AbstractSpellerCharacterSet2.charSetPath + "DSDigitsOnly.scs");
    }

    private CharSet getDigitsSmallHouseCS() {
        return AbstractSpellerCharacterSet2.getSet(AbstractSpellerCharacterSet2.charSetPath + "DSDigitsHouseChina.scs");
    }

    private CharSet getDigitsLargeCS() {
        return AbstractSpellerCharacterSet2.getSet(AbstractSpellerCharacterSet2.charSetPath + "DLChina.scs");
    }

    private CharSet getDigitsLargeShiftCS() {
        return AbstractSpellerCharacterSet2.getSet(AbstractSpellerCharacterSet2.charSetPath + "DLSpecialChina.scs");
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
                AbstractWidget.logChannel.log(1000000, "SpellerCharacterSetChinaEvolution#ensureMaintenanceArraysSize - characterTextElement is null in source array");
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

    public int getLength() {
        return this.currentCharacters.length;
    }

    public boolean isPositionEnabled(int n) {
        return this.charSetDisabled ? false : this.enabled[n];
    }

    public int keyPressed(int n) {
        byte by = this.characterSet.getFlags()[n];
        if (by != 0) {
            return by;
        }
        return this.currentCharacters[n];
    }

    public int keyReleased(int n) {
        byte by = this.characterSet.getFlags()[n];
        if (by != 0) {
            switch (by) {
                case 1: {
                    return 0;
                }
                case 2: {
                    return 1;
                }
                case 4: {
                    return 2;
                }
                case 8: {
                    return 3;
                }
                case 16: {
                    return 4;
                }
                case 32: {
                    return 5;
                }
                case 64: {
                    return 6;
                }
                case -128: {
                    return 7;
                }
            }
            return this.currentCharacters[n];
        }
        return this.currentCharacters[n];
    }

    public void enableAll() {
        for (int i = 0; i < enabledInSet.length; ++i) {
            boolean[] blArray = enabledInSet[i];
            for (int j = 0; j < blArray.length; ++j) {
                blArray[j] = true;
            }
        }
    }

    public boolean[] processMatching(String string, int[] nArray) {
        for (int i = 0; i < this.charTextElementsDirty.length; ++i) {
            this.charTextElementsDirty[i] = true;
        }
        this.renderer.setCompositeDirty(5);
        this.getAvailableSets(string, nArray);
        return null;
    }

    protected boolean[] getAvailableSets(String string, int[] nArray) {
        if (string != null) {
            int n = string.length();
            AbstractWidget.logChannel.log(10000000, "SpellerCharacterSetChinaEvolution#getAvailableSets number of valid characters in match speller model: %1", (long)n);
            this.currentMatchedSets = nArray;
            if (n > 0) {
                char[] cArray;
                this.disableAll(false);
                string.getChars(0, n, AbstractSpellerCharacterSet2.validCharsArr, 0);
                boolean[] blArray = null;
                int n3 = 0;
                int n2;
                for (n2 = 0; n2 < matchFoundOnSet.length; ++n2) {
                    SpellerCharacterSetChinaEvolution.matchFoundOnSet[n2] = false;
                }
                for (n2 = 0; n2 < nArray.length; ++n2) {
                    switch (nArray[n2]) {
                        default: {
                            AbstractWidget.logChannel.log(10000, "SpellerCharacterSetChinaEvolution#getAvailableSets unknwon set index: %1 errors may occur", (long)n2);
                        }
                        case 1: {
                            cArray = this.getUpperCaseCS().getCharacters();
                            n3 = 0;
                            break;
                        }
                        case 2: {
                            cArray = this.getUpperCaseCS().getCharacters();
                            n3 = 1;
                            break;
                        }
                        case 8: {
                            cArray = this.getDigitsLargeCS().getCharacters();
                            n3 = 5;
                            break;
                        }
                        case 16: {
                            cArray = this.getDigitsSmallCS().getCharacters();
                            n3 = 2;
                            break;
                        }
                        case 32: {
                            cArray = this.getDigitsOnlyCS().getCharacters();
                            n3 = 3;
                            break;
                        }
                        case 64: {
                            cArray = this.getDigitsSmallHouseCS().getCharacters();
                            n3 = 4;
                            break;
                        }
                        case 128: {
                            cArray = this.getDigitsLargeShiftCS().getCharacters();
                            n3 = 6;
                        }
                    }
                    blArray = enabledInSet[n3];
                    for (int i = 0; i < blArray.length; ++i) {
                        blArray[i] = false;
                    }
                    if (cArray != null) {
                        this.processCharSetMatching(n3, blArray, n, cArray);
                    }
                }
            } else {
                this.foundNothing();
            }
        } else {
            this.foundNothing();
        }
        return matchFoundOnSet;
    }

    private void foundNothing() {
        for (int i = 0; i < matchFoundOnSet.length; ++i) {
            SpellerCharacterSetChinaEvolution.matchFoundOnSet[i] = false;
        }
        this.disableAll(true);
    }

    public boolean processPinYinMatching(String string) {
        int n2 = string.length();
        string.getChars(0, n2, AbstractSpellerCharacterSet2.validCharsArr, 0);
        boolean[] blArray = enabledInSet[0];
        int n;
        for (n = 0; n < blArray.length; ++n) {
            blArray[n] = false;
        }
        SpellerCharacterSetChinaEvolution.matchFoundOnSet[0] = false;
        this.processCharSetMatching(0, blArray, n2, this.getUpperCaseCS().getCharacters());
        for (n = 0; n < this.charTextElementsDirty.length; ++n) {
            this.charTextElementsDirty[n] = true;
        }
        this.renderer.setCompositeDirty(5);
        return matchFoundOnSet[0];
    }

    private void processCharSetMatching(int n, boolean[] blArray, int n2, char[] cArray) {
        for (int i = 0; i < n2; ++i) {
            char c = AbstractSpellerCharacterSet2.validCharsArr[i];
            for (int j = 0; j < cArray.length; ++j) {
                if (c == cArray[j]) {
                    blArray[j] = true;
                    SpellerCharacterSetChinaEvolution.matchFoundOnSet[n] = true;
                }
            }
        }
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
        int n3 = 50 + (font.getAscent() + font.getDescent()) / 2;
        if (this.zoomedTextElement == null) {
            this.zoomedTextElement = this.terminal.getHWGManager().getTextElement(font, "", -1);
        }
        this.renderer.getComposite(3).addDrawable(this.zoomedTextElement, 0);
        this.zoomedTextElement.setString(this.currentCharacters, n, 1);
        this.zoomedTextElement.setPosition(n2, n3);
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
                this.renderer.setCompositeDirty(5);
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
            this.renderer.setCompositeDirty(5);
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

    public boolean isMatchOnSet(int n) {
        switch (n) {
            case 1: {
                return matchFoundOnSet[0];
            }
            case 2: 
            case 4: 
            case 6: {
                return matchFoundOnSet[1];
            }
            case 8: {
                return matchFoundOnSet[5];
            }
            case 16: {
                return matchFoundOnSet[2];
            }
            case 32: {
                return matchFoundOnSet[3];
            }
            case 64: {
                return matchFoundOnSet[4];
            }
            case 128: {
                return matchFoundOnSet[6];
            }
        }
        AbstractWidget.logChannel.log(10000, "SpellerCharacterSetChinaEvolution#isMatchOnSet unsupported character match set: %1", (long)n);
        return false;
    }

    private int getCurrentVisState(final int n) {
        int n2 = 2;
        if (!super.charSetDisabled && super.spellerController.getLocked() != 2 && this.enabled[n]) {
            if (n == super.highlightedPosition) {
                n2 = 3;
            }
            else {
                n2 = 1;
            }
        }
        return n2;
    }
}

