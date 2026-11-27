/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view.evolution.asia;

import de.audi.tghu.hmi.view.AbstractSpellerCharacterSet2;
import de.audi.tghu.hmi.view.CharSet;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.HWGManager;
import de.audi.tghu.hmi.view.ISpellerController;
import de.audi.tghu.hmi.view.RedrawContext;
import de.audi.tghu.hmi.view.asia.ISpellerCharacterSetJapan;
import de.audi.tghu.hmi.view.asia.ISpellerControllerJapan;
import de.audi.tghu.hmi.view.evolution.asia.SpellerRendererJapanEvolution;
import fi.hybrid.hwg.Composite;
import fi.hybrid.hwg.Font;
import fi.hybrid.hwg.TextElement;
import fi.hybrid.hwg.Drawable;

public class SpellerCharacterSetJapanEvolution
extends AbstractSpellerCharacterSet2
implements ISpellerCharacterSetJapan {
    private static final int SUBCHARS_MAX = 8;
    private static final float CHAR_RADIUS_OFFSET = 39.0f;
    private static final int COMPOSITE_CHARACTER_WIDTH = 34;
    private static final int COMPOSITE_CHARACTER_HEIGHT = 28;
    private static final float MIN_ANGLE = 135.0f;
    protected int fontSize = 0;
    private float stepAngle = 0.0f;
    private TextElement[] charTextElements = null;
    private boolean[] charTextElementsDirty = null;
    private TextElement zoomedTextElement;
    private TextElement[] subcharTextElements = null;
    private boolean[] subcharTextElementsDirty = null;
    private SpellerRendererJapanEvolution renderer = null;
    private char[][] currentCharacterTable = null;
    private boolean[][] enabled = null;
    protected int[] currentMatchedSets = null;
    private static final int ENABLED_IN_SET_INDEX_HIRAGANA = 0;
    private static final int ENABLED_IN_SET_INDEX_KATAKANA = 1;
    private static final int ENABLED_IN_SET_INDEX_ROMAJI = 2;
    private static final int ENABLED_IN_SET_INDEX_DIGITS_SMALL = 3;
    private static final int ENABLED_IN_SET_INDEX_DIGITS_LARGE = 4;
    private static final int ENABLED_IN_SET_INDEX_LATIN = 5;
    protected static final boolean[] matchFoundOnSet = new boolean[6];
    protected static final boolean[][][] enabledInSet = new boolean[6][35][8];
    private int highlightedSubPosition = -1;
    private int positionDakuten = -1;
    private int positionHandakuten = -1;

    public SpellerCharacterSetJapanEvolution(SpellerRendererJapanEvolution spellerRendererJapanEvolution) {
        this.renderer = spellerRendererJapanEvolution;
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
            this.renderer.setCompositeDirty(5);
            this.renderer.getComposite(5).clearDrawables();
            this.determineCharacterSet(n);
            this.ensureMaintenanceArraysSize();
            for (int i = 0; i < this.currentCharacterTable.length; ++i) {
                this.renderer.getComposite(5).addDrawable(this.charTextElements[i], 0);
                this.charTextElementsDirty[i] = true;
            }
            if ((n & 0x80) != 0) {
                this.fontSize = 2;
            } else {
                this.fontSize = 0;
            }
            this.calculateAngles();
        }
    }

    private void determineCharacterSet(int n) {
        switch (n) {
            case 1: {
                this.characterSet = this.getHiraganaCS();
                this.enabled = enabledInSet[0];
                break;
            }
            case 2: {
                this.characterSet = this.getKatakanaCS();
                this.enabled = enabledInSet[1];
                break;
            }
            case 16: {
                this.characterSet = this.getRomajiUpperCaseCS();
                this.enabled = enabledInSet[2];
                break;
            }
            case 32: {
                this.enabled = enabledInSet[2];
                break;
            }
            case 4: {
                this.characterSet = this.getLatinUpperCaseCS();
                this.enabled = enabledInSet[5];
                break;
            }
            case 8: {
                this.characterSet = this.getLatinLowerCaseCS();
                this.enabled = enabledInSet[5];
                break;
            }
            case 64: {
                this.characterSet = this.getDigitsLargeCS();
                this.enabled = enabledInSet[4];
                break;
            }
            case 128: {
                this.characterSet = this.getDigitsOnlyCS();
                this.enabled = enabledInSet[3];
                break;
            }
            case 512: {
                this.characterSet = this.getDigitsSmallMapCodeCS();
                this.enabled = enabledInSet[3];
                break;
            }
            case 256: {
                this.characterSet = this.getDigitsSmallMailboxCS();
                this.enabled = enabledInSet[3];
                break;
            }
            default: {
                ISpellerController.spellerLogCh.log(10000, "SpellerCharacterSetJapanEvolution#setCharSet charset: %1 not supported", (Object)this.characterSet);
            }
        }
        if (this.characterSet != null) {
            this.characterSet.setType(n);
            this.currentCharacterTable = this.characterSet.getCharacterTable();
        } else {
            ISpellerController.spellerLogCh.log(10000, "SpellerCharacterSetJapanEvolution#setCharSet character set is null ");
        }
    }

    private CharSet getHiraganaCS() {
        return AbstractSpellerCharacterSet2.getSet(AbstractSpellerCharacterSet2.charSetPath + "UCLHiragana.scs");
    }

    private CharSet getKatakanaCS() {
        return AbstractSpellerCharacterSet2.getSet(AbstractSpellerCharacterSet2.charSetPath + "UCLKatakana.scs");
    }

    private CharSet getRomajiUpperCaseCS() {
        return AbstractSpellerCharacterSet2.getSet(AbstractSpellerCharacterSet2.charSetPath + "UCLDefault.scs");
    }

    private CharSet getDigitsLargeCS() {
        return AbstractSpellerCharacterSet2.getSet(AbstractSpellerCharacterSet2.charSetPath + "DLJapan.scs");
    }

    private CharSet getDigitsOnlyCS() {
        return AbstractSpellerCharacterSet2.getSet(AbstractSpellerCharacterSet2.charSetPath + "DSDigitsOnly.scs");
    }

    private CharSet getDigitsSmallMapCodeCS() {
        return AbstractSpellerCharacterSet2.getSet(AbstractSpellerCharacterSet2.charSetPath + "DSDigitsMapCode.scs");
    }

    private CharSet getDigitsSmallMailboxCS() {
        return AbstractSpellerCharacterSet2.getSet(AbstractSpellerCharacterSet2.charSetPath + "DSMailboxJapan.scs");
    }

    private CharSet getLatinUpperCaseCS() {
        return AbstractSpellerCharacterSet2.getSet(AbstractSpellerCharacterSet2.charSetPath + "UCLDefault.scs");
    }

    private CharSet getLatinLowerCaseCS() {
        return AbstractSpellerCharacterSet2.getSet(AbstractSpellerCharacterSet2.charSetPath + "LCLDefault.scs");
    }

    private void ensureMaintenanceArraysSize() {
        if (this.charTextElements.length < this.currentCharacterTable.length) {
            TextElement[] textElementArray = new TextElement[this.currentCharacterTable.length];
            HWGManager hWGManager = this.terminal.getHWGManager();
            int n;
            for (n = 0; n < this.charTextElements.length; ++n) {
                if (this.charTextElements[n] != null) {
                    textElementArray[n] = this.charTextElements[n];
                    continue;
                }
                ISpellerController.spellerLogCh.log(1000000, "SpellerCharacterSetEvolution#ensureMaintenanceArraysSize - characterTextElement is null in source array");
                textElementArray[n] = hWGManager.getTextElement(this.renderer.getCurrentFont(0), "", 0);
            }
            for (n = this.charTextElements.length; n < textElementArray.length; ++n) {
                textElementArray[n] = hWGManager.getTextElement(this.renderer.getCurrentFont(0), "", 0);
            }
            this.charTextElements = textElementArray;
        }
        if (this.charTextElementsDirty.length < this.currentCharacterTable.length) {
            this.charTextElementsDirty = new boolean[this.currentCharacterTable.length];
        }
        if (this.enabled.length < this.currentCharacterTable.length) {
            this.enabled = new boolean[this.currentCharacterTable.length][8];
        }
    }

    public boolean[] processMatching(String string, int[] nArray) {
        int n;
        for (n = 0; n < this.charTextElementsDirty.length; ++n) {
            this.charTextElementsDirty[n] = true;
        }
        for (n = 0; n < this.subcharTextElementsDirty.length; ++n) {
            this.subcharTextElementsDirty[n] = true;
        }
        this.renderer.setCompositeDirty(5);
        this.renderer.setCompositeDirty(10);
        this.getAvailableSets(string, nArray);
        return null;
    }

    private boolean[] getAvailableSets(String string, int[] nArray) {
        if (string != null) {
            int n = string.length();
            ISpellerController.spellerLogCh.log(10000000, "SpellerCharacterSetJapanEvolution#getAvailableSets number of valid characters in match speller model: %1", (long)n);
            this.currentMatchedSets = nArray;
            if (n > 0) {
                char[] cArray;
                char[][] cArray2;
                this.disableAll(false);
                string.getChars(0, n, AbstractSpellerCharacterSet2.validCharsArr, 0);
                boolean[][] blArray = null;
                int n3 = 0;
                int n2;
                for (n2 = 0; n2 < matchFoundOnSet.length; ++n2) {
                    SpellerCharacterSetJapanEvolution.matchFoundOnSet[n2] = false;
                }
                for (n2 = 0; n2 < nArray.length; ++n2) {
                    switch (nArray[n2]) {
                        default: {
                            ISpellerController.spellerLogCh.log(10000, "SpellerCharacterSetJapanEvolution#getAvailableSets unknwon set index: %1 errors may occur", (long)n2);
                        }
                        case 1: {
                            cArray2 = this.getHiraganaCS().getCharacterTable();
                            cArray = null;
                            n3 = 0;
                            break;
                        }
                        case 2: {
                            cArray2 = this.getKatakanaCS().getCharacterTable();
                            cArray = null;
                            n3 = 1;
                            break;
                        }
                        case 16: {
                            cArray2 = null;
                            cArray = this.getRomajiUpperCaseCS().getCharacters();
                            break;
                        }
                        case 64: {
                            cArray2 = this.getDigitsLargeCS().getCharacterTable();
                            cArray = null;
                            n3 = 4;
                            break;
                        }
                        case 128: {
                            cArray2 = null;
                            cArray = this.getDigitsOnlyCS().getCharacters();
                            n3 = 3;
                            break;
                        }
                        case 512: {
                            cArray2 = null;
                            cArray = this.getDigitsSmallMapCodeCS().getCharacters();
                            n3 = 3;
                            break;
                        }
                        case 256: {
                            cArray2 = null;
                            cArray = this.getDigitsSmallMailboxCS().getCharacters();
                            n3 = 3;
                            break;
                        }
                        case 4: {
                            cArray2 = null;
                            cArray = this.getLatinUpperCaseCS().getCharacters();
                            n3 = 5;
                        }
                    }
                    blArray = enabledInSet[n3];
                    for (int i = 0; i < blArray.length; ++i) {
                        for (int j = 0; j < blArray[i].length; ++j) {
                            blArray[i][j] = false;
                        }
                    }
                    if (cArray2 != null) {
                        this.processCharTableMatching(n3, blArray, n, cArray2);
                        continue;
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
            SpellerCharacterSetJapanEvolution.matchFoundOnSet[i] = false;
        }
        this.disableAll(true);
    }

    public boolean processRomajiMatching(String string) {
        int n2 = string.length();
        string.getChars(0, n2, AbstractSpellerCharacterSet2.validCharsArr, 0);
        boolean[][] blArray = enabledInSet[2];
        int n;
        for (n = 0; n < blArray.length; ++n) {
            for (int i = 0; i < blArray[n].length; ++i) {
                blArray[n][i] = false;
            }
        }
        SpellerCharacterSetJapanEvolution.matchFoundOnSet[2] = false;
        this.processCharSetMatching(2, blArray, n2, this.getRomajiUpperCaseCS().getCharacters());
        for (n = 0; n < this.charTextElementsDirty.length; ++n) {
            this.charTextElementsDirty[n] = true;
        }
        for (n = 0; n < this.subcharTextElementsDirty.length; ++n) {
            this.subcharTextElementsDirty[n] = true;
        }
        this.renderer.setCompositeDirty(5);
        this.renderer.setCompositeDirty(10);
        return matchFoundOnSet[2];
    }

    private void processCharSetMatching(int n, boolean[][] blArray, int n2, char[] cArray) {
        for (int i = 0; i < n2; ++i) {
            char c = AbstractSpellerCharacterSet2.validCharsArr[i];
            for (int j = 0; j < cArray.length; ++j) {
                if (c == cArray[j]) {
                    blArray[j][n] = true;
                    SpellerCharacterSetJapanEvolution.matchFoundOnSet[n] = true;
                }
            }
        }
    }

    private void processCharTableMatching(int n, boolean[][] blArray, int n2, char[][] cArray) {
        for (int i = 0; i < n2; ++i) {
            char c = AbstractSpellerCharacterSet2.validCharsArr[i];
            for (int j = 0; j < cArray.length; ++j) {
                for (int k = 0; k < cArray[j].length; ++k) {
                    if (c == cArray[j][k]) {
                        blArray[j][k] = true;
                        SpellerCharacterSetJapanEvolution.matchFoundOnSet[n] = true;
                    }
                }
            }
        }
    }

    public void initialize(HMITerminalImpl hMITerminalImpl) {
        super.initialize(hMITerminalImpl);
        this.highlightedPosition = -1;
        if (this.charTextElements == null) {
            this.charTextElements = new TextElement[35];
        }
        if (this.subcharTextElements == null) {
            this.subcharTextElements = new TextElement[8];
        }
        if (this.charTextElementsDirty == null) {
            this.charTextElementsDirty = new boolean[35];
        }
        if (this.subcharTextElementsDirty == null) {
            this.subcharTextElementsDirty = new boolean[8];
        }
        if (this.enabled == null) {
            this.enabled = new boolean[35][8];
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
        for (n = 0; n < this.subcharTextElements.length; ++n) {
            if (this.subcharTextElements[n] != null) {
                hWGManager.destroyDrawable(this.subcharTextElements[n]);
            }
            this.subcharTextElements[n] = hWGManager.getTextElement(this.renderer.getCurrentFont(0), "", 0);
        }
        for (n = 0; n < this.subcharTextElementsDirty.length; ++n) {
            this.subcharTextElementsDirty[n] = true;
        }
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
        for (int i = 0; i < this.currentCharacterTable.length; ++i) {
            if (this.charTextElementsDirty[i]) {
                this.charTextElements[i].setColor(redrawContext.getColor(this.getCurrentVisState(i)));
                this.charTextElementsDirty[i] = false;
            }
        }
    }

    public void renderPosition(RedrawContext redrawContext, int n) {
        Font font = this.renderer.getCurrentFont(4);
        int n2 = 80 - font.charWidth(this.currentCharacterTable[n][0]) / 2;
        int n3 = 50 + (font.getAscent() + font.getDescent()) / 2;
        if (this.zoomedTextElement == null) {
            this.zoomedTextElement = this.terminal.getHWGManager().getTextElement(font, "", -1);
        }
        this.renderer.getComposite(3).addDrawable(this.zoomedTextElement, 0);
        this.zoomedTextElement.setString(this.currentCharacterTable[n], 0, 1);
        this.zoomedTextElement.setPosition(n2, n3);
    }

    public void renderSubelement(RedrawContext redrawContext) {
        Composite composite = this.renderer.getComposite(10);
        Composite composite2 = this.renderer.getComposite(11);
        int n = composite.getWidth() / this.currentCharacterTable[0].length;
        for (int i = 0; i < this.currentCharacterTable[0].length; ++i) {
            this.subcharTextElements[i].setPosition(10 + i * n, 33);
            composite.addDrawable(this.subcharTextElements[i], 10);
            if (this.subcharTextElementsDirty[i]) {
                int n2 = this.getVisStateSubChar(i);
                if (n2 == 3) {
                    composite2.setPosition(10 + i * n - 6, 3);
                }
                this.subcharTextElements[i].setColor(redrawContext.getColor(n2));
                this.subcharTextElementsDirty[i] = false;
            }
        }
    }

    protected int getCurrentVisState(final int n) {
        int n2 = 2;
        if (super.spellerController.getLocked() != 2 && this.isPositionEnabled(n)) {
            if (n == super.highlightedPosition) {
                n2 = 3;
            }
            else {
                n2 = 1;
            }
        }
        return n2;
    }

    protected int getVisStateSubChar(final int n) {
        int n2 = 2;
        if (!super.charSetDisabled && super.spellerController.getLocked() != 2 && super.highlightedPosition >= 0 && this.enabled[super.highlightedPosition][n]) {
            if (n == this.highlightedSubPosition) {
                n2 = 3;
            }
            else {
                n2 = 1;
            }
        }
        return n2;
    }

    public void setHighlighted(int n) {
        if (-1 <= n && n < this.currentCharacterTable.length) {
            if (this.highlightedPosition != n) {
                if (this.highlightedPosition >= 0) {
                    this.charTextElementsDirty[this.highlightedPosition] = true;
                }
                this.highlightedPosition = n;
                if (n >= 0) {
                    this.charTextElementsDirty[n] = true;
                }
                if (this.characterSet.hasSubcharacters()) {
                    this.refreshSubchars(n);
                }
                this.renderer.setCompositeDirty(5);
            }
        } else {
            ISpellerController.spellerLogCh.log(10000, "SpellerCharacterSetJapanEvolution#setHighlighted Highlight position %1 is invalid.", (long)n);
        }
    }

    private void refreshSubchars(int n) {
        int n2;
        for (n2 = 0; n2 < this.subcharTextElementsDirty.length; ++n2) {
            this.subcharTextElementsDirty[n2] = true;
        }
        if (n == -1) {
            for (n2 = 0; n2 < this.currentCharacterTable[0].length; ++n2) {
                this.subcharTextElements[n2].setString("");
            }
            this.renderer.getComposite(11).setPosition(0, 50);
        } else {
            n2 = this.currentCharacterTable[n].length < this.subcharTextElements.length ? this.currentCharacterTable[n].length : this.subcharTextElements.length;
            for (int i = 0; i < n2; ++i) {
                char c = this.currentCharacterTable[n][i];
                if (c != '\u0000') {
                    this.subcharTextElements[i].setString(this.currentCharacterTable[n], i, 1);
                    continue;
                }
                this.subcharTextElements[i].setString("");
            }
        }
    }

    public void setHighlightedSubchar(int n) {
        if (-1 <= n && n < this.currentCharacterTable.length) {
            if (this.highlightedSubPosition != n) {
                if (this.highlightedSubPosition >= 0) {
                    this.subcharTextElementsDirty[this.highlightedSubPosition] = true;
                }
                this.highlightedSubPosition = n;
                if (n >= 0) {
                    this.subcharTextElementsDirty[n] = true;
                }
            }
            this.renderer.setCompositeDirty(10);
        } else {
            ISpellerController.spellerLogCh.log(10000, "SpellerCharacterSetJapanEvolution#setHighlightedSubchar Highlight position %1 is invalid.", (long)n);
        }
    }

    private Font getCurrentFont() {
        if (this.currentCharacterTable.length < 15) {
            return this.renderer.getCurrentFont(2);
        }
        return this.renderer.getCurrentFont(0);
    }

    private void calculateAngles() {
        Font font = this.getCurrentFont();
        this.stepAngle = 270.0f / ((float)this.currentCharacterTable.length - 1.0f);
        int[] nArray = this.characterSet.getDeltaX();
        int[] nArray2 = this.characterSet.getDeltaY();
        float f2;
        double d;
        float f = this.renderer.getRadius() + 39.0f;
        TextElement textElement;
        for (int i = 0; i < this.currentCharacterTable.length; ++i) {
            f2 = 135.0f + (float)i * this.stepAngle;
            d = (double)f2 * (3.141592653589793 / 180);
            textElement = this.charTextElements[i];
            textElement.setFont(font);
            textElement.setString(this.currentCharacterTable[i], 0, 1);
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
            if (this.currentCharacterTable != null) {
                n = this.currentCharacterTable.length;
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

    public int getSubelementLength(int n) {
        if (0 <= n && n < this.currentCharacterTable.length) {
            return this.currentCharacterTable[n].length;
        }
        return 0;
    }

    public boolean isSubelementEnabled(int n, int n2) {
        if (0 <= n && n < this.enabled.length && 0 <= n2 && n2 < this.enabled[0].length) {
            return this.charSetDisabled ? false : this.enabled[n][n2];
        }
        ISpellerController.spellerLogCh.log(100000, "SpellerCharacterSetJapanEvolution#isSubelementEnabled out of range circlePosition: %1 elementPosition: %2", (long)n, (long)n2);
        return false;
    }

    public void setController(ISpellerControllerJapan iSpellerControllerJapan) {
        this.spellerController = iSpellerControllerJapan;
    }

    public void enableAll() {
        final char[][] characterTable = this.getHiraganaCS().getCharacterTable();
        for (int i = 0; i < characterTable.length; ++i) {
            for (int j = 0; j < characterTable[0].length; ++j) {
                if (characterTable[i][j] != '\0') {
                    SpellerCharacterSetJapanEvolution.enabledInSet[0][i][j] = true;
                    SpellerCharacterSetJapanEvolution.enabledInSet[1][i][j] = true;
                }
            }
        }
        for (int k = 0; k < SpellerCharacterSetJapanEvolution.enabledInSet[5].length; ++k) {
            for (int l = 0; l < SpellerCharacterSetJapanEvolution.enabledInSet[5][0].length; ++l) {
                SpellerCharacterSetJapanEvolution.enabledInSet[5][k][l] = true;
            }
        }
        for (int n = 0; n < SpellerCharacterSetJapanEvolution.enabledInSet[4].length; ++n) {
            for (int n2 = 0; n2 < SpellerCharacterSetJapanEvolution.enabledInSet[4][0].length; ++n2) {
                SpellerCharacterSetJapanEvolution.enabledInSet[4][n][n2] = true;
            }
        }
        for (int n3 = 0; n3 < SpellerCharacterSetJapanEvolution.enabledInSet[3].length; ++n3) {
            for (int n4 = 0; n4 < SpellerCharacterSetJapanEvolution.enabledInSet[3][0].length; ++n4) {
                SpellerCharacterSetJapanEvolution.enabledInSet[3][n3][n4] = true;
            }
        }
    }

    public void enableCharacter(char c, boolean bl) {
        switch (c) {
            case '\u309b': {
                if (this.positionDakuten == -1) {
                    this.positionDakuten = this.getHiraganaMainCharacterPosition(c);
                }
                if (!(this.positionDakuten == -1)) {
                    SpellerCharacterSetJapanEvolution.enabledInSet[0][this.positionDakuten][0] = bl;
                    SpellerCharacterSetJapanEvolution.enabledInSet[1][this.positionDakuten][0] = bl;
                    this.charTextElementsDirty[this.positionDakuten] = true;
                }
                break;
            }
            case '\u309c': {
                if (this.positionHandakuten == -1) {
                    this.positionHandakuten = this.getHiraganaMainCharacterPosition(c);
                }
                if (!(this.positionDakuten == -1)) {
                    SpellerCharacterSetJapanEvolution.enabledInSet[0][this.positionHandakuten][0] = bl;
                    SpellerCharacterSetJapanEvolution.enabledInSet[1][this.positionHandakuten][0] = bl;
                    this.charTextElementsDirty[this.positionHandakuten] = true;
                }
                break;
            }
            default: {
                char[][] cArray = this.getHiraganaCS().getCharacterTable();
                for (int i = 0; i < cArray.length; ++i) {
                    for (int j = 0; j < cArray[0].length; ++j) {
                        if (cArray[i][j] == c) {
                            SpellerCharacterSetJapanEvolution.enabledInSet[0][i][j] = bl;
                            SpellerCharacterSetJapanEvolution.enabledInSet[1][i][j] = bl;
                            this.charTextElementsDirty[i] = true;
                        }
                    }
                }
            }
        }
        this.renderer.setCompositeDirty(5);
    }

    private int getHiraganaMainCharacterPosition(char c) {
        char[][] cArray = this.getHiraganaCS().getCharacterTable();
        for (int i = 0; i < cArray.length; ++i) {
            for (int j = 0; j < cArray[0].length; ++j) {
                if (cArray[i][j] == c) {
                    return i;
                }
            }
        }
        ISpellerController.spellerLogCh.log(10000000, "SpellerCharacterSetJapanEvolution#getHiraganaCharacterPosition position of character: %1 has not been found - returning -1", c);
        return -1;
    }

    public int getLength() {
        return this.currentCharacterTable.length;
    }

    public boolean isMatchOnSet(int n) {
        switch (n) {
            case 1: {
                return matchFoundOnSet[0];
            }
            case 2: {
                return matchFoundOnSet[1];
            }
            case 16: 
            case 32: 
            case 48: {
                return matchFoundOnSet[2];
            }
            case 64: {
                return matchFoundOnSet[4];
            }
            case 128: {
                return matchFoundOnSet[3];
            }
            case 4: 
            case 8: {
                return matchFoundOnSet[5];
            }
        }
        ISpellerController.spellerLogCh.log(10000, "SpellerCharacterSetJapanEvolution#isMatchOnSet unsupported character match set: %1", (long)n);
        return false;
    }

    public boolean isPositionEnabled(int n) {
        if (this.charSetDisabled) {
            return false;
        }
        boolean[] blArray = this.enabled[n];
        for (int i = 0; i < blArray.length; ++i) {
            if (blArray[i]) {
                return true;
            }
        }
        return false;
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
            return this.currentCharacterTable[n][this.highlightedSubPosition];
        }
        if (this.highlightedSubPosition == -1) {
            return this.currentCharacterTable[n][0];
        }
        return this.currentCharacterTable[n][this.highlightedSubPosition];
    }
}

