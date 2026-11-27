/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view.evolution.asia;

import de.audi.tghu.hmi.view.AbstractSpellerControlSet2;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.HWGManager;
import de.audi.tghu.hmi.view.ISpellerController;
import de.audi.tghu.hmi.view.RedrawContext;
import de.audi.tghu.hmi.view.asia.ISpellerControlSetJapan;
import de.audi.tghu.hmi.view.asia.ISpellerControllerJapan;
import de.audi.tghu.hmi.view.evolution.asia.SpellerRendererJapanEvolution;
import fi.hybrid.hwg.Bitmap;
import fi.hybrid.hwg.Composite;
import fi.hybrid.hwg.Font;
import fi.hybrid.hwg.TextElement;
import fi.hybrid.hwg.Drawable;

public class SpellerControlSetJapanEvolution
extends AbstractSpellerControlSet2
implements ISpellerControlSetJapan {
    private static final int SIZE_NORMAL = 0;
    private static final int SIZE_ZOOM = 1;
    private static final int MAGNIFIER_CENTER_X = 80;
    private static final int MAGNIFIER_CENTER_Y = 50;
    private static final int POS_KATAKANA_TOGGLE = 0;
    private static final int POS_NUM_LET_TOGGLE = 1;
    private static final int POS_DELETE = 2;
    private static final int POS_SPACE = 3;
    private static final int POS_SHIFT = 4;
    private static final int POS_EXIT = 5;
    private static final int POS_ARROW_RIGHT = 6;
    private static final int POS_ARROW_LEFT = 7;
    private static final int POS_KANJI_CONV = 8;
    private static final int CONTROL_COUNT = 9;
    private TextElement exitTypeTextElement;
    private TextElement numLetTextElement;
    private TextElement kanjiConvTextElement;
    private TextElement romajiToggleTextElement;
    private TextElement hiraganaToggleTextElement;
    public static final int EXIT_TYPE_X = 106;
    public static final int EXIT_TYPE_Y = 48;
    private static final int DEFAULT_EXIT_TYPE_WIDTH = 50;
    private TextElement zoomedText = null;
    private boolean[] compositeDirty = new boolean[9];
    private SpellerRendererJapanEvolution renderer = null;
    private ISpellerControllerJapan spellerController;
    private int[] controlButtonStates = new int[9];
    private static final int CONTROL_LABEL_DIGITS = 1;
    private static final int CONTROL_LABEL_LATIN = 2;
    private static final int CONTROL_LABEL_HIRAGANA = 3;
    private static final int CONTROL_LABEL_KATAKANA = 4;
    private static final int CONTROL_LABEL_ROMANJI = 5;
    private static final float[] angles = new float[]{50.0f, 56.0f, 65.0f, 75.0f, 85.5f, 90.0f, 95.0f, 102.0f, 113.0f};

    public SpellerControlSetJapanEvolution(SpellerRendererJapanEvolution spellerRendererJapanEvolution) {
        this.renderer = spellerRendererJapanEvolution;
        this.enabled = new boolean[9];
    }

    public float getAngle(int n) {
        return angles[n];
    }

    public void initialize(HMITerminalImpl hMITerminalImpl) {
        this.terminal = hMITerminalImpl;
        this.setCompositesDirty(true);
    }

    public void uninitialize() {
        HWGManager hWGManager = this.terminal.getHWGManager();
        if (this.exitTypeTextElement != null) {
            hWGManager.destroyDrawable(this.exitTypeTextElement);
            this.exitTypeTextElement = null;
        }
        if (this.numLetTextElement != null) {
            hWGManager.destroyDrawable(this.numLetTextElement);
            this.numLetTextElement = null;
        }
        if (this.kanjiConvTextElement != null) {
            hWGManager.destroyDrawable(this.kanjiConvTextElement);
            this.kanjiConvTextElement = null;
        }
        if (this.romajiToggleTextElement != null) {
            hWGManager.destroyDrawable(this.romajiToggleTextElement);
            this.romajiToggleTextElement = null;
        }
        if (this.hiraganaToggleTextElement != null) {
            hWGManager.destroyDrawable(this.hiraganaToggleTextElement);
            this.hiraganaToggleTextElement = null;
        }
        if (this.zoomedText != null) {
            hWGManager.destroyDrawable(this.zoomedText);
            this.zoomedText = null;
        }
    }

    public int getLength() {
        return 9;
    }

    public int getPositionOfControl(int n) {
        switch (n) {
            case 0: {
                return 0;
            }
            case 7: {
                return 1;
            }
            case 6: {
                return 2;
            }
            case 5: {
                return 3;
            }
            case 4: {
                return 4;
            }
            case 3: {
                return 5;
            }
            case 2: {
                return 6;
            }
            case 1: {
                return 7;
            }
            case 8: {
                return 8;
            }
        }
        ISpellerController.spellerLogCh.log(10000, "SpellerControllerEvolutionJapan#getPositionOfControl unknown control: %1", (long)n);
        return -1;
    }

    public void setEnabled(int n, boolean bl) {
        int n2 = this.getPositionOfControl(n);
        if (this.enabled[n2] != bl) {
            this.enabled[n2] = bl;
            this.setCompositeDirty(n2);
        }
    }

    public boolean isEnabled(int n) {
        int n2 = this.getPositionOfControl(n);
        return n2 != -1 ? this.enabled[n2] : false;
    }

    public boolean isPositionEnabled(int n) {
        if (0 <= n && n < 9) {
            return this.enabled[n];
        }
        return false;
    }

    public void render(RedrawContext redrawContext) {
        if (this.compositeDirty[7]) {
            this.renderLeftArrow(redrawContext, 0);
        }
        if (this.compositeDirty[6]) {
            this.renderRightArrow(redrawContext, 0);
        }
        if (this.compositeDirty[4]) {
            this.renderShift(redrawContext, 0);
        }
        if (this.compositeDirty[0]) {
            this.renderHiKaRoToggle(redrawContext, 0);
        }
        if (this.compositeDirty[5]) {
            this.renderExitType(redrawContext, 0);
        }
        if (this.compositeDirty[1]) {
            this.renderNumLetToggle(redrawContext, 0);
        }
        if (this.compositeDirty[3]) {
            this.renderSpace(redrawContext, 0);
        }
        if (this.compositeDirty[2]) {
            this.renderDel(redrawContext, 0);
        }
        if (this.compositeDirty[8]) {
            this.renderKanjiConv(redrawContext, 0);
        }
        this.setCompositesDirty(false);
    }

    private void setCompositesDirty(boolean bl) {
        if (this.compositeDirty != null) {
            for (int i = 0; i < this.compositeDirty.length; ++i) {
                this.compositeDirty[i] = bl;
            }
        }
    }

    private void setCompositeDirty(int n) {
        if (this.compositeDirty != null && this.compositeDirty.length > n) {
            this.compositeDirty[n] = true;
            this.renderer.setCompositeDirty(6);
        }
    }

    public void renderPosition(RedrawContext redrawContext, int n) {
        switch (n) {
            case 2: {
                this.renderDel(redrawContext, 1);
                break;
            }
            case 7: {
                this.renderLeftArrow(redrawContext, 1);
                break;
            }
            case 6: {
                this.renderRightArrow(redrawContext, 1);
                break;
            }
            case 5: {
                this.renderExitType(redrawContext, 1);
                break;
            }
            case 4: {
                this.renderShift(redrawContext, 1);
                break;
            }
            case 0: {
                this.renderHiKaRoToggle(redrawContext, 1);
                break;
            }
            case 1: {
                this.renderNumLetToggle(redrawContext, 1);
                break;
            }
            case 3: {
                this.renderSpace(redrawContext, 1);
                break;
            }
            case 8: {
                this.renderKanjiConv(redrawContext, 1);
                break;
            }
            default: {
                ISpellerController.spellerLogCh.log(10000, "SpellerControlSetJapann#renderPosition unknown SpellerControlSet position: %1", (long)n);
            }
        }
    }

    public void setHighlighted(int n) {
        if (this.highlighted != n) {
            if (n == -1) {
                if (this.highlighted >= 0) {
                    this.compositeDirty[this.highlighted] = true;
                    this.setCompositeDirty(this.highlighted);
                }
                this.highlighted = n;
            } else if (n < 9) {
                this.highlighted = n;
                this.setCompositeDirty(n);
            } else {
                ISpellerController.spellerLogCh.log(10000, "SpellerControlSetEvolution#setHighlighted highlight position %1 is invalid.", (long)n);
            }
        }
    }

    private void renderLeftArrow(RedrawContext redrawContext, int n) {
        if (n == 0) {
            Bitmap bitmap = this.renderer.getBitmap(3);
            this.renderer.getComposite(6).addDrawable(bitmap, 0);
            bitmap.setModulateColor(redrawContext.getColor(this.getCurrentVisState(7)));
            bitmap.setPosition(44, 0);
        } else {
            Bitmap bitmap = this.renderer.getBitmap(12);
            Composite composite = this.renderer.getComposite(3);
            composite.addDrawable(bitmap, 0);
            bitmap.setPosition(composite.getWidth() / 2 - bitmap.getWidth() / 2, composite.getHeight() / 2 - bitmap.getHeight() / 2);
        }
    }

    private void renderRightArrow(RedrawContext redrawContext, int n) {
        if (n == 0) {
            Bitmap bitmap = this.renderer.getBitmap(4);
            this.renderer.getComposite(6).addDrawable(bitmap, 0);
            bitmap.setModulateColor(redrawContext.getColor(this.getCurrentVisState(6)));
            bitmap.setPosition(62, 0);
        } else {
            Bitmap bitmap = this.renderer.getBitmap(13);
            Composite composite = this.renderer.getComposite(3);
            composite.addDrawable(bitmap, 0);
            bitmap.setPosition(composite.getWidth() / 2 - bitmap.getWidth() / 2, composite.getHeight() / 2 - bitmap.getHeight() / 2);
        }
    }

    private void renderShift(RedrawContext redrawContext, int n) {
        if (n == 0) {
            Bitmap bitmap = this.renderer.getBitmap(5);
            this.renderer.getComposite(6).addDrawable(bitmap, 0);
            bitmap.setModulateColor(redrawContext.getColor(this.getCurrentVisState(4)));
            bitmap.setPosition(85, 0);
        } else {
            Bitmap bitmap = this.renderer.getBitmap(14);
            Composite composite = this.renderer.getComposite(3);
            composite.addDrawable(bitmap, 0);
            bitmap.setPosition(composite.getWidth() / 2 - bitmap.getWidth() / 2, composite.getHeight() / 2 - bitmap.getHeight() / 2);
        }
    }

    private void renderHiKaRoToggle(RedrawContext redrawContext, int n) {
        String string = null;
        switch (this.controlButtonStates[0]) {
            case 0:
            default: {
                string = this.currentControlSetLabels[3];
                break;
            }
            case 1: {
                string = this.currentControlSetLabels[4];
                break;
            }
            case 2: {
                string = this.currentControlSetLabels[5];
            }
        }
        if (n == 0) {
            Bitmap bitmap = this.renderer.getBitmap(6);
            this.renderer.getComposite(6).addDrawable(bitmap, 0);
            bitmap.setModulateColor(redrawContext.getColor(this.getCurrentVisState(0)));
            bitmap.setPosition(195, 0);
            if (this.hiraganaToggleTextElement == null) {
                this.hiraganaToggleTextElement = this.terminal.getHWGManager().getTextElement(this.renderer.getCurrentFont(1), string, redrawContext.getColor(this.getCurrentVisState(0)));
                this.hiraganaToggleTextElement.setPosition(197, 22);
                this.renderer.getComposite(6).addDrawable(this.hiraganaToggleTextElement, 0);
            } else {
                this.hiraganaToggleTextElement.setString(string);
                this.hiraganaToggleTextElement.setColor(redrawContext.getColor(this.getCurrentVisState(0)));
            }
        } else {
            Font font = this.renderer.getCurrentFont(5);
            if (this.zoomedText == null) {
                this.zoomedText = this.terminal.getHWGManager().getTextElement(font, "", -1);
            }
            int n2 = 50 + (font.getAscent() + font.getDescent()) / 2;
            int n3 = 0;
            this.zoomedText.setString(string);
            n3 = this.zoomedText.getWidth() / 2;
            this.zoomedText.setPosition(80 - n3, n2);
            this.renderer.getComposite(3).addDrawable(this.zoomedText, 0);
        }
    }

    private void renderExitType(RedrawContext redrawContext, int n) {
        Font font;
        if (n == 0) {
            font = this.renderer.getCurrentFont(1);
            if (this.exitTypeTextElement == null) {
                this.exitTypeTextElement = this.terminal.getHWGManager().getTextElement(font, "", redrawContext.getColor(this.getCurrentVisState(5)));
                this.exitTypeTextElement.setPosition(106, 48);
                this.renderer.getComposite(6).addDrawable(this.exitTypeTextElement, 0);
            } else {
                this.exitTypeTextElement.setColor(redrawContext.getColor(this.getCurrentVisState(5)));
            }
        } else {
            font = this.renderer.getCurrentFont(5);
            if (this.zoomedText == null) {
                this.zoomedText = this.terminal.getHWGManager().getTextElement(font, "", -1);
            }
        }
        int n2 = 50 + (font.getAscent() + font.getDescent()) / 2;
        int n3 = this.renderer.getSubmitTextId(this.exitType);
        String string = "";
        if (n3 != -1) {
            string = AbstractWidget.hmiService.getText(n3);
        } else {
            ISpellerController.spellerLogCh.log(10000, "SpellerControlSetEvolution#renderExitType no submit text IDs for exitType %1 are configured - render errors may occur", (long)this.exitType);
        }
        switch (this.exitType) {
            case 0: 
            case 1: 
            case 2: 
            case 3: 
            case 4: {
                if (n == 0) {
                    this.exitTypeTextElement.setString(string);
                    break;
                }
                this.zoomedText.setString(string);
                int n4 = this.zoomedText.getWidth() / 2;
                this.zoomedText.setPosition(80 - n4, n2);
                this.renderer.getComposite(3).addDrawable(this.zoomedText, 0);
                break;
            }
            default: {
                ISpellerController.spellerLogCh.log(10000, "SpellerControlSetEvolution#renderExitType unknown speller exit type: %1", (long)this.exitType);
            }
        }
        if (n == 0) {
            Bitmap bitmap = this.renderer.getBitmap(7);
            this.renderer.getComposite(6).addDrawable(bitmap, 0);
            bitmap.setModulateColor(redrawContext.getColor(this.getCurrentVisState(5)));
            bitmap.setPosition(83, 0);
        }
    }

    private void renderNumLetToggle(RedrawContext redrawContext, int n) {
        String string = null;
        switch (this.controlButtonStates[1]) {
            case 3:
            default: {
                string = this.currentControlSetLabels[2];
                break;
            }
            case 4: {
                string = this.currentControlSetLabels[1];
            }
        }
        if (n == 0) {
            Bitmap bitmap = this.renderer.getBitmap(8);
            this.renderer.getComposite(6).addDrawable(bitmap, 0);
            int n2 = this.getCurrentVisState(1);
            bitmap.setModulateColor(redrawContext.getColor(n2));
            bitmap.setPosition(147, 0);
            if (this.numLetTextElement == null) {
                this.numLetTextElement = this.terminal.getHWGManager().getTextElement(this.renderer.getCurrentFont(1), "", 0);
                this.renderer.getComposite(6).addDrawable(this.numLetTextElement, 0);
            }
            this.numLetTextElement.setString(string);
            this.numLetTextElement.setPosition(149, 22);
            this.numLetTextElement.setPosition(148, 22);
            this.numLetTextElement.setColor(redrawContext.getColor(n2));
        } else {
            Font font = this.renderer.getCurrentFont(5);
            if (this.zoomedText == null) {
                this.zoomedText = this.terminal.getHWGManager().getTextElement(font, "", -1);
            }
            int n3 = 50 + (font.getAscent() + font.getDescent()) / 2;
            int n4 = 0;
            this.zoomedText.setString(string);
            if ((this.characterSet & 3) != 0) {
                n4 = this.zoomedText.getWidth() / 2;
            } else {
                n4 = this.zoomedText.getWidth() / 2 + 3;
            }
            this.zoomedText.setPosition(80 - n4, n3);
            this.renderer.getComposite(3).addDrawable(this.zoomedText, 0);
        }
    }

    private void renderSpace(RedrawContext redrawContext, int n) {
        if (n == 0) {
            Bitmap bitmap = this.renderer.getBitmap(9);
            this.renderer.getComposite(6).addDrawable(bitmap, 0);
            bitmap.setModulateColor(redrawContext.getColor(this.getCurrentVisState(3)));
            bitmap.setPosition(107, 0);
        } else {
            Bitmap bitmap = this.renderer.getBitmap(15);
            Composite composite = this.renderer.getComposite(3);
            composite.addDrawable(bitmap, 0);
            bitmap.setPosition(composite.getWidth() / 2 - bitmap.getWidth() / 2, composite.getHeight() / 2 - bitmap.getHeight() / 2);
        }
    }

    private void renderDel(RedrawContext redrawContext, int n) {
        if (n == 0) {
            Bitmap bitmap = this.renderer.getBitmap(10);
            this.renderer.getComposite(6).addDrawable(bitmap, 0);
            bitmap.setModulateColor(redrawContext.getColor(this.getCurrentVisState(2)));
            bitmap.setPosition(127, 0);
        } else {
            Bitmap bitmap = this.renderer.getBitmap(16);
            Composite composite = this.renderer.getComposite(3);
            composite.addDrawable(bitmap, 0);
            bitmap.setPosition(composite.getWidth() / 2 - bitmap.getWidth() / 2, composite.getHeight() / 2 - bitmap.getHeight() / 2);
        }
    }

    private void renderKanjiConv(RedrawContext redrawContext, int n) {
        if (n == 0) {
            Bitmap bitmap = this.renderer.getBitmap(11);
            this.renderer.getComposite(6).addDrawable(bitmap, 0);
            int n2;
            if (this.spellerController.isKanjiConversionActive()) {
                n2 = 3;
            } else {
                n2 = this.getCurrentVisState(8);
            }
            bitmap.setModulateColor(redrawContext.getColor(n2));
            if (this.kanjiConvTextElement == null) {
                this.kanjiConvTextElement = this.terminal.getHWGManager().getTextElement(this.renderer.getCurrentFont(1), "", 0);
                this.renderer.getComposite(6).addDrawable(this.kanjiConvTextElement, 0);
            }
            this.kanjiConvTextElement.setPosition(3, 22);
            this.kanjiConvTextElement.setString(this.currentControlSetLabels[0]);
            this.kanjiConvTextElement.setColor(redrawContext.getColor(n2));
        } else {
            Font font = this.renderer.getCurrentFont(5);
            if (this.zoomedText == null) {
                this.zoomedText = this.terminal.getHWGManager().getTextElement(font, "", -1);
            }
            int n3 = 50 + (font.getAscent() + font.getDescent()) / 2;
            int n4 = 0;
            this.zoomedText.setString(this.currentControlSetLabels[0]);
            n4 = this.zoomedText.getWidth() / 2;
            this.zoomedText.setPosition(80 - n4, n3);
            this.renderer.getComposite(3).addDrawable(this.zoomedText, 0);
        }
    }

    public void setExitType(int n) {
        if (n != this.exitType) {
            super.setExitType(n);
            this.setCompositeDirty(5);
            if (this.highlighted == 5) {
                this.renderer.setCompositeDirty(3);
            }
        }
    }

    public int getExitTypeWidth() {
        if (this.exitTypeTextElement != null) {
            return this.exitTypeTextElement.getWidth();
        }
        ISpellerController.spellerLogCh.log(1000000, "SpellerControlSetJapanEvolution#getExitTypeWidth exitTypeTextElement not available yet - returning default width");
        return 50;
    }

    public void setCharSet(int n) {
        if (this.characterSet != n) {
            this.setCompositeDirty(1);
            this.setCompositeDirty(0);
            if (this.highlighted == 1 || this.highlighted == 0) {
                this.renderer.setCompositeDirty(3);
            }
            super.setCharSet(n);
        }
    }

    public int getControlType(int n) {
        switch (n) {
            case 2: {
                return 6;
            }
            case 3: {
                return 5;
            }
            case 1: {
                return 7;
            }
            case 5: {
                return 3;
            }
            case 0: {
                return 0;
            }
            case 4: {
                return 4;
            }
            case 6: {
                return 2;
            }
            case 7: {
                return 1;
            }
            case 8: {
                return 8;
            }
        }
        ISpellerController.spellerLogCh.log(10000, "SpellerControlSetJapanEvolution#keyReleased invalid SpellerControlSet position: %1", (long)n);
        return -1;
    }

    public void setControlState(int n, int n2) {
        this.controlButtonStates[this.getPositionOfControl((int)n)] = n2;
    }

    protected String[] loadControlSetLabels(int n) {
        switch (n) {
            case 7: {
                return new String[]{"a", "0-9", "\u0410-\u042f"};
            }
        }
        return new String[]{"\u6f22\u5b57", "0-9", "A-Z", "\u304b\u306a", "\u30ab\u30ca", "\u30ed\u30fc\u30de\u5b57"};
    }

    public void setController(ISpellerControllerJapan iSpellerControllerJapan) {
        this.spellerController = iSpellerControllerJapan;
    }

    private int getCurrentVisState(final int n) {
        int n2 = 2;
        if (this.spellerController.getLocked() != 2 && super.enabled[n]) {
            if (n == super.highlighted) {
                n2 = 3;
            }
            else {
                n2 = 1;
            }
        }
        return n2;
    }
}

