/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.system.hmi.evolution;

import de.audi.atip.base.Framework;
import de.audi.atip.hmi.HMIService;
import de.audi.atip.hmi.model.ChoiceModel;
import de.audi.atip.hmi.model.HMIModel;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.atip.hmi.view.HMIView;
import de.audi.atip.hmi.view.Screen;
import de.audi.atip.sysapp.SysConst;
import de.audi.tghu.fwhmi.PhoneLinkScreen;
import de.audi.tghu.fwhmi.HMITerminalRegistry;
import de.audi.tghu.hmi.view.ATIPFont;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.ChoiceImageCellWidget;
import de.audi.tghu.hmi.view.ChoiceLabelCellWidget;
import de.audi.tghu.hmi.view.ClockCellWidget;
import de.audi.tghu.hmi.view.DropShadowRenderer;
import de.audi.tghu.hmi.view.FontLoader;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.ImageCellWidget;
import de.audi.tghu.hmi.view.LabelCellWidget;
import de.audi.tghu.hmi.view.LabelWidget;
import de.audi.tghu.hmi.view.MultilineLabelWidget;
import de.audi.tghu.hmi.view.ScreenWidget;
import de.audi.tghu.hmi.view.TemperatureCellWidget;
import de.audi.tghu.hmi.view.evolution.CommonWidgetTemplatesEvolution;
import de.audi.tghu.hmi.view.evolution.SoftKeyWidgetEvolution;
import de.audi.tghu.hmi.view.evolution.StatusBarWidgetEvolution;
import de.audi.tghu.hmi.view.Theme;
import de.audi.tghu.system.hmi.evolution.FontFactory;
import de.audi.tghu.system.hmi.evolution.SystemScreenBag1;
import de.audi.tghu.system.hmi.evolution.SystemScreenBag2;
import de.audi.tghu.tone.app.volume.popup.VolumePopup;
import de.audi.tghu.tone.app.volume.popup.VolumePopupScreen;
import de.audi.tghu.tone.app.volume.popup.VolumePopupTexts;
import fi.hybrid.a2dg.SolidPaint;
import java.util.NoSuchElementException;

public class SystemScreenFactory
extends AbstractScreenFactory {
    static SolidPaint[] paints = new SolidPaint[13];
    static SolidPaint[][] paintArrays = new SolidPaint[19][];
    private static HMIService hmiService;
    private static final int SIZE = 52;
    public static AbstractWidget[] refWidgets;
    private static final int MODULE_ID = 0;
    private static SystemScreenFactory screenFactory;

    private static SolidPaint getPaint(int n) {
        if (paints[n] != null) {
            return paints[n];
        }
        switch (n) {
            case 0: {
                SystemScreenFactory.paints[0] = new SolidPaint(-16777216);
                break;
            }
            case 1: {
                SystemScreenFactory.paints[1] = new SolidPaint(-65536);
                break;
            }
            case 2: {
                SystemScreenFactory.paints[2] = new SolidPaint(-8355712);
                break;
            }
            case 3: {
                SystemScreenFactory.paints[3] = new SolidPaint(-1);
                break;
            }
            case 4: {
                SystemScreenFactory.paints[4] = new SolidPaint(-6068120);
                break;
            }
            case 5: {
                SystemScreenFactory.paints[5] = new SolidPaint(-15532544);
                break;
            }
            case 6: {
                SystemScreenFactory.paints[6] = new SolidPaint(-13657089);
                break;
            }
            case 7: {
                SystemScreenFactory.paints[7] = new SolidPaint(-37376);
                break;
            }
            case 8: {
                SystemScreenFactory.paints[8] = new SolidPaint(-9006489);
                break;
            }
            case 9: {
                SystemScreenFactory.paints[9] = new SolidPaint(-9004872);
                break;
            }
            case 10: {
                SystemScreenFactory.paints[10] = new SolidPaint(-5603231);
                break;
            }
            case 11: {
                SystemScreenFactory.paints[11] = new SolidPaint(-11513776);
                break;
            }
            case 12: {
                SystemScreenFactory.paints[12] = new SolidPaint(-16711936);
                break;
            }
            default: {
                Framework.getLogChannel("ScreenFactory").log(10000, "Invalid paint id " + n + ".");
            }
        }
        return paints[n];
    }

    static SolidPaint[] getPaintArray(int n) {
        if (paintArrays[n] != null) {
            return paintArrays[n];
        }
        switch (n) {
            case 0: {
                SystemScreenFactory.paintArrays[0] = new SolidPaint[]{SystemScreenFactory.getPaint(0), SystemScreenFactory.getPaint(1), SystemScreenFactory.getPaint(2), SystemScreenFactory.getPaint(3)};
                break;
            }
            case 1: {
                SystemScreenFactory.paintArrays[1] = new SolidPaint[]{SystemScreenFactory.getPaint(0), SystemScreenFactory.getPaint(4), SystemScreenFactory.getPaint(2), SystemScreenFactory.getPaint(3)};
                break;
            }
            case 2: {
                SystemScreenFactory.paintArrays[2] = new SolidPaint[]{SystemScreenFactory.getPaint(0), SystemScreenFactory.getPaint(0), SystemScreenFactory.getPaint(2), SystemScreenFactory.getPaint(3)};
                break;
            }
            case 3: {
                SystemScreenFactory.paintArrays[3] = new SolidPaint[]{SystemScreenFactory.getPaint(0), SystemScreenFactory.getPaint(3), SystemScreenFactory.getPaint(2), SystemScreenFactory.getPaint(3)};
                break;
            }
            case 4: {
                SystemScreenFactory.paintArrays[4] = new SolidPaint[]{SystemScreenFactory.getPaint(0), SystemScreenFactory.getPaint(5), SystemScreenFactory.getPaint(2), SystemScreenFactory.getPaint(3), SystemScreenFactory.getPaint(0), SystemScreenFactory.getPaint(6), SystemScreenFactory.getPaint(2), SystemScreenFactory.getPaint(3), SystemScreenFactory.getPaint(0), SystemScreenFactory.getPaint(7), SystemScreenFactory.getPaint(2), SystemScreenFactory.getPaint(3), SystemScreenFactory.getPaint(0), SystemScreenFactory.getPaint(1), SystemScreenFactory.getPaint(2), SystemScreenFactory.getPaint(3)};
                break;
            }
            case 5: {
                SystemScreenFactory.paintArrays[5] = new SolidPaint[]{SystemScreenFactory.getPaint(0), SystemScreenFactory.getPaint(8), SystemScreenFactory.getPaint(2), SystemScreenFactory.getPaint(3), SystemScreenFactory.getPaint(0), SystemScreenFactory.getPaint(9), SystemScreenFactory.getPaint(2), SystemScreenFactory.getPaint(3), SystemScreenFactory.getPaint(0), SystemScreenFactory.getPaint(10), SystemScreenFactory.getPaint(2), SystemScreenFactory.getPaint(3), SystemScreenFactory.getPaint(0), SystemScreenFactory.getPaint(4), SystemScreenFactory.getPaint(2), SystemScreenFactory.getPaint(3)};
                break;
            }
            case 6: {
                SystemScreenFactory.paintArrays[6] = new SolidPaint[]{SystemScreenFactory.getPaint(0), SystemScreenFactory.getPaint(6), SystemScreenFactory.getPaint(2), SystemScreenFactory.getPaint(3)};
                break;
            }
            case 7: {
                SystemScreenFactory.paintArrays[7] = new SolidPaint[]{SystemScreenFactory.getPaint(0), SystemScreenFactory.getPaint(6), SystemScreenFactory.getPaint(11), SystemScreenFactory.getPaint(3)};
                break;
            }
            case 8: {
                SystemScreenFactory.paintArrays[8] = new SolidPaint[]{SystemScreenFactory.getPaint(0), SystemScreenFactory.getPaint(9), SystemScreenFactory.getPaint(2), SystemScreenFactory.getPaint(3)};
                break;
            }
            case 9: {
                SystemScreenFactory.paintArrays[9] = new SolidPaint[]{SystemScreenFactory.getPaint(0), SystemScreenFactory.getPaint(5), SystemScreenFactory.getPaint(2), SystemScreenFactory.getPaint(3)};
                break;
            }
            case 10: {
                SystemScreenFactory.paintArrays[10] = new SolidPaint[]{SystemScreenFactory.getPaint(0), SystemScreenFactory.getPaint(8), SystemScreenFactory.getPaint(11), SystemScreenFactory.getPaint(12)};
                break;
            }
            case 11: {
                SystemScreenFactory.paintArrays[11] = new SolidPaint[]{SystemScreenFactory.getPaint(0), SystemScreenFactory.getPaint(8), SystemScreenFactory.getPaint(2), SystemScreenFactory.getPaint(3)};
                break;
            }
            case 12: {
                SystemScreenFactory.paintArrays[12] = new SolidPaint[]{SystemScreenFactory.getPaint(0), SystemScreenFactory.getPaint(12), SystemScreenFactory.getPaint(2), SystemScreenFactory.getPaint(3)};
                break;
            }
            case 13: {
                SystemScreenFactory.paintArrays[13] = new SolidPaint[]{SystemScreenFactory.getPaint(0), SystemScreenFactory.getPaint(4), SystemScreenFactory.getPaint(11), SystemScreenFactory.getPaint(1)};
                break;
            }
            case 14: {
                SystemScreenFactory.paintArrays[14] = new SolidPaint[]{SystemScreenFactory.getPaint(0), SystemScreenFactory.getPaint(7), SystemScreenFactory.getPaint(2), SystemScreenFactory.getPaint(3)};
                break;
            }
            case 15: {
                SystemScreenFactory.paintArrays[15] = new SolidPaint[]{SystemScreenFactory.getPaint(0), SystemScreenFactory.getPaint(10), SystemScreenFactory.getPaint(11), SystemScreenFactory.getPaint(7)};
                break;
            }
            case 16: {
                SystemScreenFactory.paintArrays[16] = new SolidPaint[]{SystemScreenFactory.getPaint(0), SystemScreenFactory.getPaint(10), SystemScreenFactory.getPaint(2), SystemScreenFactory.getPaint(3)};
                break;
            }
            case 17: {
                SystemScreenFactory.paintArrays[17] = new SolidPaint[]{SystemScreenFactory.getPaint(0), SystemScreenFactory.getPaint(9), SystemScreenFactory.getPaint(11), SystemScreenFactory.getPaint(6)};
                break;
            }
            case 18: {
                SystemScreenFactory.paintArrays[18] = new SolidPaint[]{SystemScreenFactory.getPaint(0), SystemScreenFactory.getPaint(1), SystemScreenFactory.getPaint(2), SystemScreenFactory.getPaint(3), SystemScreenFactory.getPaint(0), SystemScreenFactory.getPaint(5), SystemScreenFactory.getPaint(2), SystemScreenFactory.getPaint(3)};
                break;
            }
            default: {
                Framework.getLogChannel("ScreenFactory").log(10000, "Invalid paint array id " + n + ".");
            }
        }
        return paintArrays[n];
    }

    private SystemScreenFactory() {
        super(0, 52);
    }

    public static SystemScreenFactory getInstance() {
        if (screenFactory == null) {
            screenFactory = new SystemScreenFactory();
            hmiService = Framework.getHMIService();
        }
        return screenFactory;
    }

    protected Screen createDefaultScreen(int n) {
        ScreenWidget screenWidget = new ScreenWidget(0);
        screenWidget.setFonts(new ATIPFont[]{((HMITerminalImpl)HMITerminalRegistry.getTerminal(0)).getFontLoader().getATIPFont(FontLoader.STANDARD_FONT_PLAIN, 0, 28)});
        screenWidget.setPaints(new SolidPaint[]{new SolidPaint(-16777216), new SolidPaint(-7829368)});
        LabelWidget labelWidget = new LabelWidget(0, 150, 800, 30);
        labelWidget.setAlignment(2, 5);
        labelWidget.setText("There's no screen with id: " + n);
        screenWidget.add(labelWidget);
        return screenWidget;
    }

    public String getText(int n) {
        return VolumePopupTexts.contains(n) ? VolumePopupTexts.get(n, this.getLanguage()) : super.getText(n);
    }

    public String getName() {
        return "HMISystemEvolution";
    }

    public static HMIModel getModel(int n) throws NoSuchElementException {
        HMIModel hMIModel = hmiService.getModel(n);
        if (hMIModel == null) {
            throw new NoSuchElementException("Model with id " + n + " not available.");
        }
        return hMIModel;
    }

    protected Screen createScreen(int n) {
        switch (n) {
            case 1: {
                return SystemScreenBag1.noTelBundle(this);
            }
            case 5: {
                return SystemScreenBag1.pwrBlackScreen(this);
            }
            case 6: {
                return SystemScreenBag1.pwrSleepScreen(this);
            }
            case 8: {
                return SystemScreenBag1.engineeringWaitScreen(this);
            }
            case 9: {
                return SystemScreenBag1.sdsHelpPopup(this);
            }
            case 10: {
                return SystemScreenBag1.sdsPostTrainingPopup(this);
            }
            case 11: {
                return SystemScreenBag1.sdsPostTrainingSuccessPopup(this);
            }
            case 12: {
                return SystemScreenBag1.sdsPostTrainingFailedPopup(this);
            }
            case 13: {
                return SystemScreenBag1.tempCarBatWarning(this);
            }
            case 14: {
                return SystemScreenBag1.sdsHelpGenericPopu2(this);
            }
            case 16: {
                return SystemScreenBag1.navInitSysWait(this);
            }
            case 17: {
                return SystemScreenBag1.telInitSysWait(this);
            }
            case 18: {
                return SystemScreenBag1.adrInitSysWait(this);
            }
            case 19: {
                return SystemScreenBag1.carInitSysWait(this);
            }
            case 20: {
                return SystemScreenBag1.tunInitSysWait(this);
            }
            case 21: {
                return SystemScreenBag1.mediaInitSysWait(this);
            }
            case 22: {
                return SystemScreenBag1.infoInitSysWait(this);
            }
            case 23: {
                return SystemScreenBag1.noTunerBundleAvailable(this);
            }
            case 24: {
                return SystemScreenBag1.noMediaBundleAvailable(this);
            }
            case 25: {
                return SystemScreenBag1.noTelBundleAvailable(this);
            }
            case 26: {
                return SystemScreenBag1.noAdrBundleAvailable(this);
            }
            case 27: {
                return SystemScreenBag1.noNaviBundleAvailable(this);
            }
            case 28: {
                return SystemScreenBag2.noCarBundleAvailable(this);
            }
            case 29: {
                return SystemScreenBag2.noInfoBundleAvailable(this);
            }
            case 30: {
                return SystemScreenBag2.diag(this);
            }
            case 32: {
                return SystemScreenBag2.diagnosisPopup(this);
            }
            case 33: {
                return SystemScreenBag2.noInfoBundleSetupAvailable(this);
            }
            case 34: {
                return SystemScreenBag2.noNaviBundleSetupAvailable(this);
            }
            case 35: {
                return SystemScreenBag2.noAdrBundleSetupAvailable(this);
            }
            case 36: {
                return SystemScreenBag2.noTelBundleSetupAvailable(this);
            }
            case 37: {
                PhoneLinkScreen androidAutoScreen = new PhoneLinkScreen(this);
                androidAutoScreen.setFonts(FontFactory.getFonts(0));
                androidAutoScreen.setPaints(!Theme.isEnabled() ? SystemScreenFactory.getPaintArray(0) : new SolidPaint[]{SystemScreenFactory.getPaint(0), SystemScreenFactory.getPaint(7), SystemScreenFactory.getPaint(2), SystemScreenFactory.getPaint(3)});
                return androidAutoScreen;
            }
            case 38: {
                return SystemScreenBag2.tempSettingsActive(this);
            }
            case 39: {
                return SystemScreenBag2.imageContainer(this);
            }
            case 40: {
                return SystemScreenBag2.tempSystemTemp(this);
            }
            case 41: {
                return SystemScreenBag2.pwrBlackLedsOn(this);
            }
            case 42: {
                return SystemScreenBag2.messageScreen(this);
            }
            case 43: {
                return SystemScreenBag2.legalDisclaimerPopup(this);
            }
            case 44: {
                return SystemScreenBag2.legalDisclaimerPopupOrange(this);
            }
            case 45: {
                return SystemScreenBag2.legalDisclaimerPopupGreen(this);
            }
            case 46: {
                return SystemScreenBag2.legalDisclaimerPopupBlue(this);
            }
            case 47: {
                return SystemScreenBag2.theftProtection(this);
            }
            case 48: {
                return SystemScreenBag2.tempPttMainNoSds(this);
            }
            case 49: {
                return SystemScreenBag2.tempPttMainBasic(this);
            }
            case 50: {
                return SystemScreenBag2.tempPttMainHigh(this);
            }
            case VolumePopup.EVOLUTION_SCREEN_ID: {
                return VolumePopupScreen.create(this);
            }
        }
        return this.createDefaultScreen(n);
    }

    public static AbstractWidget getRefWidget(int n) {
        if (refWidgets[n] != null) {
            return refWidgets[n];
        }
        AbstractWidget abstractWidget = null;
        switch (n) {
            case 0: {
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKNW(new int[]{-1, 8146, 8147, -1, 8148, -1, 8149, 8017, -1, 8150});
                softKeyWidgetEvolution.setEnabled(false);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 1: {
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKSW(new int[]{-1, 8156, 8157, -1, 8158, -1, 8159, 8023, -1, 8160});
                softKeyWidgetEvolution.setEnabled(false);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 2: {
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKSE(new int[]{-1, 8166, 8167, -1, 8168, -1, 8169, 8029, -1, 8170});
                softKeyWidgetEvolution.setEnabled(false);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 3: {
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKNE(new int[]{-1, 8176, 8177, 8178, 8179, -1, 8180, 8035, -1, 8181});
                softKeyWidgetEvolution.setEnabled(false);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 4: {
                ClockCellWidget clockCellWidget = new ClockCellWidget();
                clockCellWidget.setBitmaps(new int[]{8243, 8244});
                clockCellWidget.setAlignment(2, 0, 0, -1);
                clockCellWidget.setModelID(10);
                SystemScreenFactory.refWidgets[5] = clockCellWidget;
                ChoiceImageCellWidget choiceImageCellWidget = new ChoiceImageCellWidget();
                choiceImageCellWidget.setBitmaps(new int[]{8245, 8246, 8247, 8248, 8249, 8250});
                choiceImageCellWidget.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget.setModelID(30235);
                SystemScreenFactory.refWidgets[6] = choiceImageCellWidget;
                ChoiceImageCellWidget choiceImageCellWidget2 = new ChoiceImageCellWidget();
                choiceImageCellWidget2.setBitmaps(new int[]{8041, 8251, 8252, 8253, 8254, 8255, 8256});
                choiceImageCellWidget2.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget2.setModelID(110072);
                SystemScreenFactory.refWidgets[7] = choiceImageCellWidget2;
                ChoiceImageCellWidget choiceImageCellWidget3 = new ChoiceImageCellWidget();
                choiceImageCellWidget3.setBitmaps(new int[]{8041, 8257, 8258});
                choiceImageCellWidget3.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget3.setModelID(30262);
                SystemScreenFactory.refWidgets[8] = choiceImageCellWidget3;
                ChoiceImageCellWidget choiceImageCellWidget4 = new ChoiceImageCellWidget();
                choiceImageCellWidget4.setBitmaps(new int[]{8041, 8259});
                choiceImageCellWidget4.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget4.setModelID(30181);
                SystemScreenFactory.refWidgets[9] = choiceImageCellWidget4;
                ChoiceImageCellWidget choiceImageCellWidget5 = new ChoiceImageCellWidget();
                choiceImageCellWidget5.setBitmaps(new int[]{8041, 8260, 8261, 8262, 8263});
                choiceImageCellWidget5.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget5.setModelID(30208);
                SystemScreenFactory.refWidgets[10] = choiceImageCellWidget5;
                ChoiceImageCellWidget choiceImageCellWidget6 = new ChoiceImageCellWidget();
                choiceImageCellWidget6.setBitmaps(new int[]{8041, 8264});
                choiceImageCellWidget6.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget6.setModelID(100017);
                SystemScreenFactory.refWidgets[11] = choiceImageCellWidget6;
                ChoiceImageCellWidget choiceImageCellWidget7 = new ChoiceImageCellWidget();
                choiceImageCellWidget7.setBitmaps(new int[]{8041, 8265, 8266});
                choiceImageCellWidget7.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget7.setModelID(30291);
                SystemScreenFactory.refWidgets[12] = choiceImageCellWidget7;
                LabelCellWidget labelCellWidget = new LabelCellWidget();
                labelCellWidget.setAlignment(2, 0, 0, -1);
                labelCellWidget.setFonts(FontFactory.getFonts(3));
                labelCellWidget.setModelID(73);
                SystemScreenFactory.refWidgets[13] = labelCellWidget;
                ChoiceLabelCellWidget choiceLabelCellWidget = new ChoiceLabelCellWidget();
                choiceLabelCellWidget.setContent(new int[]{7036, 7037, 7038});
                choiceLabelCellWidget.setPaints(SystemScreenFactory.getPaintArray(2));
                choiceLabelCellWidget.setFonts(FontFactory.getFonts(3));
                choiceLabelCellWidget.setModelID(69);
                choiceLabelCellWidget.setReplacementIDs(new int[]{68});
                SystemScreenFactory.refWidgets[14] = choiceLabelCellWidget;
                ImageCellWidget imageCellWidget = new ImageCellWidget();
                imageCellWidget.setAlignment(2, 0, 0, -1);
                imageCellWidget.setBitmaps(new int[]{8066, 8567});
                LabelCellWidget labelCellWidget2 = new LabelCellWidget();
                labelCellWidget2.setTextId(7039);
                labelCellWidget2.setAlignment(2, 0, 0, -1);
                labelCellWidget2.setPaints(SystemScreenFactory.getPaintArray(2));
                labelCellWidget2.setFonts(FontFactory.getFonts(3));
                ChoiceImageCellWidget choiceImageCellWidget8 = new ChoiceImageCellWidget();
                choiceImageCellWidget8.setBitmaps(new int[]{8064, 8064, 8064, 8064, 8065, 8065, 8065, 8065});
                choiceImageCellWidget8.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget8.setModelID(48);
                SystemScreenFactory.refWidgets[15] = choiceImageCellWidget8;
                ChoiceLabelCellWidget choiceLabelCellWidget2 = new ChoiceLabelCellWidget();
                choiceLabelCellWidget2.setContent(new int[]{7036, 7040, 7036, 7041, 7036, 7036, 7036});
                choiceLabelCellWidget2.setAlignment(2, 0, 0, -1);
                choiceLabelCellWidget2.setPaints(SystemScreenFactory.getPaintArray(2));
                choiceLabelCellWidget2.setFonts(FontFactory.getFonts(2));
                choiceLabelCellWidget2.setModelID(48);
                SystemScreenFactory.refWidgets[16] = choiceLabelCellWidget2;
                TemperatureCellWidget temperatureCellWidget = new TemperatureCellWidget();
                temperatureCellWidget.setAlignment(2, 0, 0, -1);
                temperatureCellWidget.setModelID(85);
                SystemScreenFactory.refWidgets[17] = temperatureCellWidget;
                ChoiceImageCellWidget choiceImageCellWidget9 = new ChoiceImageCellWidget();
                choiceImageCellWidget9.setBitmaps(new int[]{8041, 8563, 8564});
                choiceImageCellWidget9.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget9.setModelID(80794);
                SystemScreenFactory.refWidgets[18] = choiceImageCellWidget9;
                StatusBarWidgetEvolution statusBarWidgetEvolution = new StatusBarWidgetEvolution(209, 422, 382, 33);
                statusBarWidgetEvolution.setBitmaps(new int[]{8037, 8242});
                statusBarWidgetEvolution.setSDSHelpTextIDs(new int[]{7034, 7035});
                statusBarWidgetEvolution.setPaints(SystemScreenFactory.getPaintArray(1));
                statusBarWidgetEvolution.setFonts(FontFactory.getFonts(2));
                statusBarWidgetEvolution.add(clockCellWidget, 1);
                statusBarWidgetEvolution.add(choiceImageCellWidget, 2);
                statusBarWidgetEvolution.add(choiceImageCellWidget2, 3);
                statusBarWidgetEvolution.add(choiceImageCellWidget3, 4);
                statusBarWidgetEvolution.add(choiceImageCellWidget4, 9);
                statusBarWidgetEvolution.add(choiceImageCellWidget5, 10);
                statusBarWidgetEvolution.add(choiceImageCellWidget6, 5);
                statusBarWidgetEvolution.add(choiceImageCellWidget7, 6);
                statusBarWidgetEvolution.add(labelCellWidget, 30);
                statusBarWidgetEvolution.add(choiceLabelCellWidget, 16);
                statusBarWidgetEvolution.add(imageCellWidget, 15);
                statusBarWidgetEvolution.add(labelCellWidget2, 17);
                statusBarWidgetEvolution.add(choiceImageCellWidget8, 11);
                statusBarWidgetEvolution.add(choiceLabelCellWidget2, 12);
                statusBarWidgetEvolution.add(temperatureCellWidget, 14);
                statusBarWidgetEvolution.add(choiceImageCellWidget9, 19);
                abstractWidget = statusBarWidgetEvolution;
                break;
            }
            case 19: {
                ClockCellWidget clockCellWidget = new ClockCellWidget();
                clockCellWidget.setBitmaps(new int[]{8243, 8244});
                clockCellWidget.setAlignment(2, 0, 0, -1);
                clockCellWidget.setModelID(10);
                SystemScreenFactory.refWidgets[20] = clockCellWidget;
                ChoiceImageCellWidget choiceImageCellWidget = new ChoiceImageCellWidget();
                choiceImageCellWidget.setMulticolorBitmaps(new int[][]{{8041, 8042, 8043, 8044, 8045, 8046, 8047}, {8041, 8332, 8333, 8334, 8335, 8336, 8337}, {8041, 8185, 8186, 8187, 8188, 8189, 8190}, {8041, 8245, 8246, 8247, 8248, 8249, 8250}});
                choiceImageCellWidget.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget.setModelID(30235);
                SystemScreenFactory.refWidgets[21] = choiceImageCellWidget;
                ChoiceImageCellWidget choiceImageCellWidget10 = new ChoiceImageCellWidget();
                choiceImageCellWidget10.setMulticolorBitmaps(new int[][]{{8041, 8048, 8049, 8050, 8051, 8052, 8053}, {8041, 8338, 8339, 8340, 8341, 8342, 8343}, {8041, 8191, 8192, 8193, 8194, 8195, 8196}, {8041, 8251, 8252, 8253, 8254, 8255, 8256}});
                choiceImageCellWidget10.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget10.setModelID(110072);
                SystemScreenFactory.refWidgets[22] = choiceImageCellWidget10;
                ChoiceImageCellWidget choiceImageCellWidget11 = new ChoiceImageCellWidget();
                choiceImageCellWidget11.setMulticolorBitmaps(new int[][]{{8041, 8054, 8055}, {8041, 8344, 8345}, {8041, 8197, 8198}, {8041, 8257, 8258}});
                choiceImageCellWidget11.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget11.setModelID(30262);
                SystemScreenFactory.refWidgets[23] = choiceImageCellWidget11;
                ChoiceImageCellWidget choiceImageCellWidget12 = new ChoiceImageCellWidget();
                choiceImageCellWidget12.setMulticolorBitmaps(new int[][]{{8041, 8056}, {8041, 8346}, {8041, 8199}, {8041, 8259}});
                choiceImageCellWidget12.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget12.setModelID(30181);
                SystemScreenFactory.refWidgets[24] = choiceImageCellWidget12;
                ChoiceImageCellWidget choiceImageCellWidget13 = new ChoiceImageCellWidget();
                choiceImageCellWidget13.setMulticolorBitmaps(new int[][]{{8041, 8057, 8058, 8059, 8060}, {8041, 8347, 8348, 8349, 8350}, {8041, 8200, 8201, 8202, 8203}, {8041, 8260, 8261, 8262, 8263}});
                choiceImageCellWidget13.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget13.setModelID(30208);
                SystemScreenFactory.refWidgets[25] = choiceImageCellWidget13;
                ChoiceImageCellWidget choiceImageCellWidget14 = new ChoiceImageCellWidget();
                choiceImageCellWidget14.setMulticolorBitmaps(new int[][]{{8041, 8061}, {8041, 8353}, {8041, 8206}, {8041, 8264}});
                choiceImageCellWidget14.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget14.setModelID(100017);
                SystemScreenFactory.refWidgets[26] = choiceImageCellWidget14;
                ChoiceImageCellWidget choiceImageCellWidget15 = new ChoiceImageCellWidget();
                choiceImageCellWidget15.setMulticolorBitmaps(new int[][]{{8041, 8062, 8063}, {8041, 8351, 8352}, {8041, 8204, 8205}, {8041, 8265, 8266}});
                choiceImageCellWidget15.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget15.setModelID(30291);
                SystemScreenFactory.refWidgets[27] = choiceImageCellWidget15;
                LabelCellWidget labelCellWidget = new LabelCellWidget();
                labelCellWidget.setAlignment(2, 0, 0, -1);
                labelCellWidget.setFonts(FontFactory.getFonts(3));
                labelCellWidget.setModelID(73);
                SystemScreenFactory.refWidgets[28] = labelCellWidget;
                ChoiceLabelCellWidget choiceLabelCellWidget = new ChoiceLabelCellWidget();
                choiceLabelCellWidget.setContent(new int[]{7036, 7037, 7038});
                choiceLabelCellWidget.setPaints(SystemScreenFactory.getPaintArray(2));
                choiceLabelCellWidget.setFonts(FontFactory.getFonts(3));
                choiceLabelCellWidget.setModelID(69);
                choiceLabelCellWidget.setReplacementIDs(new int[]{68});
                SystemScreenFactory.refWidgets[29] = choiceLabelCellWidget;
                ImageCellWidget imageCellWidget = new ImageCellWidget();
                imageCellWidget.setAlignment(2, 0, 0, -1);
                imageCellWidget.setBitmaps(new int[]{8066, 8567});
                LabelCellWidget labelCellWidget3 = new LabelCellWidget();
                labelCellWidget3.setTextId(7039);
                labelCellWidget3.setAlignment(2, 0, 0, -1);
                labelCellWidget3.setPaints(SystemScreenFactory.getPaintArray(2));
                labelCellWidget3.setFonts(FontFactory.getFonts(3));
                ChoiceImageCellWidget choiceImageCellWidget16 = new ChoiceImageCellWidget();
                choiceImageCellWidget16.setBitmaps(new int[]{8064, 8064, 8064, 8064, 8065, 8065, 8065, 8065});
                choiceImageCellWidget16.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget16.setModelID(48);
                SystemScreenFactory.refWidgets[30] = choiceImageCellWidget16;
                ChoiceLabelCellWidget choiceLabelCellWidget3 = new ChoiceLabelCellWidget();
                choiceLabelCellWidget3.setContent(new int[]{7036, 7040, 7036, 7041, 7036, 7036, 7036});
                choiceLabelCellWidget3.setAlignment(2, 0, 0, -1);
                choiceLabelCellWidget3.setPaints(SystemScreenFactory.getPaintArray(2));
                choiceLabelCellWidget3.setFonts(FontFactory.getFonts(2));
                choiceLabelCellWidget3.setModelID(48);
                SystemScreenFactory.refWidgets[31] = choiceLabelCellWidget3;
                TemperatureCellWidget temperatureCellWidget = new TemperatureCellWidget();
                temperatureCellWidget.setTextId(7050);
                temperatureCellWidget.setAlignment(2, 0, 0, -1);
                SystemScreenFactory.refWidgets[32] = temperatureCellWidget;
                ChoiceImageCellWidget choiceImageCellWidget17 = new ChoiceImageCellWidget();
                choiceImageCellWidget17.setBitmaps(new int[]{8041, 8563, 8564});
                choiceImageCellWidget17.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget17.setModelID(80794);
                SystemScreenFactory.refWidgets[33] = choiceImageCellWidget17;
                StatusBarWidgetEvolution statusBarWidgetEvolution = new StatusBarWidgetEvolution(209, 422, 382, 33);
                statusBarWidgetEvolution.setMulticolorBitmaps(new int[][]{{8037, 8038}, {8037, 8331}, {8037, 8182}, {8037, 8242}});
                statusBarWidgetEvolution.setSDSHelpTextIDs(new int[]{7034, 7035});
                statusBarWidgetEvolution.setPaints(SystemScreenFactory.getPaintArray(5));
                statusBarWidgetEvolution.setFonts(FontFactory.getFonts(2));
                statusBarWidgetEvolution.add(clockCellWidget, 1);
                statusBarWidgetEvolution.add(choiceImageCellWidget, 2);
                statusBarWidgetEvolution.add(choiceImageCellWidget10, 3);
                statusBarWidgetEvolution.add(choiceImageCellWidget11, 4);
                statusBarWidgetEvolution.add(choiceImageCellWidget12, 9);
                statusBarWidgetEvolution.add(choiceImageCellWidget13, 10);
                statusBarWidgetEvolution.add(choiceImageCellWidget14, 5);
                statusBarWidgetEvolution.add(choiceImageCellWidget15, 6);
                statusBarWidgetEvolution.add(labelCellWidget, 30);
                statusBarWidgetEvolution.add(choiceLabelCellWidget, 16);
                statusBarWidgetEvolution.add(imageCellWidget, 15);
                statusBarWidgetEvolution.add(labelCellWidget3, 17);
                statusBarWidgetEvolution.add(choiceImageCellWidget16, 11);
                statusBarWidgetEvolution.add(choiceLabelCellWidget3, 12);
                statusBarWidgetEvolution.add(temperatureCellWidget, 14);
                statusBarWidgetEvolution.add(choiceImageCellWidget17, 19);
                abstractWidget = statusBarWidgetEvolution;
                break;
            }
            case 34: {
                ClockCellWidget clockCellWidget = new ClockCellWidget();
                clockCellWidget.setBitmaps(new int[]{8243, 8244});
                clockCellWidget.setAlignment(2, 0, 0, -1);
                clockCellWidget.setModelID(10);
                SystemScreenFactory.refWidgets[35] = clockCellWidget;
                ChoiceImageCellWidget choiceImageCellWidget = new ChoiceImageCellWidget();
                choiceImageCellWidget.setBitmaps(new int[]{8041, 8332, 8333, 8334, 8335, 8336, 8337});
                choiceImageCellWidget.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget.setModelID(30235);
                SystemScreenFactory.refWidgets[36] = choiceImageCellWidget;
                ChoiceImageCellWidget choiceImageCellWidget18 = new ChoiceImageCellWidget();
                choiceImageCellWidget18.setBitmaps(new int[]{8041, 8338, 8339, 8340, 8341, 8342, 8343});
                choiceImageCellWidget18.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget18.setModelID(110072);
                SystemScreenFactory.refWidgets[37] = choiceImageCellWidget18;
                ChoiceImageCellWidget choiceImageCellWidget19 = new ChoiceImageCellWidget();
                choiceImageCellWidget19.setBitmaps(new int[]{8041, 8344, 8345});
                choiceImageCellWidget19.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget19.setModelID(30262);
                SystemScreenFactory.refWidgets[38] = choiceImageCellWidget19;
                ChoiceImageCellWidget choiceImageCellWidget20 = new ChoiceImageCellWidget();
                choiceImageCellWidget20.setBitmaps(new int[]{8041, 8346});
                choiceImageCellWidget20.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget20.setModelID(30181);
                SystemScreenFactory.refWidgets[39] = choiceImageCellWidget20;
                ChoiceImageCellWidget choiceImageCellWidget21 = new ChoiceImageCellWidget();
                choiceImageCellWidget21.setBitmaps(new int[]{8041, 8347, 8348, 8349, 8350});
                choiceImageCellWidget21.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget21.setModelID(30208);
                SystemScreenFactory.refWidgets[40] = choiceImageCellWidget21;
                ChoiceImageCellWidget choiceImageCellWidget22 = new ChoiceImageCellWidget();
                choiceImageCellWidget22.setBitmaps(new int[]{8041, 8351, 8352});
                choiceImageCellWidget22.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget22.setModelID(30291);
                SystemScreenFactory.refWidgets[41] = choiceImageCellWidget22;
                ChoiceImageCellWidget choiceImageCellWidget23 = new ChoiceImageCellWidget();
                choiceImageCellWidget23.setBitmaps(new int[]{8041, 8353});
                choiceImageCellWidget23.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget23.setModelID(100017);
                SystemScreenFactory.refWidgets[42] = choiceImageCellWidget23;
                LabelCellWidget labelCellWidget = new LabelCellWidget();
                labelCellWidget.setFonts(FontFactory.getFonts(3));
                labelCellWidget.setModelID(73);
                SystemScreenFactory.refWidgets[43] = labelCellWidget;
                ChoiceImageCellWidget choiceImageCellWidget24 = new ChoiceImageCellWidget();
                choiceImageCellWidget24.setBitmaps(new int[]{8064, 8064, 8064, 8064, 8065, 8065, 8065, 8065});
                choiceImageCellWidget24.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget24.setModelID(48);
                SystemScreenFactory.refWidgets[44] = choiceImageCellWidget24;
                ChoiceLabelCellWidget choiceLabelCellWidget = new ChoiceLabelCellWidget();
                choiceLabelCellWidget.setContent(new int[]{7036, 7040, 7036, 7041, 7036, 7036, 7036});
                choiceLabelCellWidget.setAlignment(2, 0, 0, -1);
                choiceLabelCellWidget.setPaints(SystemScreenFactory.getPaintArray(2));
                choiceLabelCellWidget.setFonts(FontFactory.getFonts(2));
                choiceLabelCellWidget.setModelID(48);
                SystemScreenFactory.refWidgets[45] = choiceLabelCellWidget;
                LabelCellWidget labelCellWidget4 = new LabelCellWidget();
                labelCellWidget4.setTextId(7039);
                labelCellWidget4.setAlignment(2, 0, 0, -1);
                labelCellWidget4.setPaints(SystemScreenFactory.getPaintArray(2));
                labelCellWidget4.setFonts(FontFactory.getFonts(3));
                ImageCellWidget imageCellWidget = new ImageCellWidget();
                imageCellWidget.setAlignment(2, 0, 0, -1);
                imageCellWidget.setBitmaps(new int[]{8066, 8567});
                ChoiceLabelCellWidget choiceLabelCellWidget4 = new ChoiceLabelCellWidget();
                choiceLabelCellWidget4.setContent(new int[]{7036, 7037, 7038});
                choiceLabelCellWidget4.setPaints(SystemScreenFactory.getPaintArray(2));
                choiceLabelCellWidget4.setFonts(FontFactory.getFonts(3));
                choiceLabelCellWidget4.setModelID(69);
                choiceLabelCellWidget4.setReplacementIDs(new int[]{68});
                SystemScreenFactory.refWidgets[46] = choiceLabelCellWidget4;
                TemperatureCellWidget temperatureCellWidget = new TemperatureCellWidget();
                temperatureCellWidget.setAlignment(2, 0, 0, -1);
                temperatureCellWidget.setModelID(85);
                SystemScreenFactory.refWidgets[47] = temperatureCellWidget;
                ChoiceImageCellWidget choiceImageCellWidget25 = new ChoiceImageCellWidget();
                choiceImageCellWidget25.setBitmaps(new int[]{8041, 8557, 8558});
                choiceImageCellWidget25.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget25.setModelID(80794);
                SystemScreenFactory.refWidgets[48] = choiceImageCellWidget25;
                StatusBarWidgetEvolution statusBarWidgetEvolution = new StatusBarWidgetEvolution(209, 422, 382, 33);
                statusBarWidgetEvolution.setBitmaps(new int[]{8037, 8331});
                statusBarWidgetEvolution.setSDSHelpTextIDs(new int[]{7034, 7035});
                statusBarWidgetEvolution.setPaints(SystemScreenFactory.getPaintArray(8));
                statusBarWidgetEvolution.setFonts(FontFactory.getFonts(2));
                statusBarWidgetEvolution.add(clockCellWidget, 1);
                statusBarWidgetEvolution.add(choiceImageCellWidget, 2);
                statusBarWidgetEvolution.add(choiceImageCellWidget18, 3);
                statusBarWidgetEvolution.add(choiceImageCellWidget19, 4);
                statusBarWidgetEvolution.add(choiceImageCellWidget20, 9);
                statusBarWidgetEvolution.add(choiceImageCellWidget21, 10);
                statusBarWidgetEvolution.add(choiceImageCellWidget22, 6);
                statusBarWidgetEvolution.add(choiceImageCellWidget23, 5);
                statusBarWidgetEvolution.add(labelCellWidget, 30);
                statusBarWidgetEvolution.add(choiceImageCellWidget24, 11);
                statusBarWidgetEvolution.add(choiceLabelCellWidget, 12);
                statusBarWidgetEvolution.add(labelCellWidget4, 17);
                statusBarWidgetEvolution.add(imageCellWidget, 15);
                statusBarWidgetEvolution.add(choiceLabelCellWidget4, 16);
                statusBarWidgetEvolution.add(temperatureCellWidget, 14);
                statusBarWidgetEvolution.add(choiceImageCellWidget25, 19);
                abstractWidget = statusBarWidgetEvolution;
                break;
            }
            case 49: {
                ClockCellWidget clockCellWidget = new ClockCellWidget();
                clockCellWidget.setBitmaps(new int[]{8243, 8244});
                clockCellWidget.setAlignment(2, 0, 0, -1);
                clockCellWidget.setModelID(10);
                SystemScreenFactory.refWidgets[50] = clockCellWidget;
                ChoiceImageCellWidget choiceImageCellWidget = new ChoiceImageCellWidget();
                choiceImageCellWidget.setBitmaps(new int[]{8041, 8042, 8043, 8044, 8045, 8046, 8047});
                choiceImageCellWidget.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget.setModelID(30235);
                SystemScreenFactory.refWidgets[51] = choiceImageCellWidget;
                ChoiceImageCellWidget choiceImageCellWidget26 = new ChoiceImageCellWidget();
                choiceImageCellWidget26.setBitmaps(new int[]{8041, 8048, 8049, 8050, 8051, 8052, 8053});
                choiceImageCellWidget26.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget26.setModelID(110072);
                SystemScreenFactory.refWidgets[52] = choiceImageCellWidget26;
                ChoiceImageCellWidget choiceImageCellWidget27 = new ChoiceImageCellWidget();
                choiceImageCellWidget27.setBitmaps(new int[]{8041, 8054, 8055});
                choiceImageCellWidget27.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget27.setModelID(30262);
                SystemScreenFactory.refWidgets[53] = choiceImageCellWidget27;
                ChoiceImageCellWidget choiceImageCellWidget28 = new ChoiceImageCellWidget();
                choiceImageCellWidget28.setBitmaps(new int[]{8041, 8056});
                choiceImageCellWidget28.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget28.setModelID(30181);
                SystemScreenFactory.refWidgets[54] = choiceImageCellWidget28;
                ChoiceImageCellWidget choiceImageCellWidget29 = new ChoiceImageCellWidget();
                choiceImageCellWidget29.setBitmaps(new int[]{8041, 8057, 8058, 8059, 8060});
                choiceImageCellWidget29.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget29.setModelID(30208);
                SystemScreenFactory.refWidgets[55] = choiceImageCellWidget29;
                ChoiceImageCellWidget choiceImageCellWidget30 = new ChoiceImageCellWidget();
                choiceImageCellWidget30.setBitmaps(new int[]{8041, 8061});
                choiceImageCellWidget30.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget30.setModelID(100017);
                SystemScreenFactory.refWidgets[56] = choiceImageCellWidget30;
                ChoiceImageCellWidget choiceImageCellWidget31 = new ChoiceImageCellWidget();
                choiceImageCellWidget31.setBitmaps(new int[]{8041, 8062, 8063});
                choiceImageCellWidget31.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget31.setModelID(30291);
                SystemScreenFactory.refWidgets[57] = choiceImageCellWidget31;
                LabelCellWidget labelCellWidget = new LabelCellWidget();
                labelCellWidget.setAlignment(2, 0, 0, -1);
                labelCellWidget.setFonts(FontFactory.getFonts(3));
                labelCellWidget.setModelID(73);
                SystemScreenFactory.refWidgets[58] = labelCellWidget;
                ChoiceLabelCellWidget choiceLabelCellWidget = new ChoiceLabelCellWidget();
                choiceLabelCellWidget.setContent(new int[]{7036, 7037, 7038});
                choiceLabelCellWidget.setPaints(SystemScreenFactory.getPaintArray(2));
                choiceLabelCellWidget.setFonts(FontFactory.getFonts(3));
                choiceLabelCellWidget.setModelID(69);
                choiceLabelCellWidget.setReplacementIDs(new int[]{68});
                SystemScreenFactory.refWidgets[59] = choiceLabelCellWidget;
                ImageCellWidget imageCellWidget = new ImageCellWidget();
                imageCellWidget.setAlignment(2, 0, 0, -1);
                imageCellWidget.setBitmaps(new int[]{8066, 8567});
                LabelCellWidget labelCellWidget5 = new LabelCellWidget();
                labelCellWidget5.setTextId(7039);
                labelCellWidget5.setAlignment(2, 0, 0, -1);
                labelCellWidget5.setPaints(SystemScreenFactory.getPaintArray(2));
                labelCellWidget5.setFonts(FontFactory.getFonts(3));
                ChoiceImageCellWidget choiceImageCellWidget32 = new ChoiceImageCellWidget();
                choiceImageCellWidget32.setBitmaps(new int[]{8064, 8064, 8064, 8064, 8065, 8065, 8065, 8065});
                choiceImageCellWidget32.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget32.setModelID(48);
                SystemScreenFactory.refWidgets[60] = choiceImageCellWidget32;
                ChoiceLabelCellWidget choiceLabelCellWidget5 = new ChoiceLabelCellWidget();
                choiceLabelCellWidget5.setContent(new int[]{7036, 7040, 7036, 7041, 7036, 7036, 7036});
                choiceLabelCellWidget5.setAlignment(2, 0, 0, -1);
                choiceLabelCellWidget5.setPaints(SystemScreenFactory.getPaintArray(2));
                choiceLabelCellWidget5.setFonts(FontFactory.getFonts(2));
                choiceLabelCellWidget5.setModelID(48);
                SystemScreenFactory.refWidgets[61] = choiceLabelCellWidget5;
                TemperatureCellWidget temperatureCellWidget = new TemperatureCellWidget();
                temperatureCellWidget.setAlignment(2, 0, 0, -1);
                temperatureCellWidget.setModelID(85);
                SystemScreenFactory.refWidgets[62] = temperatureCellWidget;
                ChoiceImageCellWidget choiceImageCellWidget33 = new ChoiceImageCellWidget();
                choiceImageCellWidget33.setBitmaps(new int[]{8041, 8559, 8560});
                choiceImageCellWidget33.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget33.setModelID(80794);
                SystemScreenFactory.refWidgets[63] = choiceImageCellWidget33;
                StatusBarWidgetEvolution statusBarWidgetEvolution = new StatusBarWidgetEvolution(209, 422, 382, 33);
                statusBarWidgetEvolution.setBitmaps(new int[]{8037, 8038});
                statusBarWidgetEvolution.setSDSHelpTextIDs(new int[]{7034, 7035});
                statusBarWidgetEvolution.setPaints(SystemScreenFactory.getPaintArray(11));
                statusBarWidgetEvolution.setFonts(FontFactory.getFonts(2));
                statusBarWidgetEvolution.add(clockCellWidget, 1);
                statusBarWidgetEvolution.add(choiceImageCellWidget, 2);
                statusBarWidgetEvolution.add(choiceImageCellWidget26, 3);
                statusBarWidgetEvolution.add(choiceImageCellWidget27, 4);
                statusBarWidgetEvolution.add(choiceImageCellWidget28, 9);
                statusBarWidgetEvolution.add(choiceImageCellWidget29, 10);
                statusBarWidgetEvolution.add(choiceImageCellWidget30, 5);
                statusBarWidgetEvolution.add(choiceImageCellWidget31, 6);
                statusBarWidgetEvolution.add(labelCellWidget, 30);
                statusBarWidgetEvolution.add(choiceLabelCellWidget, 16);
                statusBarWidgetEvolution.add(imageCellWidget, 15);
                statusBarWidgetEvolution.add(labelCellWidget5, 17);
                statusBarWidgetEvolution.add(choiceImageCellWidget32, 11);
                statusBarWidgetEvolution.add(choiceLabelCellWidget5, 12);
                statusBarWidgetEvolution.add(temperatureCellWidget, 14);
                statusBarWidgetEvolution.add(choiceImageCellWidget33, 19);
                abstractWidget = statusBarWidgetEvolution;
                break;
            }
            case 64: {
                ClockCellWidget clockCellWidget = new ClockCellWidget();
                clockCellWidget.setBitmaps(new int[]{8243, 8244});
                clockCellWidget.setAlignment(2, 0, 0, -1);
                clockCellWidget.setModelID(10);
                SystemScreenFactory.refWidgets[65] = clockCellWidget;
                ChoiceImageCellWidget choiceImageCellWidget = new ChoiceImageCellWidget();
                choiceImageCellWidget.setBitmaps(new int[]{8041, 8185, 8186, 8187, 8188, 8189, 8190});
                choiceImageCellWidget.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget.setModelID(30235);
                SystemScreenFactory.refWidgets[66] = choiceImageCellWidget;
                ChoiceImageCellWidget choiceImageCellWidget34 = new ChoiceImageCellWidget();
                choiceImageCellWidget34.setBitmaps(new int[]{8041, 8191, 8192, 8193, 8194, 8195, 8196});
                choiceImageCellWidget34.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget34.setModelID(110072);
                SystemScreenFactory.refWidgets[67] = choiceImageCellWidget34;
                ChoiceImageCellWidget choiceImageCellWidget35 = new ChoiceImageCellWidget();
                choiceImageCellWidget35.setBitmaps(new int[]{8041, 8197, 8198});
                choiceImageCellWidget35.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget35.setModelID(30262);
                SystemScreenFactory.refWidgets[68] = choiceImageCellWidget35;
                ChoiceImageCellWidget choiceImageCellWidget36 = new ChoiceImageCellWidget();
                choiceImageCellWidget36.setBitmaps(new int[]{8041, 8199});
                choiceImageCellWidget36.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget36.setModelID(30181);
                SystemScreenFactory.refWidgets[69] = choiceImageCellWidget36;
                ChoiceImageCellWidget choiceImageCellWidget37 = new ChoiceImageCellWidget();
                choiceImageCellWidget37.setBitmaps(new int[]{8041, 8200, 8201, 8202, 8203});
                choiceImageCellWidget37.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget37.setModelID(30208);
                SystemScreenFactory.refWidgets[70] = choiceImageCellWidget37;
                ChoiceImageCellWidget choiceImageCellWidget38 = new ChoiceImageCellWidget();
                choiceImageCellWidget38.setBitmaps(new int[]{8041, 8204, 8205});
                choiceImageCellWidget38.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget38.setModelID(30291);
                SystemScreenFactory.refWidgets[71] = choiceImageCellWidget38;
                ChoiceImageCellWidget choiceImageCellWidget39 = new ChoiceImageCellWidget();
                choiceImageCellWidget39.setBitmaps(new int[]{8041, 8206});
                choiceImageCellWidget39.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget39.setModelID(100017);
                SystemScreenFactory.refWidgets[72] = choiceImageCellWidget39;
                LabelCellWidget labelCellWidget = new LabelCellWidget();
                labelCellWidget.setFonts(FontFactory.getFonts(3));
                labelCellWidget.setModelID(73);
                SystemScreenFactory.refWidgets[73] = labelCellWidget;
                ChoiceLabelCellWidget choiceLabelCellWidget = new ChoiceLabelCellWidget();
                choiceLabelCellWidget.setContent(new int[]{7036, 7037, 7038});
                choiceLabelCellWidget.setPaints(SystemScreenFactory.getPaintArray(2));
                choiceLabelCellWidget.setFonts(FontFactory.getFonts(3));
                choiceLabelCellWidget.setModelID(69);
                choiceLabelCellWidget.setReplacementIDs(new int[]{68});
                SystemScreenFactory.refWidgets[74] = choiceLabelCellWidget;
                ImageCellWidget imageCellWidget = new ImageCellWidget();
                imageCellWidget.setAlignment(2, 0, 0, -1);
                imageCellWidget.setBitmaps(new int[]{8066, 8567});
                LabelCellWidget labelCellWidget6 = new LabelCellWidget();
                labelCellWidget6.setTextId(7039);
                labelCellWidget6.setAlignment(2, 0, 0, -1);
                labelCellWidget6.setPaints(SystemScreenFactory.getPaintArray(2));
                labelCellWidget6.setFonts(FontFactory.getFonts(3));
                ChoiceImageCellWidget choiceImageCellWidget40 = new ChoiceImageCellWidget();
                choiceImageCellWidget40.setBitmaps(new int[]{8064, 8064, 8064, 8064, 8065, 8065, 8065, 8065});
                choiceImageCellWidget40.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget40.setModelID(48);
                SystemScreenFactory.refWidgets[75] = choiceImageCellWidget40;
                ChoiceLabelCellWidget choiceLabelCellWidget6 = new ChoiceLabelCellWidget();
                choiceLabelCellWidget6.setContent(new int[]{7036, 7040, 7036, 7041, 7036, 7036, 7036});
                choiceLabelCellWidget6.setAlignment(2, 0, 0, -1);
                choiceLabelCellWidget6.setPaints(SystemScreenFactory.getPaintArray(2));
                choiceLabelCellWidget6.setFonts(FontFactory.getFonts(2));
                choiceLabelCellWidget6.setModelID(48);
                SystemScreenFactory.refWidgets[76] = choiceLabelCellWidget6;
                TemperatureCellWidget temperatureCellWidget = new TemperatureCellWidget();
                temperatureCellWidget.setAlignment(2, 0, 0, -1);
                temperatureCellWidget.setModelID(85);
                SystemScreenFactory.refWidgets[77] = temperatureCellWidget;
                ChoiceImageCellWidget choiceImageCellWidget41 = new ChoiceImageCellWidget();
                choiceImageCellWidget41.setBitmaps(new int[]{8041, 8561, 8562});
                choiceImageCellWidget41.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget41.setModelID(80794);
                SystemScreenFactory.refWidgets[78] = choiceImageCellWidget41;
                StatusBarWidgetEvolution statusBarWidgetEvolution = new StatusBarWidgetEvolution(209, 422, 382, 33);
                statusBarWidgetEvolution.setBitmaps(new int[]{8037, 8182});
                statusBarWidgetEvolution.setSDSHelpTextIDs(new int[]{7034, 7035});
                statusBarWidgetEvolution.setPaints(SystemScreenFactory.getPaintArray(16));
                statusBarWidgetEvolution.setFonts(FontFactory.getFonts(2));
                statusBarWidgetEvolution.add(clockCellWidget, 1);
                statusBarWidgetEvolution.add(choiceImageCellWidget, 2);
                statusBarWidgetEvolution.add(choiceImageCellWidget34, 3);
                statusBarWidgetEvolution.add(choiceImageCellWidget35, 4);
                statusBarWidgetEvolution.add(choiceImageCellWidget36, 9);
                statusBarWidgetEvolution.add(choiceImageCellWidget37, 10);
                statusBarWidgetEvolution.add(choiceImageCellWidget38, 6);
                statusBarWidgetEvolution.add(choiceImageCellWidget39, 5);
                statusBarWidgetEvolution.add(labelCellWidget, 30);
                statusBarWidgetEvolution.add(choiceLabelCellWidget, 16);
                statusBarWidgetEvolution.add(imageCellWidget, 15);
                statusBarWidgetEvolution.add(labelCellWidget6, 17);
                statusBarWidgetEvolution.add(choiceImageCellWidget40, 11);
                statusBarWidgetEvolution.add(choiceLabelCellWidget6, 12);
                statusBarWidgetEvolution.add(temperatureCellWidget, 14);
                statusBarWidgetEvolution.add(choiceImageCellWidget41, 19);
                abstractWidget = statusBarWidgetEvolution;
                break;
            }
            default: {
                Framework.getLogChannel("ScreenFactory").log(10000, "Invalid reference widget id " + n + ".");
            }
        }
        SystemScreenFactory.refWidgets[n] = abstractWidget;
        return abstractWidget;
    }

    private static boolean evaluateAdrInitSysWaitScreenSkSELabelHUTelephoneInstalledCondition() {
        try {
            return SysConst.getSysConst(24) == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateAdrInitSysWaitScreenSkSWLabelHUNavigationInstalledCondition() {
        try {
            return SysConst.getSysConst(23) == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarInitSysWaitScreenSkNELabelHideCondition() {
        try {
            return SysConst.getSysConst(28) == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateInfoInitSysWaitScreenSkSELabelHideIfNoNaviOrNARCondition() {
        try {
            return SysConst.getSysConst(23) != 1 || SysConst.getSysConst(29) == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateInfoInitSysWaitScreenSkNWLabelHUVariantNARCondition() {
        try {
            return SysConst.getSysConst(29) == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateMediaInitSysWaitScreenSkNWLabelSichtbarCondition() {
        try {
            return SysConst.getSysConst(35) == 0 || SysConst.getSysConst(57) == 0 && SysConst.getSysConst(58) == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavInitSysWaitScreenSkSELabelAsiaOnlyVisibleIfAsiaCondition() {
        try {
            return SysConst.getSysConst(52) == 8 || SysConst.getSysConst(52) == 7;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavInitSysWaitScreenSkSELabelInvisibleIfAsiaCondition() {
        try {
            return SysConst.getSysConst(52) == 8 || SysConst.getSysConst(52) == 7;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavInitSysWaitScreenTemperatureCellTemperatureVisibleCondition() {
        try {
            return ((ChoiceModel)SystemScreenFactory.getModel(65)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavInitSysWaitScreenTemperatureCellTemperatureShowValueCondition() {
        try {
            return ((ChoiceModel)SystemScreenFactory.getModel(86)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavInitSysWaitScreenTemperatureCellTemperatureShowLowCondition() {
        try {
            return ((ChoiceModel)SystemScreenFactory.getModel(86)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavInitSysWaitScreenTemperatureCellTemperatureShowHighCondition() {
        try {
            return ((ChoiceModel)SystemScreenFactory.getModel(86)).getValue() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavInitSysWaitScreenTmcIconNoTmcIconCondition() {
        try {
            return ((ChoiceModel)SystemScreenFactory.getModel(71)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNavInitSysWaitScreenProgressLabelInvisibleCondition() {
        try {
            return ((ChoiceModel)SystemScreenFactory.getModel(313)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNoAdrBundleSetupAvailableScreenSkSELabelEOLBluetoothpresentCondition() {
        try {
            return SysConst.getSysConst(43) == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNoAdrBundleSetupAvailableScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition() {
        try {
            return SysConst.getSysConst(43) == 1 && ((ChoiceModel)SystemScreenFactory.getModel(61)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNoAdrBundleSetupAvailableScreenSkNEAppSettingsInitializedCondition() {
        try {
            return ((ChoiceModel)SystemScreenFactory.getModel(61)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNoAdrBundleSetupAvailableScreenSkSWAppSettingsInitializedCondition() {
        try {
            return ((ChoiceModel)SystemScreenFactory.getModel(61)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNoAdrBundleSetupAvailableScreenSkNWLabelTimeSettingsSoftkeygreyoutCondition() {
        try {
            return ((ChoiceModel)SystemScreenFactory.getModel(79)).getStatus() == 0 || ((ChoiceModel)SystemScreenFactory.getModel(61)).getValue() != 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNoAdrBundleSetupAvailableScreenSkNWLabelTimeSettingsSoftleyhideCondition() {
        try {
            return ((ChoiceModel)SystemScreenFactory.getModel(79)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNoAdrBundleSetupAvailableScreenSkNWTimeSettingsSoftkeygreyoutCondition() {
        try {
            return ((ChoiceModel)SystemScreenFactory.getModel(79)).getStatus() == 0 || ((ChoiceModel)SystemScreenFactory.getModel(61)).getValue() != 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNoInfoBundleSetupAvailableScreenSkSELabelEOLBluetoothpresentCondition() {
        try {
            return SysConst.getSysConst(43) == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNoInfoBundleSetupAvailableScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition() {
        try {
            return SysConst.getSysConst(43) == 1 && ((ChoiceModel)SystemScreenFactory.getModel(61)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNoInfoBundleSetupAvailableScreenSkSWAppSettingsInitializedCondition() {
        try {
            return ((ChoiceModel)SystemScreenFactory.getModel(61)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNoInfoBundleSetupAvailableScreenSkNEAppSettingsInitializedCondition() {
        try {
            return ((ChoiceModel)SystemScreenFactory.getModel(61)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNoInfoBundleSetupAvailableScreenSkNWTimeSettingsSoftkeygreyoutCondition() {
        try {
            return ((ChoiceModel)SystemScreenFactory.getModel(79)).getStatus() == 0 || ((ChoiceModel)SystemScreenFactory.getModel(61)).getValue() != 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNoInfoBundleSetupAvailableScreenSkNWLabelTimeSettingsSoftleyhideCondition() {
        try {
            return ((ChoiceModel)SystemScreenFactory.getModel(79)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNoNaviBundleSetupAvailableScreenSkSELabelEOLBluetoothpresentCondition() {
        try {
            return SysConst.getSysConst(43) == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNoNaviBundleSetupAvailableScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition() {
        try {
            return SysConst.getSysConst(43) == 1 && ((ChoiceModel)SystemScreenFactory.getModel(61)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNoNaviBundleSetupAvailableScreenSkNEAppSettingsInitializedCondition() {
        try {
            return ((ChoiceModel)SystemScreenFactory.getModel(61)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNoNaviBundleSetupAvailableScreenSkSWAppSettingsInitializedCondition() {
        try {
            return ((ChoiceModel)SystemScreenFactory.getModel(61)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNoNaviBundleSetupAvailableScreenSkNWTimeSettingsSoftkeygreyoutCondition() {
        try {
            return ((ChoiceModel)SystemScreenFactory.getModel(79)).getStatus() == 0 || ((ChoiceModel)SystemScreenFactory.getModel(61)).getValue() != 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNoNaviBundleSetupAvailableScreenSkNWLabelTimeSettingsSoftleyhideCondition() {
        try {
            return ((ChoiceModel)SystemScreenFactory.getModel(79)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNoTelBundleScreenTemperatureCellTemperatureVisibleCondition() {
        try {
            return ((ChoiceModel)SystemScreenFactory.getModel(65)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNoTelBundleScreenTemperatureCellTemperatureShowValueCondition() {
        try {
            return ((ChoiceModel)SystemScreenFactory.getModel(86)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNoTelBundleScreenTemperatureCellTemperatureShowLowCondition() {
        try {
            return ((ChoiceModel)SystemScreenFactory.getModel(86)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNoTelBundleScreenTemperatureCellTemperatureShowHighCondition() {
        try {
            return ((ChoiceModel)SystemScreenFactory.getModel(86)).getValue() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNoTelBundleSetupAvailableScreenSkSELabelEOLBluetoothpresentCondition() {
        try {
            return SysConst.getSysConst(43) == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNoTelBundleSetupAvailableScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition() {
        try {
            return SysConst.getSysConst(43) == 1 && ((ChoiceModel)SystemScreenFactory.getModel(61)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNoTelBundleSetupAvailableScreenSkNEAppSettingsInitializedCondition() {
        try {
            return ((ChoiceModel)SystemScreenFactory.getModel(61)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNoTelBundleSetupAvailableScreenSkSWAppSettingsInitializedCondition() {
        try {
            return ((ChoiceModel)SystemScreenFactory.getModel(61)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNoTelBundleSetupAvailableScreenSkNWTimeSettingsSoftkeygreyoutCondition() {
        try {
            return ((ChoiceModel)SystemScreenFactory.getModel(79)).getStatus() == 0 || ((ChoiceModel)SystemScreenFactory.getModel(61)).getValue() != 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateNoTelBundleSetupAvailableScreenSkNWLabelTimeSettingsSoftleyhideCondition() {
        try {
            return ((ChoiceModel)SystemScreenFactory.getModel(79)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluatePwrSleepScreenScreenTemperatureCellTemperatureVisibleCondition() {
        try {
            return ((ChoiceModel)SystemScreenFactory.getModel(65)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluatePwrSleepScreenScreenTemperatureCellTemperatureShowValueCondition() {
        try {
            return ((ChoiceModel)SystemScreenFactory.getModel(86)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluatePwrSleepScreenScreenTemperatureCellTemperatureShowLowCondition() {
        try {
            return ((ChoiceModel)SystemScreenFactory.getModel(86)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluatePwrSleepScreenScreenTemperatureCellTemperatureShowHighCondition() {
        try {
            return ((ChoiceModel)SystemScreenFactory.getModel(86)).getValue() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateSdsHelpPopupScreenTemperatureCellTemperatureVisibleCondition() {
        try {
            return ((ChoiceModel)SystemScreenFactory.getModel(65)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateSdsHelpPopupScreenTemperatureCellTemperatureShowValueCondition() {
        try {
            return ((ChoiceModel)SystemScreenFactory.getModel(86)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateSdsHelpPopupScreenTemperatureCellTemperatureShowLowCondition() {
        try {
            return ((ChoiceModel)SystemScreenFactory.getModel(86)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateSdsHelpPopupScreenTemperatureCellTemperatureShowHighCondition() {
        try {
            return ((ChoiceModel)SystemScreenFactory.getModel(86)).getValue() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelInitSysWaitScreenSkNELabelHideIfNoNadModuleCondition() {
        try {
            return SysConst.getSysConst(56) == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelInitSysWaitScreenSkSELabelHideIfNoNadModuleCondition() {
        try {
            return SysConst.getSysConst(56) == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelInitSysWaitScreenSkSEDisableCondition() {
        try {
            return SysConst.getSysConst(56) == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelInitSysWaitScreenTemperatureCellTemperatureVisibleCondition() {
        try {
            return ((ChoiceModel)SystemScreenFactory.getModel(65)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelInitSysWaitScreenTemperatureCellTemperatureShowValueCondition() {
        try {
            return ((ChoiceModel)SystemScreenFactory.getModel(86)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelInitSysWaitScreenTemperatureCellTemperatureShowLowCondition() {
        try {
            return ((ChoiceModel)SystemScreenFactory.getModel(86)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelInitSysWaitScreenTemperatureCellTemperatureShowHighCondition() {
        try {
            return ((ChoiceModel)SystemScreenFactory.getModel(86)).getValue() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTempPttMainBasicScreenInfoTextNoNaviNoNaviCondition() {
        try {
            return SysConst.getSysConst(23) == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTempPttMainBasicScreenInfoTextNaviAvailableCondition() {
        try {
            return SysConst.getSysConst(23) != 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunInitSysWaitScreenTemperatureCellTemperatureVisibleCondition() {
        try {
            return ((ChoiceModel)SystemScreenFactory.getModel(65)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunInitSysWaitScreenTemperatureCellTemperatureShowValueCondition() {
        try {
            return ((ChoiceModel)SystemScreenFactory.getModel(86)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunInitSysWaitScreenTemperatureCellTemperatureShowLowCondition() {
        try {
            return ((ChoiceModel)SystemScreenFactory.getModel(86)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunInitSysWaitScreenTemperatureCellTemperatureShowHighCondition() {
        try {
            return ((ChoiceModel)SystemScreenFactory.getModel(86)).getValue() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    public void executeCondition(int n, int n2, HMIView[] hMIViewArray) {
        switch (n2) {
            case VolumePopup.EVOLUTION_SCREEN_ID: {
                VolumePopupScreen.executeCondition(n, hMIViewArray);
                break;
            }
            case 18: {
                this.executeConditionadrInitSysWaitScreen(n, hMIViewArray);
                break;
            }
            case 19: {
                this.executeConditioncarInitSysWaitScreen(n, hMIViewArray);
                break;
            }
            case 30: {
                this.executeConditiondiagScreen(n, hMIViewArray);
                break;
            }
            case 22: {
                this.executeConditioninfoInitSysWaitScreen(n, hMIViewArray);
                break;
            }
            case 43: {
                this.executeConditionlegalDisclaimerPopupScreen(n, hMIViewArray);
                break;
            }
            case 46: {
                this.executeConditionlegalDisclaimerPopupBlueScreen(n, hMIViewArray);
                break;
            }
            case 45: {
                this.executeConditionlegalDisclaimerPopupGreenScreen(n, hMIViewArray);
                break;
            }
            case 44: {
                this.executeConditionlegalDisclaimerPopupOrangeScreen(n, hMIViewArray);
                break;
            }
            case 21: {
                this.executeConditionmediaInitSysWaitScreen(n, hMIViewArray);
                break;
            }
            case 16: {
                this.executeConditionnavInitSysWaitScreen(n, hMIViewArray);
                break;
            }
            case 26: {
                this.executeConditionnoAdrBundleAvailableScreen(n, hMIViewArray);
                break;
            }
            case 35: {
                this.executeConditionnoAdrBundleSetupAvailableScreen(n, hMIViewArray);
                break;
            }
            case 28: {
                this.executeConditionnoCarBundleAvailableScreen(n, hMIViewArray);
                break;
            }
            case 29: {
                this.executeConditionnoInfoBundleAvailableScreen(n, hMIViewArray);
                break;
            }
            case 33: {
                this.executeConditionnoInfoBundleSetupAvailableScreen(n, hMIViewArray);
                break;
            }
            case 24: {
                this.executeConditionnoMediaBundleAvailableScreen(n, hMIViewArray);
                break;
            }
            case 27: {
                this.executeConditionnoNaviBundleAvailableScreen(n, hMIViewArray);
                break;
            }
            case 34: {
                this.executeConditionnoNaviBundleSetupAvailableScreen(n, hMIViewArray);
                break;
            }
            case 1: {
                this.executeConditionnoTelBundleScreen(n, hMIViewArray);
                break;
            }
            case 25: {
                this.executeConditionnoTelBundleAvailableScreen(n, hMIViewArray);
                break;
            }
            case 36: {
                this.executeConditionnoTelBundleSetupAvailableScreen(n, hMIViewArray);
                break;
            }
            case 23: {
                this.executeConditionnoTunerBundleAvailableScreen(n, hMIViewArray);
                break;
            }
            case 6: {
                this.executeConditionpwrSleepScreenScreen(n, hMIViewArray);
                break;
            }
            case 14: {
                this.executeConditionsdsHelpGenericPopu2Screen(n, hMIViewArray);
                break;
            }
            case 9: {
                this.executeConditionsdsHelpPopupScreen(n, hMIViewArray);
                break;
            }
            case 12: {
                this.executeConditionsdsPostTrainingFailedPopupScreen(n, hMIViewArray);
                break;
            }
            case 10: {
                this.executeConditionsdsPostTrainingPopupScreen(n, hMIViewArray);
                break;
            }
            case 11: {
                this.executeConditionsdsPostTrainingSuccessPopupScreen(n, hMIViewArray);
                break;
            }
            case 17: {
                this.executeConditiontelInitSysWaitScreen(n, hMIViewArray);
                break;
            }
            case 49: {
                this.executeConditiontempPttMainBasicScreen(n, hMIViewArray);
                break;
            }
            case 50: {
                this.executeConditiontempPttMainHighScreen(n, hMIViewArray);
                break;
            }
            case 48: {
                this.executeConditiontempPttMainNoSdsScreen(n, hMIViewArray);
                break;
            }
            case 38: {
                this.executeConditiontempSettingsActiveScreen(n, hMIViewArray);
                break;
            }
            case 47: {
                this.executeConditiontheftProtectionScreen(n, hMIViewArray);
                break;
            }
            case 20: {
                this.executeConditiontunInitSysWaitScreen(n, hMIViewArray);
                break;
            }
            default:
        }
    }

    public void executeConditionadrInitSysWaitScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(SystemScreenFactory.evaluateAdrInitSysWaitScreenSkSELabelHUTelephoneInstalledCondition());
                ((LabelWidget)hMIViewArray[1]).setVisible(SystemScreenFactory.evaluateAdrInitSysWaitScreenSkSWLabelHUNavigationInstalledCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SystemScreenFactory.evaluateTelInitSysWaitScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (SystemScreenFactory.evaluateTelInitSysWaitScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SystemScreenFactory.evaluateTelInitSysWaitScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SystemScreenFactory.evaluateTelInitSysWaitScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditioncarInitSysWaitScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SystemScreenFactory.evaluateCarInitSysWaitScreenSkNELabelHideCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SystemScreenFactory.evaluateNoTelBundleScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (SystemScreenFactory.evaluateNoTelBundleScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SystemScreenFactory.evaluateNoTelBundleScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SystemScreenFactory.evaluateNoTelBundleScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiondiagScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SystemScreenFactory.evaluateNoTelBundleScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (SystemScreenFactory.evaluateNoTelBundleScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SystemScreenFactory.evaluateNoTelBundleScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SystemScreenFactory.evaluateNoTelBundleScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditioninfoInitSysWaitScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SystemScreenFactory.evaluateInfoInitSysWaitScreenSkSELabelHideIfNoNaviOrNARCondition());
                ((LabelWidget)hMIViewArray[1]).setVisible(!SystemScreenFactory.evaluateInfoInitSysWaitScreenSkNWLabelHUVariantNARCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SystemScreenFactory.evaluateNavInitSysWaitScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (SystemScreenFactory.evaluateNavInitSysWaitScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SystemScreenFactory.evaluateNavInitSysWaitScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SystemScreenFactory.evaluateNavInitSysWaitScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionlegalDisclaimerPopupScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SystemScreenFactory.evaluateNoTelBundleScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (SystemScreenFactory.evaluateNoTelBundleScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SystemScreenFactory.evaluateNoTelBundleScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SystemScreenFactory.evaluateNoTelBundleScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionlegalDisclaimerPopupBlueScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SystemScreenFactory.evaluateNavInitSysWaitScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (SystemScreenFactory.evaluateNavInitSysWaitScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SystemScreenFactory.evaluateNavInitSysWaitScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SystemScreenFactory.evaluateNavInitSysWaitScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionlegalDisclaimerPopupGreenScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SystemScreenFactory.evaluateTelInitSysWaitScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (SystemScreenFactory.evaluateTelInitSysWaitScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SystemScreenFactory.evaluateTelInitSysWaitScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SystemScreenFactory.evaluateTelInitSysWaitScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionlegalDisclaimerPopupOrangeScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SystemScreenFactory.evaluateTunInitSysWaitScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (SystemScreenFactory.evaluateTunInitSysWaitScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SystemScreenFactory.evaluateTunInitSysWaitScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SystemScreenFactory.evaluateTunInitSysWaitScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionmediaInitSysWaitScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SystemScreenFactory.evaluateMediaInitSysWaitScreenSkNWLabelSichtbarCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SystemScreenFactory.evaluateTunInitSysWaitScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (SystemScreenFactory.evaluateTunInitSysWaitScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SystemScreenFactory.evaluateTunInitSysWaitScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SystemScreenFactory.evaluateTunInitSysWaitScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionnavInitSysWaitScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(SystemScreenFactory.evaluateNavInitSysWaitScreenSkSELabelAsiaOnlyVisibleIfAsiaCondition());
                ((LabelWidget)hMIViewArray[1]).setVisible(!SystemScreenFactory.evaluateNavInitSysWaitScreenSkSELabelInvisibleIfAsiaCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SystemScreenFactory.evaluateNavInitSysWaitScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 71: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!SystemScreenFactory.evaluateNavInitSysWaitScreenTmcIconNoTmcIconCondition());
                break;
            }
            case 86: {
                if (SystemScreenFactory.evaluateNavInitSysWaitScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SystemScreenFactory.evaluateNavInitSysWaitScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SystemScreenFactory.evaluateNavInitSysWaitScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 313: {
                ((LabelWidget)hMIViewArray[0]).setVisible(SystemScreenFactory.evaluateNavInitSysWaitScreenProgressLabelInvisibleCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionnoAdrBundleAvailableScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SystemScreenFactory.evaluateTelInitSysWaitScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (SystemScreenFactory.evaluateTelInitSysWaitScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SystemScreenFactory.evaluateTelInitSysWaitScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SystemScreenFactory.evaluateTelInitSysWaitScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionnoAdrBundleSetupAvailableScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(SystemScreenFactory.evaluateNoAdrBundleSetupAvailableScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(SystemScreenFactory.evaluateNoAdrBundleSetupAvailableScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(SystemScreenFactory.evaluateNoAdrBundleSetupAvailableScreenSkNEAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(SystemScreenFactory.evaluateNoAdrBundleSetupAvailableScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(SystemScreenFactory.evaluateNoAdrBundleSetupAvailableScreenSkSWAppSettingsInitializedCondition());
                ((LabelWidget)hMIViewArray[3]).setEnabled(!SystemScreenFactory.evaluateNoAdrBundleSetupAvailableScreenSkNWLabelTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(!SystemScreenFactory.evaluateNoAdrBundleSetupAvailableScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SystemScreenFactory.evaluateTelInitSysWaitScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SystemScreenFactory.evaluateNoAdrBundleSetupAvailableScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((LabelWidget)hMIViewArray[1]).setEnabled(!SystemScreenFactory.evaluateNoAdrBundleSetupAvailableScreenSkNWLabelTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!SystemScreenFactory.evaluateNoAdrBundleSetupAvailableScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (SystemScreenFactory.evaluateTelInitSysWaitScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SystemScreenFactory.evaluateTelInitSysWaitScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SystemScreenFactory.evaluateTelInitSysWaitScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionnoCarBundleAvailableScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SystemScreenFactory.evaluateNoTelBundleScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (SystemScreenFactory.evaluateNoTelBundleScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SystemScreenFactory.evaluateNoTelBundleScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SystemScreenFactory.evaluateNoTelBundleScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionnoInfoBundleAvailableScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SystemScreenFactory.evaluateNavInitSysWaitScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (SystemScreenFactory.evaluateNavInitSysWaitScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SystemScreenFactory.evaluateNavInitSysWaitScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SystemScreenFactory.evaluateNavInitSysWaitScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionnoInfoBundleSetupAvailableScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(SystemScreenFactory.evaluateNoInfoBundleSetupAvailableScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(SystemScreenFactory.evaluateNoInfoBundleSetupAvailableScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(SystemScreenFactory.evaluateNoInfoBundleSetupAvailableScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(SystemScreenFactory.evaluateNoInfoBundleSetupAvailableScreenSkNEAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(SystemScreenFactory.evaluateNoInfoBundleSetupAvailableScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!SystemScreenFactory.evaluateNoInfoBundleSetupAvailableScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SystemScreenFactory.evaluateNavInitSysWaitScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SystemScreenFactory.evaluateNoInfoBundleSetupAvailableScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!SystemScreenFactory.evaluateNoInfoBundleSetupAvailableScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (SystemScreenFactory.evaluateNavInitSysWaitScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SystemScreenFactory.evaluateNavInitSysWaitScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SystemScreenFactory.evaluateNavInitSysWaitScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionnoMediaBundleAvailableScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SystemScreenFactory.evaluateTunInitSysWaitScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (SystemScreenFactory.evaluateTunInitSysWaitScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SystemScreenFactory.evaluateTunInitSysWaitScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SystemScreenFactory.evaluateTunInitSysWaitScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionnoNaviBundleAvailableScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SystemScreenFactory.evaluateNavInitSysWaitScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (SystemScreenFactory.evaluateNavInitSysWaitScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SystemScreenFactory.evaluateNavInitSysWaitScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SystemScreenFactory.evaluateNavInitSysWaitScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionnoNaviBundleSetupAvailableScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(SystemScreenFactory.evaluateNoNaviBundleSetupAvailableScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(SystemScreenFactory.evaluateNoNaviBundleSetupAvailableScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(SystemScreenFactory.evaluateNoNaviBundleSetupAvailableScreenSkNEAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(SystemScreenFactory.evaluateNoNaviBundleSetupAvailableScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(SystemScreenFactory.evaluateNoNaviBundleSetupAvailableScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!SystemScreenFactory.evaluateNoNaviBundleSetupAvailableScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SystemScreenFactory.evaluateNavInitSysWaitScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SystemScreenFactory.evaluateNoNaviBundleSetupAvailableScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!SystemScreenFactory.evaluateNoNaviBundleSetupAvailableScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (SystemScreenFactory.evaluateNavInitSysWaitScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SystemScreenFactory.evaluateNavInitSysWaitScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SystemScreenFactory.evaluateNavInitSysWaitScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionnoTelBundleScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SystemScreenFactory.evaluateNoTelBundleScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (SystemScreenFactory.evaluateNoTelBundleScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SystemScreenFactory.evaluateNoTelBundleScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SystemScreenFactory.evaluateNoTelBundleScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionnoTelBundleAvailableScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SystemScreenFactory.evaluateTelInitSysWaitScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (SystemScreenFactory.evaluateTelInitSysWaitScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SystemScreenFactory.evaluateTelInitSysWaitScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SystemScreenFactory.evaluateTelInitSysWaitScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionnoTelBundleSetupAvailableScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(SystemScreenFactory.evaluateNoTelBundleSetupAvailableScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(SystemScreenFactory.evaluateNoTelBundleSetupAvailableScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(SystemScreenFactory.evaluateNoTelBundleSetupAvailableScreenSkNEAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(SystemScreenFactory.evaluateNoTelBundleSetupAvailableScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(SystemScreenFactory.evaluateNoTelBundleSetupAvailableScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!SystemScreenFactory.evaluateNoTelBundleSetupAvailableScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SystemScreenFactory.evaluateTelInitSysWaitScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SystemScreenFactory.evaluateNoTelBundleSetupAvailableScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!SystemScreenFactory.evaluateNoTelBundleSetupAvailableScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (SystemScreenFactory.evaluateTelInitSysWaitScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SystemScreenFactory.evaluateTelInitSysWaitScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SystemScreenFactory.evaluateTelInitSysWaitScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionnoTunerBundleAvailableScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SystemScreenFactory.evaluateTunInitSysWaitScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (SystemScreenFactory.evaluateTunInitSysWaitScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SystemScreenFactory.evaluateTunInitSysWaitScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SystemScreenFactory.evaluateTunInitSysWaitScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionpwrSleepScreenScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SystemScreenFactory.evaluatePwrSleepScreenScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (SystemScreenFactory.evaluatePwrSleepScreenScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SystemScreenFactory.evaluatePwrSleepScreenScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SystemScreenFactory.evaluatePwrSleepScreenScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionsdsHelpGenericPopu2Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SystemScreenFactory.evaluateSdsHelpPopupScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (SystemScreenFactory.evaluateSdsHelpPopupScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SystemScreenFactory.evaluateSdsHelpPopupScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SystemScreenFactory.evaluateSdsHelpPopupScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionsdsHelpPopupScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SystemScreenFactory.evaluateSdsHelpPopupScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (SystemScreenFactory.evaluateSdsHelpPopupScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SystemScreenFactory.evaluateSdsHelpPopupScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SystemScreenFactory.evaluateSdsHelpPopupScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionsdsPostTrainingFailedPopupScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SystemScreenFactory.evaluateSdsHelpPopupScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (SystemScreenFactory.evaluateSdsHelpPopupScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SystemScreenFactory.evaluateSdsHelpPopupScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SystemScreenFactory.evaluateSdsHelpPopupScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionsdsPostTrainingPopupScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SystemScreenFactory.evaluateSdsHelpPopupScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (SystemScreenFactory.evaluateSdsHelpPopupScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SystemScreenFactory.evaluateSdsHelpPopupScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SystemScreenFactory.evaluateSdsHelpPopupScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionsdsPostTrainingSuccessPopupScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SystemScreenFactory.evaluateSdsHelpPopupScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (SystemScreenFactory.evaluateSdsHelpPopupScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SystemScreenFactory.evaluateSdsHelpPopupScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SystemScreenFactory.evaluateSdsHelpPopupScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelInitSysWaitScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(SystemScreenFactory.evaluateTelInitSysWaitScreenSkNELabelHideIfNoNadModuleCondition());
                ((LabelWidget)hMIViewArray[1]).setVisible(SystemScreenFactory.evaluateTelInitSysWaitScreenSkSELabelHideIfNoNadModuleCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(SystemScreenFactory.evaluateTelInitSysWaitScreenSkSEDisableCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SystemScreenFactory.evaluateTelInitSysWaitScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (SystemScreenFactory.evaluateTelInitSysWaitScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SystemScreenFactory.evaluateTelInitSysWaitScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SystemScreenFactory.evaluateTelInitSysWaitScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontempPttMainBasicScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((MultilineLabelWidget)hMIViewArray[0]).setVisible(SystemScreenFactory.evaluateTempPttMainBasicScreenInfoTextNoNaviNoNaviCondition());
                ((MultilineLabelWidget)hMIViewArray[1]).setVisible(SystemScreenFactory.evaluateTempPttMainBasicScreenInfoTextNaviAvailableCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SystemScreenFactory.evaluateNoTelBundleScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (SystemScreenFactory.evaluateNoTelBundleScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SystemScreenFactory.evaluateNoTelBundleScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SystemScreenFactory.evaluateNoTelBundleScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontempPttMainHighScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SystemScreenFactory.evaluateNoTelBundleScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (SystemScreenFactory.evaluateNoTelBundleScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SystemScreenFactory.evaluateNoTelBundleScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SystemScreenFactory.evaluateNoTelBundleScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontempPttMainNoSdsScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SystemScreenFactory.evaluateNoTelBundleScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (SystemScreenFactory.evaluateNoTelBundleScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SystemScreenFactory.evaluateNoTelBundleScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SystemScreenFactory.evaluateNoTelBundleScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontempSettingsActiveScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SystemScreenFactory.evaluateNoTelBundleScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (SystemScreenFactory.evaluateNoTelBundleScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SystemScreenFactory.evaluateNoTelBundleScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SystemScreenFactory.evaluateNoTelBundleScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontheftProtectionScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SystemScreenFactory.evaluateNoTelBundleScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (SystemScreenFactory.evaluateNoTelBundleScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SystemScreenFactory.evaluateNoTelBundleScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SystemScreenFactory.evaluateNoTelBundleScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontunInitSysWaitScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SystemScreenFactory.evaluateTunInitSysWaitScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (SystemScreenFactory.evaluateTunInitSysWaitScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SystemScreenFactory.evaluateTunInitSysWaitScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SystemScreenFactory.evaluateTunInitSysWaitScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    static {
        refWidgets = new AbstractWidget[79];
        DropShadowRenderer.setBitmaps(new int[]{8500, 8501, 8502, 8503});
    }
}

