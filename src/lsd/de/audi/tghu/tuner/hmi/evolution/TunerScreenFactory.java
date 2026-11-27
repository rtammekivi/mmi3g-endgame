/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.tuner.hmi.evolution;

import de.audi.atip.base.Framework;
import de.audi.atip.hmi.HMIService;
import de.audi.atip.hmi.model.ChoiceModel;
import de.audi.atip.hmi.model.HMIModel;
import de.audi.atip.hmi.model.RangeModel;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.atip.hmi.view.HMIView;
import de.audi.atip.hmi.view.Screen;
import de.audi.atip.sysapp.SysConst;
import de.audi.tghu.fwhmi.HMITerminalRegistry;
import de.audi.tghu.hmi.view.ATIPFont;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.ActionChoiceLabelWidget;
import de.audi.tghu.hmi.view.ActionWidget;
import de.audi.tghu.hmi.view.ButtonWidget;
import de.audi.tghu.hmi.view.CheckBoxWidget;
import de.audi.tghu.hmi.view.ChoiceImageCellWidget;
import de.audi.tghu.hmi.view.ChoiceLabelCellWidget;
import de.audi.tghu.hmi.view.ClockCellWidget;
import de.audi.tghu.hmi.view.ComboBoxWidget;
import de.audi.tghu.hmi.view.ContainerCellWidget;
import de.audi.tghu.hmi.view.FontLoader;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.ImageCellWidget;
import de.audi.tghu.hmi.view.LabelCellWidget;
import de.audi.tghu.hmi.view.LabelWidget;
import de.audi.tghu.hmi.view.ListWidget;
import de.audi.tghu.hmi.view.MultilineLabelWidget;
import de.audi.tghu.hmi.view.RotaryActionWidget;
import de.audi.tghu.hmi.view.ScreenWidget;
import de.audi.tghu.hmi.view.SubmenuWidget;
import de.audi.tghu.hmi.view.TemperatureCellWidget;
import de.audi.tghu.hmi.view.evolution.CommonWidgetTemplatesEvolution;
import de.audi.tghu.hmi.view.evolution.RotaryWidgetEvolution;
import de.audi.tghu.hmi.view.evolution.SoftKeyWidgetEvolution;
import de.audi.tghu.hmi.view.evolution.StatusBarWidgetEvolution;
import de.audi.tghu.tuner.hmi.evolution.FontFactory;
import de.audi.tghu.tuner.hmi.evolution.TunerScreenBag1;
import de.audi.tghu.tuner.hmi.evolution.TunerScreenBag2;
import de.audi.tghu.tuner.hmi.evolution.TunerScreenBag3;
import fi.hybrid.a2dg.SolidPaint;
import java.util.NoSuchElementException;

public class TunerScreenFactory
extends AbstractScreenFactory {
    static SolidPaint[] paints = new SolidPaint[6];
    static SolidPaint[][] paintArrays = new SolidPaint[7][];
    private static HMIService hmiService;
    private static final int SIZE = 65;
    public static AbstractWidget[] refWidgets;
    private static final int MODULE_ID = 1;
    private static TunerScreenFactory screenFactory;

    private static SolidPaint getPaint(int n) {
        if (paints[n] != null) {
            return paints[n];
        }
        switch (n) {
            case 0: {
                TunerScreenFactory.paints[0] = new SolidPaint(-16777216);
                break;
            }
            case 1: {
                TunerScreenFactory.paints[1] = new SolidPaint(-37376);
                break;
            }
            case 2: {
                TunerScreenFactory.paints[2] = new SolidPaint(-8355712);
                break;
            }
            case 3: {
                TunerScreenFactory.paints[3] = new SolidPaint(-1);
                break;
            }
            case 4: {
                TunerScreenFactory.paints[4] = new SolidPaint(-5603231);
                break;
            }
            case 5: {
                TunerScreenFactory.paints[5] = new SolidPaint(-11513776);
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
                TunerScreenFactory.paintArrays[0] = new SolidPaint[]{TunerScreenFactory.getPaint(0), TunerScreenFactory.getPaint(1), TunerScreenFactory.getPaint(2), TunerScreenFactory.getPaint(3)};
                break;
            }
            case 1: {
                TunerScreenFactory.paintArrays[1] = new SolidPaint[]{TunerScreenFactory.getPaint(0), TunerScreenFactory.getPaint(4), TunerScreenFactory.getPaint(5), TunerScreenFactory.getPaint(1)};
                break;
            }
            case 2: {
                TunerScreenFactory.paintArrays[2] = new SolidPaint[]{TunerScreenFactory.getPaint(0), TunerScreenFactory.getPaint(4), TunerScreenFactory.getPaint(2), TunerScreenFactory.getPaint(3)};
                break;
            }
            case 3: {
                TunerScreenFactory.paintArrays[3] = new SolidPaint[]{TunerScreenFactory.getPaint(0), TunerScreenFactory.getPaint(0), TunerScreenFactory.getPaint(2), TunerScreenFactory.getPaint(3)};
                break;
            }
            case 4: {
                TunerScreenFactory.paintArrays[4] = new SolidPaint[]{TunerScreenFactory.getPaint(0), TunerScreenFactory.getPaint(3), TunerScreenFactory.getPaint(3), TunerScreenFactory.getPaint(3)};
                break;
            }
            case 5: {
                TunerScreenFactory.paintArrays[5] = new SolidPaint[]{TunerScreenFactory.getPaint(0), TunerScreenFactory.getPaint(3), TunerScreenFactory.getPaint(2), TunerScreenFactory.getPaint(3)};
                break;
            }
            case 6: {
                TunerScreenFactory.paintArrays[6] = new SolidPaint[]{TunerScreenFactory.getPaint(0), TunerScreenFactory.getPaint(4), TunerScreenFactory.getPaint(4), TunerScreenFactory.getPaint(4)};
                break;
            }
            default: {
                Framework.getLogChannel("ScreenFactory").log(10000, "Invalid paint array id " + n + ".");
            }
        }
        return paintArrays[n];
    }

    private TunerScreenFactory() {
        super(1, 65);
    }

    public static TunerScreenFactory getInstance() {
        if (screenFactory == null) {
            screenFactory = new TunerScreenFactory();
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

    public String getName() {
        return "HMITunerEvolution";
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
            case 10001: {
                return TunerScreenBag1.tunUpdate(this);
            }
            case 10002: {
                return TunerScreenBag1.tunFuncFMMain(this);
            }
            case 10003: {
                return TunerScreenBag1.tunFuncFMTextWait(this);
            }
            case 10004: {
                return TunerScreenBag1.tunFuncFMText(this);
            }
            case 10005: {
                return TunerScreenBag1.tunFuncFMTextNoText(this);
            }
            case 10006: {
                return TunerScreenBag1.tunFuncDABMain(this);
            }
            case 10007: {
                return TunerScreenBag1.tunFuncDABTextWait(this);
            }
            case 10008: {
                return TunerScreenBag1.tunFuncDABText(this);
            }
            case 10009: {
                return TunerScreenBag1.tunFuncDABTextNoText(this);
            }
            case 10010: {
                return TunerScreenBag1.tunFuncAMMain(this);
            }
            case 10011: {
                return TunerScreenBag1.tunBand(this);
            }
            case 10012: {
                return TunerScreenBag1.tunSelectFM(this);
            }
            case 10013: {
                return TunerScreenBag1.tunSelectMW(this);
            }
            case 10014: {
                return TunerScreenBag1.tunSelectLW(this);
            }
            case 10015: {
                return TunerScreenBag1.tunSelectSW(this);
            }
            case 10016: {
                return TunerScreenBag1.tunSelectDABStation(this);
            }
            case 10018: {
                return TunerScreenBag1.tunSelectSDARS(this);
            }
            case 10019: {
                return TunerScreenBag1.tunMemSave(this);
            }
            case 10020: {
                return TunerScreenBag1.tunMemLoad(this);
            }
            case 10021: {
                return TunerScreenBag2.tunSetupFM(this);
            }
            case 10022: {
                return TunerScreenBag2.tunSetupAM(this);
            }
            case 10023: {
                return TunerScreenBag2.tunSetupDAB(this);
            }
            case 10024: {
                return TunerScreenBag2.tunSetupMemoryConfirm(this);
            }
            case 10025: {
                return TunerScreenBag2.tunSetupMemorySelect(this);
            }
            case 10026: {
                return TunerScreenBag2.tunSetupMemoryList(this);
            }
            case 10032: {
                return TunerScreenBag2.tunSetupAnnFilter(this);
            }
            case 10033: {
                return TunerScreenBag2.tunFuncDABInfoEmpty(this);
            }
            case 10034: {
                return TunerScreenBag2.tunFuncDABInfoIndex(this);
            }
            case 10035: {
                return TunerScreenBag2.tunFuncDABInfoVThreshold(this);
            }
            case 10036: {
                return TunerScreenBag2.tunFuncSDARSMain(this);
            }
            case 10037: {
                return TunerScreenBag2.tunSelectTemp(this);
            }
            case 10038: {
                return TunerScreenBag2.tunFuncSatInfoWait(this);
            }
            case 10039: {
                return TunerScreenBag2.tunFuncSatInfo(this);
            }
            case 10040: {
                return TunerScreenBag2.tunFuncSatInfoNoinfo(this);
            }
            case 10041: {
                return TunerScreenBag2.tunSatInit(this);
            }
            case 10042: {
                return TunerScreenBag2.tunSelectSatCategoryOver(this);
            }
            case 10043: {
                return TunerScreenBag2.tunSelectSatSerialnumber(this);
            }
            case 10044: {
                return TunerScreenBag2.tunSetupSDARMain(this);
            }
            case 10045: {
                return TunerScreenBag3.tunSetupSDARDisplay(this);
            }
            case 10046: {
                return TunerScreenBag3.tunSetupVolume(this);
            }
            case 10047: {
                return TunerScreenBag3.tunFuncDABInfoBWS(this);
            }
            case 10048: {
                return TunerScreenBag3.tunSatUpdateCh(this);
            }
            case 10049: {
                return TunerScreenBag3.tunSatNotSubscribed(this);
            }
            case 10050: {
                return TunerScreenBag3.tunSatAntenna(this);
            }
            case 10051: {
                return TunerScreenBag3.tunSatError(this);
            }
            case 10052: {
                return TunerScreenBag3.tunSatUpdateSubscr(this);
            }
            case 10053: {
                return TunerScreenBag3.tunSatUpdateSubscr2(this);
            }
            case 10054: {
                return TunerScreenBag3.tunSatChNotSubscribed(this);
            }
            case 10055: {
                return TunerScreenBag3.tunSetupSDARSerialnumber(this);
            }
            case 10056: {
                return TunerScreenBag3.tunSetupSDARCategory(this);
            }
            case 10057: {
                return TunerScreenBag3.tunFuncDABInfoBWSNA(this);
            }
            case 10058: {
                return TunerScreenBag3.tunFuncDABInfoBWSWait(this);
            }
            case 10059: {
                return TunerScreenBag3.tunFuncDABInfoSLSNA(this);
            }
            case 10060: {
                return TunerScreenBag3.tunFuncDABInfoSLSWait(this);
            }
            case 10061: {
                return TunerScreenBag3.tunFuncDABInfoSLS(this);
            }
            case 10062: {
                return TunerScreenBag3.tunSetupEntabs(this);
            }
            case 10063: {
                return TunerScreenBag3.tunMemConfirm(this);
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
                LabelWidget labelWidget = CommonWidgetTemplatesEvolution.createEvolutionSKNWLabel(17003, TunerScreenFactory.getPaintArray(1));
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKNW(new int[]{-1, 8141, 8142, -1, 8143, -1, 8144, 8017, -1, 8145});
                softKeyWidgetEvolution.add(labelWidget);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 1: {
                LabelWidget labelWidget = CommonWidgetTemplatesEvolution.createEvolutionSKSWLabel(17004, TunerScreenFactory.getPaintArray(1));
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKSW(new int[]{-1, 8151, 8152, -1, 8153, -1, 8154, 8023, -1, 8155});
                softKeyWidgetEvolution.add(labelWidget);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 2: {
                LabelWidget labelWidget = CommonWidgetTemplatesEvolution.createEvolutionSKSELabel(17005, TunerScreenFactory.getPaintArray(1));
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKSE(new int[]{-1, 8161, 8162, -1, 8163, -1, 8164, 8029, -1, 8165});
                softKeyWidgetEvolution.add(labelWidget);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 3: {
                LabelWidget labelWidget = CommonWidgetTemplatesEvolution.createEvolutionSKNELabel(17006, TunerScreenFactory.getPaintArray(1));
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKNE(new int[]{-1, 8171, 8172, -1, 8173, -1, 8174, 8035, -1, 8175});
                softKeyWidgetEvolution.add(labelWidget);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 4: {
                ChoiceLabelCellWidget choiceLabelCellWidget = new ChoiceLabelCellWidget();
                choiceLabelCellWidget.setContent(new int[]{17007, 17008, 17009, 17010, 17011, 17012, 17013, 17014});
                choiceLabelCellWidget.setAlignment(2, 0, 0, -1);
                choiceLabelCellWidget.setModelID(93);
                TunerScreenFactory.refWidgets[5] = choiceLabelCellWidget;
                ImageCellWidget imageCellWidget = new ImageCellWidget();
                imageCellWidget.setAlignment(2, 0, 0, -1);
                imageCellWidget.setBitmaps(new int[]{18090});
                TunerScreenFactory.refWidgets[6] = imageCellWidget;
                LabelCellWidget labelCellWidget = new LabelCellWidget();
                labelCellWidget.setTextId(17015);
                labelCellWidget.setAlignment(2, 0, 0, -1);
                labelCellWidget.setVisible(false);
                LabelCellWidget labelCellWidget2 = new LabelCellWidget();
                labelCellWidget2.setTextId(17016);
                labelCellWidget2.setAlignment(2, 0, 0, -1);
                labelCellWidget2.setVisible(false);
                TunerScreenFactory.refWidgets[7] = labelCellWidget2;
                ChoiceImageCellWidget choiceImageCellWidget = new ChoiceImageCellWidget();
                choiceImageCellWidget.setBitmaps(new int[]{8041, 8207, 8208});
                choiceImageCellWidget.setAlignment(2, 13, 0, -1);
                choiceImageCellWidget.setModelID(72);
                TunerScreenFactory.refWidgets[8] = choiceImageCellWidget;
                ContainerCellWidget containerCellWidget = new ContainerCellWidget(203, 4, 390, 50);
                containerCellWidget.setAlignment(2, 0, 0, 0);
                containerCellWidget.setFonts(FontFactory.getFonts(1));
                containerCellWidget.add(choiceLabelCellWidget);
                containerCellWidget.add(imageCellWidget);
                containerCellWidget.add(labelCellWidget);
                containerCellWidget.add(labelCellWidget2);
                containerCellWidget.add(choiceImageCellWidget);
                abstractWidget = containerCellWidget;
                break;
            }
            case 9: {
                ClockCellWidget clockCellWidget = new ClockCellWidget();
                clockCellWidget.setBitmaps(new int[]{8243, 8244});
                clockCellWidget.setAlignment(2, 0, 0, -1);
                clockCellWidget.setModelID(10);
                TunerScreenFactory.refWidgets[10] = clockCellWidget;
                ChoiceImageCellWidget choiceImageCellWidget = new ChoiceImageCellWidget();
                choiceImageCellWidget.setBitmaps(new int[]{8041, 8185, 8186, 8187, 8188, 8189, 8190});
                choiceImageCellWidget.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget.setModelID(30235);
                TunerScreenFactory.refWidgets[11] = choiceImageCellWidget;
                ChoiceImageCellWidget choiceImageCellWidget2 = new ChoiceImageCellWidget();
                choiceImageCellWidget2.setBitmaps(new int[]{8041, 8191, 8192, 8193, 8194, 8195, 8196});
                choiceImageCellWidget2.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget2.setModelID(110072);
                TunerScreenFactory.refWidgets[12] = choiceImageCellWidget2;
                ChoiceImageCellWidget choiceImageCellWidget3 = new ChoiceImageCellWidget();
                choiceImageCellWidget3.setBitmaps(new int[]{8041, 8197, 8198});
                choiceImageCellWidget3.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget3.setModelID(30262);
                TunerScreenFactory.refWidgets[13] = choiceImageCellWidget3;
                ChoiceImageCellWidget choiceImageCellWidget4 = new ChoiceImageCellWidget();
                choiceImageCellWidget4.setBitmaps(new int[]{8041, 8199});
                choiceImageCellWidget4.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget4.setModelID(30181);
                TunerScreenFactory.refWidgets[14] = choiceImageCellWidget4;
                ChoiceImageCellWidget choiceImageCellWidget5 = new ChoiceImageCellWidget();
                choiceImageCellWidget5.setBitmaps(new int[]{8041, 8200, 8201, 8202, 8203});
                choiceImageCellWidget5.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget5.setModelID(30208);
                TunerScreenFactory.refWidgets[15] = choiceImageCellWidget5;
                ChoiceImageCellWidget choiceImageCellWidget6 = new ChoiceImageCellWidget();
                choiceImageCellWidget6.setBitmaps(new int[]{8041, 8204, 8205});
                choiceImageCellWidget6.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget6.setModelID(30291);
                TunerScreenFactory.refWidgets[16] = choiceImageCellWidget6;
                ChoiceImageCellWidget choiceImageCellWidget7 = new ChoiceImageCellWidget();
                choiceImageCellWidget7.setBitmaps(new int[]{8041, 8206});
                choiceImageCellWidget7.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget7.setModelID(100017);
                TunerScreenFactory.refWidgets[17] = choiceImageCellWidget7;
                LabelCellWidget labelCellWidget = new LabelCellWidget();
                labelCellWidget.setFonts(FontFactory.getFonts(3));
                labelCellWidget.setModelID(73);
                TunerScreenFactory.refWidgets[18] = labelCellWidget;
                ChoiceLabelCellWidget choiceLabelCellWidget = new ChoiceLabelCellWidget();
                choiceLabelCellWidget.setContent(new int[]{17019, 17020, 17021});
                choiceLabelCellWidget.setPaints(TunerScreenFactory.getPaintArray(3));
                choiceLabelCellWidget.setFonts(FontFactory.getFonts(3));
                choiceLabelCellWidget.setModelID(69);
                choiceLabelCellWidget.setReplacementIDs(new int[]{68});
                TunerScreenFactory.refWidgets[19] = choiceLabelCellWidget;
                ImageCellWidget imageCellWidget = new ImageCellWidget();
                imageCellWidget.setAlignment(2, 0, 0, -1);
                imageCellWidget.setBitmaps(new int[]{8066, 8567});
                LabelCellWidget labelCellWidget3 = new LabelCellWidget();
                labelCellWidget3.setTextId(17022);
                labelCellWidget3.setAlignment(2, 0, 0, -1);
                labelCellWidget3.setPaints(TunerScreenFactory.getPaintArray(3));
                labelCellWidget3.setFonts(FontFactory.getFonts(3));
                ChoiceImageCellWidget choiceImageCellWidget8 = new ChoiceImageCellWidget();
                choiceImageCellWidget8.setBitmaps(new int[]{8064, 8064, 8064, 8064, 8065, 8065, 8065, 8065});
                choiceImageCellWidget8.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget8.setModelID(48);
                TunerScreenFactory.refWidgets[20] = choiceImageCellWidget8;
                ChoiceLabelCellWidget choiceLabelCellWidget2 = new ChoiceLabelCellWidget();
                choiceLabelCellWidget2.setContent(new int[]{17019, 17023, 17019, 17024, 17019, 17019, 17019});
                choiceLabelCellWidget2.setAlignment(2, 0, 0, -1);
                choiceLabelCellWidget2.setPaints(TunerScreenFactory.getPaintArray(3));
                choiceLabelCellWidget2.setFonts(FontFactory.getFonts(2));
                choiceLabelCellWidget2.setModelID(48);
                TunerScreenFactory.refWidgets[21] = choiceLabelCellWidget2;
                TemperatureCellWidget temperatureCellWidget = new TemperatureCellWidget();
                temperatureCellWidget.setAlignment(2, 0, 0, -1);
                temperatureCellWidget.setModelID(85);
                TunerScreenFactory.refWidgets[22] = temperatureCellWidget;
                ChoiceImageCellWidget choiceImageCellWidget9 = new ChoiceImageCellWidget();
                choiceImageCellWidget9.setBitmaps(new int[]{8041, 8561, 8562});
                choiceImageCellWidget9.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget9.setModelID(80794);
                TunerScreenFactory.refWidgets[23] = choiceImageCellWidget9;
                StatusBarWidgetEvolution statusBarWidgetEvolution = new StatusBarWidgetEvolution(209, 422, 382, 33);
                statusBarWidgetEvolution.setBitmaps(new int[]{8037, 8182});
                statusBarWidgetEvolution.setSDSHelpTextIDs(new int[]{17017, 17018});
                statusBarWidgetEvolution.setPaints(TunerScreenFactory.getPaintArray(2));
                statusBarWidgetEvolution.setFonts(FontFactory.getFonts(2));
                statusBarWidgetEvolution.add(clockCellWidget, 1);
                statusBarWidgetEvolution.add(choiceImageCellWidget, 2);
                statusBarWidgetEvolution.add(choiceImageCellWidget2, 3);
                statusBarWidgetEvolution.add(choiceImageCellWidget3, 4);
                statusBarWidgetEvolution.add(choiceImageCellWidget4, 9);
                statusBarWidgetEvolution.add(choiceImageCellWidget5, 10);
                statusBarWidgetEvolution.add(choiceImageCellWidget6, 6);
                statusBarWidgetEvolution.add(choiceImageCellWidget7, 5);
                statusBarWidgetEvolution.add(labelCellWidget, 30);
                statusBarWidgetEvolution.add(choiceLabelCellWidget, 16);
                statusBarWidgetEvolution.add(imageCellWidget, 15);
                statusBarWidgetEvolution.add(labelCellWidget3, 17);
                statusBarWidgetEvolution.add(choiceImageCellWidget8, 11);
                statusBarWidgetEvolution.add(choiceLabelCellWidget2, 12);
                statusBarWidgetEvolution.add(temperatureCellWidget, 14);
                statusBarWidgetEvolution.add(choiceImageCellWidget9, 19);
                abstractWidget = statusBarWidgetEvolution;
                break;
            }
            case 24: {
                LabelWidget labelWidget = CommonWidgetTemplatesEvolution.createEvolutionSKNWLabel(17149, TunerScreenFactory.getPaintArray(1));
                TunerScreenFactory.refWidgets[25] = labelWidget;
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKNW(new int[]{-1, 8141, 8142, -1, 8143, -1, 8144, 8017, -1, 8145});
                softKeyWidgetEvolution.add(labelWidget);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 26: {
                LabelWidget labelWidget = CommonWidgetTemplatesEvolution.createEvolutionSKSWLabel(17150, TunerScreenFactory.getPaintArray(1));
                labelWidget.setEnabled(false);
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKSW(new int[]{-1, 8151, 8152, -1, 8153, -1, 8154, 8023, -1, 8155});
                softKeyWidgetEvolution.add(labelWidget);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 27: {
                LabelWidget labelWidget = CommonWidgetTemplatesEvolution.createEvolutionSKSELabel(17151, TunerScreenFactory.getPaintArray(1));
                labelWidget.setEnabled(false);
                TunerScreenFactory.refWidgets[28] = labelWidget;
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKSE(new int[]{-1, 8161, 8162, -1, 8163, -1, 8164, 8029, -1, 8165});
                softKeyWidgetEvolution.add(labelWidget);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 29: {
                LabelWidget labelWidget = CommonWidgetTemplatesEvolution.createEvolutionSKNELabel(17152, TunerScreenFactory.getPaintArray(1));
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKNE(new int[]{-1, 8171, 8172, -1, 8173, -1, 8174, 8035, -1, 8175});
                softKeyWidgetEvolution.add(labelWidget);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 30: {
                ChoiceLabelCellWidget choiceLabelCellWidget = new ChoiceLabelCellWidget();
                choiceLabelCellWidget.setContent(new int[]{17153, 17154, 17155, 17156, 17011, 17157, 17158, 17159});
                choiceLabelCellWidget.setAlignment(2, 0, 0, -1);
                choiceLabelCellWidget.setModelID(93);
                TunerScreenFactory.refWidgets[31] = choiceLabelCellWidget;
                ImageCellWidget imageCellWidget = new ImageCellWidget();
                imageCellWidget.setAlignment(2, 0, 0, -1);
                imageCellWidget.setBitmaps(new int[]{18090});
                TunerScreenFactory.refWidgets[32] = imageCellWidget;
                ContainerCellWidget containerCellWidget = new ContainerCellWidget(203, 4, 390, 50);
                containerCellWidget.setAlignment(2, 0, 0, 0);
                containerCellWidget.setFonts(FontFactory.getFonts(1));
                containerCellWidget.add(choiceLabelCellWidget);
                containerCellWidget.add(imageCellWidget);
                abstractWidget = containerCellWidget;
                break;
            }
            case 33: {
                LabelWidget labelWidget = CommonWidgetTemplatesEvolution.createEvolutionSKSWLabel(17004, TunerScreenFactory.getPaintArray(1));
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKSW(new int[]{-1, 8151, 8152, -1, 8153, -1, 8154, 8023, -1, 8155});
                softKeyWidgetEvolution.setEnabled(false);
                softKeyWidgetEvolution.add(labelWidget);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 34: {
                LabelWidget labelWidget = CommonWidgetTemplatesEvolution.createEvolutionSKNWLabel(17003, TunerScreenFactory.getPaintArray(1));
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKNW(new int[]{-1, 8141, 8142, -1, 8143, -1, 8144, 8017, -1, 8145});
                softKeyWidgetEvolution.setEnabled(false);
                softKeyWidgetEvolution.add(labelWidget);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            default: {
                Framework.getLogChannel("ScreenFactory").log(10000, "Invalid reference widget id " + n + ".");
            }
        }
        TunerScreenFactory.refWidgets[n] = abstractWidget;
        return abstractWidget;
    }

    private static boolean evaluateTunBandScreenBandLWNotNarAndAvCondition() {
        try {
            return SysConst.getSysConst(29) == 1 || ((ChoiceModel)TunerScreenFactory.getModel(10159)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunBandScreenBandSDARSTunerSDARSAvailableCondition() {
        try {
            return ((ChoiceModel)TunerScreenFactory.getModel(322)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunBandScreenBandSDARSEOLFlagSDARSAvailableCondition() {
        try {
            return ((ChoiceModel)TunerScreenFactory.getModel(322)).getStatus() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunBandScreenBandDABTunerDABAvailableCondition() {
        try {
            return ((ChoiceModel)TunerScreenFactory.getModel(10019)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunBandScreenBandDABEOLDabAvailableCondition() {
        try {
            return ((ChoiceModel)TunerScreenFactory.getModel(10019)).getStatus() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunBandScreenBandMWMwAvailableCondition() {
        try {
            return ((ChoiceModel)TunerScreenFactory.getModel(10158)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunFuncAMMainScreenHdMuteIconVisibleCondition() {
        try {
            return ((ChoiceModel)TunerScreenFactory.getModel(10170)).getValue() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunFuncAMMainScreenHdIconVisibleCondition() {
        try {
            return ((ChoiceModel)TunerScreenFactory.getModel(10170)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunFuncDABInfoBWSScreenTemperatureCellTemperatureVisibleCondition() {
        try {
            return ((ChoiceModel)TunerScreenFactory.getModel(65)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunFuncDABInfoBWSScreenTemperatureCellTemperatureShowValueCondition() {
        try {
            return ((ChoiceModel)TunerScreenFactory.getModel(86)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunFuncDABInfoBWSScreenTemperatureCellTemperatureShowLowCondition() {
        try {
            return ((ChoiceModel)TunerScreenFactory.getModel(86)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunFuncDABInfoBWSScreenTemperatureCellTemperatureShowHighCondition() {
        try {
            return ((ChoiceModel)TunerScreenFactory.getModel(86)).getValue() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunFuncDABInfoSLSScreenTemperatureCellTemperatureVisibleCondition() {
        try {
            return ((ChoiceModel)TunerScreenFactory.getModel(65)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunFuncDABInfoSLSScreenTemperatureCellTemperatureShowValueCondition() {
        try {
            return ((ChoiceModel)TunerScreenFactory.getModel(86)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunFuncDABInfoSLSScreenTemperatureCellTemperatureShowLowCondition() {
        try {
            return ((ChoiceModel)TunerScreenFactory.getModel(86)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunFuncDABInfoSLSScreenTemperatureCellTemperatureShowHighCondition() {
        try {
            return ((ChoiceModel)TunerScreenFactory.getModel(86)).getValue() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunFuncDABMainScreenInfoBasicHUTypeBasicCondition() {
        try {
            return SysConst.getSysConst(28) == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunFuncDABMainScreenInfoHUTypeBasicCondition() {
        try {
            return SysConst.getSysConst(28) == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunFuncFMMainScreenHdMuteIconVisibleCondition() {
        try {
            return ((ChoiceModel)TunerScreenFactory.getModel(10170)).getValue() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunFuncFMMainScreenHdIconVisibleCondition() {
        try {
            return ((ChoiceModel)TunerScreenFactory.getModel(10170)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunFuncFMTextScreenHdMuteIconVisibleCondition() {
        try {
            return ((ChoiceModel)TunerScreenFactory.getModel(10170)).getValue() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunFuncFMTextScreenHdIconVisibleCondition() {
        try {
            return ((ChoiceModel)TunerScreenFactory.getModel(10170)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunFuncFMTextNoTextScreenHdMuteIconVisibleCondition() {
        try {
            return ((ChoiceModel)TunerScreenFactory.getModel(10170)).getValue() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunFuncFMTextNoTextScreenHdIconVisibleCondition() {
        try {
            return ((ChoiceModel)TunerScreenFactory.getModel(10170)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunFuncFMTextWaitScreenHdMuteIconVisibleCondition() {
        try {
            return ((ChoiceModel)TunerScreenFactory.getModel(10170)).getValue() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunFuncFMTextWaitScreenHdIconVisibleCondition() {
        try {
            return ((ChoiceModel)TunerScreenFactory.getModel(10170)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunMemLoadScreenMoveStationMoveStationVisibleCondition() {
        try {
            return ((ChoiceModel)TunerScreenFactory.getModel(48)).getValue() != 2 && ((ChoiceModel)TunerScreenFactory.getModel(48)).getValue() != 4 && ((ChoiceModel)TunerScreenFactory.getModel(48)).getValue() != 6 && ((ChoiceModel)TunerScreenFactory.getModel(48)).getValue() != 7 && ((ChoiceModel)TunerScreenFactory.getModel(10118)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunMemLoadScreenSaveStationSaveStationVisibleCondition() {
        try {
            return ((ChoiceModel)TunerScreenFactory.getModel(48)).getValue() != 2 && ((ChoiceModel)TunerScreenFactory.getModel(48)).getValue() != 4 && ((ChoiceModel)TunerScreenFactory.getModel(48)).getValue() != 6 && ((ChoiceModel)TunerScreenFactory.getModel(48)).getValue() != 7 && ((ChoiceModel)TunerScreenFactory.getModel(10118)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunMemSaveScreenMoveStationMoveStationVisibleCondition() {
        try {
            return ((ChoiceModel)TunerScreenFactory.getModel(48)).getValue() != 2 && ((ChoiceModel)TunerScreenFactory.getModel(48)).getValue() != 4 && ((ChoiceModel)TunerScreenFactory.getModel(48)).getValue() != 6 && ((ChoiceModel)TunerScreenFactory.getModel(48)).getValue() != 7 && ((ChoiceModel)TunerScreenFactory.getModel(10118)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunMemSaveScreenSaveStationSaveStationVisibleCondition() {
        try {
            return ((ChoiceModel)TunerScreenFactory.getModel(48)).getValue() != 2 && ((ChoiceModel)TunerScreenFactory.getModel(48)).getValue() != 4 && ((ChoiceModel)TunerScreenFactory.getModel(48)).getValue() != 6 && ((ChoiceModel)TunerScreenFactory.getModel(48)).getValue() != 7 && ((ChoiceModel)TunerScreenFactory.getModel(10118)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunSatChNotSubscribedScreenInfoTextHdUnitHdRadioCondition() {
        try {
            return ((ChoiceModel)TunerScreenFactory.getModel(10166)).getValue() == 1 && SysConst.getSysConst(28) != 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunSatChNotSubscribedScreenInfoTextBasicShowOnlyInBasicCondition() {
        try {
            return SysConst.getSysConst(28) == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunSatChNotSubscribedScreenInfoTextShowNotInBasicCondition() {
        try {
            return SysConst.getSysConst(28) == 2 || ((ChoiceModel)TunerScreenFactory.getModel(10166)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunSatNotSubscribedScreenInfoTextHdUnitHdRadioCondition() {
        try {
            return ((ChoiceModel)TunerScreenFactory.getModel(10166)).getValue() == 1 && SysConst.getSysConst(28) != 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunSatNotSubscribedScreenInfoTextBasicShowOnlyInBasicCondition() {
        try {
            return SysConst.getSysConst(28) == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunSatNotSubscribedScreenInfoTextShowNotInBasicCondition() {
        try {
            return ((ChoiceModel)TunerScreenFactory.getModel(10166)).getValue() == 1 || SysConst.getSysConst(28) == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunSelectLWScreenUpdateAmdoubletunerCondition() {
        try {
            return ((ChoiceModel)TunerScreenFactory.getModel(10002)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunSelectLWScreenScanningBandVisible522Condition() {
        try {
            return ((ChoiceModel)TunerScreenFactory.getModel(10117)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunSelectMWScreenUpdateInvisible16Condition() {
        try {
            return ((ChoiceModel)TunerScreenFactory.getModel(10002)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunSelectMWScreenScanningBandVisible5Condition() {
        try {
            return ((ChoiceModel)TunerScreenFactory.getModel(10117)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunSelectSDARSScreenOverviewDeactivateCondition() {
        try {
            return ((ChoiceModel)TunerScreenFactory.getModel(10162)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunSelectSWScreenUpdateAmdoubletunerCondition() {
        try {
            return ((ChoiceModel)TunerScreenFactory.getModel(10002)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunSelectSWScreenScanningBandVisible523Condition() {
        try {
            return ((ChoiceModel)TunerScreenFactory.getModel(10117)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunSelectSatSerialnumberScreenInfoTextBasicHUTypeBasicCondition() {
        try {
            return SysConst.getSysConst(28) == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunSelectSatSerialnumberScreenInfoTextHUTypeBasicCondition() {
        try {
            return SysConst.getSysConst(28) == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunSetupAMScreenTunerVolumeDisableCondition() {
        try {
            return ((RangeModel)TunerScreenFactory.getModel(100025)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunSetupAMScreenTunerVolumeHUVariantNARCondition() {
        try {
            return SysConst.getSysConst(29) == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunSetupAMScreenTaOnHUVariantNARCondition() {
        try {
            return SysConst.getSysConst(29) == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunSetupAMScreenHdStationInformationVisibleInNARCondition() {
        try {
            return SysConst.getSysConst(29) == 1 && ((ChoiceModel)TunerScreenFactory.getModel(10166)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunSetupAMScreenHdStationInformationDisabledCondition() {
        try {
            return ((ChoiceModel)TunerScreenFactory.getModel(10167)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunSetupAMScreenHdRadioVisibleInNARCondition() {
        try {
            return SysConst.getSysConst(29) == 1 && ((ChoiceModel)TunerScreenFactory.getModel(10166)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunSetupAMScreenAnnouncementDABAvailableORNoNARCondition() {
        try {
            return ((ChoiceModel)TunerScreenFactory.getModel(10019)).getValue() == 1 && ((ChoiceModel)TunerScreenFactory.getModel(10154)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunSetupAMScreenEntertainmentEnabledCondition() {
        try {
            return ((RangeModel)TunerScreenFactory.getModel(100022)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunSetupAMScreenEntertainmentInvisibleCondition() {
        try {
            return ((RangeModel)TunerScreenFactory.getModel(100022)).getStatus() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunSetupAnnFilterScreenFilterListFilterListdeactivatedCondition() {
        try {
            return ((ChoiceModel)TunerScreenFactory.getModel(10127)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunSetupDABScreenAnnouncementSop2featureCondition() {
        try {
            return ((ChoiceModel)TunerScreenFactory.getModel(10154)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunSetupDABScreenEntertainmentDisabledCondition() {
        try {
            return ((RangeModel)TunerScreenFactory.getModel(100022)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunSetupDABScreenEntertainmentInvisibleCondition() {
        try {
            return ((RangeModel)TunerScreenFactory.getModel(100022)).getStatus() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunSetupDABScreenTunerVolumeDisableCondition() {
        try {
            return ((RangeModel)TunerScreenFactory.getModel(100025)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunSetupEntabsScreenRotaryDisableCondition() {
        try {
            return ((RangeModel)TunerScreenFactory.getModel(100022)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunSetupFMScreenSkSELabelEOLBluetoothpresentCondition() {
        try {
            return SysConst.getSysConst(43) == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunSetupFMScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition() {
        try {
            return SysConst.getSysConst(43) == 1 && ((ChoiceModel)TunerScreenFactory.getModel(61)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunSetupFMScreenStationSortHUVariantNARCondition() {
        try {
            return SysConst.getSysConst(29) == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunSetupFMScreenStationNameNARHUVariantNARCondition() {
        try {
            return SysConst.getSysConst(29) == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunSetupFMScreenStationNameHuregionnarCondition() {
        try {
            return SysConst.getSysConst(29) == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunSetupFMScreenLocalStationsHUVariantNARCondition() {
        try {
            return SysConst.getSysConst(29) == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunSetupFMScreenStationTraceHUVariantNARCondition() {
        try {
            return SysConst.getSysConst(29) == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunSetupFMScreenTunerVolumeDisableCondition() {
        try {
            return ((RangeModel)TunerScreenFactory.getModel(100025)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunSetupFMScreenTunerVolumeHUVariantNARCondition() {
        try {
            return SysConst.getSysConst(29) == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunSetupFMScreenTaOnHUVariantNARCondition() {
        try {
            return SysConst.getSysConst(29) == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunSetupFMScreenHdStationInformationVisibleInNARCondition() {
        try {
            return SysConst.getSysConst(29) == 1 && ((ChoiceModel)TunerScreenFactory.getModel(10166)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunSetupFMScreenHdStationInformationDisabledCondition() {
        try {
            return ((ChoiceModel)TunerScreenFactory.getModel(10167)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunSetupFMScreenHdRadioVisibleInNARCondition() {
        try {
            return SysConst.getSysConst(29) == 1 && ((ChoiceModel)TunerScreenFactory.getModel(10166)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunSetupFMScreenSkNEAppSettingsInitializedCondition() {
        try {
            return ((ChoiceModel)TunerScreenFactory.getModel(61)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunSetupFMScreenSkSWAppSettingsInitializedCondition() {
        try {
            return ((ChoiceModel)TunerScreenFactory.getModel(61)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunSetupFMScreenSkNWTimeSettingsSoftkeygreyoutCondition() {
        try {
            return ((ChoiceModel)TunerScreenFactory.getModel(79)).getStatus() == 0 || ((ChoiceModel)TunerScreenFactory.getModel(61)).getValue() != 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunSetupFMScreenSkNWLabelTimeSettingsSoftleyhideCondition() {
        try {
            return ((ChoiceModel)TunerScreenFactory.getModel(79)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunSetupFMScreenSiriusImageOnlyVisibleInSDARSCondition() {
        try {
            return ((ChoiceModel)TunerScreenFactory.getModel(10006)).getValue() == 7;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunSetupFMScreenAnnouncementDABAvailableORNARCondition() {
        try {
            return ((ChoiceModel)TunerScreenFactory.getModel(10019)).getValue() == 1 && ((ChoiceModel)TunerScreenFactory.getModel(10154)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunSetupFMScreenEntertainmentDisableCondition() {
        try {
            return ((RangeModel)TunerScreenFactory.getModel(100022)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunSetupFMScreenEntertainmentInvisibleCondition() {
        try {
            return ((RangeModel)TunerScreenFactory.getModel(100022)).getStatus() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunSetupSDARCategoryScreenDeactivateFilterDisabledCondition() {
        try {
            return ((ChoiceModel)TunerScreenFactory.getModel(10163)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunSetupSDARSerialnumberScreenInfoTextHdUnitHdRadioCondition() {
        try {
            return ((ChoiceModel)TunerScreenFactory.getModel(10166)).getValue() == 1 && SysConst.getSysConst(28) != 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunSetupSDARSerialnumberScreenInfoTextBasicHUTypeBasicCondition() {
        try {
            return SysConst.getSysConst(28) == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunSetupSDARSerialnumberScreenInfoTextHUTypeBasicCondition() {
        try {
            return SysConst.getSysConst(28) == 2 || ((ChoiceModel)TunerScreenFactory.getModel(10166)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunSetupVolumeScreenRotaryDisableCondition() {
        try {
            return ((RangeModel)TunerScreenFactory.getModel(100025)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunUpdateScreenSkSWDisabledCondition() {
        try {
            return SysConst.getSysConst(29) == 1 && ((ChoiceModel)TunerScreenFactory.getModel(312)).getValue() == 1 || ((ChoiceModel)TunerScreenFactory.getModel(10119)).getValue() > 0 && ((ChoiceModel)TunerScreenFactory.getModel(10006)).getValue() == 7;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunUpdateScreenTemperatureCellTemperatureVisibleCondition() {
        try {
            return ((ChoiceModel)TunerScreenFactory.getModel(65)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunUpdateScreenTemperatureCellTemperatureShowValueCondition() {
        try {
            return ((ChoiceModel)TunerScreenFactory.getModel(86)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunUpdateScreenTemperatureCellTemperatureShowLowCondition() {
        try {
            return ((ChoiceModel)TunerScreenFactory.getModel(86)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunUpdateScreenTemperatureCellTemperatureShowHighCondition() {
        try {
            return ((ChoiceModel)TunerScreenFactory.getModel(86)).getValue() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunUpdateScreenTpModeInvisible10Condition() {
        try {
            return ((ChoiceModel)TunerScreenFactory.getModel(72)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunUpdateScreenTitleScanVisibleCondition() {
        try {
            return ((ChoiceModel)TunerScreenFactory.getModel(92)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunUpdateScreenSiriusImageOnlyVisibleInSDARSCondition() {
        try {
            return ((ChoiceModel)TunerScreenFactory.getModel(10006)).getValue() == 7;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunUpdateScreenTitleBandInvisibleinSDARSCondition() {
        try {
            return ((ChoiceModel)TunerScreenFactory.getModel(10006)).getValue() == 7;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunUpdateScreenSkSEDisableCondition() {
        try {
            return ((ChoiceModel)TunerScreenFactory.getModel(10119)).getValue() > 0 && ((ChoiceModel)TunerScreenFactory.getModel(10006)).getValue() == 7;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTunUpdateScreenSkNWDisableCondition() {
        try {
            return ((ChoiceModel)TunerScreenFactory.getModel(10119)).getValue() > 0 && ((ChoiceModel)TunerScreenFactory.getModel(10006)).getValue() == 7;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    public void executeCondition(int n, int n2, HMIView[] hMIViewArray) {
        switch (n2) {
            case 10011: {
                this.executeConditiontunBandScreen(n, hMIViewArray);
                break;
            }
            case 10010: {
                this.executeConditiontunFuncAMMainScreen(n, hMIViewArray);
                break;
            }
            case 10047: {
                this.executeConditiontunFuncDABInfoBWSScreen(n, hMIViewArray);
                break;
            }
            case 10057: {
                this.executeConditiontunFuncDABInfoBWSNAScreen(n, hMIViewArray);
                break;
            }
            case 10058: {
                this.executeConditiontunFuncDABInfoBWSWaitScreen(n, hMIViewArray);
                break;
            }
            case 10033: {
                this.executeConditiontunFuncDABInfoEmptyScreen(n, hMIViewArray);
                break;
            }
            case 10034: {
                this.executeConditiontunFuncDABInfoIndexScreen(n, hMIViewArray);
                break;
            }
            case 10061: {
                this.executeConditiontunFuncDABInfoSLSScreen(n, hMIViewArray);
                break;
            }
            case 10059: {
                this.executeConditiontunFuncDABInfoSLSNAScreen(n, hMIViewArray);
                break;
            }
            case 10060: {
                this.executeConditiontunFuncDABInfoSLSWaitScreen(n, hMIViewArray);
                break;
            }
            case 10035: {
                this.executeConditiontunFuncDABInfoVThresholdScreen(n, hMIViewArray);
                break;
            }
            case 10006: {
                this.executeConditiontunFuncDABMainScreen(n, hMIViewArray);
                break;
            }
            case 10008: {
                this.executeConditiontunFuncDABTextScreen(n, hMIViewArray);
                break;
            }
            case 10009: {
                this.executeConditiontunFuncDABTextNoTextScreen(n, hMIViewArray);
                break;
            }
            case 10007: {
                this.executeConditiontunFuncDABTextWaitScreen(n, hMIViewArray);
                break;
            }
            case 10002: {
                this.executeConditiontunFuncFMMainScreen(n, hMIViewArray);
                break;
            }
            case 10004: {
                this.executeConditiontunFuncFMTextScreen(n, hMIViewArray);
                break;
            }
            case 10005: {
                this.executeConditiontunFuncFMTextNoTextScreen(n, hMIViewArray);
                break;
            }
            case 10003: {
                this.executeConditiontunFuncFMTextWaitScreen(n, hMIViewArray);
                break;
            }
            case 10036: {
                this.executeConditiontunFuncSDARSMainScreen(n, hMIViewArray);
                break;
            }
            case 10039: {
                this.executeConditiontunFuncSatInfoScreen(n, hMIViewArray);
                break;
            }
            case 10040: {
                this.executeConditiontunFuncSatInfoNoinfoScreen(n, hMIViewArray);
                break;
            }
            case 10038: {
                this.executeConditiontunFuncSatInfoWaitScreen(n, hMIViewArray);
                break;
            }
            case 10063: {
                this.executeConditiontunMemConfirmScreen(n, hMIViewArray);
                break;
            }
            case 10020: {
                this.executeConditiontunMemLoadScreen(n, hMIViewArray);
                break;
            }
            case 10019: {
                this.executeConditiontunMemSaveScreen(n, hMIViewArray);
                break;
            }
            case 10050: {
                this.executeConditiontunSatAntennaScreen(n, hMIViewArray);
                break;
            }
            case 10054: {
                this.executeConditiontunSatChNotSubscribedScreen(n, hMIViewArray);
                break;
            }
            case 10051: {
                this.executeConditiontunSatErrorScreen(n, hMIViewArray);
                break;
            }
            case 10041: {
                this.executeConditiontunSatInitScreen(n, hMIViewArray);
                break;
            }
            case 10049: {
                this.executeConditiontunSatNotSubscribedScreen(n, hMIViewArray);
                break;
            }
            case 10048: {
                this.executeConditiontunSatUpdateChScreen(n, hMIViewArray);
                break;
            }
            case 10052: {
                this.executeConditiontunSatUpdateSubscrScreen(n, hMIViewArray);
                break;
            }
            case 10053: {
                this.executeConditiontunSatUpdateSubscr2Screen(n, hMIViewArray);
                break;
            }
            case 10016: {
                this.executeConditiontunSelectDABStationScreen(n, hMIViewArray);
                break;
            }
            case 10012: {
                this.executeConditiontunSelectFMScreen(n, hMIViewArray);
                break;
            }
            case 10014: {
                this.executeConditiontunSelectLWScreen(n, hMIViewArray);
                break;
            }
            case 10013: {
                this.executeConditiontunSelectMWScreen(n, hMIViewArray);
                break;
            }
            case 10018: {
                this.executeConditiontunSelectSDARSScreen(n, hMIViewArray);
                break;
            }
            case 10015: {
                this.executeConditiontunSelectSWScreen(n, hMIViewArray);
                break;
            }
            case 10042: {
                this.executeConditiontunSelectSatCategoryOverScreen(n, hMIViewArray);
                break;
            }
            case 10043: {
                this.executeConditiontunSelectSatSerialnumberScreen(n, hMIViewArray);
                break;
            }
            case 10037: {
                this.executeConditiontunSelectTempScreen(n, hMIViewArray);
                break;
            }
            case 10022: {
                this.executeConditiontunSetupAMScreen(n, hMIViewArray);
                break;
            }
            case 10032: {
                this.executeConditiontunSetupAnnFilterScreen(n, hMIViewArray);
                break;
            }
            case 10023: {
                this.executeConditiontunSetupDABScreen(n, hMIViewArray);
                break;
            }
            case 10062: {
                this.executeConditiontunSetupEntabsScreen(n, hMIViewArray);
                break;
            }
            case 10021: {
                this.executeConditiontunSetupFMScreen(n, hMIViewArray);
                break;
            }
            case 10024: {
                this.executeConditiontunSetupMemoryConfirmScreen(n, hMIViewArray);
                break;
            }
            case 10026: {
                this.executeConditiontunSetupMemoryListScreen(n, hMIViewArray);
                break;
            }
            case 10025: {
                this.executeConditiontunSetupMemorySelectScreen(n, hMIViewArray);
                break;
            }
            case 10056: {
                this.executeConditiontunSetupSDARCategoryScreen(n, hMIViewArray);
                break;
            }
            case 10045: {
                this.executeConditiontunSetupSDARDisplayScreen(n, hMIViewArray);
                break;
            }
            case 10044: {
                this.executeConditiontunSetupSDARMainScreen(n, hMIViewArray);
                break;
            }
            case 10055: {
                this.executeConditiontunSetupSDARSerialnumberScreen(n, hMIViewArray);
                break;
            }
            case 10046: {
                this.executeConditiontunSetupVolumeScreen(n, hMIViewArray);
                break;
            }
            case 10001: {
                this.executeConditiontunUpdateScreen(n, hMIViewArray);
                break;
            }
            default:
        }
    }

    public void executeConditiontunBandScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSWDisabledCondition());
                ((ActionWidget)hMIViewArray[1]).setVisible(!TunerScreenFactory.evaluateTunBandScreenBandLWNotNarAndAvCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!TunerScreenFactory.evaluateTunUpdateScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 92: {
                ((LabelCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTitleScanVisibleCondition());
                break;
            }
            case 312: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSWDisabledCondition());
                break;
            }
            case 322: {
                ((ActionWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunBandScreenBandSDARSEOLFlagSDARSAvailableCondition());
                ((ActionWidget)hMIViewArray[1]).setEnabled(TunerScreenFactory.evaluateTunBandScreenBandSDARSTunerSDARSAvailableCondition());
                break;
            }
            case 10006: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenSiriusImageOnlyVisibleInSDARSCondition());
                ((ChoiceLabelCellWidget)hMIViewArray[1]).setVisible(!TunerScreenFactory.evaluateTunUpdateScreenTitleBandInvisibleinSDARSCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSWDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkNWDisableCondition());
                break;
            }
            case 10019: {
                ((ActionWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunBandScreenBandDABEOLDabAvailableCondition());
                ((ActionWidget)hMIViewArray[1]).setEnabled(TunerScreenFactory.evaluateTunBandScreenBandDABTunerDABAvailableCondition());
                break;
            }
            case 10119: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSWDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkNWDisableCondition());
                break;
            }
            case 10158: {
                ((ActionWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunBandScreenBandMWMwAvailableCondition());
                break;
            }
            case 10159: {
                ((ActionWidget)hMIViewArray[0]).setVisible(!TunerScreenFactory.evaluateTunBandScreenBandLWNotNarAndAvCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontunFuncAMMainScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!TunerScreenFactory.evaluateTunUpdateScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 92: {
                ((LabelCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTitleScanVisibleCondition());
                break;
            }
            case 10006: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenSiriusImageOnlyVisibleInSDARSCondition());
                ((ChoiceLabelCellWidget)hMIViewArray[1]).setVisible(!TunerScreenFactory.evaluateTunUpdateScreenTitleBandInvisibleinSDARSCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkNWDisableCondition());
                break;
            }
            case 10119: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkNWDisableCondition());
                break;
            }
            case 10170: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunFuncAMMainScreenHdMuteIconVisibleCondition());
                ((ImageCellWidget)hMIViewArray[1]).setVisible(TunerScreenFactory.evaluateTunFuncAMMainScreenHdIconVisibleCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontunFuncDABInfoBWSScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSWDisabledCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunFuncDABInfoBWSScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!TunerScreenFactory.evaluateTunUpdateScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (TunerScreenFactory.evaluateTunFuncDABInfoBWSScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (TunerScreenFactory.evaluateTunFuncDABInfoBWSScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (TunerScreenFactory.evaluateTunFuncDABInfoBWSScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 92: {
                ((LabelCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTitleScanVisibleCondition());
                break;
            }
            case 312: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSWDisabledCondition());
                break;
            }
            case 10006: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenSiriusImageOnlyVisibleInSDARSCondition());
                ((ChoiceLabelCellWidget)hMIViewArray[1]).setVisible(!TunerScreenFactory.evaluateTunUpdateScreenTitleBandInvisibleinSDARSCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSWDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkNWDisableCondition());
                break;
            }
            case 10119: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSWDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkNWDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontunFuncDABInfoBWSNAScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!TunerScreenFactory.evaluateTunUpdateScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 92: {
                ((LabelCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTitleScanVisibleCondition());
                break;
            }
            case 10006: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenSiriusImageOnlyVisibleInSDARSCondition());
                ((ChoiceLabelCellWidget)hMIViewArray[1]).setVisible(!TunerScreenFactory.evaluateTunUpdateScreenTitleBandInvisibleinSDARSCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkNWDisableCondition());
                break;
            }
            case 10119: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkNWDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontunFuncDABInfoBWSWaitScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!TunerScreenFactory.evaluateTunUpdateScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 92: {
                ((LabelCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTitleScanVisibleCondition());
                break;
            }
            case 10006: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenSiriusImageOnlyVisibleInSDARSCondition());
                ((ChoiceLabelCellWidget)hMIViewArray[1]).setVisible(!TunerScreenFactory.evaluateTunUpdateScreenTitleBandInvisibleinSDARSCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkNWDisableCondition());
                break;
            }
            case 10119: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkNWDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontunFuncDABInfoEmptyScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!TunerScreenFactory.evaluateTunUpdateScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 92: {
                ((LabelCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTitleScanVisibleCondition());
                break;
            }
            case 10006: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenSiriusImageOnlyVisibleInSDARSCondition());
                ((ChoiceLabelCellWidget)hMIViewArray[1]).setVisible(!TunerScreenFactory.evaluateTunUpdateScreenTitleBandInvisibleinSDARSCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkNWDisableCondition());
                break;
            }
            case 10119: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkNWDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontunFuncDABInfoIndexScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!TunerScreenFactory.evaluateTunUpdateScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 92: {
                ((LabelCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTitleScanVisibleCondition());
                break;
            }
            case 10006: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenSiriusImageOnlyVisibleInSDARSCondition());
                ((ChoiceLabelCellWidget)hMIViewArray[1]).setVisible(!TunerScreenFactory.evaluateTunUpdateScreenTitleBandInvisibleinSDARSCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkNWDisableCondition());
                break;
            }
            case 10119: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkNWDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontunFuncDABInfoSLSScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSWDisabledCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunFuncDABInfoSLSScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!TunerScreenFactory.evaluateTunUpdateScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (TunerScreenFactory.evaluateTunFuncDABInfoSLSScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (TunerScreenFactory.evaluateTunFuncDABInfoSLSScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (TunerScreenFactory.evaluateTunFuncDABInfoSLSScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 92: {
                ((LabelCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTitleScanVisibleCondition());
                break;
            }
            case 312: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSWDisabledCondition());
                break;
            }
            case 10006: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenSiriusImageOnlyVisibleInSDARSCondition());
                ((ChoiceLabelCellWidget)hMIViewArray[1]).setVisible(!TunerScreenFactory.evaluateTunUpdateScreenTitleBandInvisibleinSDARSCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSWDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkNWDisableCondition());
                break;
            }
            case 10119: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSWDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkNWDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontunFuncDABInfoSLSNAScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!TunerScreenFactory.evaluateTunUpdateScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 92: {
                ((LabelCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTitleScanVisibleCondition());
                break;
            }
            case 10006: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenSiriusImageOnlyVisibleInSDARSCondition());
                ((ChoiceLabelCellWidget)hMIViewArray[1]).setVisible(!TunerScreenFactory.evaluateTunUpdateScreenTitleBandInvisibleinSDARSCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkNWDisableCondition());
                break;
            }
            case 10119: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkNWDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontunFuncDABInfoSLSWaitScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!TunerScreenFactory.evaluateTunUpdateScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 92: {
                ((LabelCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTitleScanVisibleCondition());
                break;
            }
            case 10006: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenSiriusImageOnlyVisibleInSDARSCondition());
                ((ChoiceLabelCellWidget)hMIViewArray[1]).setVisible(!TunerScreenFactory.evaluateTunUpdateScreenTitleBandInvisibleinSDARSCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkNWDisableCondition());
                break;
            }
            case 10119: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkNWDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontunFuncDABInfoVThresholdScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!TunerScreenFactory.evaluateTunUpdateScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 92: {
                ((LabelCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTitleScanVisibleCondition());
                break;
            }
            case 10006: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenSiriusImageOnlyVisibleInSDARSCondition());
                ((ChoiceLabelCellWidget)hMIViewArray[1]).setVisible(!TunerScreenFactory.evaluateTunUpdateScreenTitleBandInvisibleinSDARSCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkNWDisableCondition());
                break;
            }
            case 10119: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkNWDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontunFuncDABMainScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((ButtonWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunFuncDABMainScreenInfoBasicHUTypeBasicCondition());
                ((ButtonWidget)hMIViewArray[1]).setVisible(!TunerScreenFactory.evaluateTunFuncDABMainScreenInfoHUTypeBasicCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!TunerScreenFactory.evaluateTunUpdateScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 92: {
                ((LabelCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTitleScanVisibleCondition());
                break;
            }
            case 10006: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenSiriusImageOnlyVisibleInSDARSCondition());
                ((ChoiceLabelCellWidget)hMIViewArray[1]).setVisible(!TunerScreenFactory.evaluateTunUpdateScreenTitleBandInvisibleinSDARSCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkNWDisableCondition());
                break;
            }
            case 10119: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkNWDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontunFuncDABTextScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!TunerScreenFactory.evaluateTunUpdateScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 92: {
                ((LabelCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTitleScanVisibleCondition());
                break;
            }
            case 10006: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenSiriusImageOnlyVisibleInSDARSCondition());
                ((ChoiceLabelCellWidget)hMIViewArray[1]).setVisible(!TunerScreenFactory.evaluateTunUpdateScreenTitleBandInvisibleinSDARSCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkNWDisableCondition());
                break;
            }
            case 10119: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkNWDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontunFuncDABTextNoTextScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!TunerScreenFactory.evaluateTunUpdateScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 92: {
                ((LabelCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTitleScanVisibleCondition());
                break;
            }
            case 10006: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenSiriusImageOnlyVisibleInSDARSCondition());
                ((ChoiceLabelCellWidget)hMIViewArray[1]).setVisible(!TunerScreenFactory.evaluateTunUpdateScreenTitleBandInvisibleinSDARSCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkNWDisableCondition());
                break;
            }
            case 10119: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkNWDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontunFuncDABTextWaitScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!TunerScreenFactory.evaluateTunUpdateScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 92: {
                ((LabelCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTitleScanVisibleCondition());
                break;
            }
            case 10006: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenSiriusImageOnlyVisibleInSDARSCondition());
                ((ChoiceLabelCellWidget)hMIViewArray[1]).setVisible(!TunerScreenFactory.evaluateTunUpdateScreenTitleBandInvisibleinSDARSCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkNWDisableCondition());
                break;
            }
            case 10119: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkNWDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontunFuncFMMainScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!TunerScreenFactory.evaluateTunUpdateScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 92: {
                ((LabelCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTitleScanVisibleCondition());
                break;
            }
            case 10006: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenSiriusImageOnlyVisibleInSDARSCondition());
                ((ChoiceLabelCellWidget)hMIViewArray[1]).setVisible(!TunerScreenFactory.evaluateTunUpdateScreenTitleBandInvisibleinSDARSCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkNWDisableCondition());
                break;
            }
            case 10119: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkNWDisableCondition());
                break;
            }
            case 10170: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunFuncFMMainScreenHdMuteIconVisibleCondition());
                ((ImageCellWidget)hMIViewArray[1]).setVisible(TunerScreenFactory.evaluateTunFuncFMMainScreenHdIconVisibleCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontunFuncFMTextScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!TunerScreenFactory.evaluateTunUpdateScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 92: {
                ((LabelCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTitleScanVisibleCondition());
                break;
            }
            case 10006: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenSiriusImageOnlyVisibleInSDARSCondition());
                ((ChoiceLabelCellWidget)hMIViewArray[1]).setVisible(!TunerScreenFactory.evaluateTunUpdateScreenTitleBandInvisibleinSDARSCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkNWDisableCondition());
                break;
            }
            case 10119: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkNWDisableCondition());
                break;
            }
            case 10170: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunFuncFMTextScreenHdMuteIconVisibleCondition());
                ((ImageCellWidget)hMIViewArray[1]).setVisible(TunerScreenFactory.evaluateTunFuncFMTextScreenHdIconVisibleCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontunFuncFMTextNoTextScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!TunerScreenFactory.evaluateTunUpdateScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 92: {
                ((LabelCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTitleScanVisibleCondition());
                break;
            }
            case 10006: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenSiriusImageOnlyVisibleInSDARSCondition());
                ((ChoiceLabelCellWidget)hMIViewArray[1]).setVisible(!TunerScreenFactory.evaluateTunUpdateScreenTitleBandInvisibleinSDARSCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkNWDisableCondition());
                break;
            }
            case 10119: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkNWDisableCondition());
                break;
            }
            case 10170: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunFuncFMTextNoTextScreenHdMuteIconVisibleCondition());
                ((ImageCellWidget)hMIViewArray[1]).setVisible(TunerScreenFactory.evaluateTunFuncFMTextNoTextScreenHdIconVisibleCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontunFuncFMTextWaitScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!TunerScreenFactory.evaluateTunUpdateScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 92: {
                ((LabelCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTitleScanVisibleCondition());
                break;
            }
            case 10006: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenSiriusImageOnlyVisibleInSDARSCondition());
                ((ChoiceLabelCellWidget)hMIViewArray[1]).setVisible(!TunerScreenFactory.evaluateTunUpdateScreenTitleBandInvisibleinSDARSCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkNWDisableCondition());
                break;
            }
            case 10119: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkNWDisableCondition());
                break;
            }
            case 10170: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunFuncFMTextWaitScreenHdMuteIconVisibleCondition());
                ((ImageCellWidget)hMIViewArray[1]).setVisible(TunerScreenFactory.evaluateTunFuncFMTextWaitScreenHdIconVisibleCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontunFuncSDARSMainScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!TunerScreenFactory.evaluateTunUpdateScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 92: {
                ((LabelCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTitleScanVisibleCondition());
                break;
            }
            case 10006: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenSiriusImageOnlyVisibleInSDARSCondition());
                ((ChoiceLabelCellWidget)hMIViewArray[1]).setVisible(!TunerScreenFactory.evaluateTunUpdateScreenTitleBandInvisibleinSDARSCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkNWDisableCondition());
                break;
            }
            case 10119: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkNWDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontunFuncSatInfoScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!TunerScreenFactory.evaluateTunUpdateScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 92: {
                ((LabelCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTitleScanVisibleCondition());
                break;
            }
            case 10006: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenSiriusImageOnlyVisibleInSDARSCondition());
                ((ChoiceLabelCellWidget)hMIViewArray[1]).setVisible(!TunerScreenFactory.evaluateTunUpdateScreenTitleBandInvisibleinSDARSCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkNWDisableCondition());
                break;
            }
            case 10119: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkNWDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontunFuncSatInfoNoinfoScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!TunerScreenFactory.evaluateTunUpdateScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 92: {
                ((LabelCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTitleScanVisibleCondition());
                break;
            }
            case 10006: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenSiriusImageOnlyVisibleInSDARSCondition());
                ((ChoiceLabelCellWidget)hMIViewArray[1]).setVisible(!TunerScreenFactory.evaluateTunUpdateScreenTitleBandInvisibleinSDARSCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkNWDisableCondition());
                break;
            }
            case 10119: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkNWDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontunFuncSatInfoWaitScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!TunerScreenFactory.evaluateTunUpdateScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 92: {
                ((LabelCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTitleScanVisibleCondition());
                break;
            }
            case 10006: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenSiriusImageOnlyVisibleInSDARSCondition());
                ((ChoiceLabelCellWidget)hMIViewArray[1]).setVisible(!TunerScreenFactory.evaluateTunUpdateScreenTitleBandInvisibleinSDARSCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkNWDisableCondition());
                break;
            }
            case 10119: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkNWDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontunMemConfirmScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSWDisabledCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!TunerScreenFactory.evaluateTunUpdateScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 92: {
                ((LabelCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTitleScanVisibleCondition());
                break;
            }
            case 312: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSWDisabledCondition());
                break;
            }
            case 10006: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenSiriusImageOnlyVisibleInSDARSCondition());
                ((ChoiceLabelCellWidget)hMIViewArray[1]).setVisible(!TunerScreenFactory.evaluateTunUpdateScreenTitleBandInvisibleinSDARSCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSWDisabledCondition());
                break;
            }
            case 10119: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSWDisabledCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontunMemLoadScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSWDisabledCondition());
                break;
            }
            case 48: {
                ((ActionChoiceLabelWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunMemLoadScreenMoveStationMoveStationVisibleCondition());
                ((ActionChoiceLabelWidget)hMIViewArray[1]).setVisible(TunerScreenFactory.evaluateTunMemLoadScreenSaveStationSaveStationVisibleCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!TunerScreenFactory.evaluateTunUpdateScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 92: {
                ((LabelCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTitleScanVisibleCondition());
                break;
            }
            case 312: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSWDisabledCondition());
                break;
            }
            case 10006: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenSiriusImageOnlyVisibleInSDARSCondition());
                ((ChoiceLabelCellWidget)hMIViewArray[1]).setVisible(!TunerScreenFactory.evaluateTunUpdateScreenTitleBandInvisibleinSDARSCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSWDisabledCondition());
                break;
            }
            case 10118: {
                ((ActionChoiceLabelWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunMemLoadScreenMoveStationMoveStationVisibleCondition());
                ((ActionChoiceLabelWidget)hMIViewArray[1]).setVisible(TunerScreenFactory.evaluateTunMemLoadScreenSaveStationSaveStationVisibleCondition());
                break;
            }
            case 10119: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSWDisabledCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontunMemSaveScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSWDisabledCondition());
                break;
            }
            case 48: {
                ((ActionChoiceLabelWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunMemSaveScreenMoveStationMoveStationVisibleCondition());
                ((ActionChoiceLabelWidget)hMIViewArray[1]).setVisible(TunerScreenFactory.evaluateTunMemSaveScreenSaveStationSaveStationVisibleCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!TunerScreenFactory.evaluateTunUpdateScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 92: {
                ((LabelCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTitleScanVisibleCondition());
                break;
            }
            case 312: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSWDisabledCondition());
                break;
            }
            case 10006: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenSiriusImageOnlyVisibleInSDARSCondition());
                ((ChoiceLabelCellWidget)hMIViewArray[1]).setVisible(!TunerScreenFactory.evaluateTunUpdateScreenTitleBandInvisibleinSDARSCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSWDisabledCondition());
                break;
            }
            case 10118: {
                ((ActionChoiceLabelWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunMemSaveScreenMoveStationMoveStationVisibleCondition());
                ((ActionChoiceLabelWidget)hMIViewArray[1]).setVisible(TunerScreenFactory.evaluateTunMemSaveScreenSaveStationSaveStationVisibleCondition());
                break;
            }
            case 10119: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSWDisabledCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontunSatAntennaScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!TunerScreenFactory.evaluateTunUpdateScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 92: {
                ((LabelCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTitleScanVisibleCondition());
                break;
            }
            case 10006: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSEDisableCondition());
                ((ImageCellWidget)hMIViewArray[1]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenSiriusImageOnlyVisibleInSDARSCondition());
                ((ChoiceLabelCellWidget)hMIViewArray[2]).setVisible(!TunerScreenFactory.evaluateTunUpdateScreenTitleBandInvisibleinSDARSCondition());
                break;
            }
            case 10119: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSEDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontunSatChNotSubscribedScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((MultilineLabelWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunSatChNotSubscribedScreenInfoTextHdUnitHdRadioCondition());
                ((MultilineLabelWidget)hMIViewArray[1]).setVisible(TunerScreenFactory.evaluateTunSatChNotSubscribedScreenInfoTextBasicShowOnlyInBasicCondition());
                ((MultilineLabelWidget)hMIViewArray[2]).setVisible(!TunerScreenFactory.evaluateTunSatChNotSubscribedScreenInfoTextShowNotInBasicCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!TunerScreenFactory.evaluateTunUpdateScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 92: {
                ((LabelCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTitleScanVisibleCondition());
                break;
            }
            case 10006: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSEDisableCondition());
                ((ImageCellWidget)hMIViewArray[1]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenSiriusImageOnlyVisibleInSDARSCondition());
                ((ChoiceLabelCellWidget)hMIViewArray[2]).setVisible(!TunerScreenFactory.evaluateTunUpdateScreenTitleBandInvisibleinSDARSCondition());
                break;
            }
            case 10119: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSEDisableCondition());
                break;
            }
            case 10166: {
                ((MultilineLabelWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunSatChNotSubscribedScreenInfoTextHdUnitHdRadioCondition());
                ((MultilineLabelWidget)hMIViewArray[1]).setVisible(!TunerScreenFactory.evaluateTunSatChNotSubscribedScreenInfoTextShowNotInBasicCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontunSatErrorScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!TunerScreenFactory.evaluateTunUpdateScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 92: {
                ((LabelCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTitleScanVisibleCondition());
                break;
            }
            case 10006: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSEDisableCondition());
                ((ImageCellWidget)hMIViewArray[1]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenSiriusImageOnlyVisibleInSDARSCondition());
                ((ChoiceLabelCellWidget)hMIViewArray[2]).setVisible(!TunerScreenFactory.evaluateTunUpdateScreenTitleBandInvisibleinSDARSCondition());
                break;
            }
            case 10119: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSEDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontunSatInitScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSWDisabledCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!TunerScreenFactory.evaluateTunUpdateScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 92: {
                ((LabelCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTitleScanVisibleCondition());
                break;
            }
            case 312: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSWDisabledCondition());
                break;
            }
            case 10006: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSWDisabledCondition());
                ((ImageCellWidget)hMIViewArray[1]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenSiriusImageOnlyVisibleInSDARSCondition());
                ((ChoiceLabelCellWidget)hMIViewArray[2]).setVisible(!TunerScreenFactory.evaluateTunUpdateScreenTitleBandInvisibleinSDARSCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkNWDisableCondition());
                break;
            }
            case 10119: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSWDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkNWDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontunSatNotSubscribedScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((MultilineLabelWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunSatNotSubscribedScreenInfoTextHdUnitHdRadioCondition());
                ((MultilineLabelWidget)hMIViewArray[1]).setVisible(TunerScreenFactory.evaluateTunSatNotSubscribedScreenInfoTextBasicShowOnlyInBasicCondition());
                ((MultilineLabelWidget)hMIViewArray[2]).setVisible(!TunerScreenFactory.evaluateTunSatNotSubscribedScreenInfoTextShowNotInBasicCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!TunerScreenFactory.evaluateTunUpdateScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 92: {
                ((LabelCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTitleScanVisibleCondition());
                break;
            }
            case 10006: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSEDisableCondition());
                ((ImageCellWidget)hMIViewArray[1]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenSiriusImageOnlyVisibleInSDARSCondition());
                ((ChoiceLabelCellWidget)hMIViewArray[2]).setVisible(!TunerScreenFactory.evaluateTunUpdateScreenTitleBandInvisibleinSDARSCondition());
                break;
            }
            case 10119: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSEDisableCondition());
                break;
            }
            case 10166: {
                ((MultilineLabelWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunSatNotSubscribedScreenInfoTextHdUnitHdRadioCondition());
                ((MultilineLabelWidget)hMIViewArray[1]).setVisible(!TunerScreenFactory.evaluateTunSatNotSubscribedScreenInfoTextShowNotInBasicCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontunSatUpdateChScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!TunerScreenFactory.evaluateTunUpdateScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 92: {
                ((LabelCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTitleScanVisibleCondition());
                break;
            }
            case 10006: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSEDisableCondition());
                ((ImageCellWidget)hMIViewArray[1]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenSiriusImageOnlyVisibleInSDARSCondition());
                ((ChoiceLabelCellWidget)hMIViewArray[2]).setVisible(!TunerScreenFactory.evaluateTunUpdateScreenTitleBandInvisibleinSDARSCondition());
                break;
            }
            case 10119: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSEDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontunSatUpdateSubscrScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!TunerScreenFactory.evaluateTunUpdateScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 92: {
                ((LabelCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTitleScanVisibleCondition());
                break;
            }
            case 10006: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSEDisableCondition());
                ((ImageCellWidget)hMIViewArray[1]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenSiriusImageOnlyVisibleInSDARSCondition());
                ((ChoiceLabelCellWidget)hMIViewArray[2]).setVisible(!TunerScreenFactory.evaluateTunUpdateScreenTitleBandInvisibleinSDARSCondition());
                break;
            }
            case 10119: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSEDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontunSatUpdateSubscr2Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!TunerScreenFactory.evaluateTunUpdateScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 92: {
                ((LabelCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTitleScanVisibleCondition());
                break;
            }
            case 10006: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSEDisableCondition());
                ((ImageCellWidget)hMIViewArray[1]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenSiriusImageOnlyVisibleInSDARSCondition());
                ((ChoiceLabelCellWidget)hMIViewArray[2]).setVisible(!TunerScreenFactory.evaluateTunUpdateScreenTitleBandInvisibleinSDARSCondition());
                break;
            }
            case 10119: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSEDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontunSelectDABStationScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSWDisabledCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!TunerScreenFactory.evaluateTunUpdateScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 92: {
                ((LabelCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTitleScanVisibleCondition());
                break;
            }
            case 312: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSWDisabledCondition());
                break;
            }
            case 10006: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenSiriusImageOnlyVisibleInSDARSCondition());
                ((ChoiceLabelCellWidget)hMIViewArray[1]).setVisible(!TunerScreenFactory.evaluateTunUpdateScreenTitleBandInvisibleinSDARSCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSWDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkNWDisableCondition());
                break;
            }
            case 10119: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSWDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkNWDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontunSelectFMScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSWDisabledCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!TunerScreenFactory.evaluateTunUpdateScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 92: {
                ((LabelCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTitleScanVisibleCondition());
                break;
            }
            case 312: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSWDisabledCondition());
                break;
            }
            case 10006: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenSiriusImageOnlyVisibleInSDARSCondition());
                ((ChoiceLabelCellWidget)hMIViewArray[1]).setVisible(!TunerScreenFactory.evaluateTunUpdateScreenTitleBandInvisibleinSDARSCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSWDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkNWDisableCondition());
                break;
            }
            case 10119: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSWDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkNWDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontunSelectLWScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSWDisabledCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!TunerScreenFactory.evaluateTunUpdateScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 92: {
                ((LabelCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTitleScanVisibleCondition());
                break;
            }
            case 312: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSWDisabledCondition());
                break;
            }
            case 10002: {
                ((ActionWidget)hMIViewArray[0]).setVisible(!TunerScreenFactory.evaluateTunSelectLWScreenUpdateAmdoubletunerCondition());
                break;
            }
            case 10006: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenSiriusImageOnlyVisibleInSDARSCondition());
                ((ChoiceLabelCellWidget)hMIViewArray[1]).setVisible(!TunerScreenFactory.evaluateTunUpdateScreenTitleBandInvisibleinSDARSCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSWDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkNWDisableCondition());
                break;
            }
            case 10117: {
                ((ActionWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunSelectLWScreenScanningBandVisible522Condition());
                break;
            }
            case 10119: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSWDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkNWDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontunSelectMWScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSWDisabledCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!TunerScreenFactory.evaluateTunUpdateScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 92: {
                ((LabelCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTitleScanVisibleCondition());
                break;
            }
            case 312: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSWDisabledCondition());
                break;
            }
            case 10002: {
                ((ActionWidget)hMIViewArray[0]).setVisible(!TunerScreenFactory.evaluateTunSelectMWScreenUpdateInvisible16Condition());
                break;
            }
            case 10006: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenSiriusImageOnlyVisibleInSDARSCondition());
                ((ChoiceLabelCellWidget)hMIViewArray[1]).setVisible(!TunerScreenFactory.evaluateTunUpdateScreenTitleBandInvisibleinSDARSCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSWDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkNWDisableCondition());
                break;
            }
            case 10117: {
                ((ActionWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunSelectMWScreenScanningBandVisible5Condition());
                break;
            }
            case 10119: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSWDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkNWDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontunSelectSDARSScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSWDisabledCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!TunerScreenFactory.evaluateTunUpdateScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 92: {
                ((LabelCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTitleScanVisibleCondition());
                break;
            }
            case 312: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSWDisabledCondition());
                break;
            }
            case 10006: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenSiriusImageOnlyVisibleInSDARSCondition());
                ((ChoiceLabelCellWidget)hMIViewArray[1]).setVisible(!TunerScreenFactory.evaluateTunUpdateScreenTitleBandInvisibleinSDARSCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSWDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkNWDisableCondition());
                break;
            }
            case 10119: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSWDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkNWDisableCondition());
                break;
            }
            case 10162: {
                ((SubmenuWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunSelectSDARSScreenOverviewDeactivateCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontunSelectSWScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSWDisabledCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!TunerScreenFactory.evaluateTunUpdateScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 92: {
                ((LabelCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTitleScanVisibleCondition());
                break;
            }
            case 312: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSWDisabledCondition());
                break;
            }
            case 10002: {
                ((ActionWidget)hMIViewArray[0]).setVisible(!TunerScreenFactory.evaluateTunSelectSWScreenUpdateAmdoubletunerCondition());
                break;
            }
            case 10006: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenSiriusImageOnlyVisibleInSDARSCondition());
                ((ChoiceLabelCellWidget)hMIViewArray[1]).setVisible(!TunerScreenFactory.evaluateTunUpdateScreenTitleBandInvisibleinSDARSCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSWDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkNWDisableCondition());
                break;
            }
            case 10117: {
                ((ActionWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunSelectSWScreenScanningBandVisible523Condition());
                break;
            }
            case 10119: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSWDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkNWDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontunSelectSatCategoryOverScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSWDisabledCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!TunerScreenFactory.evaluateTunUpdateScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 92: {
                ((LabelCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTitleScanVisibleCondition());
                break;
            }
            case 312: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSWDisabledCondition());
                break;
            }
            case 10006: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSWDisabledCondition());
                ((ImageCellWidget)hMIViewArray[1]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenSiriusImageOnlyVisibleInSDARSCondition());
                ((ChoiceLabelCellWidget)hMIViewArray[2]).setVisible(!TunerScreenFactory.evaluateTunUpdateScreenTitleBandInvisibleinSDARSCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkNWDisableCondition());
                break;
            }
            case 10119: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSWDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkNWDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontunSelectSatSerialnumberScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSWDisabledCondition());
                ((MultilineLabelWidget)hMIViewArray[1]).setVisible(TunerScreenFactory.evaluateTunSelectSatSerialnumberScreenInfoTextBasicHUTypeBasicCondition());
                ((MultilineLabelWidget)hMIViewArray[2]).setVisible(!TunerScreenFactory.evaluateTunSelectSatSerialnumberScreenInfoTextHUTypeBasicCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!TunerScreenFactory.evaluateTunUpdateScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 92: {
                ((LabelCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTitleScanVisibleCondition());
                break;
            }
            case 312: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSWDisabledCondition());
                break;
            }
            case 10006: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSWDisabledCondition());
                ((ImageCellWidget)hMIViewArray[1]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenSiriusImageOnlyVisibleInSDARSCondition());
                ((ChoiceLabelCellWidget)hMIViewArray[2]).setVisible(!TunerScreenFactory.evaluateTunUpdateScreenTitleBandInvisibleinSDARSCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkNWDisableCondition());
                break;
            }
            case 10119: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSWDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkNWDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontunSelectTempScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSWDisabledCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!TunerScreenFactory.evaluateTunUpdateScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 92: {
                ((LabelCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTitleScanVisibleCondition());
                break;
            }
            case 312: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSWDisabledCondition());
                break;
            }
            case 10006: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenSiriusImageOnlyVisibleInSDARSCondition());
                ((ChoiceLabelCellWidget)hMIViewArray[1]).setVisible(!TunerScreenFactory.evaluateTunUpdateScreenTitleBandInvisibleinSDARSCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSWDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkNWDisableCondition());
                break;
            }
            case 10119: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSWDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkNWDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontunSetupAMScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunSetupFMScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(TunerScreenFactory.evaluateTunSetupFMScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((RotaryActionWidget)hMIViewArray[2]).setVisible(!TunerScreenFactory.evaluateTunSetupAMScreenTunerVolumeHUVariantNARCondition());
                ((ComboBoxWidget)hMIViewArray[3]).setVisible(!TunerScreenFactory.evaluateTunSetupAMScreenTaOnHUVariantNARCondition());
                ((ComboBoxWidget)hMIViewArray[4]).setVisible(TunerScreenFactory.evaluateTunSetupAMScreenHdStationInformationVisibleInNARCondition());
                ((ComboBoxWidget)hMIViewArray[5]).setVisible(TunerScreenFactory.evaluateTunSetupAMScreenHdRadioVisibleInNARCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(TunerScreenFactory.evaluateTunSetupFMScreenSkNEAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(TunerScreenFactory.evaluateTunSetupFMScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(TunerScreenFactory.evaluateTunSetupFMScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!TunerScreenFactory.evaluateTunSetupFMScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!TunerScreenFactory.evaluateTunSetupFMScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!TunerScreenFactory.evaluateTunSetupFMScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 10006: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunSetupFMScreenSiriusImageOnlyVisibleInSDARSCondition());
                break;
            }
            case 10019: {
                ((ComboBoxWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunSetupAMScreenAnnouncementDABAvailableORNoNARCondition());
                break;
            }
            case 10154: {
                ((ComboBoxWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunSetupAMScreenAnnouncementDABAvailableORNoNARCondition());
                break;
            }
            case 10166: {
                ((ComboBoxWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunSetupAMScreenHdStationInformationVisibleInNARCondition());
                ((ComboBoxWidget)hMIViewArray[1]).setVisible(TunerScreenFactory.evaluateTunSetupAMScreenHdRadioVisibleInNARCondition());
                break;
            }
            case 10167: {
                ((ComboBoxWidget)hMIViewArray[0]).setEnabled(!TunerScreenFactory.evaluateTunSetupAMScreenHdStationInformationDisabledCondition());
                break;
            }
            case 100022: {
                ((RotaryActionWidget)hMIViewArray[0]).setVisible(!TunerScreenFactory.evaluateTunSetupAMScreenEntertainmentInvisibleCondition());
                ((RotaryActionWidget)hMIViewArray[1]).setEnabled(!TunerScreenFactory.evaluateTunSetupAMScreenEntertainmentEnabledCondition());
                break;
            }
            case 100025: {
                ((RotaryActionWidget)hMIViewArray[0]).setEnabled(!TunerScreenFactory.evaluateTunSetupAMScreenTunerVolumeDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontunSetupAnnFilterScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunSetupFMScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(TunerScreenFactory.evaluateTunSetupFMScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(TunerScreenFactory.evaluateTunSetupFMScreenSkNEAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(TunerScreenFactory.evaluateTunSetupFMScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(TunerScreenFactory.evaluateTunSetupFMScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!TunerScreenFactory.evaluateTunSetupFMScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!TunerScreenFactory.evaluateTunSetupFMScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!TunerScreenFactory.evaluateTunSetupFMScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 10006: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunSetupFMScreenSiriusImageOnlyVisibleInSDARSCondition());
                break;
            }
            case 10127: {
                ((ListWidget)hMIViewArray[0]).setEnabled(!TunerScreenFactory.evaluateTunSetupAnnFilterScreenFilterListFilterListdeactivatedCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontunSetupDABScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunSetupFMScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(TunerScreenFactory.evaluateTunSetupFMScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(TunerScreenFactory.evaluateTunSetupFMScreenSkNEAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(TunerScreenFactory.evaluateTunSetupFMScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(TunerScreenFactory.evaluateTunSetupFMScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!TunerScreenFactory.evaluateTunSetupFMScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!TunerScreenFactory.evaluateTunSetupFMScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!TunerScreenFactory.evaluateTunSetupFMScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 10006: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunSetupFMScreenSiriusImageOnlyVisibleInSDARSCondition());
                break;
            }
            case 10154: {
                ((ComboBoxWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunSetupDABScreenAnnouncementSop2featureCondition());
                break;
            }
            case 100022: {
                ((RotaryActionWidget)hMIViewArray[0]).setVisible(!TunerScreenFactory.evaluateTunSetupDABScreenEntertainmentInvisibleCondition());
                ((RotaryActionWidget)hMIViewArray[1]).setEnabled(!TunerScreenFactory.evaluateTunSetupDABScreenEntertainmentDisabledCondition());
                break;
            }
            case 100025: {
                ((RotaryActionWidget)hMIViewArray[0]).setEnabled(!TunerScreenFactory.evaluateTunSetupDABScreenTunerVolumeDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontunSetupEntabsScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunSetupFMScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(TunerScreenFactory.evaluateTunSetupFMScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(TunerScreenFactory.evaluateTunSetupFMScreenSkNEAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(TunerScreenFactory.evaluateTunSetupFMScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(TunerScreenFactory.evaluateTunSetupFMScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!TunerScreenFactory.evaluateTunSetupFMScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!TunerScreenFactory.evaluateTunSetupFMScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!TunerScreenFactory.evaluateTunSetupFMScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 10006: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunSetupFMScreenSiriusImageOnlyVisibleInSDARSCondition());
                break;
            }
            case 100022: {
                ((RotaryWidgetEvolution)hMIViewArray[0]).setEnabled(!TunerScreenFactory.evaluateTunSetupEntabsScreenRotaryDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontunSetupFMScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunSetupFMScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(TunerScreenFactory.evaluateTunSetupFMScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((ComboBoxWidget)hMIViewArray[2]).setVisible(!TunerScreenFactory.evaluateTunSetupFMScreenStationSortHUVariantNARCondition());
                ((ComboBoxWidget)hMIViewArray[3]).setVisible(TunerScreenFactory.evaluateTunSetupFMScreenStationNameNARHUVariantNARCondition());
                ((ComboBoxWidget)hMIViewArray[4]).setVisible(!TunerScreenFactory.evaluateTunSetupFMScreenStationNameHuregionnarCondition());
                ((CheckBoxWidget)hMIViewArray[5]).setVisible(!TunerScreenFactory.evaluateTunSetupFMScreenLocalStationsHUVariantNARCondition());
                ((ComboBoxWidget)hMIViewArray[6]).setVisible(!TunerScreenFactory.evaluateTunSetupFMScreenStationTraceHUVariantNARCondition());
                ((RotaryActionWidget)hMIViewArray[7]).setVisible(!TunerScreenFactory.evaluateTunSetupFMScreenTunerVolumeHUVariantNARCondition());
                ((ComboBoxWidget)hMIViewArray[8]).setVisible(!TunerScreenFactory.evaluateTunSetupFMScreenTaOnHUVariantNARCondition());
                ((ComboBoxWidget)hMIViewArray[9]).setVisible(TunerScreenFactory.evaluateTunSetupFMScreenHdStationInformationVisibleInNARCondition());
                ((ComboBoxWidget)hMIViewArray[10]).setVisible(TunerScreenFactory.evaluateTunSetupFMScreenHdRadioVisibleInNARCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(TunerScreenFactory.evaluateTunSetupFMScreenSkNEAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(TunerScreenFactory.evaluateTunSetupFMScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(TunerScreenFactory.evaluateTunSetupFMScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!TunerScreenFactory.evaluateTunSetupFMScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!TunerScreenFactory.evaluateTunSetupFMScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!TunerScreenFactory.evaluateTunSetupFMScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 10006: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunSetupFMScreenSiriusImageOnlyVisibleInSDARSCondition());
                break;
            }
            case 10019: {
                ((ComboBoxWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunSetupFMScreenAnnouncementDABAvailableORNARCondition());
                break;
            }
            case 10154: {
                ((ComboBoxWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunSetupFMScreenAnnouncementDABAvailableORNARCondition());
                break;
            }
            case 10166: {
                ((ComboBoxWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunSetupFMScreenHdStationInformationVisibleInNARCondition());
                ((ComboBoxWidget)hMIViewArray[1]).setVisible(TunerScreenFactory.evaluateTunSetupFMScreenHdRadioVisibleInNARCondition());
                break;
            }
            case 10167: {
                ((ComboBoxWidget)hMIViewArray[0]).setEnabled(!TunerScreenFactory.evaluateTunSetupFMScreenHdStationInformationDisabledCondition());
                break;
            }
            case 100022: {
                ((RotaryActionWidget)hMIViewArray[0]).setVisible(!TunerScreenFactory.evaluateTunSetupFMScreenEntertainmentInvisibleCondition());
                ((RotaryActionWidget)hMIViewArray[1]).setEnabled(!TunerScreenFactory.evaluateTunSetupFMScreenEntertainmentDisableCondition());
                break;
            }
            case 100025: {
                ((RotaryActionWidget)hMIViewArray[0]).setEnabled(!TunerScreenFactory.evaluateTunSetupFMScreenTunerVolumeDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontunSetupMemoryConfirmScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunSetupFMScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(TunerScreenFactory.evaluateTunSetupFMScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(TunerScreenFactory.evaluateTunSetupFMScreenSkNEAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(TunerScreenFactory.evaluateTunSetupFMScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(TunerScreenFactory.evaluateTunSetupFMScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!TunerScreenFactory.evaluateTunSetupFMScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!TunerScreenFactory.evaluateTunSetupFMScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!TunerScreenFactory.evaluateTunSetupFMScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 10006: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunSetupFMScreenSiriusImageOnlyVisibleInSDARSCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontunSetupMemoryListScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunSetupFMScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(TunerScreenFactory.evaluateTunSetupFMScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(TunerScreenFactory.evaluateTunSetupFMScreenSkNEAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(TunerScreenFactory.evaluateTunSetupFMScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(TunerScreenFactory.evaluateTunSetupFMScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!TunerScreenFactory.evaluateTunSetupFMScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!TunerScreenFactory.evaluateTunSetupFMScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!TunerScreenFactory.evaluateTunSetupFMScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 10006: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunSetupFMScreenSiriusImageOnlyVisibleInSDARSCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontunSetupMemorySelectScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunSetupFMScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(TunerScreenFactory.evaluateTunSetupFMScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(TunerScreenFactory.evaluateTunSetupFMScreenSkNEAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(TunerScreenFactory.evaluateTunSetupFMScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(TunerScreenFactory.evaluateTunSetupFMScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!TunerScreenFactory.evaluateTunSetupFMScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!TunerScreenFactory.evaluateTunSetupFMScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!TunerScreenFactory.evaluateTunSetupFMScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 10006: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunSetupFMScreenSiriusImageOnlyVisibleInSDARSCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontunSetupSDARCategoryScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunSetupFMScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(TunerScreenFactory.evaluateTunSetupFMScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(TunerScreenFactory.evaluateTunSetupFMScreenSkNEAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(TunerScreenFactory.evaluateTunSetupFMScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(TunerScreenFactory.evaluateTunSetupFMScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!TunerScreenFactory.evaluateTunSetupFMScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!TunerScreenFactory.evaluateTunSetupFMScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!TunerScreenFactory.evaluateTunSetupFMScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 10006: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunSetupFMScreenSiriusImageOnlyVisibleInSDARSCondition());
                break;
            }
            case 10163: {
                ((CheckBoxWidget)hMIViewArray[0]).setEnabled(!TunerScreenFactory.evaluateTunSetupSDARCategoryScreenDeactivateFilterDisabledCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontunSetupSDARDisplayScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunSetupFMScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(TunerScreenFactory.evaluateTunSetupFMScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(TunerScreenFactory.evaluateTunSetupFMScreenSkNEAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(TunerScreenFactory.evaluateTunSetupFMScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(TunerScreenFactory.evaluateTunSetupFMScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!TunerScreenFactory.evaluateTunSetupFMScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!TunerScreenFactory.evaluateTunSetupFMScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!TunerScreenFactory.evaluateTunSetupFMScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 10006: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunSetupFMScreenSiriusImageOnlyVisibleInSDARSCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontunSetupSDARMainScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunSetupFMScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(TunerScreenFactory.evaluateTunSetupFMScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(TunerScreenFactory.evaluateTunSetupFMScreenSkNEAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(TunerScreenFactory.evaluateTunSetupFMScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(TunerScreenFactory.evaluateTunSetupFMScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!TunerScreenFactory.evaluateTunSetupFMScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!TunerScreenFactory.evaluateTunSetupFMScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!TunerScreenFactory.evaluateTunSetupFMScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 10006: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunSetupFMScreenSiriusImageOnlyVisibleInSDARSCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontunSetupSDARSerialnumberScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunSetupFMScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(TunerScreenFactory.evaluateTunSetupFMScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((MultilineLabelWidget)hMIViewArray[2]).setVisible(TunerScreenFactory.evaluateTunSetupSDARSerialnumberScreenInfoTextHdUnitHdRadioCondition());
                ((MultilineLabelWidget)hMIViewArray[3]).setVisible(TunerScreenFactory.evaluateTunSetupSDARSerialnumberScreenInfoTextBasicHUTypeBasicCondition());
                ((MultilineLabelWidget)hMIViewArray[4]).setVisible(!TunerScreenFactory.evaluateTunSetupSDARSerialnumberScreenInfoTextHUTypeBasicCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(TunerScreenFactory.evaluateTunSetupFMScreenSkNEAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(TunerScreenFactory.evaluateTunSetupFMScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(TunerScreenFactory.evaluateTunSetupFMScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!TunerScreenFactory.evaluateTunSetupFMScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!TunerScreenFactory.evaluateTunSetupFMScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!TunerScreenFactory.evaluateTunSetupFMScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 10006: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunSetupFMScreenSiriusImageOnlyVisibleInSDARSCondition());
                break;
            }
            case 10166: {
                ((MultilineLabelWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunSetupSDARSerialnumberScreenInfoTextHdUnitHdRadioCondition());
                ((MultilineLabelWidget)hMIViewArray[1]).setVisible(!TunerScreenFactory.evaluateTunSetupSDARSerialnumberScreenInfoTextHUTypeBasicCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontunSetupVolumeScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunSetupFMScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(TunerScreenFactory.evaluateTunSetupFMScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(TunerScreenFactory.evaluateTunSetupFMScreenSkNEAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(TunerScreenFactory.evaluateTunSetupFMScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(TunerScreenFactory.evaluateTunSetupFMScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!TunerScreenFactory.evaluateTunSetupFMScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!TunerScreenFactory.evaluateTunSetupFMScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!TunerScreenFactory.evaluateTunSetupFMScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 10006: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunSetupFMScreenSiriusImageOnlyVisibleInSDARSCondition());
                break;
            }
            case 100025: {
                ((RotaryWidgetEvolution)hMIViewArray[0]).setEnabled(!TunerScreenFactory.evaluateTunSetupVolumeScreenRotaryDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontunUpdateScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSWDisabledCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!TunerScreenFactory.evaluateTunUpdateScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (TunerScreenFactory.evaluateTunUpdateScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 92: {
                ((LabelCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenTitleScanVisibleCondition());
                break;
            }
            case 312: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSWDisabledCondition());
                break;
            }
            case 10006: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(TunerScreenFactory.evaluateTunUpdateScreenSiriusImageOnlyVisibleInSDARSCondition());
                ((ChoiceLabelCellWidget)hMIViewArray[1]).setVisible(!TunerScreenFactory.evaluateTunUpdateScreenTitleBandInvisibleinSDARSCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSWDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkNWDisableCondition());
                break;
            }
            case 10119: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkSWDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!TunerScreenFactory.evaluateTunUpdateScreenSkNWDisableCondition());
                break;
            }
            default:
        }
    }

    static {
        refWidgets = new AbstractWidget[35];
    }
}

