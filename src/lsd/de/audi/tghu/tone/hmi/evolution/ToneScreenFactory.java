/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.tone.hmi.evolution;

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
import de.audi.tghu.hmi.view.ChoiceImageCellWidget;
import de.audi.tghu.hmi.view.ChoiceLabelCellWidget;
import de.audi.tghu.hmi.view.ChoiceLabelWidget;
import de.audi.tghu.hmi.view.ClockCellWidget;
import de.audi.tghu.hmi.view.ComboBoxWidget;
import de.audi.tghu.hmi.view.ContainerCellWidget;
import de.audi.tghu.hmi.view.FontLoader;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.ImageCellWidget;
import de.audi.tghu.hmi.view.LabelCellWidget;
import de.audi.tghu.hmi.view.LabelWidget;
import de.audi.tghu.hmi.view.RotaryActionWidget;
import de.audi.tghu.hmi.view.ScreenWidget;
import de.audi.tghu.hmi.view.SubmenuWidget;
import de.audi.tghu.hmi.view.TemperatureCellWidget;
import de.audi.tghu.hmi.view.evolution.CommonWidgetTemplatesEvolution;
import de.audi.tghu.hmi.view.evolution.RotaryWidgetEvolution;
import de.audi.tghu.hmi.view.evolution.SoftKeyWidgetEvolution;
import de.audi.tghu.hmi.view.evolution.StatusBarWidgetEvolution;
import de.audi.tghu.tone.hmi.evolution.FontFactory;
import de.audi.tghu.tone.hmi.evolution.ToneScreenBag1;
import fi.hybrid.a2dg.SolidPaint;
import java.util.NoSuchElementException;

public class ToneScreenFactory
extends AbstractScreenFactory {
    static SolidPaint[] paints = new SolidPaint[8];
    static SolidPaint[][] paintArrays = new SolidPaint[7][];
    private static HMIService hmiService;
    private static final int SIZE = 26;
    public static AbstractWidget[] refWidgets;
    private static final int MODULE_ID = 10;
    private static ToneScreenFactory screenFactory;

    private static SolidPaint getPaint(int n) {
        if (paints[n] != null) {
            return paints[n];
        }
        switch (n) {
            case 0: {
                ToneScreenFactory.paints[0] = new SolidPaint(-16777216);
                break;
            }
            case 1: {
                ToneScreenFactory.paints[1] = new SolidPaint(-37376);
                break;
            }
            case 2: {
                ToneScreenFactory.paints[2] = new SolidPaint(-8355712);
                break;
            }
            case 3: {
                ToneScreenFactory.paints[3] = new SolidPaint(-1);
                break;
            }
            case 4: {
                ToneScreenFactory.paints[4] = new SolidPaint(-65536);
                break;
            }
            case 5: {
                ToneScreenFactory.paints[5] = new SolidPaint(-5603231);
                break;
            }
            case 6: {
                ToneScreenFactory.paints[6] = new SolidPaint(-11513776);
                break;
            }
            case 7: {
                ToneScreenFactory.paints[7] = new SolidPaint(-6068120);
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
                ToneScreenFactory.paintArrays[0] = new SolidPaint[]{ToneScreenFactory.getPaint(0), ToneScreenFactory.getPaint(1), ToneScreenFactory.getPaint(2), ToneScreenFactory.getPaint(3), ToneScreenFactory.getPaint(0), ToneScreenFactory.getPaint(4), ToneScreenFactory.getPaint(2), ToneScreenFactory.getPaint(3)};
                break;
            }
            case 1: {
                ToneScreenFactory.paintArrays[1] = new SolidPaint[]{ToneScreenFactory.getPaint(0), ToneScreenFactory.getPaint(5), ToneScreenFactory.getPaint(6), ToneScreenFactory.getPaint(1), ToneScreenFactory.getPaint(0), ToneScreenFactory.getPaint(7), ToneScreenFactory.getPaint(6), ToneScreenFactory.getPaint(4)};
                break;
            }
            case 2: {
                ToneScreenFactory.paintArrays[2] = new SolidPaint[]{ToneScreenFactory.getPaint(0), ToneScreenFactory.getPaint(5), ToneScreenFactory.getPaint(2), ToneScreenFactory.getPaint(3)};
                break;
            }
            case 3: {
                ToneScreenFactory.paintArrays[3] = new SolidPaint[]{ToneScreenFactory.getPaint(0), ToneScreenFactory.getPaint(0), ToneScreenFactory.getPaint(2), ToneScreenFactory.getPaint(3)};
                break;
            }
            case 4: {
                ToneScreenFactory.paintArrays[4] = new SolidPaint[]{ToneScreenFactory.getPaint(0), ToneScreenFactory.getPaint(1), ToneScreenFactory.getPaint(2), ToneScreenFactory.getPaint(3)};
                break;
            }
            case 5: {
                ToneScreenFactory.paintArrays[5] = new SolidPaint[]{ToneScreenFactory.getPaint(0), ToneScreenFactory.getPaint(5), ToneScreenFactory.getPaint(5), ToneScreenFactory.getPaint(5), ToneScreenFactory.getPaint(7), ToneScreenFactory.getPaint(7), ToneScreenFactory.getPaint(7), ToneScreenFactory.getPaint(7)};
                break;
            }
            case 6: {
                ToneScreenFactory.paintArrays[6] = new SolidPaint[]{ToneScreenFactory.getPaint(0), ToneScreenFactory.getPaint(5), ToneScreenFactory.getPaint(2), ToneScreenFactory.getPaint(5), ToneScreenFactory.getPaint(7), ToneScreenFactory.getPaint(7), ToneScreenFactory.getPaint(7), ToneScreenFactory.getPaint(7)};
                break;
            }
            default: {
                Framework.getLogChannel("ScreenFactory").log(10000, "Invalid paint array id " + n + ".");
            }
        }
        return paintArrays[n];
    }

    private ToneScreenFactory() {
        super(10, 26);
    }

    public static ToneScreenFactory getInstance() {
        if (screenFactory == null) {
            screenFactory = new ToneScreenFactory();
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
        return "HMIToneEvolution";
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
            case 100001: {
                return ToneScreenBag1.toneMain(this);
            }
            case 100002: {
                return ToneScreenBag1.toneBal(this);
            }
            case 100003: {
                return ToneScreenBag1.toneFad(this);
            }
            case 100004: {
                return ToneScreenBag1.toneTreb(this);
            }
            case 100005: {
                return ToneScreenBag1.toneBass(this);
            }
            case 100006: {
                return ToneScreenBag1.tonePremiumDSP(this);
            }
            case 100007: {
                return ToneScreenBag1.toneSuperDSP(this);
            }
            case 100008: {
                return ToneScreenBag1.toneHarmanDSP(this);
            }
            case 100009: {
                return ToneScreenBag1.toneSub(this);
            }
            case 100010: {
                return ToneScreenBag1.toneVolMain(this);
            }
            case 100012: {
                return ToneScreenBag1.toneDSPLevelling(this);
            }
            case 100013: {
                return ToneScreenBag1.toneDSPSurround(this);
            }
            case 100014: {
                return ToneScreenBag1.toneVolTP(this);
            }
            case 100015: {
                return ToneScreenBag1.toneVolDec(this);
            }
            case 100016: {
                return ToneScreenBag1.toneVolSDS(this);
            }
            case 100017: {
                return ToneScreenBag1.toneVolTel(this);
            }
            case 100018: {
                return ToneScreenBag1.toneVolNav(this);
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
                ChoiceLabelWidget choiceLabelWidget = new ChoiceLabelWidget(11, 4, 208, 50);
                choiceLabelWidget.setContent(new int[]{107012, 107013, 107014, 107013, 107012});
                choiceLabelWidget.setAlignment(1, 5);
                choiceLabelWidget.setPaints(ToneScreenFactory.getPaintArray(1));
                choiceLabelWidget.setModelID(303);
                choiceLabelWidget.setChainedAction(9, 1025);
                choiceLabelWidget.setDepth(0);
                ToneScreenFactory.refWidgets[1] = choiceLabelWidget;
                SoftKeyWidgetEvolution softKeyWidgetEvolution = new SoftKeyWidgetEvolution(0, 45, 158, 195);
                softKeyWidgetEvolution.setMulticolorBitmaps(new int[][]{{-1, 8141, 8142, -1, 8143, -1, 8144, 8017, -1, 8145}, {-1, 8146, 8147, -1, 8148, -1, 8149, 8017, -1, 8150}});
                softKeyWidgetEvolution.setListenEvent(9);
                softKeyWidgetEvolution.setEvent(131);
                softKeyWidgetEvolution.add(choiceLabelWidget);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 2: {
                ChoiceLabelWidget choiceLabelWidget = new ChoiceLabelWidget(11, 419, 208, 50);
                choiceLabelWidget.setContent(new int[]{107015, 107016, 107017, 107017, 107018});
                choiceLabelWidget.setAlignment(1, 5);
                choiceLabelWidget.setPaints(ToneScreenFactory.getPaintArray(1));
                choiceLabelWidget.setModelID(303);
                choiceLabelWidget.setChainedAction(9, 1025);
                choiceLabelWidget.setDepth(0);
                ToneScreenFactory.refWidgets[3] = choiceLabelWidget;
                SoftKeyWidgetEvolution softKeyWidgetEvolution = new SoftKeyWidgetEvolution(0, 240, 157, 204);
                softKeyWidgetEvolution.setMulticolorBitmaps(new int[][]{{-1, 8151, 8152, -1, 8153, -1, 8154, 8023, -1, 8155}, {-1, 8156, 8157, -1, 8158, -1, 8159, 8023, -1, 8160}});
                softKeyWidgetEvolution.setListenEvent(10);
                softKeyWidgetEvolution.setEvent(133);
                softKeyWidgetEvolution.add(choiceLabelWidget);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 4: {
                LabelWidget labelWidget = CommonWidgetTemplatesEvolution.createEvolutionSKSELabel(107019, ToneScreenFactory.getPaintArray(1));
                SoftKeyWidgetEvolution softKeyWidgetEvolution = new SoftKeyWidgetEvolution(643, 240, 157, 204);
                softKeyWidgetEvolution.setMulticolorBitmaps(new int[][]{{-1, 8161, 8162, -1, 8163, -1, 8164, 8029, -1, 8165}, {-1, 8166, 8167, -1, 8168, -1, 8169, 8029, -1, 8170}});
                softKeyWidgetEvolution.setListenEvent(12);
                softKeyWidgetEvolution.setEvent(134);
                softKeyWidgetEvolution.add(labelWidget);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 5: {
                ChoiceLabelWidget choiceLabelWidget = new ChoiceLabelWidget(581, 4, 208, 50);
                choiceLabelWidget.setContent(new int[]{107020, 107021, 107022, 107022, 107022});
                choiceLabelWidget.setAlignment(3, 5);
                choiceLabelWidget.setPaints(ToneScreenFactory.getPaintArray(1));
                choiceLabelWidget.setModelID(303);
                choiceLabelWidget.setDepth(0);
                ToneScreenFactory.refWidgets[6] = choiceLabelWidget;
                SoftKeyWidgetEvolution softKeyWidgetEvolution = new SoftKeyWidgetEvolution(642, 45, 158, 195);
                softKeyWidgetEvolution.setMulticolorBitmaps(new int[][]{{-1, 8171, 8172, -1, 8173, -1, 8174, 8035, -1, 8175}, {-1, 8176, 8177, 8178, 8179, -1, 8180, 8035, -1, 8181}});
                softKeyWidgetEvolution.setListenEvent(11);
                softKeyWidgetEvolution.setEvent(132);
                softKeyWidgetEvolution.add(choiceLabelWidget);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 7: {
                ClockCellWidget clockCellWidget = new ClockCellWidget();
                clockCellWidget.setBitmaps(new int[]{8183, 8184});
                clockCellWidget.setAlignment(2, 0, 0, -1);
                clockCellWidget.setModelID(10);
                ToneScreenFactory.refWidgets[8] = clockCellWidget;
                ChoiceImageCellWidget choiceImageCellWidget = new ChoiceImageCellWidget();
                choiceImageCellWidget.setBitmaps(new int[]{8041, 8185, 8186, 8187, 8188, 8189, 8190});
                choiceImageCellWidget.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget.setModelID(30235);
                ToneScreenFactory.refWidgets[9] = choiceImageCellWidget;
                ChoiceImageCellWidget choiceImageCellWidget2 = new ChoiceImageCellWidget();
                choiceImageCellWidget2.setBitmaps(new int[]{8041, 8191, 8192, 8193, 8194, 8195, 8196});
                choiceImageCellWidget2.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget2.setModelID(110072);
                ToneScreenFactory.refWidgets[10] = choiceImageCellWidget2;
                ChoiceImageCellWidget choiceImageCellWidget3 = new ChoiceImageCellWidget();
                choiceImageCellWidget3.setBitmaps(new int[]{8041, 8197, 8198});
                choiceImageCellWidget3.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget3.setModelID(30262);
                ToneScreenFactory.refWidgets[11] = choiceImageCellWidget3;
                ChoiceImageCellWidget choiceImageCellWidget4 = new ChoiceImageCellWidget();
                choiceImageCellWidget4.setBitmaps(new int[]{8041, 8199});
                choiceImageCellWidget4.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget4.setModelID(30181);
                ToneScreenFactory.refWidgets[12] = choiceImageCellWidget4;
                ChoiceImageCellWidget choiceImageCellWidget5 = new ChoiceImageCellWidget();
                choiceImageCellWidget5.setBitmaps(new int[]{8041, 8200, 8201, 8202, 8203});
                choiceImageCellWidget5.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget5.setModelID(30208);
                ToneScreenFactory.refWidgets[13] = choiceImageCellWidget5;
                ChoiceImageCellWidget choiceImageCellWidget6 = new ChoiceImageCellWidget();
                choiceImageCellWidget6.setBitmaps(new int[]{8041, 8204, 8205});
                choiceImageCellWidget6.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget6.setModelID(30291);
                ToneScreenFactory.refWidgets[14] = choiceImageCellWidget6;
                ChoiceImageCellWidget choiceImageCellWidget7 = new ChoiceImageCellWidget();
                choiceImageCellWidget7.setBitmaps(new int[]{8041, 8206});
                choiceImageCellWidget7.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget7.setModelID(100017);
                ToneScreenFactory.refWidgets[15] = choiceImageCellWidget7;
                LabelCellWidget labelCellWidget = new LabelCellWidget();
                labelCellWidget.setFonts(FontFactory.getFonts(3));
                labelCellWidget.setModelID(73);
                ToneScreenFactory.refWidgets[16] = labelCellWidget;
                ChoiceLabelCellWidget choiceLabelCellWidget = new ChoiceLabelCellWidget();
                choiceLabelCellWidget.setContent(new int[]{107025, 107026, 107027});
                choiceLabelCellWidget.setPaints(ToneScreenFactory.getPaintArray(3));
                choiceLabelCellWidget.setFonts(FontFactory.getFonts(3));
                choiceLabelCellWidget.setModelID(69);
                choiceLabelCellWidget.setReplacementIDs(new int[]{68});
                ToneScreenFactory.refWidgets[17] = choiceLabelCellWidget;
                ImageCellWidget imageCellWidget = new ImageCellWidget();
                imageCellWidget.setAlignment(2, 0, 0, -1);
                imageCellWidget.setBitmaps(new int[]{8066, 8567});
                LabelCellWidget labelCellWidget2 = new LabelCellWidget();
                labelCellWidget2.setTextId(107028);
                labelCellWidget2.setAlignment(2, 0, 0, -1);
                labelCellWidget2.setPaints(ToneScreenFactory.getPaintArray(3));
                labelCellWidget2.setFonts(FontFactory.getFonts(3));
                ChoiceImageCellWidget choiceImageCellWidget8 = new ChoiceImageCellWidget();
                choiceImageCellWidget8.setBitmaps(new int[]{8064, 8064, 8064, 8064, 8065, 8065, 8065, 8065});
                choiceImageCellWidget8.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget8.setModelID(48);
                ToneScreenFactory.refWidgets[18] = choiceImageCellWidget8;
                ChoiceLabelCellWidget choiceLabelCellWidget2 = new ChoiceLabelCellWidget();
                choiceLabelCellWidget2.setContent(new int[]{107025, 107029, 107025, 107030, 107025, 107025, 107025});
                choiceLabelCellWidget2.setAlignment(2, 0, 0, -1);
                choiceLabelCellWidget2.setPaints(ToneScreenFactory.getPaintArray(3));
                choiceLabelCellWidget2.setFonts(FontFactory.getFonts(2));
                choiceLabelCellWidget2.setModelID(48);
                ToneScreenFactory.refWidgets[19] = choiceLabelCellWidget2;
                TemperatureCellWidget temperatureCellWidget = new TemperatureCellWidget();
                temperatureCellWidget.setAlignment(2, 0, 0, -1);
                temperatureCellWidget.setModelID(85);
                ToneScreenFactory.refWidgets[20] = temperatureCellWidget;
                ChoiceImageCellWidget choiceImageCellWidget9 = new ChoiceImageCellWidget();
                choiceImageCellWidget9.setBitmaps(new int[]{8041, 8561, 8562});
                choiceImageCellWidget9.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget9.setModelID(80794);
                ToneScreenFactory.refWidgets[21] = choiceImageCellWidget9;
                StatusBarWidgetEvolution statusBarWidgetEvolution = new StatusBarWidgetEvolution(209, 422, 382, 33);
                statusBarWidgetEvolution.setBitmaps(new int[]{8037, 8182});
                statusBarWidgetEvolution.setSDSHelpTextIDs(new int[]{107023, 107024});
                statusBarWidgetEvolution.setPaints(ToneScreenFactory.getPaintArray(2));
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
                statusBarWidgetEvolution.add(labelCellWidget2, 17);
                statusBarWidgetEvolution.add(choiceImageCellWidget8, 11);
                statusBarWidgetEvolution.add(choiceLabelCellWidget2, 12);
                statusBarWidgetEvolution.add(temperatureCellWidget, 14);
                statusBarWidgetEvolution.add(choiceImageCellWidget9, 19);
                abstractWidget = statusBarWidgetEvolution;
                break;
            }
            case 22: {
                ChoiceLabelCellWidget choiceLabelCellWidget = new ChoiceLabelCellWidget();
                choiceLabelCellWidget.setContent(new int[]{107031, 107032, 107033, 107034, 107035, 107036, 107037, 107038});
                choiceLabelCellWidget.setAlignment(2, 0, 0, -1);
                choiceLabelCellWidget.setModelID(93);
                ToneScreenFactory.refWidgets[23] = choiceLabelCellWidget;
                ImageCellWidget imageCellWidget = new ImageCellWidget();
                imageCellWidget.setAlignment(2, 0, 0, -1);
                imageCellWidget.setBitmaps(new int[]{108007});
                ToneScreenFactory.refWidgets[24] = imageCellWidget;
                LabelCellWidget labelCellWidget = new LabelCellWidget();
                labelCellWidget.setTextId(107039);
                labelCellWidget.setAlignment(2, 0, 0, -1);
                labelCellWidget.setVisible(false);
                LabelCellWidget labelCellWidget3 = new LabelCellWidget();
                labelCellWidget3.setTextId(107040);
                labelCellWidget3.setAlignment(2, 0, 0, -1);
                labelCellWidget3.setVisible(false);
                ToneScreenFactory.refWidgets[25] = labelCellWidget3;
                ChoiceImageCellWidget choiceImageCellWidget = new ChoiceImageCellWidget();
                choiceImageCellWidget.setBitmaps(new int[]{8041, 8207, 8208});
                choiceImageCellWidget.setAlignment(2, 13, 0, -1);
                choiceImageCellWidget.setModelID(72);
                ToneScreenFactory.refWidgets[26] = choiceImageCellWidget;
                ContainerCellWidget containerCellWidget = new ContainerCellWidget(203, 4, 390, 50);
                containerCellWidget.setAlignment(2, 0, 0, 0);
                containerCellWidget.setFonts(FontFactory.getFonts(4));
                containerCellWidget.setVisible(false);
                containerCellWidget.add(choiceLabelCellWidget);
                containerCellWidget.add(imageCellWidget);
                containerCellWidget.add(labelCellWidget);
                containerCellWidget.add(labelCellWidget3);
                containerCellWidget.add(choiceImageCellWidget);
                abstractWidget = containerCellWidget;
                break;
            }
            case 27: {
                LabelCellWidget labelCellWidget = new LabelCellWidget();
                labelCellWidget.setTextId(107041);
                labelCellWidget.setAlignment(2, 0, 3, -1);
                ChoiceImageCellWidget choiceImageCellWidget = new ChoiceImageCellWidget();
                choiceImageCellWidget.setBitmaps(new int[]{8041, -1, 8209, 8210, 8211, 8212, 8213, 8214, 8215, 8216, 8217, 8218, 8219, 8220, 8221, 8222, 8223, 8224, 8225, 8226, 8227, 8209, 8210, 8211, 8212, 8213, 8214, 8215, 8216, 8217, 8218, 8219, 8220, 8221, 8222, 8223, 8224, 8225, 8226, 8228, 8229, 8230, 8231, 8231, 8232, 8233, 8234, 8235, 8236, 28189, 8238, 28190, 28209});
                choiceImageCellWidget.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget.setModelID(271);
                ToneScreenFactory.refWidgets[28] = choiceImageCellWidget;
                ChoiceImageCellWidget choiceImageCellWidget10 = new ChoiceImageCellWidget();
                choiceImageCellWidget10.setBitmaps(new int[]{8041, 8538, 8539, 8539, 8540});
                choiceImageCellWidget10.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget10.setModelID(272);
                choiceImageCellWidget10.setVisible(false);
                ToneScreenFactory.refWidgets[29] = choiceImageCellWidget10;
                ImageCellWidget imageCellWidget = new ImageCellWidget();
                imageCellWidget.setAlignment(2, 0, 0, -1);
                imageCellWidget.setBitmaps(new int[]{8544});
                ToneScreenFactory.refWidgets[30] = imageCellWidget;
                ChoiceImageCellWidget choiceImageCellWidget11 = new ChoiceImageCellWidget();
                choiceImageCellWidget11.setBitmaps(new int[]{8041, 8543});
                choiceImageCellWidget11.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget11.setModelID(20295);
                ToneScreenFactory.refWidgets[31] = choiceImageCellWidget11;
                ChoiceImageCellWidget choiceImageCellWidget12 = new ChoiceImageCellWidget();
                choiceImageCellWidget12.setBitmaps(new int[]{8041, 8207, 8208});
                choiceImageCellWidget12.setAlignment(2, 13, 0, -1);
                choiceImageCellWidget12.setModelID(72);
                ToneScreenFactory.refWidgets[32] = choiceImageCellWidget12;
                ContainerCellWidget containerCellWidget = new ContainerCellWidget(236, 4, 328, 50);
                containerCellWidget.setCellSpacing(0);
                containerCellWidget.setAlignment(2, 0, 0, -1);
                containerCellWidget.setFonts(FontFactory.getFonts(4));
                containerCellWidget.add(labelCellWidget);
                containerCellWidget.add(choiceImageCellWidget);
                containerCellWidget.add(choiceImageCellWidget10);
                containerCellWidget.add(imageCellWidget);
                containerCellWidget.add(choiceImageCellWidget11);
                containerCellWidget.add(choiceImageCellWidget12);
                abstractWidget = containerCellWidget;
                break;
            }
            default: {
                Framework.getLogChannel("ScreenFactory").log(10000, "Invalid reference widget id " + n + ".");
            }
        }
        ToneScreenFactory.refWidgets[n] = abstractWidget;
        return abstractWidget;
    }

    private static boolean evaluateToneBalScreenRotaryStatusBarTAMessageActiveCondition() {
        try {
            return ((ChoiceModel)ToneScreenFactory.getModel(69)).getValue() == 1 || ((ChoiceModel)ToneScreenFactory.getModel(69)).getValue() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateToneBassScreenRotaryStatusBarTAMessageActiveCondition() {
        try {
            return ((ChoiceModel)ToneScreenFactory.getModel(69)).getValue() == 1 || ((ChoiceModel)ToneScreenFactory.getModel(69)).getValue() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateToneDSPLevellingScreenRotaryStatusBarTAMessageActiveCondition() {
        try {
            return ((ChoiceModel)ToneScreenFactory.getModel(69)).getValue() == 1 || ((ChoiceModel)ToneScreenFactory.getModel(69)).getValue() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateToneDSPSurroundScreenRotaryGreyOutCondition() {
        try {
            return ((ChoiceModel)ToneScreenFactory.getModel(69)).getValue() == 1 || ((ChoiceModel)ToneScreenFactory.getModel(69)).getValue() == 2 || ((ChoiceModel)ToneScreenFactory.getModel(100014)).getValue() != 3 && ((ChoiceModel)ToneScreenFactory.getModel(100014)).getValue() != 4 && ((ChoiceModel)ToneScreenFactory.getModel(100012)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateToneFadScreenRotaryStatusBarTAMessageActiveCondition() {
        try {
            return ((ChoiceModel)ToneScreenFactory.getModel(69)).getValue() == 1 || ((ChoiceModel)ToneScreenFactory.getModel(69)).getValue() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateToneMainScreenSkSWSWDisabledCondition() {
        try {
            return ((ChoiceModel)ToneScreenFactory.getModel(303)).getValue() == 4 || ((ChoiceModel)ToneScreenFactory.getModel(303)).getValue() == 1 && SysConst.getSysConst(29) == 1 && ((ChoiceModel)ToneScreenFactory.getModel(312)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateToneMainScreenSkNWLabelHideForBasicCondition() {
        try {
            return ((ChoiceModel)ToneScreenFactory.getModel(303)).getValue() == 2 && (SysConst.getSysConst(35) == 0 || SysConst.getSysConst(57) == 0 && SysConst.getSysConst(58) == 0);
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateToneMainScreenSkNWGreyOutCondition() {
        try {
            return ((ChoiceModel)ToneScreenFactory.getModel(303)).getValue() == 2 && (SysConst.getSysConst(57) == 0 && SysConst.getSysConst(58) == 0 && ((ChoiceModel)ToneScreenFactory.getModel(20030)).getValue() != 5 || ((ChoiceModel)ToneScreenFactory.getModel(20030)).getValue() == 6 || ((ChoiceModel)ToneScreenFactory.getModel(20030)).getValue() == 7 || SysConst.getSysConst(35) == 0 && ((ChoiceModel)ToneScreenFactory.getModel(20030)).getValue() != 5 || ((ChoiceModel)ToneScreenFactory.getModel(20030)).getValue() != 5 && ((ChoiceModel)ToneScreenFactory.getModel(20054)).getValue() == 1) || ((ChoiceModel)ToneScreenFactory.getModel(303)).getValue() == 0 || ((ChoiceModel)ToneScreenFactory.getModel(303)).getValue() == 4;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateToneMainScreenTemperatureCellTemperatureVisibleCondition() {
        try {
            return ((ChoiceModel)ToneScreenFactory.getModel(65)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateToneMainScreenTemperatureCellTemperatureShowValueCondition() {
        try {
            return ((ChoiceModel)ToneScreenFactory.getModel(86)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateToneMainScreenTemperatureCellTemperatureShowLowCondition() {
        try {
            return ((ChoiceModel)ToneScreenFactory.getModel(86)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateToneMainScreenTemperatureCellTemperatureShowHighCondition() {
        try {
            return ((ChoiceModel)ToneScreenFactory.getModel(86)).getValue() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateToneMainScreenTpModeInvisible10Condition() {
        try {
            return ((ChoiceModel)ToneScreenFactory.getModel(72)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateToneMainScreenTpModeInvisibleCondition() {
        try {
            return ((ChoiceModel)ToneScreenFactory.getModel(72)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateToneMainScreenTitleScanVisibleCondition() {
        try {
            return ((ChoiceModel)ToneScreenFactory.getModel(92)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateToneMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition() {
        try {
            return ((ChoiceModel)ToneScreenFactory.getModel(272)).getValue() == 0 || ((ChoiceModel)ToneScreenFactory.getModel(20030)).getValue() == 4 || ((ChoiceModel)ToneScreenFactory.getModel(20030)).getValue() == 5 || ((ChoiceModel)ToneScreenFactory.getModel(20030)).getValue() == 6 || ((ChoiceModel)ToneScreenFactory.getModel(20030)).getValue() == 7 || ((ChoiceModel)ToneScreenFactory.getModel(20350)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateToneMainScreenSiriusImageOnlyVisibleInSDARSCondition() {
        try {
            return ((ChoiceModel)ToneScreenFactory.getModel(10006)).getValue() == 7;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateToneMainScreenTitleBandInvisibleInSDARSCondition() {
        try {
            return ((ChoiceModel)ToneScreenFactory.getModel(10006)).getValue() == 7;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateToneMainScreenNewMixModeHideCondition() {
        try {
            return ((ChoiceModel)ToneScreenFactory.getModel(20295)).getValue() == 0 || ((ChoiceModel)ToneScreenFactory.getModel(20030)).getValue() == 4 || ((ChoiceModel)ToneScreenFactory.getModel(20030)).getValue() == 5 || ((ChoiceModel)ToneScreenFactory.getModel(20030)).getValue() == 6 || ((ChoiceModel)ToneScreenFactory.getModel(20030)).getValue() == 7;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateToneMainScreenRepeatPlaylistShowOnlyIfPlaylistCondition() {
        try {
            return ((ChoiceModel)ToneScreenFactory.getModel(20350)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateToneMainScreenTitleMediaShowMediaTitlelineCondition() {
        try {
            return ((ChoiceModel)ToneScreenFactory.getModel(100004)).getValue() > 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateToneMainScreenTitleTunerTunerTitlelineVisibleCondition() {
        try {
            return ((ChoiceModel)ToneScreenFactory.getModel(100004)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateToneMainScreenDspBangOlufsenSoundVersionSuperSoundCondition() {
        try {
            return ((ChoiceModel)ToneScreenFactory.getModel(100016)).getValue() == 3;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateToneMainScreenDspHarmanSoundVersionStandardCondition() {
        try {
            return ((ChoiceModel)ToneScreenFactory.getModel(100016)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateToneMainScreenSubHarmanSoundVersionStandard2Condition() {
        try {
            return ((ChoiceModel)ToneScreenFactory.getModel(100016)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateToneMainScreenDspBoseSoundVersionPremiumDSPCondition() {
        try {
            return ((ChoiceModel)ToneScreenFactory.getModel(100016)).getValue() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateToneMainScreenGalaBasisSoundVersionBasisCondition() {
        try {
            return ((ChoiceModel)ToneScreenFactory.getModel(100016)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTonePremiumDSPScreenVncOnlyVisibleForBOLear1And2Condition() {
        try {
            return ((ChoiceModel)ToneScreenFactory.getModel(100012)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTonePremiumDSPScreenAudioPilotOnlyVisibleForBoseCondition() {
        try {
            return ((ChoiceModel)ToneScreenFactory.getModel(100012)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTonePremiumDSPScreenSurroundLevelGreyoutCondition() {
        try {
            return ((ChoiceModel)ToneScreenFactory.getModel(100014)).getValue() != 3 && ((ChoiceModel)ToneScreenFactory.getModel(100014)).getValue() != 4 && ((ChoiceModel)ToneScreenFactory.getModel(100012)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTonePremiumDSPScreenSoundSetBOLear1Ask2BoLear1Ask2VariantCondition() {
        try {
            return ((ChoiceModel)ToneScreenFactory.getModel(100012)).getValue() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTonePremiumDSPScreenSoundSetBOLear2BoLear2VariantCondition() {
        try {
            return ((ChoiceModel)ToneScreenFactory.getModel(100012)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTonePremiumDSPScreenSoundSetBoseBoseVariantCondition() {
        try {
            return ((ChoiceModel)ToneScreenFactory.getModel(100012)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateToneSubScreenRotaryStatusBarTAMessageActiveCondition() {
        try {
            return ((ChoiceModel)ToneScreenFactory.getModel(69)).getValue() == 1 || ((ChoiceModel)ToneScreenFactory.getModel(69)).getValue() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateToneSuperDSPScreenSurroundLevelGreyOutCondition() {
        try {
            return ((ChoiceModel)ToneScreenFactory.getModel(100014)).getValue() != 3 && ((ChoiceModel)ToneScreenFactory.getModel(100014)).getValue() != 4 && ((ChoiceModel)ToneScreenFactory.getModel(100012)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateToneTrebScreenRotaryStatusBarTAMessageActiveCondition() {
        try {
            return ((ChoiceModel)ToneScreenFactory.getModel(69)).getValue() == 1 || ((ChoiceModel)ToneScreenFactory.getModel(69)).getValue() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateToneVolDecScreenRotaryStatusBarTAMessageActiveCondition() {
        try {
            return ((RangeModel)ToneScreenFactory.getModel(100022)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateToneVolMainScreenSdsEnabledCondition() {
        try {
            return ((RangeModel)ToneScreenFactory.getModel(100024)).getStatus() == 1 && ((ChoiceModel)ToneScreenFactory.getModel(110190)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateToneVolMainScreenSdsInvisibleCondition() {
        try {
            return SysConst.getSysConst(33) == 1 && ((ChoiceModel)ToneScreenFactory.getModel(304)).getValue() != 1 && ((RangeModel)ToneScreenFactory.getModel(100024)).getStatus() != 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateToneVolMainScreenTrafficEnabledCondition() {
        try {
            return ((RangeModel)ToneScreenFactory.getModel(100025)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateToneVolMainScreenTrafficInvisibleCondition() {
        try {
            return ((RangeModel)ToneScreenFactory.getModel(100025)).getStatus() == 2 || SysConst.getSysConst(29) == 1 || SysConst.getSysConst(52) == 7;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateToneVolMainScreenEntertainmentInvisible33Condition() {
        try {
            return ((RangeModel)ToneScreenFactory.getModel(100022)).getStatus() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateToneVolMainScreenEntertainmentDisabledCondition() {
        try {
            return ((RangeModel)ToneScreenFactory.getModel(100022)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateToneVolMainScreenNavigationDisable12Condition() {
        try {
            return ((RangeModel)ToneScreenFactory.getModel(100023)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateToneVolMainScreenNavigationInvisible32Condition() {
        try {
            return ((RangeModel)ToneScreenFactory.getModel(100023)).getStatus() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateToneVolMainScreenTelephoneEnabled3Condition() {
        try {
            return ((RangeModel)ToneScreenFactory.getModel(100026)).getStatus() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateToneVolMainScreenTelephoneInvisible35Condition() {
        try {
            return ((RangeModel)ToneScreenFactory.getModel(100026)).getStatus() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateToneVolNavScreenRotaryDisabled21Condition() {
        try {
            return ((ChoiceModel)ToneScreenFactory.getModel(69)).getValue() == 1 || ((RangeModel)ToneScreenFactory.getModel(100023)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateToneVolSDSScreenRotaryDisabledCondition() {
        try {
            return ((RangeModel)ToneScreenFactory.getModel(100024)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateToneVolTPScreenRotaryDisableCondition() {
        try {
            return ((RangeModel)ToneScreenFactory.getModel(100025)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateToneVolTelScreenRotaryDisabledCondition() {
        try {
            return ((RangeModel)ToneScreenFactory.getModel(100026)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    public void executeCondition(int n, int n2, HMIView[] hMIViewArray) {
        switch (n2) {
            case 100002: {
                this.executeConditiontoneBalScreen(n, hMIViewArray);
                break;
            }
            case 100005: {
                this.executeConditiontoneBassScreen(n, hMIViewArray);
                break;
            }
            case 100012: {
                this.executeConditiontoneDSPLevellingScreen(n, hMIViewArray);
                break;
            }
            case 100013: {
                this.executeConditiontoneDSPSurroundScreen(n, hMIViewArray);
                break;
            }
            case 100003: {
                this.executeConditiontoneFadScreen(n, hMIViewArray);
                break;
            }
            case 100008: {
                this.executeConditiontoneHarmanDSPScreen(n, hMIViewArray);
                break;
            }
            case 100001: {
                this.executeConditiontoneMainScreen(n, hMIViewArray);
                break;
            }
            case 100006: {
                this.executeConditiontonePremiumDSPScreen(n, hMIViewArray);
                break;
            }
            case 100009: {
                this.executeConditiontoneSubScreen(n, hMIViewArray);
                break;
            }
            case 100007: {
                this.executeConditiontoneSuperDSPScreen(n, hMIViewArray);
                break;
            }
            case 100004: {
                this.executeConditiontoneTrebScreen(n, hMIViewArray);
                break;
            }
            case 100015: {
                this.executeConditiontoneVolDecScreen(n, hMIViewArray);
                break;
            }
            case 100010: {
                this.executeConditiontoneVolMainScreen(n, hMIViewArray);
                break;
            }
            case 100018: {
                this.executeConditiontoneVolNavScreen(n, hMIViewArray);
                break;
            }
            case 100016: {
                this.executeConditiontoneVolSDSScreen(n, hMIViewArray);
                break;
            }
            case 100014: {
                this.executeConditiontoneVolTPScreen(n, hMIViewArray);
                break;
            }
            case 100017: {
                this.executeConditiontoneVolTelScreen(n, hMIViewArray);
                break;
            }
            default:
        }
    }

    public void executeConditiontoneBalScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkSWSWDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenSkNWLabelHideForBasicCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkNWGreyOutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(ToneScreenFactory.evaluateToneMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 69: {
                ((RotaryWidgetEvolution)hMIViewArray[0]).setEnabled(!ToneScreenFactory.evaluateToneBalScreenRotaryStatusBarTAMessageActiveCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!ToneScreenFactory.evaluateToneMainScreenTpModeInvisibleCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (ToneScreenFactory.evaluateToneMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (ToneScreenFactory.evaluateToneMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (ToneScreenFactory.evaluateToneMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 92: {
                ((LabelCellWidget)hMIViewArray[0]).setVisible(ToneScreenFactory.evaluateToneMainScreenTitleScanVisibleCondition());
                break;
            }
            case 272: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!ToneScreenFactory.evaluateToneMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 303: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkSWSWDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenSkNWLabelHideForBasicCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkNWGreyOutCondition());
                break;
            }
            case 312: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkSWSWDisabledCondition());
                break;
            }
            case 10006: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(ToneScreenFactory.evaluateToneMainScreenSiriusImageOnlyVisibleInSDARSCondition());
                ((ChoiceLabelCellWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenTitleBandInvisibleInSDARSCondition());
                break;
            }
            case 20030: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!ToneScreenFactory.evaluateToneMainScreenNewMixModeHideCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkNWGreyOutCondition());
                break;
            }
            case 20054: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkNWGreyOutCondition());
                break;
            }
            case 20295: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!ToneScreenFactory.evaluateToneMainScreenNewMixModeHideCondition());
                break;
            }
            case 20350: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(ToneScreenFactory.evaluateToneMainScreenRepeatPlaylistShowOnlyIfPlaylistCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 100004: {
                ((ContainerCellWidget)hMIViewArray[0]).setVisible(ToneScreenFactory.evaluateToneMainScreenTitleTunerTunerTitlelineVisibleCondition());
                ((ContainerCellWidget)hMIViewArray[1]).setVisible(ToneScreenFactory.evaluateToneMainScreenTitleMediaShowMediaTitlelineCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontoneBassScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkSWSWDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenSkNWLabelHideForBasicCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkNWGreyOutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(ToneScreenFactory.evaluateToneMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 69: {
                ((RotaryWidgetEvolution)hMIViewArray[0]).setEnabled(!ToneScreenFactory.evaluateToneBassScreenRotaryStatusBarTAMessageActiveCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!ToneScreenFactory.evaluateToneMainScreenTpModeInvisibleCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (ToneScreenFactory.evaluateToneMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (ToneScreenFactory.evaluateToneMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (ToneScreenFactory.evaluateToneMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 92: {
                ((LabelCellWidget)hMIViewArray[0]).setVisible(ToneScreenFactory.evaluateToneMainScreenTitleScanVisibleCondition());
                break;
            }
            case 272: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!ToneScreenFactory.evaluateToneMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 303: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkSWSWDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenSkNWLabelHideForBasicCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkNWGreyOutCondition());
                break;
            }
            case 312: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkSWSWDisabledCondition());
                break;
            }
            case 10006: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(ToneScreenFactory.evaluateToneMainScreenSiriusImageOnlyVisibleInSDARSCondition());
                ((ChoiceLabelCellWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenTitleBandInvisibleInSDARSCondition());
                break;
            }
            case 20030: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!ToneScreenFactory.evaluateToneMainScreenNewMixModeHideCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkNWGreyOutCondition());
                break;
            }
            case 20054: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkNWGreyOutCondition());
                break;
            }
            case 20295: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!ToneScreenFactory.evaluateToneMainScreenNewMixModeHideCondition());
                break;
            }
            case 20350: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(ToneScreenFactory.evaluateToneMainScreenRepeatPlaylistShowOnlyIfPlaylistCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 100004: {
                ((ContainerCellWidget)hMIViewArray[0]).setVisible(ToneScreenFactory.evaluateToneMainScreenTitleTunerTunerTitlelineVisibleCondition());
                ((ContainerCellWidget)hMIViewArray[1]).setVisible(ToneScreenFactory.evaluateToneMainScreenTitleMediaShowMediaTitlelineCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontoneDSPLevellingScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkSWSWDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenSkNWLabelHideForBasicCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkNWGreyOutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(ToneScreenFactory.evaluateToneMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 69: {
                ((RotaryWidgetEvolution)hMIViewArray[0]).setEnabled(!ToneScreenFactory.evaluateToneDSPLevellingScreenRotaryStatusBarTAMessageActiveCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!ToneScreenFactory.evaluateToneMainScreenTpModeInvisibleCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (ToneScreenFactory.evaluateToneMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (ToneScreenFactory.evaluateToneMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (ToneScreenFactory.evaluateToneMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 92: {
                ((LabelCellWidget)hMIViewArray[0]).setVisible(ToneScreenFactory.evaluateToneMainScreenTitleScanVisibleCondition());
                break;
            }
            case 272: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!ToneScreenFactory.evaluateToneMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 303: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkSWSWDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenSkNWLabelHideForBasicCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkNWGreyOutCondition());
                break;
            }
            case 312: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkSWSWDisabledCondition());
                break;
            }
            case 10006: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(ToneScreenFactory.evaluateToneMainScreenSiriusImageOnlyVisibleInSDARSCondition());
                ((ChoiceLabelCellWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenTitleBandInvisibleInSDARSCondition());
                break;
            }
            case 20030: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!ToneScreenFactory.evaluateToneMainScreenNewMixModeHideCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkNWGreyOutCondition());
                break;
            }
            case 20054: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkNWGreyOutCondition());
                break;
            }
            case 20295: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!ToneScreenFactory.evaluateToneMainScreenNewMixModeHideCondition());
                break;
            }
            case 20350: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(ToneScreenFactory.evaluateToneMainScreenRepeatPlaylistShowOnlyIfPlaylistCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 100004: {
                ((ContainerCellWidget)hMIViewArray[0]).setVisible(ToneScreenFactory.evaluateToneMainScreenTitleTunerTunerTitlelineVisibleCondition());
                ((ContainerCellWidget)hMIViewArray[1]).setVisible(ToneScreenFactory.evaluateToneMainScreenTitleMediaShowMediaTitlelineCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontoneDSPSurroundScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkSWSWDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenSkNWLabelHideForBasicCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkNWGreyOutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(ToneScreenFactory.evaluateToneMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 69: {
                ((RotaryWidgetEvolution)hMIViewArray[0]).setEnabled(!ToneScreenFactory.evaluateToneDSPSurroundScreenRotaryGreyOutCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!ToneScreenFactory.evaluateToneMainScreenTpModeInvisibleCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (ToneScreenFactory.evaluateToneMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (ToneScreenFactory.evaluateToneMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (ToneScreenFactory.evaluateToneMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 92: {
                ((LabelCellWidget)hMIViewArray[0]).setVisible(ToneScreenFactory.evaluateToneMainScreenTitleScanVisibleCondition());
                break;
            }
            case 272: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!ToneScreenFactory.evaluateToneMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 303: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkSWSWDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenSkNWLabelHideForBasicCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkNWGreyOutCondition());
                break;
            }
            case 312: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkSWSWDisabledCondition());
                break;
            }
            case 10006: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(ToneScreenFactory.evaluateToneMainScreenSiriusImageOnlyVisibleInSDARSCondition());
                ((ChoiceLabelCellWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenTitleBandInvisibleInSDARSCondition());
                break;
            }
            case 20030: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!ToneScreenFactory.evaluateToneMainScreenNewMixModeHideCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkNWGreyOutCondition());
                break;
            }
            case 20054: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkNWGreyOutCondition());
                break;
            }
            case 20295: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!ToneScreenFactory.evaluateToneMainScreenNewMixModeHideCondition());
                break;
            }
            case 20350: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(ToneScreenFactory.evaluateToneMainScreenRepeatPlaylistShowOnlyIfPlaylistCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 100004: {
                ((ContainerCellWidget)hMIViewArray[0]).setVisible(ToneScreenFactory.evaluateToneMainScreenTitleTunerTunerTitlelineVisibleCondition());
                ((ContainerCellWidget)hMIViewArray[1]).setVisible(ToneScreenFactory.evaluateToneMainScreenTitleMediaShowMediaTitlelineCondition());
                break;
            }
            case 100012: {
                ((RotaryWidgetEvolution)hMIViewArray[0]).setEnabled(!ToneScreenFactory.evaluateToneDSPSurroundScreenRotaryGreyOutCondition());
                break;
            }
            case 100014: {
                ((RotaryWidgetEvolution)hMIViewArray[0]).setEnabled(!ToneScreenFactory.evaluateToneDSPSurroundScreenRotaryGreyOutCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontoneFadScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkSWSWDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenSkNWLabelHideForBasicCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkNWGreyOutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(ToneScreenFactory.evaluateToneMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 69: {
                ((RotaryWidgetEvolution)hMIViewArray[0]).setEnabled(!ToneScreenFactory.evaluateToneFadScreenRotaryStatusBarTAMessageActiveCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!ToneScreenFactory.evaluateToneMainScreenTpModeInvisibleCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (ToneScreenFactory.evaluateToneMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (ToneScreenFactory.evaluateToneMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (ToneScreenFactory.evaluateToneMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 92: {
                ((LabelCellWidget)hMIViewArray[0]).setVisible(ToneScreenFactory.evaluateToneMainScreenTitleScanVisibleCondition());
                break;
            }
            case 272: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!ToneScreenFactory.evaluateToneMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 303: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkSWSWDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenSkNWLabelHideForBasicCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkNWGreyOutCondition());
                break;
            }
            case 312: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkSWSWDisabledCondition());
                break;
            }
            case 10006: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(ToneScreenFactory.evaluateToneMainScreenSiriusImageOnlyVisibleInSDARSCondition());
                ((ChoiceLabelCellWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenTitleBandInvisibleInSDARSCondition());
                break;
            }
            case 20030: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!ToneScreenFactory.evaluateToneMainScreenNewMixModeHideCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkNWGreyOutCondition());
                break;
            }
            case 20054: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkNWGreyOutCondition());
                break;
            }
            case 20295: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!ToneScreenFactory.evaluateToneMainScreenNewMixModeHideCondition());
                break;
            }
            case 20350: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(ToneScreenFactory.evaluateToneMainScreenRepeatPlaylistShowOnlyIfPlaylistCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 100004: {
                ((ContainerCellWidget)hMIViewArray[0]).setVisible(ToneScreenFactory.evaluateToneMainScreenTitleTunerTunerTitlelineVisibleCondition());
                ((ContainerCellWidget)hMIViewArray[1]).setVisible(ToneScreenFactory.evaluateToneMainScreenTitleMediaShowMediaTitlelineCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontoneHarmanDSPScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkSWSWDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenSkNWLabelHideForBasicCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkNWGreyOutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(ToneScreenFactory.evaluateToneMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!ToneScreenFactory.evaluateToneMainScreenTpModeInvisibleCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (ToneScreenFactory.evaluateToneMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (ToneScreenFactory.evaluateToneMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (ToneScreenFactory.evaluateToneMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 92: {
                ((LabelCellWidget)hMIViewArray[0]).setVisible(ToneScreenFactory.evaluateToneMainScreenTitleScanVisibleCondition());
                break;
            }
            case 272: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!ToneScreenFactory.evaluateToneMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 303: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkSWSWDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenSkNWLabelHideForBasicCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkNWGreyOutCondition());
                break;
            }
            case 312: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkSWSWDisabledCondition());
                break;
            }
            case 10006: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(ToneScreenFactory.evaluateToneMainScreenSiriusImageOnlyVisibleInSDARSCondition());
                ((ChoiceLabelCellWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenTitleBandInvisibleInSDARSCondition());
                break;
            }
            case 20030: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!ToneScreenFactory.evaluateToneMainScreenNewMixModeHideCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkNWGreyOutCondition());
                break;
            }
            case 20054: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkNWGreyOutCondition());
                break;
            }
            case 20295: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!ToneScreenFactory.evaluateToneMainScreenNewMixModeHideCondition());
                break;
            }
            case 20350: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(ToneScreenFactory.evaluateToneMainScreenRepeatPlaylistShowOnlyIfPlaylistCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 100004: {
                ((ContainerCellWidget)hMIViewArray[0]).setVisible(ToneScreenFactory.evaluateToneMainScreenTitleTunerTunerTitlelineVisibleCondition());
                ((ContainerCellWidget)hMIViewArray[1]).setVisible(ToneScreenFactory.evaluateToneMainScreenTitleMediaShowMediaTitlelineCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontoneMainScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkSWSWDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenSkNWLabelHideForBasicCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkNWGreyOutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(ToneScreenFactory.evaluateToneMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!ToneScreenFactory.evaluateToneMainScreenTpModeInvisible10Condition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenTpModeInvisibleCondition());
                break;
            }
            case 86: {
                if (ToneScreenFactory.evaluateToneMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (ToneScreenFactory.evaluateToneMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (ToneScreenFactory.evaluateToneMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 92: {
                ((LabelCellWidget)hMIViewArray[0]).setVisible(ToneScreenFactory.evaluateToneMainScreenTitleScanVisibleCondition());
                break;
            }
            case 272: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!ToneScreenFactory.evaluateToneMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 303: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkSWSWDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenSkNWLabelHideForBasicCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkNWGreyOutCondition());
                break;
            }
            case 312: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkSWSWDisabledCondition());
                break;
            }
            case 10006: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(ToneScreenFactory.evaluateToneMainScreenSiriusImageOnlyVisibleInSDARSCondition());
                ((ChoiceLabelCellWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenTitleBandInvisibleInSDARSCondition());
                break;
            }
            case 20030: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!ToneScreenFactory.evaluateToneMainScreenNewMixModeHideCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkNWGreyOutCondition());
                break;
            }
            case 20054: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkNWGreyOutCondition());
                break;
            }
            case 20295: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!ToneScreenFactory.evaluateToneMainScreenNewMixModeHideCondition());
                break;
            }
            case 20350: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(ToneScreenFactory.evaluateToneMainScreenRepeatPlaylistShowOnlyIfPlaylistCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 100004: {
                ((ContainerCellWidget)hMIViewArray[0]).setVisible(ToneScreenFactory.evaluateToneMainScreenTitleMediaShowMediaTitlelineCondition());
                ((ContainerCellWidget)hMIViewArray[1]).setVisible(ToneScreenFactory.evaluateToneMainScreenTitleTunerTunerTitlelineVisibleCondition());
                break;
            }
            case 100016: {
                ((SubmenuWidget)hMIViewArray[0]).setVisible(ToneScreenFactory.evaluateToneMainScreenDspBangOlufsenSoundVersionSuperSoundCondition());
                ((SubmenuWidget)hMIViewArray[1]).setVisible(ToneScreenFactory.evaluateToneMainScreenDspHarmanSoundVersionStandardCondition());
                ((RotaryActionWidget)hMIViewArray[2]).setVisible(ToneScreenFactory.evaluateToneMainScreenSubHarmanSoundVersionStandard2Condition());
                ((SubmenuWidget)hMIViewArray[3]).setVisible(ToneScreenFactory.evaluateToneMainScreenDspBoseSoundVersionPremiumDSPCondition());
                ((ComboBoxWidget)hMIViewArray[4]).setVisible(ToneScreenFactory.evaluateToneMainScreenGalaBasisSoundVersionBasisCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontonePremiumDSPScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkSWSWDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenSkNWLabelHideForBasicCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkNWGreyOutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(ToneScreenFactory.evaluateToneMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!ToneScreenFactory.evaluateToneMainScreenTpModeInvisibleCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (ToneScreenFactory.evaluateToneMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (ToneScreenFactory.evaluateToneMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (ToneScreenFactory.evaluateToneMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 92: {
                ((LabelCellWidget)hMIViewArray[0]).setVisible(ToneScreenFactory.evaluateToneMainScreenTitleScanVisibleCondition());
                break;
            }
            case 272: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!ToneScreenFactory.evaluateToneMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 303: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkSWSWDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenSkNWLabelHideForBasicCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkNWGreyOutCondition());
                break;
            }
            case 312: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkSWSWDisabledCondition());
                break;
            }
            case 10006: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(ToneScreenFactory.evaluateToneMainScreenSiriusImageOnlyVisibleInSDARSCondition());
                ((ChoiceLabelCellWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenTitleBandInvisibleInSDARSCondition());
                break;
            }
            case 20030: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!ToneScreenFactory.evaluateToneMainScreenNewMixModeHideCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkNWGreyOutCondition());
                break;
            }
            case 20054: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkNWGreyOutCondition());
                break;
            }
            case 20295: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!ToneScreenFactory.evaluateToneMainScreenNewMixModeHideCondition());
                break;
            }
            case 20350: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(ToneScreenFactory.evaluateToneMainScreenRepeatPlaylistShowOnlyIfPlaylistCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 100004: {
                ((ContainerCellWidget)hMIViewArray[0]).setVisible(ToneScreenFactory.evaluateToneMainScreenTitleTunerTunerTitlelineVisibleCondition());
                ((ContainerCellWidget)hMIViewArray[1]).setVisible(ToneScreenFactory.evaluateToneMainScreenTitleMediaShowMediaTitlelineCondition());
                break;
            }
            case 100012: {
                ((ComboBoxWidget)hMIViewArray[0]).setVisible(!ToneScreenFactory.evaluateTonePremiumDSPScreenVncOnlyVisibleForBOLear1And2Condition());
                ((ComboBoxWidget)hMIViewArray[1]).setVisible(ToneScreenFactory.evaluateTonePremiumDSPScreenAudioPilotOnlyVisibleForBoseCondition());
                ((RotaryActionWidget)hMIViewArray[2]).setEnabled(!ToneScreenFactory.evaluateTonePremiumDSPScreenSurroundLevelGreyoutCondition());
                ((ComboBoxWidget)hMIViewArray[3]).setVisible(ToneScreenFactory.evaluateTonePremiumDSPScreenSoundSetBOLear1Ask2BoLear1Ask2VariantCondition());
                ((ComboBoxWidget)hMIViewArray[4]).setVisible(ToneScreenFactory.evaluateTonePremiumDSPScreenSoundSetBOLear2BoLear2VariantCondition());
                ((ComboBoxWidget)hMIViewArray[5]).setVisible(ToneScreenFactory.evaluateTonePremiumDSPScreenSoundSetBoseBoseVariantCondition());
                break;
            }
            case 100014: {
                ((RotaryActionWidget)hMIViewArray[0]).setEnabled(!ToneScreenFactory.evaluateTonePremiumDSPScreenSurroundLevelGreyoutCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontoneSubScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkSWSWDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenSkNWLabelHideForBasicCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkNWGreyOutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(ToneScreenFactory.evaluateToneMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 69: {
                ((RotaryWidgetEvolution)hMIViewArray[0]).setEnabled(!ToneScreenFactory.evaluateToneSubScreenRotaryStatusBarTAMessageActiveCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!ToneScreenFactory.evaluateToneMainScreenTpModeInvisibleCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (ToneScreenFactory.evaluateToneMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (ToneScreenFactory.evaluateToneMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (ToneScreenFactory.evaluateToneMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 92: {
                ((LabelCellWidget)hMIViewArray[0]).setVisible(ToneScreenFactory.evaluateToneMainScreenTitleScanVisibleCondition());
                break;
            }
            case 272: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!ToneScreenFactory.evaluateToneMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 303: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkSWSWDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenSkNWLabelHideForBasicCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkNWGreyOutCondition());
                break;
            }
            case 312: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkSWSWDisabledCondition());
                break;
            }
            case 10006: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(ToneScreenFactory.evaluateToneMainScreenSiriusImageOnlyVisibleInSDARSCondition());
                ((ChoiceLabelCellWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenTitleBandInvisibleInSDARSCondition());
                break;
            }
            case 20030: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!ToneScreenFactory.evaluateToneMainScreenNewMixModeHideCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkNWGreyOutCondition());
                break;
            }
            case 20054: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkNWGreyOutCondition());
                break;
            }
            case 20295: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!ToneScreenFactory.evaluateToneMainScreenNewMixModeHideCondition());
                break;
            }
            case 20350: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(ToneScreenFactory.evaluateToneMainScreenRepeatPlaylistShowOnlyIfPlaylistCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 100004: {
                ((ContainerCellWidget)hMIViewArray[0]).setVisible(ToneScreenFactory.evaluateToneMainScreenTitleTunerTunerTitlelineVisibleCondition());
                ((ContainerCellWidget)hMIViewArray[1]).setVisible(ToneScreenFactory.evaluateToneMainScreenTitleMediaShowMediaTitlelineCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontoneSuperDSPScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkSWSWDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenSkNWLabelHideForBasicCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkNWGreyOutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(ToneScreenFactory.evaluateToneMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!ToneScreenFactory.evaluateToneMainScreenTpModeInvisibleCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (ToneScreenFactory.evaluateToneMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (ToneScreenFactory.evaluateToneMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (ToneScreenFactory.evaluateToneMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 92: {
                ((LabelCellWidget)hMIViewArray[0]).setVisible(ToneScreenFactory.evaluateToneMainScreenTitleScanVisibleCondition());
                break;
            }
            case 272: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!ToneScreenFactory.evaluateToneMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 303: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkSWSWDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenSkNWLabelHideForBasicCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkNWGreyOutCondition());
                break;
            }
            case 312: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkSWSWDisabledCondition());
                break;
            }
            case 10006: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(ToneScreenFactory.evaluateToneMainScreenSiriusImageOnlyVisibleInSDARSCondition());
                ((ChoiceLabelCellWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenTitleBandInvisibleInSDARSCondition());
                break;
            }
            case 20030: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!ToneScreenFactory.evaluateToneMainScreenNewMixModeHideCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkNWGreyOutCondition());
                break;
            }
            case 20054: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkNWGreyOutCondition());
                break;
            }
            case 20295: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!ToneScreenFactory.evaluateToneMainScreenNewMixModeHideCondition());
                break;
            }
            case 20350: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(ToneScreenFactory.evaluateToneMainScreenRepeatPlaylistShowOnlyIfPlaylistCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 100004: {
                ((ContainerCellWidget)hMIViewArray[0]).setVisible(ToneScreenFactory.evaluateToneMainScreenTitleTunerTunerTitlelineVisibleCondition());
                ((ContainerCellWidget)hMIViewArray[1]).setVisible(ToneScreenFactory.evaluateToneMainScreenTitleMediaShowMediaTitlelineCondition());
                break;
            }
            case 100012: {
                ((RotaryActionWidget)hMIViewArray[0]).setEnabled(!ToneScreenFactory.evaluateToneSuperDSPScreenSurroundLevelGreyOutCondition());
                break;
            }
            case 100014: {
                ((RotaryActionWidget)hMIViewArray[0]).setEnabled(!ToneScreenFactory.evaluateToneSuperDSPScreenSurroundLevelGreyOutCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontoneTrebScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkSWSWDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenSkNWLabelHideForBasicCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkNWGreyOutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(ToneScreenFactory.evaluateToneMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 69: {
                ((RotaryWidgetEvolution)hMIViewArray[0]).setEnabled(!ToneScreenFactory.evaluateToneTrebScreenRotaryStatusBarTAMessageActiveCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!ToneScreenFactory.evaluateToneMainScreenTpModeInvisibleCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (ToneScreenFactory.evaluateToneMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (ToneScreenFactory.evaluateToneMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (ToneScreenFactory.evaluateToneMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 92: {
                ((LabelCellWidget)hMIViewArray[0]).setVisible(ToneScreenFactory.evaluateToneMainScreenTitleScanVisibleCondition());
                break;
            }
            case 272: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!ToneScreenFactory.evaluateToneMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 303: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkSWSWDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenSkNWLabelHideForBasicCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkNWGreyOutCondition());
                break;
            }
            case 312: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkSWSWDisabledCondition());
                break;
            }
            case 10006: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(ToneScreenFactory.evaluateToneMainScreenSiriusImageOnlyVisibleInSDARSCondition());
                ((ChoiceLabelCellWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenTitleBandInvisibleInSDARSCondition());
                break;
            }
            case 20030: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!ToneScreenFactory.evaluateToneMainScreenNewMixModeHideCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkNWGreyOutCondition());
                break;
            }
            case 20054: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkNWGreyOutCondition());
                break;
            }
            case 20295: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!ToneScreenFactory.evaluateToneMainScreenNewMixModeHideCondition());
                break;
            }
            case 20350: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(ToneScreenFactory.evaluateToneMainScreenRepeatPlaylistShowOnlyIfPlaylistCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 100004: {
                ((ContainerCellWidget)hMIViewArray[0]).setVisible(ToneScreenFactory.evaluateToneMainScreenTitleTunerTunerTitlelineVisibleCondition());
                ((ContainerCellWidget)hMIViewArray[1]).setVisible(ToneScreenFactory.evaluateToneMainScreenTitleMediaShowMediaTitlelineCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontoneVolDecScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkSWSWDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenSkNWLabelHideForBasicCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkNWGreyOutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(ToneScreenFactory.evaluateToneMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!ToneScreenFactory.evaluateToneMainScreenTpModeInvisibleCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (ToneScreenFactory.evaluateToneMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (ToneScreenFactory.evaluateToneMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (ToneScreenFactory.evaluateToneMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 92: {
                ((LabelCellWidget)hMIViewArray[0]).setVisible(ToneScreenFactory.evaluateToneMainScreenTitleScanVisibleCondition());
                break;
            }
            case 272: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!ToneScreenFactory.evaluateToneMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 303: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkSWSWDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenSkNWLabelHideForBasicCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkNWGreyOutCondition());
                break;
            }
            case 312: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkSWSWDisabledCondition());
                break;
            }
            case 10006: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(ToneScreenFactory.evaluateToneMainScreenSiriusImageOnlyVisibleInSDARSCondition());
                ((ChoiceLabelCellWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenTitleBandInvisibleInSDARSCondition());
                break;
            }
            case 20030: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!ToneScreenFactory.evaluateToneMainScreenNewMixModeHideCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkNWGreyOutCondition());
                break;
            }
            case 20054: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkNWGreyOutCondition());
                break;
            }
            case 20295: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!ToneScreenFactory.evaluateToneMainScreenNewMixModeHideCondition());
                break;
            }
            case 20350: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(ToneScreenFactory.evaluateToneMainScreenRepeatPlaylistShowOnlyIfPlaylistCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 100004: {
                ((ContainerCellWidget)hMIViewArray[0]).setVisible(ToneScreenFactory.evaluateToneMainScreenTitleTunerTunerTitlelineVisibleCondition());
                ((ContainerCellWidget)hMIViewArray[1]).setVisible(ToneScreenFactory.evaluateToneMainScreenTitleMediaShowMediaTitlelineCondition());
                break;
            }
            case 100022: {
                ((RotaryWidgetEvolution)hMIViewArray[0]).setEnabled(!ToneScreenFactory.evaluateToneVolDecScreenRotaryStatusBarTAMessageActiveCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontoneVolMainScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkSWSWDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenSkNWLabelHideForBasicCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkNWGreyOutCondition());
                ((RotaryActionWidget)hMIViewArray[3]).setVisible(ToneScreenFactory.evaluateToneVolMainScreenSdsInvisibleCondition());
                ((RotaryActionWidget)hMIViewArray[4]).setVisible(!ToneScreenFactory.evaluateToneVolMainScreenTrafficInvisibleCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(ToneScreenFactory.evaluateToneMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!ToneScreenFactory.evaluateToneMainScreenTpModeInvisibleCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (ToneScreenFactory.evaluateToneMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (ToneScreenFactory.evaluateToneMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (ToneScreenFactory.evaluateToneMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 92: {
                ((LabelCellWidget)hMIViewArray[0]).setVisible(ToneScreenFactory.evaluateToneMainScreenTitleScanVisibleCondition());
                break;
            }
            case 272: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!ToneScreenFactory.evaluateToneMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 303: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkSWSWDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenSkNWLabelHideForBasicCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkNWGreyOutCondition());
                break;
            }
            case 304: {
                ((RotaryActionWidget)hMIViewArray[0]).setVisible(ToneScreenFactory.evaluateToneVolMainScreenSdsInvisibleCondition());
                break;
            }
            case 312: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkSWSWDisabledCondition());
                break;
            }
            case 10006: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(ToneScreenFactory.evaluateToneMainScreenSiriusImageOnlyVisibleInSDARSCondition());
                ((ChoiceLabelCellWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenTitleBandInvisibleInSDARSCondition());
                break;
            }
            case 20030: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!ToneScreenFactory.evaluateToneMainScreenNewMixModeHideCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkNWGreyOutCondition());
                break;
            }
            case 20054: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkNWGreyOutCondition());
                break;
            }
            case 20295: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!ToneScreenFactory.evaluateToneMainScreenNewMixModeHideCondition());
                break;
            }
            case 20350: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(ToneScreenFactory.evaluateToneMainScreenRepeatPlaylistShowOnlyIfPlaylistCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 100004: {
                ((ContainerCellWidget)hMIViewArray[0]).setVisible(ToneScreenFactory.evaluateToneMainScreenTitleTunerTunerTitlelineVisibleCondition());
                ((ContainerCellWidget)hMIViewArray[1]).setVisible(ToneScreenFactory.evaluateToneMainScreenTitleMediaShowMediaTitlelineCondition());
                break;
            }
            case 100022: {
                ((RotaryActionWidget)hMIViewArray[0]).setEnabled(!ToneScreenFactory.evaluateToneVolMainScreenEntertainmentDisabledCondition());
                ((RotaryActionWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneVolMainScreenEntertainmentInvisible33Condition());
                break;
            }
            case 100023: {
                ((RotaryActionWidget)hMIViewArray[0]).setVisible(!ToneScreenFactory.evaluateToneVolMainScreenNavigationInvisible32Condition());
                ((RotaryActionWidget)hMIViewArray[1]).setEnabled(!ToneScreenFactory.evaluateToneVolMainScreenNavigationDisable12Condition());
                break;
            }
            case 100024: {
                ((RotaryActionWidget)hMIViewArray[0]).setVisible(ToneScreenFactory.evaluateToneVolMainScreenSdsInvisibleCondition());
                ((RotaryActionWidget)hMIViewArray[1]).setEnabled(ToneScreenFactory.evaluateToneVolMainScreenSdsEnabledCondition());
                break;
            }
            case 100025: {
                ((RotaryActionWidget)hMIViewArray[0]).setVisible(!ToneScreenFactory.evaluateToneVolMainScreenTrafficInvisibleCondition());
                ((RotaryActionWidget)hMIViewArray[1]).setEnabled(!ToneScreenFactory.evaluateToneVolMainScreenTrafficEnabledCondition());
                break;
            }
            case 100026: {
                ((RotaryActionWidget)hMIViewArray[0]).setVisible(!ToneScreenFactory.evaluateToneVolMainScreenTelephoneInvisible35Condition());
                ((RotaryActionWidget)hMIViewArray[1]).setEnabled(ToneScreenFactory.evaluateToneVolMainScreenTelephoneEnabled3Condition());
                break;
            }
            case 110190: {
                ((RotaryActionWidget)hMIViewArray[0]).setEnabled(ToneScreenFactory.evaluateToneVolMainScreenSdsEnabledCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontoneVolNavScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkSWSWDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenSkNWLabelHideForBasicCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkNWGreyOutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(ToneScreenFactory.evaluateToneMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 69: {
                ((RotaryWidgetEvolution)hMIViewArray[0]).setEnabled(!ToneScreenFactory.evaluateToneVolNavScreenRotaryDisabled21Condition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!ToneScreenFactory.evaluateToneMainScreenTpModeInvisibleCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (ToneScreenFactory.evaluateToneMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (ToneScreenFactory.evaluateToneMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (ToneScreenFactory.evaluateToneMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 92: {
                ((LabelCellWidget)hMIViewArray[0]).setVisible(ToneScreenFactory.evaluateToneMainScreenTitleScanVisibleCondition());
                break;
            }
            case 272: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!ToneScreenFactory.evaluateToneMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 303: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkSWSWDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenSkNWLabelHideForBasicCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkNWGreyOutCondition());
                break;
            }
            case 312: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkSWSWDisabledCondition());
                break;
            }
            case 10006: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(ToneScreenFactory.evaluateToneMainScreenSiriusImageOnlyVisibleInSDARSCondition());
                ((ChoiceLabelCellWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenTitleBandInvisibleInSDARSCondition());
                break;
            }
            case 20030: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!ToneScreenFactory.evaluateToneMainScreenNewMixModeHideCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkNWGreyOutCondition());
                break;
            }
            case 20054: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkNWGreyOutCondition());
                break;
            }
            case 20295: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!ToneScreenFactory.evaluateToneMainScreenNewMixModeHideCondition());
                break;
            }
            case 20350: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(ToneScreenFactory.evaluateToneMainScreenRepeatPlaylistShowOnlyIfPlaylistCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 100004: {
                ((ContainerCellWidget)hMIViewArray[0]).setVisible(ToneScreenFactory.evaluateToneMainScreenTitleTunerTunerTitlelineVisibleCondition());
                ((ContainerCellWidget)hMIViewArray[1]).setVisible(ToneScreenFactory.evaluateToneMainScreenTitleMediaShowMediaTitlelineCondition());
                break;
            }
            case 100023: {
                ((RotaryWidgetEvolution)hMIViewArray[0]).setEnabled(!ToneScreenFactory.evaluateToneVolNavScreenRotaryDisabled21Condition());
                break;
            }
            default:
        }
    }

    public void executeConditiontoneVolSDSScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkSWSWDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenSkNWLabelHideForBasicCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkNWGreyOutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(ToneScreenFactory.evaluateToneMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!ToneScreenFactory.evaluateToneMainScreenTpModeInvisibleCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (ToneScreenFactory.evaluateToneMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (ToneScreenFactory.evaluateToneMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (ToneScreenFactory.evaluateToneMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 92: {
                ((LabelCellWidget)hMIViewArray[0]).setVisible(ToneScreenFactory.evaluateToneMainScreenTitleScanVisibleCondition());
                break;
            }
            case 272: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!ToneScreenFactory.evaluateToneMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 303: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkSWSWDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenSkNWLabelHideForBasicCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkNWGreyOutCondition());
                break;
            }
            case 312: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkSWSWDisabledCondition());
                break;
            }
            case 10006: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(ToneScreenFactory.evaluateToneMainScreenSiriusImageOnlyVisibleInSDARSCondition());
                ((ChoiceLabelCellWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenTitleBandInvisibleInSDARSCondition());
                break;
            }
            case 20030: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!ToneScreenFactory.evaluateToneMainScreenNewMixModeHideCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkNWGreyOutCondition());
                break;
            }
            case 20054: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkNWGreyOutCondition());
                break;
            }
            case 20295: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!ToneScreenFactory.evaluateToneMainScreenNewMixModeHideCondition());
                break;
            }
            case 20350: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(ToneScreenFactory.evaluateToneMainScreenRepeatPlaylistShowOnlyIfPlaylistCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 100004: {
                ((ContainerCellWidget)hMIViewArray[0]).setVisible(ToneScreenFactory.evaluateToneMainScreenTitleTunerTunerTitlelineVisibleCondition());
                ((ContainerCellWidget)hMIViewArray[1]).setVisible(ToneScreenFactory.evaluateToneMainScreenTitleMediaShowMediaTitlelineCondition());
                break;
            }
            case 100024: {
                ((RotaryWidgetEvolution)hMIViewArray[0]).setEnabled(!ToneScreenFactory.evaluateToneVolSDSScreenRotaryDisabledCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontoneVolTPScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkSWSWDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenSkNWLabelHideForBasicCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkNWGreyOutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(ToneScreenFactory.evaluateToneMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!ToneScreenFactory.evaluateToneMainScreenTpModeInvisibleCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (ToneScreenFactory.evaluateToneMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (ToneScreenFactory.evaluateToneMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (ToneScreenFactory.evaluateToneMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 92: {
                ((LabelCellWidget)hMIViewArray[0]).setVisible(ToneScreenFactory.evaluateToneMainScreenTitleScanVisibleCondition());
                break;
            }
            case 272: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!ToneScreenFactory.evaluateToneMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 303: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkSWSWDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenSkNWLabelHideForBasicCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkNWGreyOutCondition());
                break;
            }
            case 312: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkSWSWDisabledCondition());
                break;
            }
            case 10006: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(ToneScreenFactory.evaluateToneMainScreenSiriusImageOnlyVisibleInSDARSCondition());
                ((ChoiceLabelCellWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenTitleBandInvisibleInSDARSCondition());
                break;
            }
            case 20030: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!ToneScreenFactory.evaluateToneMainScreenNewMixModeHideCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkNWGreyOutCondition());
                break;
            }
            case 20054: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkNWGreyOutCondition());
                break;
            }
            case 20295: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!ToneScreenFactory.evaluateToneMainScreenNewMixModeHideCondition());
                break;
            }
            case 20350: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(ToneScreenFactory.evaluateToneMainScreenRepeatPlaylistShowOnlyIfPlaylistCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 100004: {
                ((ContainerCellWidget)hMIViewArray[0]).setVisible(ToneScreenFactory.evaluateToneMainScreenTitleTunerTunerTitlelineVisibleCondition());
                ((ContainerCellWidget)hMIViewArray[1]).setVisible(ToneScreenFactory.evaluateToneMainScreenTitleMediaShowMediaTitlelineCondition());
                break;
            }
            case 100025: {
                ((RotaryWidgetEvolution)hMIViewArray[0]).setEnabled(!ToneScreenFactory.evaluateToneVolTPScreenRotaryDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontoneVolTelScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkSWSWDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenSkNWLabelHideForBasicCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkNWGreyOutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(ToneScreenFactory.evaluateToneMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!ToneScreenFactory.evaluateToneMainScreenTpModeInvisibleCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenTpModeInvisible10Condition());
                break;
            }
            case 86: {
                if (ToneScreenFactory.evaluateToneMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (ToneScreenFactory.evaluateToneMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (ToneScreenFactory.evaluateToneMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 92: {
                ((LabelCellWidget)hMIViewArray[0]).setVisible(ToneScreenFactory.evaluateToneMainScreenTitleScanVisibleCondition());
                break;
            }
            case 272: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!ToneScreenFactory.evaluateToneMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 303: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkSWSWDisabledCondition());
                ((ChoiceLabelWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenSkNWLabelHideForBasicCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkNWGreyOutCondition());
                break;
            }
            case 312: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkSWSWDisabledCondition());
                break;
            }
            case 10006: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(ToneScreenFactory.evaluateToneMainScreenSiriusImageOnlyVisibleInSDARSCondition());
                ((ChoiceLabelCellWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenTitleBandInvisibleInSDARSCondition());
                break;
            }
            case 20030: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!ToneScreenFactory.evaluateToneMainScreenNewMixModeHideCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkNWGreyOutCondition());
                break;
            }
            case 20054: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!ToneScreenFactory.evaluateToneMainScreenSkNWGreyOutCondition());
                break;
            }
            case 20295: {
                ((ChoiceImageCellWidget)hMIViewArray[0]).setVisible(!ToneScreenFactory.evaluateToneMainScreenNewMixModeHideCondition());
                break;
            }
            case 20350: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(ToneScreenFactory.evaluateToneMainScreenRepeatPlaylistShowOnlyIfPlaylistCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(!ToneScreenFactory.evaluateToneMainScreenChoiceImageCellMediaHideRepeatScopeIconCondition());
                break;
            }
            case 100004: {
                ((ContainerCellWidget)hMIViewArray[0]).setVisible(ToneScreenFactory.evaluateToneMainScreenTitleTunerTunerTitlelineVisibleCondition());
                ((ContainerCellWidget)hMIViewArray[1]).setVisible(ToneScreenFactory.evaluateToneMainScreenTitleMediaShowMediaTitlelineCondition());
                break;
            }
            case 100026: {
                ((RotaryWidgetEvolution)hMIViewArray[0]).setEnabled(!ToneScreenFactory.evaluateToneVolTelScreenRotaryDisabledCondition());
                break;
            }
            default:
        }
    }

    static {
        refWidgets = new AbstractWidget[33];
    }
}

