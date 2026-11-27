/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view.evolution;

import de.audi.atip.i18n.I18NTarget;
import de.audi.atip.i18n.Language;
import de.audi.tghu.hmi.view.AbstractSpellerControlSet2;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.HWGManager;
import de.audi.tghu.hmi.view.ISpellerControlSetEurope;
import de.audi.tghu.hmi.view.ISpellerController;
import de.audi.tghu.hmi.view.ISpellerControllerEurope;
import de.audi.tghu.hmi.view.RedrawContext;
import de.audi.tghu.hmi.view.evolution.SpellerRendererEuropeEvolution;
import fi.hybrid.hwg.Bitmap;
import fi.hybrid.hwg.Composite;
import fi.hybrid.hwg.Font;
import fi.hybrid.hwg.TextElement;
import fi.hybrid.hwg.Drawable;

public class SpellerControlSetEuropeEvolution
extends AbstractSpellerControlSet2
implements ISpellerControlSetEurope {
    private static final int SIZE_NORMAL = 0;
    private static final int SIZE_ZOOM = 1;
    private static final int MAGNIFIER_CENTER_X = 80;
    private static final int MAGNIFIER_CENTER_Y = 60;
    private static final int POS_DELETE = 0;
    private static final int POS_SPACE = 1;
    private static final int POS_CHARSET_TOGGLE = 2;
    private static final int POS_EXIT = 3;
    private static final int POS_SPECIAL_CS = 4;
    private static final int POS_SHIFT = 5;
    private static final int POS_ARROW_RIGHT = 6;
    private static final int POS_ARROW_LEFT = 7;
    private static final int CONTROL_COUNT = 8;
    private TextElement exitTypeTextElement;
    private TextElement numLetTextElement;
    private TextElement specialCharTextElement;
    public static final int EXIT_TYPE_X = 106;
    public static final int EXIT_TYPE_Y = 48;
    private static final int DEFAULT_EXIT_TYPE_WIDTH = 50;
    private TextElement zoomedText = null;
    private boolean[] compositeDirty = new boolean[8];
    private SpellerRendererEuropeEvolution renderer = null;
    private ISpellerControllerEurope spellerController = null;
    private static int currentLanguageIndex = -1;
    private static String[] currentLanguageLabels = null;
    private static String[] controlSetLabelsCyrillic = null;
    private static String[] controlSetLabelsEurope = null;
    private static String[] controlSetLabelsAsia = null;
    private boolean controlLabelsDirty = true;
    private static final float[] angles = new float[]{56.0f, 63.0f, 78.0f, 89.9f, 95.0f, 103.0f, 112.0f, 120.0f};

    public SpellerControlSetEuropeEvolution(SpellerRendererEuropeEvolution spellerRendererEuropeEvolution) {
        this.renderer = spellerRendererEuropeEvolution;
        this.enabled = new boolean[8];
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
        if (this.specialCharTextElement != null) {
            hWGManager.destroyDrawable(this.specialCharTextElement);
            this.specialCharTextElement = null;
        }
        if (this.zoomedText != null) {
            hWGManager.destroyDrawable(this.zoomedText);
            this.zoomedText = null;
        }
    }

    public int getLength() {
        return 8;
    }

    public int getPositionOfControl(int n) {
        switch (n) {
            case 7: {
                return 0;
            }
            case 0: {
                return 7;
            }
            case 1: {
                return 6;
            }
            case 5: {
                return 2;
            }
            case 6: {
                return 3;
            }
            case 3: {
                return 4;
            }
            case 2: {
                return 5;
            }
            case 4: {
                return 1;
            }
        }
        AbstractWidget.logChannel.log(10000, "SpellerControllerEvolutionEurope#getPositionOfControl unknown control: %1", (long)n);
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
        if (0 <= n && n < 8) {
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
        if (this.compositeDirty[5]) {
            this.renderShift(redrawContext, 0);
        }
        if (this.compositeDirty[4]) {
            this.renderSpecial(redrawContext, 0);
        }
        if (this.compositeDirty[3]) {
            this.renderExitType(redrawContext, 0);
        }
        if (this.compositeDirty[2]) {
            this.renderLetterSwitch(redrawContext, 0);
        }
        if (this.compositeDirty[1]) {
            this.renderSpace(redrawContext, 0);
        }
        if (this.compositeDirty[0]) {
            this.renderDel(redrawContext, 0);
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
            this.renderer.setCompositeDirty(5);
        }
    }

    public void renderPosition(RedrawContext redrawContext, int n) {
        switch (n) {
            case 0: {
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
            case 3: {
                this.renderExitType(redrawContext, 1);
                break;
            }
            case 5: {
                this.renderShift(redrawContext, 1);
                break;
            }
            case 4: {
                this.renderSpecial(redrawContext, 1);
                break;
            }
            case 2: {
                this.renderLetterSwitch(redrawContext, 1);
                break;
            }
            case 1: {
                this.renderSpace(redrawContext, 1);
                break;
            }
            default: {
                AbstractWidget.logChannel.log(10000, "SpellerControlSetEvolution#paintPosition unknown SpellerControlSet position: %1", (long)n);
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
            } else if (n < 8) {
                this.highlighted = n;
                this.setCompositeDirty(n);
            } else {
                AbstractWidget.logChannel.log(10000, "SpellerControlSetEvolution#setHighlighted highlight position %1 is invalid.", (long)n);
            }
        }
    }

    private void renderLeftArrow(RedrawContext redrawContext, int n) {
        if (n == 0) {
            Bitmap bitmap = this.renderer.getBitmap(3);
            this.renderer.getComposite(5).addDrawable(bitmap, 0);
            bitmap.setModulateColor(redrawContext.getColor(this.getCurrentVisState(7)));
            bitmap.setPosition(0, 0);
        } else {
            Bitmap bitmap = this.renderer.getBitmap(11);
            Composite composite = this.renderer.getComposite(2);
            composite.addDrawable(bitmap, 0);
            bitmap.setPosition(composite.getWidth() / 2 - bitmap.getWidth() / 2, composite.getHeight() / 2 - bitmap.getHeight() / 2);
        }
    }

    private void renderRightArrow(RedrawContext redrawContext, int n) {
        if (n == 0) {
            Bitmap bitmap = this.renderer.getBitmap(4);
            this.renderer.getComposite(5).addDrawable(bitmap, 0);
            bitmap.setModulateColor(redrawContext.getColor(this.getCurrentVisState(6)));
            bitmap.setPosition(18, 0);
        } else {
            Bitmap bitmap = this.renderer.getBitmap(12);
            Composite composite = this.renderer.getComposite(2);
            composite.addDrawable(bitmap, 0);
            bitmap.setPosition(composite.getWidth() / 2 - bitmap.getWidth() / 2, composite.getHeight() / 2 - bitmap.getHeight() / 2);
        }
    }

    private void renderShift(RedrawContext redrawContext, int n) {
        if (n == 0) {
            Bitmap bitmap = this.renderer.getBitmap(5);
            this.renderer.getComposite(5).addDrawable(bitmap, 0);
            bitmap.setModulateColor(redrawContext.getColor(this.getCurrentVisState(5)));
            bitmap.setPosition(38, 0);
        } else {
            Bitmap bitmap = this.renderer.getBitmap(13);
            Composite composite = this.renderer.getComposite(2);
            composite.addDrawable(bitmap, 0);
            bitmap.setPosition(composite.getWidth() / 2 - bitmap.getWidth() / 2, composite.getHeight() / 2 - bitmap.getHeight() / 2);
        }
    }

    private void renderSpecial(RedrawContext redrawContext, int n) {
        if (n == 0) {
            Bitmap bitmap = this.renderer.getBitmap(6);
            this.renderer.getComposite(5).addDrawable(bitmap, 0);
            bitmap.setModulateColor(redrawContext.getColor(this.getCurrentVisState(4)));
            bitmap.setPosition(60, 0);
            if (this.specialCharTextElement == null) {
                this.specialCharTextElement = this.terminal.getHWGManager().getTextElement(this.renderer.getCurrentFont(1), this.currentControlSetLabels[0], redrawContext.getColor(this.getCurrentVisState(4)));
                this.specialCharTextElement.setPosition(62, 22);
                this.renderer.getComposite(5).addDrawable(this.specialCharTextElement, 0);
            } else {
                this.specialCharTextElement.setColor(redrawContext.getColor(this.getCurrentVisState(4)));
            }
        } else {
            Font font = this.renderer.getCurrentFont(4);
            this.initializeZoomedText(font);
            int n2 = 60 + (font.getAscent() + font.getDescent()) / 2;
            int n3 = 0;
            this.zoomedText.setString(this.currentControlSetLabels[0]);
            n3 = this.zoomedText.getWidth() / 2;
            this.zoomedText.setPosition(80 - n3, n2);
            this.renderer.getComposite(2).addDrawable(this.zoomedText, 0);
        }
    }

    private void renderExitType(RedrawContext redrawContext, int n) {
        Font font;
        if (n == 0) {
            font = this.renderer.getCurrentFont(1);
            if (this.exitTypeTextElement == null) {
                this.exitTypeTextElement = this.terminal.getHWGManager().getTextElement(font, "", redrawContext.getColor(this.getCurrentVisState(3)));
                this.exitTypeTextElement.setPosition(106, 48);
                this.renderer.getComposite(5).addDrawable(this.exitTypeTextElement, 0);
            } else {
                this.exitTypeTextElement.setColor(redrawContext.getColor(this.getCurrentVisState(3)));
            }
        } else {
            font = this.renderer.getCurrentFont(5);
            this.initializeZoomedText(font);
        }
        int n2 = 60 + (font.getAscent() + font.getDescent()) / 2;
        int n3 = this.renderer.getSubmitTextId(this.exitType);
        String string = "";
        if (n3 != -1) {
            string = AbstractWidget.hmiService.getText(n3);
        } else {
            AbstractWidget.logChannel.log(10000, "SpellerControlSetEvolution#renderExitType no submit text IDs for exitType %1 are configured - render errors may occur", (long)this.exitType);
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
                this.renderer.getComposite(2).addDrawable(this.zoomedText, 0);
                break;
            }
            default: {
                AbstractWidget.logChannel.log(10000, "SpellerControlSetEvolution#renderExitType unknown speller exit type: %1", (long)this.exitType);
            }
        }
        if (n == 0) {
            Bitmap bitmap = this.renderer.getBitmap(7);
            this.renderer.getComposite(5).addDrawable(bitmap, 0);
            bitmap.setModulateColor(redrawContext.getColor(this.getCurrentVisState(3)));
            bitmap.setPosition(80, 0);
        }
    }

    private void renderLetterSwitch(RedrawContext redrawContext, int n) {
        if (n == 0) {
            Bitmap bitmap = this.renderer.getBitmap(8);
            this.renderer.getComposite(5).addDrawable(bitmap, 0);
            int n2 = this.getCurrentVisState(2);
            bitmap.setModulateColor(redrawContext.getColor(n2));
            bitmap.setPosition(83, 0);
            if (this.numLetTextElement == null) {
                this.numLetTextElement = this.terminal.getHWGManager().getTextElement(this.renderer.getCurrentFont(1), "", 0);
                this.renderer.getComposite(5).addDrawable(this.numLetTextElement, 0);
            }
            if ((this.characterSet & 3) != 0) {
                this.numLetTextElement.setPosition(86, 22);
                this.numLetTextElement.setString(this.currentControlSetLabels[1]);
            } else {
                this.numLetTextElement.setPosition(83, 22);
                this.numLetTextElement.setString(this.currentControlSetLabels[2]);
            }
            this.numLetTextElement.setColor(redrawContext.getColor(n2));
        } else {
            Font font = this.renderer.getCurrentFont(5);
            this.initializeZoomedText(font);
            int n3 = 60 + (font.getAscent() + font.getDescent()) / 2;
            int n4 = 0;
            if ((this.characterSet & 3) != 0) {
                this.zoomedText.setString(this.currentControlSetLabels[1]);
                n4 = this.zoomedText.getWidth() / 2;
            } else {
                this.zoomedText.setString(this.currentControlSetLabels[2]);
                n4 = this.zoomedText.getWidth() / 2 + 1;
            }
            this.zoomedText.setPosition(80 - n4, n3);
            this.renderer.getComposite(2).addDrawable(this.zoomedText, 0);
        }
    }

    private void renderSpace(RedrawContext redrawContext, int n) {
        if (n == 0) {
            Bitmap bitmap = this.renderer.getBitmap(9);
            this.renderer.getComposite(5).addDrawable(bitmap, 0);
            bitmap.setModulateColor(redrawContext.getColor(this.getCurrentVisState(1)));
            bitmap.setPosition(131, 0);
        } else {
            Bitmap bitmap = this.renderer.getBitmap(14);
            Composite composite = this.renderer.getComposite(2);
            composite.addDrawable(bitmap, 0);
            bitmap.setPosition(composite.getWidth() / 2 - bitmap.getWidth() / 2, composite.getHeight() / 2 - bitmap.getHeight() / 2);
        }
    }

    private void renderDel(RedrawContext redrawContext, int n) {
        if (n == 0) {
            Bitmap bitmap = this.renderer.getBitmap(10);
            this.renderer.getComposite(5).addDrawable(bitmap, 0);
            bitmap.setModulateColor(redrawContext.getColor(this.getCurrentVisState(0)));
            bitmap.setPosition(151, 0);
        } else {
            Bitmap bitmap = this.renderer.getBitmap(15);
            Composite composite = this.renderer.getComposite(2);
            composite.addDrawable(bitmap, 0);
            bitmap.setPosition(composite.getWidth() / 2 - bitmap.getWidth() / 2, composite.getHeight() / 2 - bitmap.getHeight() / 2);
        }
    }

    private void initializeZoomedText(Font font) {
        if (this.zoomedText == null) {
            this.zoomedText = this.terminal.getHWGManager().getTextElement(font, "", -1);
        } else {
            this.zoomedText.setFont(font);
        }
    }

    public void setExitType(int n) {
        if (n != this.exitType) {
            super.setExitType(n);
            this.setCompositeDirty(3);
            if (this.highlighted == 3) {
                this.renderer.setCompositeDirty(2);
            }
        }
    }

    public int getExitTypeWidth() {
        if (this.exitTypeTextElement != null) {
            return this.exitTypeTextElement.getWidth();
        }
        AbstractWidget.logChannel.log(1000000, "SpellerControlSetEvolutionEurope#getExitTypeWidth exitTypeTextElement not available yet - returning default width");
        return 50;
    }

    public void setCharSet(int n) {
        if (this.characterSet != n) {
            this.setCompositeDirty(4);
            this.setCompositeDirty(2);
            if (this.highlighted == 2) {
                this.renderer.setCompositeDirty(2);
            }
            super.setCharSet(n);
        }
        if (this.controlLabelsDirty) {
            this.refreshControlButtons();
        }
    }

    public void setLanguage(int n) {
        super.setLanguage(n);
        this.controlLabelsDirty = true;
    }

    public void setCountry(String string) {
        super.setCountry(string);
        this.controlLabelsDirty = true;
    }

    private void refreshControlButtons() {
        if (this.countryAbbreviation != null) {
            this.currentControlSetLabels = this.getCountrySpecificControlSetLabels();
        } else if (0 <= this.language && this.language < I18NTarget.LANGUAGES.length) {
            if (this.controlSetLabels[this.language] == null) {
                this.controlSetLabels[this.language] = this.loadControlSetLabels(this.language);
            }
            this.currentControlSetLabels = this.controlSetLabels[this.language];
        } else {
            ISpellerController.spellerLogCh.log(10000, "SpellerControlSetEuropeEvolution#setCharSet cannot determine characterSet for language with index: %1 - taking default language", (long)this.language);
        }
        this.controlLabelsDirty = false;
    }

    public int getControlType(int n) {
        switch (n) {
            case 0: {
                return 7;
            }
            case 1: {
                return 4;
            }
            case 2: {
                return 5;
            }
            case 3: {
                return 6;
            }
            case 4: {
                return 3;
            }
            case 5: {
                return 2;
            }
            case 6: {
                return 1;
            }
            case 7: {
                return 0;
            }
        }
        AbstractWidget.logChannel.log(10000, "SpellerControlSetEvolution#keyReleased invalid SpellerControlSet position: %1", (long)n);
        return -1;
    }

    protected String[] loadControlSetLabels(int n) {
        String[] stringArray = null;
        if (0 <= n && n < I18NTarget.LANGUAGES.length) {
            Language language;
            if (currentLanguageIndex != n && (language = I18NTarget.LANGUAGES[n]) != null) {
                String string = language.getCode();
                if (string.indexOf("RU") != -1) {
                    currentLanguageLabels = SpellerControlSetEuropeEvolution.getControlSetLabelsCyrillic();
                } else if (string.indexOf("CN") != -1 || string.indexOf("JP") != -1 || string.indexOf("KR") != -1) {
                    currentLanguageLabels = SpellerControlSetEuropeEvolution.getControlSetLabelsAsia();
                } else {
                    currentLanguageLabels = SpellerControlSetEuropeEvolution.getControlSetLabelsEurope();
                }
                currentLanguageIndex = n;
            }
            stringArray = currentLanguageLabels;
        } else {
            ISpellerController.spellerLogCh.log(10000, "SpellerControlSetEuropeEvolution#loadControlSetLabels language index: %1 out of range: %2", (long)n, (long)I18NTarget.LANGUAGES.length);
            stringArray = SpellerControlSetEuropeEvolution.getControlSetLabelsEurope();
        }
        return stringArray;
    }

    private String[] getCountrySpecificControlSetLabels() {
        if (this.countryAbbreviation.indexOf("RU") != -1) {
            return SpellerControlSetEuropeEvolution.getControlSetLabelsCyrillic();
        }
        return SpellerControlSetEuropeEvolution.getControlSetLabelsEurope();
    }

    private static String[] getControlSetLabelsCyrillic() {
        if (controlSetLabelsCyrillic == null) {
            controlSetLabelsCyrillic = new String[]{"a", "0-9", "\u0410-\u042f"};
        }
        return controlSetLabelsCyrillic;
    }

    private static String[] getControlSetLabelsEurope() {
        if (controlSetLabelsEurope == null) {
            controlSetLabelsEurope = new String[]{"\u00e2", "0-9", "A-Z"};
        }
        return controlSetLabelsEurope;
    }

    private static String[] getControlSetLabelsAsia() {
        if (controlSetLabelsAsia == null) {
            controlSetLabelsAsia = new String[]{" ", "0-9", "A-Z"};
        }
        return controlSetLabelsAsia;
    }

    public void setController(ISpellerControllerEurope iSpellerControllerEurope) {
        this.spellerController = iSpellerControllerEurope;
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

