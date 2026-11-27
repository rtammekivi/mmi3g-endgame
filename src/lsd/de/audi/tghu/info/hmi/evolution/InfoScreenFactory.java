/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.info.hmi.evolution;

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
import de.audi.tghu.hmi.view.ActionWidget;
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
import de.audi.tghu.hmi.view.MultilineLabelWidget;
import de.audi.tghu.hmi.view.RotaryActionWidget;
import de.audi.tghu.hmi.view.ScreenWidget;
import de.audi.tghu.hmi.view.TemperatureCellWidget;
import de.audi.tghu.hmi.view.evolution.CommonWidgetTemplatesEvolution;
import de.audi.tghu.hmi.view.evolution.RotaryWidgetEvolution;
import de.audi.tghu.hmi.view.evolution.SoftKeyWidgetEvolution;
import de.audi.tghu.hmi.view.evolution.StatusBarWidgetEvolution;
import de.audi.tghu.info.hmi.evolution.FontFactory;
import de.audi.tghu.info.hmi.evolution.InfoScreenBag1;
import fi.hybrid.a2dg.SolidPaint;
import java.util.NoSuchElementException;

public class InfoScreenFactory
extends AbstractScreenFactory {
    static SolidPaint[] paints = new SolidPaint[7];
    static SolidPaint[][] paintArrays = new SolidPaint[7][];
    private static HMIService hmiService;
    private static final int SIZE = 24;
    public static AbstractWidget[] refWidgets;
    private static final int MODULE_ID = 5;
    private static InfoScreenFactory screenFactory;

    private static SolidPaint getPaint(int n) {
        if (paints[n] != null) {
            return paints[n];
        }
        switch (n) {
            case 0: {
                InfoScreenFactory.paints[0] = new SolidPaint(-16777216);
                break;
            }
            case 1: {
                InfoScreenFactory.paints[1] = new SolidPaint(-13657089);
                break;
            }
            case 2: {
                InfoScreenFactory.paints[2] = new SolidPaint(-8355712);
                break;
            }
            case 3: {
                InfoScreenFactory.paints[3] = new SolidPaint(-1);
                break;
            }
            case 4: {
                InfoScreenFactory.paints[4] = new SolidPaint(-9004872);
                break;
            }
            case 5: {
                InfoScreenFactory.paints[5] = new SolidPaint(-11513776);
                break;
            }
            case 6: {
                InfoScreenFactory.paints[6] = new SolidPaint(-9006489);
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
                InfoScreenFactory.paintArrays[0] = new SolidPaint[]{InfoScreenFactory.getPaint(0), InfoScreenFactory.getPaint(1), InfoScreenFactory.getPaint(2), InfoScreenFactory.getPaint(3)};
                break;
            }
            case 1: {
                InfoScreenFactory.paintArrays[1] = new SolidPaint[]{InfoScreenFactory.getPaint(0), InfoScreenFactory.getPaint(4), InfoScreenFactory.getPaint(5), InfoScreenFactory.getPaint(1)};
                break;
            }
            case 2: {
                InfoScreenFactory.paintArrays[2] = new SolidPaint[]{InfoScreenFactory.getPaint(0), InfoScreenFactory.getPaint(4), InfoScreenFactory.getPaint(2), InfoScreenFactory.getPaint(3)};
                break;
            }
            case 3: {
                InfoScreenFactory.paintArrays[3] = new SolidPaint[]{InfoScreenFactory.getPaint(0), InfoScreenFactory.getPaint(0), InfoScreenFactory.getPaint(2), InfoScreenFactory.getPaint(3)};
                break;
            }
            case 4: {
                InfoScreenFactory.paintArrays[4] = new SolidPaint[]{InfoScreenFactory.getPaint(0), InfoScreenFactory.getPaint(3), InfoScreenFactory.getPaint(2), InfoScreenFactory.getPaint(3)};
                break;
            }
            case 5: {
                InfoScreenFactory.paintArrays[5] = new SolidPaint[]{InfoScreenFactory.getPaint(0), InfoScreenFactory.getPaint(4), InfoScreenFactory.getPaint(2), InfoScreenFactory.getPaint(3), InfoScreenFactory.getPaint(0), InfoScreenFactory.getPaint(6), InfoScreenFactory.getPaint(5), InfoScreenFactory.getPaint(3)};
                break;
            }
            case 6: {
                InfoScreenFactory.paintArrays[6] = new SolidPaint[]{InfoScreenFactory.getPaint(0), InfoScreenFactory.getPaint(4), InfoScreenFactory.getPaint(4), InfoScreenFactory.getPaint(4)};
                break;
            }
            default: {
                Framework.getLogChannel("ScreenFactory").log(10000, "Invalid paint array id " + n + ".");
            }
        }
        return paintArrays[n];
    }

    private InfoScreenFactory() {
        super(5, 24);
    }

    public static InfoScreenFactory getInstance() {
        if (screenFactory == null) {
            screenFactory = new InfoScreenFactory();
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
        return "HMIInfoEvolution";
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
            case 50001: {
                return InfoScreenBag1.infoMain(this);
            }
            case 50002: {
                return InfoScreenBag1.infoTMCNoMessage(this);
            }
            case 50003: {
                return InfoScreenBag1.infoTMCDetail(this);
            }
            case 50004: {
                return InfoScreenBag1.infoMapMain(this);
            }
            case 50005: {
                return InfoScreenBag1.infoTPMemoNoMessage(this);
            }
            case 50006: {
                return InfoScreenBag1.infoTPMemoList(this);
            }
            case 50007: {
                return InfoScreenBag1.infoSetupMain(this);
            }
            case 50008: {
                return InfoScreenBag1.infoSetupMemoTimer(this);
            }
            case 50009: {
                return InfoScreenBag1.infoReadOutOverview(this);
            }
            case 50010: {
                return InfoScreenBag1.infoReadOutDetail(this);
            }
            case 50011: {
                return InfoScreenBag1.infoTPMemoRecording(this);
            }
            case 50012: {
                return InfoScreenBag1.infoSetupVolNavTMC(this);
            }
            case 50013: {
                return InfoScreenBag1.infoSetupVolDec(this);
            }
            case 50014: {
                return InfoScreenBag1.infoSetupVolTP(this);
            }
            case 50015: {
                return InfoScreenBag1.infoReadoutMap(this);
            }
            case 50016: {
                return InfoScreenBag1.infoMapMainBasic(this);
            }
            case 50017: {
                return InfoScreenBag1.infoReadoutMapBasic(this);
            }
            case 50018: {
                return InfoScreenBag1.infoTrafficFlow(this);
            }
            case 50019: {
                return InfoScreenBag1.infoTMCNoMessageNAR(this);
            }
            case 50020: {
                return InfoScreenBag1.infoTMCExtreme(this);
            }
            case 50021: {
                return InfoScreenBag1.infoSetupMainNAR(this);
            }
            case 50022: {
                return InfoScreenBag1.infoNoAvailableNavi(this);
            }
            case 50023: {
                return InfoScreenBag1.infoNARTrafficServiceNA(this);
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
                LabelCellWidget labelCellWidget = new LabelCellWidget();
                labelCellWidget.setTextId(57014);
                labelCellWidget.setAlignment(2, 0, 0, -1);
                ChoiceImageCellWidget choiceImageCellWidget = new ChoiceImageCellWidget();
                choiceImageCellWidget.setBitmaps(new int[]{8041, 58000, 58001});
                choiceImageCellWidget.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget.setModelID(71);
                InfoScreenFactory.refWidgets[1] = choiceImageCellWidget;
                ImageCellWidget imageCellWidget = new ImageCellWidget();
                imageCellWidget.setAlignment(2, 0, 0, -1);
                imageCellWidget.setBitmaps(new int[]{-1});
                InfoScreenFactory.refWidgets[2] = imageCellWidget;
                ContainerCellWidget containerCellWidget = new ContainerCellWidget(203, 4, 390, 50);
                containerCellWidget.setCellSpacing(5);
                containerCellWidget.setAlignment(2, 0, 0, -1);
                containerCellWidget.setFonts(FontFactory.getFonts(1));
                containerCellWidget.add(labelCellWidget);
                containerCellWidget.add(choiceImageCellWidget);
                containerCellWidget.add(imageCellWidget);
                abstractWidget = containerCellWidget;
                break;
            }
            case 3: {
                LabelWidget labelWidget = CommonWidgetTemplatesEvolution.createEvolutionSKNWLabel(57016, InfoScreenFactory.getPaintArray(1));
                labelWidget.setEnabled(false);
                InfoScreenFactory.refWidgets[4] = labelWidget;
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKNW(new int[]{-1, 8311, 8312, -1, 8313, -1, 8314, 8017, -1, 8315});
                softKeyWidgetEvolution.add(labelWidget);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 5: {
                LabelWidget labelWidget = CommonWidgetTemplatesEvolution.createEvolutionSKSWLabel(57017, InfoScreenFactory.getPaintArray(1));
                labelWidget.setEnabled(false);
                labelWidget.setVisible(false);
                LabelWidget labelWidget2 = CommonWidgetTemplatesEvolution.createEvolutionSKSWLabel(57018, InfoScreenFactory.getPaintArray(1));
                labelWidget2.setEnabled(false);
                labelWidget2.setVisible(false);
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKSW(new int[]{-1, 8316, 8317, -1, 8318, -1, 8319, 8023, -1, 8320});
                softKeyWidgetEvolution.setEnabled(false);
                softKeyWidgetEvolution.add(labelWidget);
                softKeyWidgetEvolution.add(labelWidget2);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 6: {
                LabelWidget labelWidget = CommonWidgetTemplatesEvolution.createEvolutionSKSELabel(57019, InfoScreenFactory.getPaintArray(1));
                labelWidget.setEnabled(false);
                InfoScreenFactory.refWidgets[7] = labelWidget;
                LabelWidget labelWidget3 = CommonWidgetTemplatesEvolution.createEvolutionSKSELabel(57020, InfoScreenFactory.getPaintArray(1));
                labelWidget3.setEnabled(false);
                labelWidget3.setVisible(false);
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKSE(new int[]{-1, 8321, 8322, -1, 8323, -1, 8324, 8029, -1, 8325});
                softKeyWidgetEvolution.add(labelWidget);
                softKeyWidgetEvolution.add(labelWidget3);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 8: {
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKNE(new int[]{-1, 8326, 8327, -1, 8328, -1, 8329, 8035, -1, 8330});
                softKeyWidgetEvolution.setEnabled(false);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 9: {
                ClockCellWidget clockCellWidget = new ClockCellWidget();
                clockCellWidget.setBitmaps(new int[]{8243, 8244});
                clockCellWidget.setAlignment(2, 0, 0, -1);
                clockCellWidget.setModelID(10);
                InfoScreenFactory.refWidgets[10] = clockCellWidget;
                ChoiceImageCellWidget choiceImageCellWidget = new ChoiceImageCellWidget();
                choiceImageCellWidget.setBitmaps(new int[]{8041, 8332, 8333, 8334, 8335, 8336, 8337});
                choiceImageCellWidget.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget.setModelID(30235);
                InfoScreenFactory.refWidgets[11] = choiceImageCellWidget;
                ChoiceImageCellWidget choiceImageCellWidget2 = new ChoiceImageCellWidget();
                choiceImageCellWidget2.setBitmaps(new int[]{8041, 8338, 8339, 8340, 8341, 8342, 8343});
                choiceImageCellWidget2.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget2.setModelID(110072);
                InfoScreenFactory.refWidgets[12] = choiceImageCellWidget2;
                ChoiceImageCellWidget choiceImageCellWidget3 = new ChoiceImageCellWidget();
                choiceImageCellWidget3.setBitmaps(new int[]{8041, 8344, 8345});
                choiceImageCellWidget3.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget3.setModelID(30262);
                InfoScreenFactory.refWidgets[13] = choiceImageCellWidget3;
                ChoiceImageCellWidget choiceImageCellWidget4 = new ChoiceImageCellWidget();
                choiceImageCellWidget4.setBitmaps(new int[]{8041, 8346});
                choiceImageCellWidget4.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget4.setModelID(30181);
                InfoScreenFactory.refWidgets[14] = choiceImageCellWidget4;
                ChoiceImageCellWidget choiceImageCellWidget5 = new ChoiceImageCellWidget();
                choiceImageCellWidget5.setBitmaps(new int[]{8041, 8347, 8348, 8349, 8350});
                choiceImageCellWidget5.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget5.setModelID(30208);
                InfoScreenFactory.refWidgets[15] = choiceImageCellWidget5;
                ChoiceImageCellWidget choiceImageCellWidget6 = new ChoiceImageCellWidget();
                choiceImageCellWidget6.setBitmaps(new int[]{8041, 8351, 8352});
                choiceImageCellWidget6.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget6.setModelID(30291);
                InfoScreenFactory.refWidgets[16] = choiceImageCellWidget6;
                ChoiceImageCellWidget choiceImageCellWidget7 = new ChoiceImageCellWidget();
                choiceImageCellWidget7.setBitmaps(new int[]{8041, 8353});
                choiceImageCellWidget7.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget7.setModelID(100017);
                InfoScreenFactory.refWidgets[17] = choiceImageCellWidget7;
                LabelCellWidget labelCellWidget = new LabelCellWidget();
                labelCellWidget.setFonts(FontFactory.getFonts(2));
                labelCellWidget.setModelID(73);
                InfoScreenFactory.refWidgets[18] = labelCellWidget;
                ChoiceImageCellWidget choiceImageCellWidget8 = new ChoiceImageCellWidget();
                choiceImageCellWidget8.setBitmaps(new int[]{8064, 8064, 8064, 8064, 8065, 8065, 8065, 8065});
                choiceImageCellWidget8.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget8.setModelID(48);
                InfoScreenFactory.refWidgets[19] = choiceImageCellWidget8;
                ChoiceLabelCellWidget choiceLabelCellWidget = new ChoiceLabelCellWidget();
                choiceLabelCellWidget.setContent(new int[]{57023, 57024, 57023, 57025, 57023, 57023, 57023});
                choiceLabelCellWidget.setAlignment(2, 0, 0, -1);
                choiceLabelCellWidget.setPaints(InfoScreenFactory.getPaintArray(3));
                choiceLabelCellWidget.setFonts(FontFactory.getFonts(3));
                choiceLabelCellWidget.setModelID(48);
                InfoScreenFactory.refWidgets[20] = choiceLabelCellWidget;
                ChoiceLabelCellWidget choiceLabelCellWidget2 = new ChoiceLabelCellWidget();
                choiceLabelCellWidget2.setContent(new int[]{57023, 57026, 57027});
                choiceLabelCellWidget2.setPaints(InfoScreenFactory.getPaintArray(3));
                choiceLabelCellWidget2.setFonts(FontFactory.getFonts(2));
                choiceLabelCellWidget2.setModelID(69);
                choiceLabelCellWidget2.setReplacementIDs(new int[]{68});
                InfoScreenFactory.refWidgets[21] = choiceLabelCellWidget2;
                ImageCellWidget imageCellWidget = new ImageCellWidget();
                imageCellWidget.setAlignment(2, 0, 0, -1);
                imageCellWidget.setBitmaps(new int[]{8066, 8567});
                LabelCellWidget labelCellWidget2 = new LabelCellWidget();
                labelCellWidget2.setTextId(57028);
                labelCellWidget2.setAlignment(2, 0, 0, -1);
                labelCellWidget2.setPaints(InfoScreenFactory.getPaintArray(3));
                labelCellWidget2.setFonts(FontFactory.getFonts(2));
                TemperatureCellWidget temperatureCellWidget = new TemperatureCellWidget();
                temperatureCellWidget.setAlignment(2, 0, 0, -1);
                temperatureCellWidget.setModelID(85);
                InfoScreenFactory.refWidgets[22] = temperatureCellWidget;
                ChoiceImageCellWidget choiceImageCellWidget9 = new ChoiceImageCellWidget();
                choiceImageCellWidget9.setBitmaps(new int[]{8041, 8557, 8558});
                choiceImageCellWidget9.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget9.setModelID(80794);
                InfoScreenFactory.refWidgets[23] = choiceImageCellWidget9;
                StatusBarWidgetEvolution statusBarWidgetEvolution = new StatusBarWidgetEvolution(209, 422, 382, 33);
                statusBarWidgetEvolution.setBitmaps(new int[]{8037, 8331});
                statusBarWidgetEvolution.setSDSHelpTextIDs(new int[]{57021, 57022});
                statusBarWidgetEvolution.setPaints(InfoScreenFactory.getPaintArray(2));
                statusBarWidgetEvolution.setFonts(FontFactory.getFonts(3));
                statusBarWidgetEvolution.add(clockCellWidget, 1);
                statusBarWidgetEvolution.add(choiceImageCellWidget, 2);
                statusBarWidgetEvolution.add(choiceImageCellWidget2, 3);
                statusBarWidgetEvolution.add(choiceImageCellWidget3, 4);
                statusBarWidgetEvolution.add(choiceImageCellWidget4, 9);
                statusBarWidgetEvolution.add(choiceImageCellWidget5, 10);
                statusBarWidgetEvolution.add(choiceImageCellWidget6, 6);
                statusBarWidgetEvolution.add(choiceImageCellWidget7, 5);
                statusBarWidgetEvolution.add(labelCellWidget, 30);
                statusBarWidgetEvolution.add(choiceImageCellWidget8, 11);
                statusBarWidgetEvolution.add(choiceLabelCellWidget, 12);
                statusBarWidgetEvolution.add(choiceLabelCellWidget2, 16);
                statusBarWidgetEvolution.add(imageCellWidget, 15);
                statusBarWidgetEvolution.add(labelCellWidget2, 17);
                statusBarWidgetEvolution.add(temperatureCellWidget, 14);
                statusBarWidgetEvolution.add(choiceImageCellWidget9, 19);
                abstractWidget = statusBarWidgetEvolution;
                break;
            }
            case 24: {
                LabelWidget labelWidget = CommonWidgetTemplatesEvolution.createEvolutionSKSWLabel(57017, InfoScreenFactory.getPaintArray(1));
                labelWidget.setEnabled(false);
                labelWidget.setVisible(false);
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKSW(new int[]{-1, 8316, 8317, -1, 8318, -1, 8319, 8023, -1, 8320});
                softKeyWidgetEvolution.setEnabled(false);
                softKeyWidgetEvolution.add(labelWidget);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 25: {
                LabelWidget labelWidget = CommonWidgetTemplatesEvolution.createEvolutionSKSELabel(57019, InfoScreenFactory.getPaintArray(1));
                labelWidget.setEnabled(false);
                InfoScreenFactory.refWidgets[26] = labelWidget;
                LabelWidget labelWidget4 = CommonWidgetTemplatesEvolution.createEvolutionSKSELabel(57020, InfoScreenFactory.getPaintArray(1));
                labelWidget4.setEnabled(false);
                labelWidget4.setVisible(false);
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKSE(new int[]{-1, 8321, 8322, -1, 8323, -1, 8324, 8029, -1, 8325});
                softKeyWidgetEvolution.setEnabled(false);
                softKeyWidgetEvolution.add(labelWidget);
                softKeyWidgetEvolution.add(labelWidget4);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 27: {
                LabelWidget labelWidget = CommonWidgetTemplatesEvolution.createEvolutionSKNWLabel(57016, InfoScreenFactory.getPaintArray(1));
                labelWidget.setEnabled(false);
                InfoScreenFactory.refWidgets[28] = labelWidget;
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKNW(new int[]{-1, 8311, 8312, -1, 8313, -1, 8314, 8017, -1, 8315});
                softKeyWidgetEvolution.add(labelWidget);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 29: {
                LabelWidget labelWidget = CommonWidgetTemplatesEvolution.getEvolutionTitleLabel(57039);
                labelWidget.setFonts(FontFactory.getFonts(1));
                abstractWidget = labelWidget;
                break;
            }
            case 30: {
                LabelWidget labelWidget = CommonWidgetTemplatesEvolution.createEvolutionSKNWLabel(57053, InfoScreenFactory.getPaintArray(1));
                InfoScreenFactory.refWidgets[31] = labelWidget;
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKNW(new int[]{-1, 8311, 8312, -1, 8313, -1, 8314, 8017, -1, 8315});
                softKeyWidgetEvolution.add(labelWidget);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 32: {
                LabelWidget labelWidget = CommonWidgetTemplatesEvolution.createEvolutionSKSELabel(57054, InfoScreenFactory.getPaintArray(1));
                labelWidget.setEnabled(false);
                InfoScreenFactory.refWidgets[33] = labelWidget;
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKSE(new int[]{-1, 8321, 8322, -1, 8323, -1, 8324, 8029, -1, 8325});
                softKeyWidgetEvolution.add(labelWidget);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 34: {
                LabelWidget labelWidget = CommonWidgetTemplatesEvolution.createEvolutionSKNELabel(57055, InfoScreenFactory.getPaintArray(1));
                labelWidget.setEnabled(false);
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKNE(new int[]{-1, 8326, 8327, -1, 8328, -1, 8329, 8035, -1, 8330});
                softKeyWidgetEvolution.add(labelWidget);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 35: {
                LabelWidget labelWidget = CommonWidgetTemplatesEvolution.createEvolutionSKSWLabel(57056, InfoScreenFactory.getPaintArray(1));
                labelWidget.setEnabled(false);
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKSW(new int[]{-1, 8316, 8317, -1, 8318, -1, 8319, 8023, -1, 8320});
                softKeyWidgetEvolution.add(labelWidget);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 36: {
                LabelWidget labelWidget = CommonWidgetTemplatesEvolution.createEvolutionSKSWLabel(57017, InfoScreenFactory.getPaintArray(1));
                labelWidget.setEnabled(false);
                InfoScreenFactory.refWidgets[37] = labelWidget;
                LabelWidget labelWidget5 = CommonWidgetTemplatesEvolution.createEvolutionSKSWLabel(57018, InfoScreenFactory.getPaintArray(1));
                labelWidget5.setEnabled(false);
                labelWidget5.setVisible(false);
                InfoScreenFactory.refWidgets[38] = labelWidget5;
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKSW(new int[]{-1, 8316, 8317, -1, 8318, -1, 8319, 8023, -1, 8320});
                softKeyWidgetEvolution.add(labelWidget);
                softKeyWidgetEvolution.add(labelWidget5);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            default: {
                Framework.getLogChannel("ScreenFactory").log(10000, "Invalid reference widget id " + n + ".");
            }
        }
        InfoScreenFactory.refWidgets[n] = abstractWidget;
        return abstractWidget;
    }

    private static boolean evaluateInfoMainScreenSkSELabelHideIfNoNaviInstalledOrNARCondition() {
        try {
            return SysConst.getSysConst(23) == 1 && SysConst.getSysConst(29) != 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateInfoMainScreenSkSENavInstalledAndSHowInMapPossibleCondition() {
        try {
            return SysConst.getSysConst(23) == 1 && ((ChoiceModel)InfoScreenFactory.getModel(50037)).getValue() == 0 && SysConst.getSysConst(29) != 1 && ((ChoiceModel)InfoScreenFactory.getModel(33)).getValue() != 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateInfoMainScreenSkNWLabelHUVariantNARCondition() {
        try {
            return SysConst.getSysConst(29) == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateInfoMainScreenSkNWHUVariantNARCondition() {
        try {
            return SysConst.getSysConst(29) == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateInfoMainScreenTpIconNoNaviInstalledAndTPMemoCondition() {
        try {
            return SysConst.getSysConst(23) == 0 && ((ChoiceModel)InfoScreenFactory.getModel(72)).getValue() > 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateInfoMainScreenTmcIconHUNavigationInstalledCondition() {
        try {
            return SysConst.getSysConst(23) == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateInfoMainScreenTemperatureCellTemperatureVisibleCondition() {
        try {
            return ((ChoiceModel)InfoScreenFactory.getModel(65)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateInfoMainScreenTemperatureCellTemperatureShowValueCondition() {
        try {
            return ((ChoiceModel)InfoScreenFactory.getModel(86)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateInfoMainScreenTemperatureCellTemperatureShowLowCondition() {
        try {
            return ((ChoiceModel)InfoScreenFactory.getModel(86)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateInfoMainScreenTemperatureCellTemperatureShowHighCondition() {
        try {
            return ((ChoiceModel)InfoScreenFactory.getModel(86)).getValue() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateInfoMapMainScreenSkSELabelNARHUVariantNARCondition() {
        try {
            return SysConst.getSysConst(29) == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateInfoMapMainScreenSkSELabelHUVariantNARCondition() {
        try {
            return SysConst.getSysConst(29) == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateInfoMapMainScreenSkSELabelMapNARHUVariantNARCondition() {
        try {
            return SysConst.getSysConst(29) == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateInfoMapMainScreenSkSELabelMapHUVariantNARCondition() {
        try {
            return SysConst.getSysConst(29) == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateInfoMapMainScreenSkNWLabelMapHUVariantNARCondition() {
        try {
            return SysConst.getSysConst(29) == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateInfoMapMainScreenTemperatureCellTemperatureVisibleCondition() {
        try {
            return ((ChoiceModel)InfoScreenFactory.getModel(65)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateInfoMapMainScreenTemperatureCellTemperatureShowValueCondition() {
        try {
            return ((ChoiceModel)InfoScreenFactory.getModel(86)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateInfoMapMainScreenTemperatureCellTemperatureShowLowCondition() {
        try {
            return ((ChoiceModel)InfoScreenFactory.getModel(86)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateInfoMapMainScreenTemperatureCellTemperatureShowHighCondition() {
        try {
            return ((ChoiceModel)InfoScreenFactory.getModel(86)).getValue() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateInfoMapMainBasicScreenTemperatureCellTemperatureVisibleCondition() {
        try {
            return ((ChoiceModel)InfoScreenFactory.getModel(65)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateInfoMapMainBasicScreenTemperatureCellTemperatureShowValueCondition() {
        try {
            return ((ChoiceModel)InfoScreenFactory.getModel(86)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateInfoMapMainBasicScreenTemperatureCellTemperatureShowLowCondition() {
        try {
            return ((ChoiceModel)InfoScreenFactory.getModel(86)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateInfoMapMainBasicScreenTemperatureCellTemperatureShowHighCondition() {
        try {
            return ((ChoiceModel)InfoScreenFactory.getModel(86)).getValue() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateInfoNoAvailableNaviScreenSkSELabelHideIfNoNaviInstalledOrNARCondition() {
        try {
            return SysConst.getSysConst(23) == 1 && SysConst.getSysConst(29) != 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateInfoReadOutDetailScreenShowInMapNARHUVariantNARCondition() {
        try {
            return SysConst.getSysConst(29) == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateInfoReadOutDetailScreenReturnButtonLastEntry222Condition() {
        try {
            return ((ChoiceModel)InfoScreenFactory.getModel(50017)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateInfoReadOutDetailScreenReturnButtonDisabled19Condition() {
        try {
            return ((ChoiceModel)InfoScreenFactory.getModel(50013)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateInfoReadOutDetailScreenNextMessageLastEntry32Condition() {
        try {
            return ((ChoiceModel)InfoScreenFactory.getModel(50017)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateInfoReadOutDetailScreenNextMessageDisabled18Condition() {
        try {
            return ((ChoiceModel)InfoScreenFactory.getModel(50013)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateInfoReadOutOverviewScreenSkSWLabelNARHUVariantNARCondition() {
        try {
            return SysConst.getSysConst(29) == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateInfoReadOutOverviewScreenSkSWLabelHUVariantNARCondition() {
        try {
            return SysConst.getSysConst(29) == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateInfoReadoutMapScreenSkSWLabelNARHUVariantNARCondition() {
        try {
            return SysConst.getSysConst(29) == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateInfoReadoutMapScreenSkSWLabelHUVariantNARCondition() {
        try {
            return SysConst.getSysConst(29) == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateInfoReadoutMapScreenSkSELabelMapNARHUVariantNARCondition() {
        try {
            return SysConst.getSysConst(29) == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateInfoReadoutMapScreenSkSELabelMapHUVariantNARCondition() {
        try {
            return SysConst.getSysConst(29) == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateInfoReadoutMapScreenSkSWLabelMapNARHUVariantNARCondition() {
        try {
            return SysConst.getSysConst(29) == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateInfoReadoutMapScreenSkSWLabelMapHUVariantNARCondition() {
        try {
            return SysConst.getSysConst(29) == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateInfoReadoutMapScreenSkNWLabelMapHUVariantNARCondition() {
        try {
            return SysConst.getSysConst(29) == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateInfoReadoutMapScreenTemperatureCellTemperatureVisibleCondition() {
        try {
            return ((ChoiceModel)InfoScreenFactory.getModel(65)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateInfoReadoutMapScreenTemperatureCellTemperatureShowValueCondition() {
        try {
            return ((ChoiceModel)InfoScreenFactory.getModel(86)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateInfoReadoutMapScreenTemperatureCellTemperatureShowLowCondition() {
        try {
            return ((ChoiceModel)InfoScreenFactory.getModel(86)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateInfoReadoutMapScreenTemperatureCellTemperatureShowHighCondition() {
        try {
            return ((ChoiceModel)InfoScreenFactory.getModel(86)).getValue() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateInfoReadoutMapBasicScreenTemperatureCellTemperatureVisibleCondition() {
        try {
            return ((ChoiceModel)InfoScreenFactory.getModel(65)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateInfoReadoutMapBasicScreenTemperatureCellTemperatureShowValueCondition() {
        try {
            return ((ChoiceModel)InfoScreenFactory.getModel(86)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateInfoReadoutMapBasicScreenTemperatureCellTemperatureShowLowCondition() {
        try {
            return ((ChoiceModel)InfoScreenFactory.getModel(86)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateInfoReadoutMapBasicScreenTemperatureCellTemperatureShowHighCondition() {
        try {
            return ((ChoiceModel)InfoScreenFactory.getModel(86)).getValue() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateInfoSetupMainScreenSkSELabelEOLBluetoothpresentCondition() {
        try {
            return SysConst.getSysConst(43) == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateInfoSetupMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition() {
        try {
            return SysConst.getSysConst(43) == 1 && ((ChoiceModel)InfoScreenFactory.getModel(61)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateInfoSetupMainScreenNaviAnnVolumeHUNavigationInstalledCondition() {
        try {
            return SysConst.getSysConst(23) == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateInfoSetupMainScreenNaviAnnVolumeDisableCondition() {
        try {
            return ((RangeModel)InfoScreenFactory.getModel(100023)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateInfoSetupMainScreenAnnDuringTelHUNavigationInstalledCondition() {
        try {
            return SysConst.getSysConst(23) == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateInfoSetupMainScreenTmcAnnouncementBasicNavInstalled2Condition() {
        try {
            return SysConst.getSysConst(23) == 1 && SysConst.getSysConst(28) == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateInfoSetupMainScreenTmcAnnouncementNavInstalled2Condition() {
        try {
            return SysConst.getSysConst(23) == 1 && SysConst.getSysConst(28) != 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateInfoSetupMainScreenSkSWAppSettingsInitializedCondition() {
        try {
            return ((ChoiceModel)InfoScreenFactory.getModel(61)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateInfoSetupMainScreenSkNEAppSettingsInitializedCondition() {
        try {
            return ((ChoiceModel)InfoScreenFactory.getModel(61)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateInfoSetupMainScreenSkNWTimeSettingsSoftkeygreyoutCondition() {
        try {
            return ((ChoiceModel)InfoScreenFactory.getModel(79)).getStatus() == 0 || ((ChoiceModel)InfoScreenFactory.getModel(61)).getValue() != 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateInfoSetupMainScreenSkNWLabelTimeSettingsSoftleyhideCondition() {
        try {
            return ((ChoiceModel)InfoScreenFactory.getModel(79)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateInfoSetupMainScreenEntertainmentVolumeDisableCondition() {
        try {
            return ((RangeModel)InfoScreenFactory.getModel(100022)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateInfoSetupMainScreenEntertainmentVolumeInvisibleCondition() {
        try {
            return ((RangeModel)InfoScreenFactory.getModel(100022)).getStatus() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateInfoSetupMainScreenTrafficAnnVolumeDisableCondition() {
        try {
            return ((RangeModel)InfoScreenFactory.getModel(100025)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateInfoSetupVolDecScreenRotaryStatusBarTAMessageActiveCondition() {
        try {
            return ((RangeModel)InfoScreenFactory.getModel(100022)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateInfoSetupVolNavTMCScreenRotaryStatusBarTAMessageActiveCondition() {
        try {
            return ((ChoiceModel)InfoScreenFactory.getModel(69)).getValue() == 1 || ((ChoiceModel)InfoScreenFactory.getModel(69)).getValue() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateInfoSetupVolTPScreenRotaryDisableCondition() {
        try {
            return ((RangeModel)InfoScreenFactory.getModel(100025)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateInfoTMCDetailScreenReturnButtonLastEntry2Condition() {
        try {
            return ((ChoiceModel)InfoScreenFactory.getModel(50017)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateInfoTMCDetailScreenNextMessageLastEntryCondition() {
        try {
            return ((ChoiceModel)InfoScreenFactory.getModel(50017)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateInfoTMCNoMessageScreenSkNELabelInvisibleIfNoNaviIsInstalledORNARCondition() {
        try {
            return SysConst.getSysConst(23) != 1 || SysConst.getSysConst(29) == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateInfoTMCNoMessageNARScreenInfoTextHdUnitVisibleCondition() {
        try {
            return ((ChoiceModel)InfoScreenFactory.getModel(10166)).getValue() == 1 && SysConst.getSysConst(28) != 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateInfoTMCNoMessageNARScreenInfoTextBasicShowInBasicCondition() {
        try {
            return SysConst.getSysConst(28) == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateInfoTMCNoMessageNARScreenInfoTextInvisibleCondition() {
        try {
            return ((ChoiceModel)InfoScreenFactory.getModel(10166)).getValue() == 1 || SysConst.getSysConst(28) == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateInfoTPMemoNoMessageScreenSkNWLabelHUNavigationInstalledCondition() {
        try {
            return SysConst.getSysConst(23) == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateInfoTPMemoNoMessageScreenSkNWHUNavigationInstalledCondition() {
        try {
            return SysConst.getSysConst(23) == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateInfoTrafficFlowScreenTemperatureCellTemperatureVisibleCondition() {
        try {
            return ((ChoiceModel)InfoScreenFactory.getModel(65)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateInfoTrafficFlowScreenTemperatureCellTemperatureShowValueCondition() {
        try {
            return ((ChoiceModel)InfoScreenFactory.getModel(86)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateInfoTrafficFlowScreenTemperatureCellTemperatureShowLowCondition() {
        try {
            return ((ChoiceModel)InfoScreenFactory.getModel(86)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateInfoTrafficFlowScreenTemperatureCellTemperatureShowHighCondition() {
        try {
            return ((ChoiceModel)InfoScreenFactory.getModel(86)).getValue() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    public void executeCondition(int n, int n2, HMIView[] hMIViewArray) {
        switch (n2) {
            case 50001: {
                this.executeConditioninfoMainScreen(n, hMIViewArray);
                break;
            }
            case 50004: {
                this.executeConditioninfoMapMainScreen(n, hMIViewArray);
                break;
            }
            case 50016: {
                this.executeConditioninfoMapMainBasicScreen(n, hMIViewArray);
                break;
            }
            case 50023: {
                this.executeConditioninfoNARTrafficServiceNAScreen(n, hMIViewArray);
                break;
            }
            case 50022: {
                this.executeConditioninfoNoAvailableNaviScreen(n, hMIViewArray);
                break;
            }
            case 50010: {
                this.executeConditioninfoReadOutDetailScreen(n, hMIViewArray);
                break;
            }
            case 50009: {
                this.executeConditioninfoReadOutOverviewScreen(n, hMIViewArray);
                break;
            }
            case 50015: {
                this.executeConditioninfoReadoutMapScreen(n, hMIViewArray);
                break;
            }
            case 50017: {
                this.executeConditioninfoReadoutMapBasicScreen(n, hMIViewArray);
                break;
            }
            case 50007: {
                this.executeConditioninfoSetupMainScreen(n, hMIViewArray);
                break;
            }
            case 50021: {
                this.executeConditioninfoSetupMainNARScreen(n, hMIViewArray);
                break;
            }
            case 50008: {
                this.executeConditioninfoSetupMemoTimerScreen(n, hMIViewArray);
                break;
            }
            case 50013: {
                this.executeConditioninfoSetupVolDecScreen(n, hMIViewArray);
                break;
            }
            case 50012: {
                this.executeConditioninfoSetupVolNavTMCScreen(n, hMIViewArray);
                break;
            }
            case 50014: {
                this.executeConditioninfoSetupVolTPScreen(n, hMIViewArray);
                break;
            }
            case 50003: {
                this.executeConditioninfoTMCDetailScreen(n, hMIViewArray);
                break;
            }
            case 50020: {
                this.executeConditioninfoTMCExtremeScreen(n, hMIViewArray);
                break;
            }
            case 50002: {
                this.executeConditioninfoTMCNoMessageScreen(n, hMIViewArray);
                break;
            }
            case 50019: {
                this.executeConditioninfoTMCNoMessageNARScreen(n, hMIViewArray);
                break;
            }
            case 50006: {
                this.executeConditioninfoTPMemoListScreen(n, hMIViewArray);
                break;
            }
            case 50005: {
                this.executeConditioninfoTPMemoNoMessageScreen(n, hMIViewArray);
                break;
            }
            case 50011: {
                this.executeConditioninfoTPMemoRecordingScreen(n, hMIViewArray);
                break;
            }
            case 50018: {
                this.executeConditioninfoTrafficFlowScreen(n, hMIViewArray);
                break;
            }
            default:
        }
    }

    public void executeConditioninfoMainScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(InfoScreenFactory.evaluateInfoMainScreenSkSELabelHideIfNoNaviInstalledOrNARCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(InfoScreenFactory.evaluateInfoMainScreenSkSENavInstalledAndSHowInMapPossibleCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(!InfoScreenFactory.evaluateInfoMainScreenSkNWLabelHUVariantNARCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!InfoScreenFactory.evaluateInfoMainScreenSkNWHUVariantNARCondition());
                ((ImageCellWidget)hMIViewArray[4]).setVisible(InfoScreenFactory.evaluateInfoMainScreenTpIconNoNaviInstalledAndTPMemoCondition());
                ((ChoiceImageCellWidget)hMIViewArray[5]).setVisible(InfoScreenFactory.evaluateInfoMainScreenTmcIconHUNavigationInstalledCondition());
                break;
            }
            case 33: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(InfoScreenFactory.evaluateInfoMainScreenSkSENavInstalledAndSHowInMapPossibleCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(InfoScreenFactory.evaluateInfoMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(InfoScreenFactory.evaluateInfoMainScreenTpIconNoNaviInstalledAndTPMemoCondition());
                break;
            }
            case 86: {
                if (InfoScreenFactory.evaluateInfoMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (InfoScreenFactory.evaluateInfoMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (InfoScreenFactory.evaluateInfoMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 50037: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(InfoScreenFactory.evaluateInfoMainScreenSkSENavInstalledAndSHowInMapPossibleCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioninfoMapMainScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(InfoScreenFactory.evaluateInfoMapMainScreenSkSELabelNARHUVariantNARCondition());
                ((LabelWidget)hMIViewArray[1]).setVisible(!InfoScreenFactory.evaluateInfoMapMainScreenSkSELabelHUVariantNARCondition());
                ((ImageCellWidget)hMIViewArray[2]).setVisible(InfoScreenFactory.evaluateInfoMainScreenTpIconNoNaviInstalledAndTPMemoCondition());
                ((ChoiceImageCellWidget)hMIViewArray[3]).setVisible(InfoScreenFactory.evaluateInfoMainScreenTmcIconHUNavigationInstalledCondition());
                ((LabelWidget)hMIViewArray[4]).setVisible(!InfoScreenFactory.evaluateInfoMainScreenSkNWLabelHUVariantNARCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[5]).setEnabled(!InfoScreenFactory.evaluateInfoMainScreenSkNWHUVariantNARCondition());
                ((LabelWidget)hMIViewArray[6]).setVisible(InfoScreenFactory.evaluateInfoMapMainScreenSkSELabelMapNARHUVariantNARCondition());
                ((LabelWidget)hMIViewArray[7]).setVisible(!InfoScreenFactory.evaluateInfoMapMainScreenSkSELabelMapHUVariantNARCondition());
                ((LabelWidget)hMIViewArray[8]).setVisible(!InfoScreenFactory.evaluateInfoMapMainScreenSkNWLabelMapHUVariantNARCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(InfoScreenFactory.evaluateInfoMapMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(InfoScreenFactory.evaluateInfoMainScreenTpIconNoNaviInstalledAndTPMemoCondition());
                break;
            }
            case 86: {
                if (InfoScreenFactory.evaluateInfoMapMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (InfoScreenFactory.evaluateInfoMapMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (InfoScreenFactory.evaluateInfoMapMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditioninfoMapMainBasicScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(InfoScreenFactory.evaluateInfoMainScreenTpIconNoNaviInstalledAndTPMemoCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(InfoScreenFactory.evaluateInfoMainScreenTmcIconHUNavigationInstalledCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(InfoScreenFactory.evaluateInfoMapMainBasicScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(InfoScreenFactory.evaluateInfoMainScreenTpIconNoNaviInstalledAndTPMemoCondition());
                break;
            }
            case 86: {
                if (InfoScreenFactory.evaluateInfoMapMainBasicScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (InfoScreenFactory.evaluateInfoMapMainBasicScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (InfoScreenFactory.evaluateInfoMapMainBasicScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditioninfoNARTrafficServiceNAScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(InfoScreenFactory.evaluateInfoMainScreenTpIconNoNaviInstalledAndTPMemoCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(InfoScreenFactory.evaluateInfoMainScreenTmcIconHUNavigationInstalledCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(InfoScreenFactory.evaluateInfoMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(InfoScreenFactory.evaluateInfoMainScreenTpIconNoNaviInstalledAndTPMemoCondition());
                break;
            }
            case 86: {
                if (InfoScreenFactory.evaluateInfoMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (InfoScreenFactory.evaluateInfoMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (InfoScreenFactory.evaluateInfoMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditioninfoNoAvailableNaviScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(InfoScreenFactory.evaluateInfoNoAvailableNaviScreenSkSELabelHideIfNoNaviInstalledOrNARCondition());
                ((ImageCellWidget)hMIViewArray[1]).setVisible(InfoScreenFactory.evaluateInfoMainScreenTpIconNoNaviInstalledAndTPMemoCondition());
                ((ChoiceImageCellWidget)hMIViewArray[2]).setVisible(InfoScreenFactory.evaluateInfoMainScreenTmcIconHUNavigationInstalledCondition());
                ((LabelWidget)hMIViewArray[3]).setVisible(!InfoScreenFactory.evaluateInfoMainScreenSkNWLabelHUVariantNARCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(!InfoScreenFactory.evaluateInfoMainScreenSkNWHUVariantNARCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(InfoScreenFactory.evaluateInfoMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(InfoScreenFactory.evaluateInfoMainScreenTpIconNoNaviInstalledAndTPMemoCondition());
                break;
            }
            case 86: {
                if (InfoScreenFactory.evaluateInfoMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (InfoScreenFactory.evaluateInfoMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (InfoScreenFactory.evaluateInfoMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditioninfoReadOutDetailScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(InfoScreenFactory.evaluateInfoMainScreenTpIconNoNaviInstalledAndTPMemoCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(InfoScreenFactory.evaluateInfoMainScreenTmcIconHUNavigationInstalledCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(InfoScreenFactory.evaluateInfoMainScreenSkSELabelHideIfNoNaviInstalledOrNARCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(InfoScreenFactory.evaluateInfoMainScreenSkSENavInstalledAndSHowInMapPossibleCondition());
                ((LabelWidget)hMIViewArray[4]).setVisible(InfoScreenFactory.evaluateInfoReadOutOverviewScreenSkSWLabelNARHUVariantNARCondition());
                ((LabelWidget)hMIViewArray[5]).setVisible(!InfoScreenFactory.evaluateInfoReadOutOverviewScreenSkSWLabelHUVariantNARCondition());
                ((LabelWidget)hMIViewArray[6]).setVisible(!InfoScreenFactory.evaluateInfoMainScreenSkNWLabelHUVariantNARCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[7]).setEnabled(!InfoScreenFactory.evaluateInfoMainScreenSkNWHUVariantNARCondition());
                ((ActionWidget)hMIViewArray[8]).setVisible(InfoScreenFactory.evaluateInfoReadOutDetailScreenShowInMapNARHUVariantNARCondition());
                break;
            }
            case 33: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(InfoScreenFactory.evaluateInfoMainScreenSkSENavInstalledAndSHowInMapPossibleCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(InfoScreenFactory.evaluateInfoMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(InfoScreenFactory.evaluateInfoMainScreenTpIconNoNaviInstalledAndTPMemoCondition());
                break;
            }
            case 86: {
                if (InfoScreenFactory.evaluateInfoMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (InfoScreenFactory.evaluateInfoMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (InfoScreenFactory.evaluateInfoMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 50013: {
                ((ActionWidget)hMIViewArray[0]).setEnabled(!InfoScreenFactory.evaluateInfoReadOutDetailScreenReturnButtonDisabled19Condition());
                ((ActionWidget)hMIViewArray[1]).setEnabled(!InfoScreenFactory.evaluateInfoReadOutDetailScreenNextMessageDisabled18Condition());
                break;
            }
            case 50017: {
                ((ActionWidget)hMIViewArray[0]).setVisible(InfoScreenFactory.evaluateInfoReadOutDetailScreenReturnButtonLastEntry222Condition());
                ((ActionWidget)hMIViewArray[1]).setVisible(!InfoScreenFactory.evaluateInfoReadOutDetailScreenNextMessageLastEntry32Condition());
                break;
            }
            case 50037: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(InfoScreenFactory.evaluateInfoMainScreenSkSENavInstalledAndSHowInMapPossibleCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioninfoReadOutOverviewScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(InfoScreenFactory.evaluateInfoMainScreenTpIconNoNaviInstalledAndTPMemoCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(InfoScreenFactory.evaluateInfoMainScreenTmcIconHUNavigationInstalledCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(InfoScreenFactory.evaluateInfoMainScreenSkSELabelHideIfNoNaviInstalledOrNARCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(InfoScreenFactory.evaluateInfoMainScreenSkSENavInstalledAndSHowInMapPossibleCondition());
                ((LabelWidget)hMIViewArray[4]).setVisible(!InfoScreenFactory.evaluateInfoMainScreenSkNWLabelHUVariantNARCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[5]).setEnabled(!InfoScreenFactory.evaluateInfoMainScreenSkNWHUVariantNARCondition());
                ((LabelWidget)hMIViewArray[6]).setVisible(InfoScreenFactory.evaluateInfoReadOutOverviewScreenSkSWLabelNARHUVariantNARCondition());
                ((LabelWidget)hMIViewArray[7]).setVisible(!InfoScreenFactory.evaluateInfoReadOutOverviewScreenSkSWLabelHUVariantNARCondition());
                break;
            }
            case 33: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(InfoScreenFactory.evaluateInfoMainScreenSkSENavInstalledAndSHowInMapPossibleCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(InfoScreenFactory.evaluateInfoMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(InfoScreenFactory.evaluateInfoMainScreenTpIconNoNaviInstalledAndTPMemoCondition());
                break;
            }
            case 86: {
                if (InfoScreenFactory.evaluateInfoMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (InfoScreenFactory.evaluateInfoMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (InfoScreenFactory.evaluateInfoMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 50037: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(InfoScreenFactory.evaluateInfoMainScreenSkSENavInstalledAndSHowInMapPossibleCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioninfoReadoutMapScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(InfoScreenFactory.evaluateInfoReadoutMapScreenSkSWLabelNARHUVariantNARCondition());
                ((LabelWidget)hMIViewArray[1]).setVisible(!InfoScreenFactory.evaluateInfoReadoutMapScreenSkSWLabelHUVariantNARCondition());
                ((ImageCellWidget)hMIViewArray[2]).setVisible(InfoScreenFactory.evaluateInfoMainScreenTpIconNoNaviInstalledAndTPMemoCondition());
                ((ChoiceImageCellWidget)hMIViewArray[3]).setVisible(InfoScreenFactory.evaluateInfoMainScreenTmcIconHUNavigationInstalledCondition());
                ((LabelWidget)hMIViewArray[4]).setVisible(InfoScreenFactory.evaluateInfoMainScreenSkSELabelHideIfNoNaviInstalledOrNARCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[5]).setEnabled(InfoScreenFactory.evaluateInfoMainScreenSkSENavInstalledAndSHowInMapPossibleCondition());
                ((LabelWidget)hMIViewArray[6]).setVisible(!InfoScreenFactory.evaluateInfoMainScreenSkNWLabelHUVariantNARCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[7]).setEnabled(!InfoScreenFactory.evaluateInfoMainScreenSkNWHUVariantNARCondition());
                ((LabelWidget)hMIViewArray[8]).setVisible(InfoScreenFactory.evaluateInfoReadoutMapScreenSkSELabelMapNARHUVariantNARCondition());
                ((LabelWidget)hMIViewArray[9]).setVisible(!InfoScreenFactory.evaluateInfoReadoutMapScreenSkSELabelMapHUVariantNARCondition());
                ((LabelWidget)hMIViewArray[10]).setVisible(InfoScreenFactory.evaluateInfoReadoutMapScreenSkSWLabelMapNARHUVariantNARCondition());
                ((LabelWidget)hMIViewArray[11]).setVisible(!InfoScreenFactory.evaluateInfoReadoutMapScreenSkSWLabelMapHUVariantNARCondition());
                ((LabelWidget)hMIViewArray[12]).setVisible(!InfoScreenFactory.evaluateInfoReadoutMapScreenSkNWLabelMapHUVariantNARCondition());
                break;
            }
            case 33: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(InfoScreenFactory.evaluateInfoMainScreenSkSENavInstalledAndSHowInMapPossibleCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(InfoScreenFactory.evaluateInfoReadoutMapScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(InfoScreenFactory.evaluateInfoMainScreenTpIconNoNaviInstalledAndTPMemoCondition());
                break;
            }
            case 86: {
                if (InfoScreenFactory.evaluateInfoReadoutMapScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (InfoScreenFactory.evaluateInfoReadoutMapScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (InfoScreenFactory.evaluateInfoReadoutMapScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 50037: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(InfoScreenFactory.evaluateInfoMainScreenSkSENavInstalledAndSHowInMapPossibleCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioninfoReadoutMapBasicScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(InfoScreenFactory.evaluateInfoMainScreenTpIconNoNaviInstalledAndTPMemoCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(InfoScreenFactory.evaluateInfoMainScreenTmcIconHUNavigationInstalledCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(InfoScreenFactory.evaluateInfoReadoutMapBasicScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(InfoScreenFactory.evaluateInfoMainScreenTpIconNoNaviInstalledAndTPMemoCondition());
                break;
            }
            case 86: {
                if (InfoScreenFactory.evaluateInfoReadoutMapBasicScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (InfoScreenFactory.evaluateInfoReadoutMapBasicScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (InfoScreenFactory.evaluateInfoReadoutMapBasicScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditioninfoSetupMainScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(InfoScreenFactory.evaluateInfoSetupMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(InfoScreenFactory.evaluateInfoSetupMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                if (InfoScreenFactory.evaluateInfoSetupMainScreenNaviAnnVolumeHUNavigationInstalledCondition()) {
                    ((RotaryActionWidget)hMIViewArray[2]).setVisible(false);
                } else {
                    ((RotaryActionWidget)hMIViewArray[2]).setVisible(false);
                }
                if (InfoScreenFactory.evaluateInfoSetupMainScreenAnnDuringTelHUNavigationInstalledCondition()) {
                    ((ComboBoxWidget)hMIViewArray[3]).setVisible(false);
                } else {
                    ((ComboBoxWidget)hMIViewArray[3]).setVisible(false);
                }
                if (InfoScreenFactory.evaluateInfoSetupMainScreenTmcAnnouncementBasicNavInstalled2Condition()) {
                    ((ComboBoxWidget)hMIViewArray[4]).setVisible(false);
                } else {
                    ((ComboBoxWidget)hMIViewArray[4]).setVisible(false);
                }
                if (InfoScreenFactory.evaluateInfoSetupMainScreenTmcAnnouncementNavInstalled2Condition()) {
                    ((ComboBoxWidget)hMIViewArray[5]).setVisible(false);
                    break;
                }
                ((ComboBoxWidget)hMIViewArray[5]).setVisible(false);
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(InfoScreenFactory.evaluateInfoSetupMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(InfoScreenFactory.evaluateInfoSetupMainScreenSkNEAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(InfoScreenFactory.evaluateInfoSetupMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!InfoScreenFactory.evaluateInfoSetupMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(InfoScreenFactory.evaluateInfoMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!InfoScreenFactory.evaluateInfoSetupMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!InfoScreenFactory.evaluateInfoSetupMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (InfoScreenFactory.evaluateInfoMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (InfoScreenFactory.evaluateInfoMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (InfoScreenFactory.evaluateInfoMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 100022: {
                ((RotaryActionWidget)hMIViewArray[0]).setVisible(!InfoScreenFactory.evaluateInfoSetupMainScreenEntertainmentVolumeInvisibleCondition());
                ((RotaryActionWidget)hMIViewArray[1]).setEnabled(!InfoScreenFactory.evaluateInfoSetupMainScreenEntertainmentVolumeDisableCondition());
                break;
            }
            case 100023: {
                ((RotaryActionWidget)hMIViewArray[0]).setEnabled(!InfoScreenFactory.evaluateInfoSetupMainScreenNaviAnnVolumeDisableCondition());
                break;
            }
            case 100025: {
                ((RotaryActionWidget)hMIViewArray[0]).setEnabled(!InfoScreenFactory.evaluateInfoSetupMainScreenTrafficAnnVolumeDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioninfoSetupMainNARScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(InfoScreenFactory.evaluateInfoSetupMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(InfoScreenFactory.evaluateInfoSetupMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(InfoScreenFactory.evaluateInfoSetupMainScreenSkNEAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(InfoScreenFactory.evaluateInfoSetupMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(InfoScreenFactory.evaluateInfoSetupMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!InfoScreenFactory.evaluateInfoSetupMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(InfoScreenFactory.evaluateInfoMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!InfoScreenFactory.evaluateInfoSetupMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!InfoScreenFactory.evaluateInfoSetupMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (InfoScreenFactory.evaluateInfoMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (InfoScreenFactory.evaluateInfoMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (InfoScreenFactory.evaluateInfoMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditioninfoSetupMemoTimerScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(InfoScreenFactory.evaluateInfoSetupMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(InfoScreenFactory.evaluateInfoSetupMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(InfoScreenFactory.evaluateInfoSetupMainScreenSkNEAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(InfoScreenFactory.evaluateInfoSetupMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(InfoScreenFactory.evaluateInfoSetupMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!InfoScreenFactory.evaluateInfoSetupMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(InfoScreenFactory.evaluateInfoMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!InfoScreenFactory.evaluateInfoSetupMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!InfoScreenFactory.evaluateInfoSetupMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (InfoScreenFactory.evaluateInfoMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (InfoScreenFactory.evaluateInfoMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (InfoScreenFactory.evaluateInfoMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditioninfoSetupVolDecScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(InfoScreenFactory.evaluateInfoSetupMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(InfoScreenFactory.evaluateInfoSetupMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(InfoScreenFactory.evaluateInfoSetupMainScreenSkNEAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(InfoScreenFactory.evaluateInfoSetupMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(InfoScreenFactory.evaluateInfoSetupMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!InfoScreenFactory.evaluateInfoSetupMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(InfoScreenFactory.evaluateInfoMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!InfoScreenFactory.evaluateInfoSetupMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!InfoScreenFactory.evaluateInfoSetupMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (InfoScreenFactory.evaluateInfoMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (InfoScreenFactory.evaluateInfoMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (InfoScreenFactory.evaluateInfoMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 100022: {
                ((RotaryWidgetEvolution)hMIViewArray[0]).setEnabled(!InfoScreenFactory.evaluateInfoSetupVolDecScreenRotaryStatusBarTAMessageActiveCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioninfoSetupVolNavTMCScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(InfoScreenFactory.evaluateInfoSetupMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(InfoScreenFactory.evaluateInfoSetupMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(InfoScreenFactory.evaluateInfoSetupMainScreenSkNEAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(InfoScreenFactory.evaluateInfoSetupMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(InfoScreenFactory.evaluateInfoSetupMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!InfoScreenFactory.evaluateInfoSetupMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(InfoScreenFactory.evaluateInfoMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 69: {
                ((RotaryWidgetEvolution)hMIViewArray[0]).setEnabled(!InfoScreenFactory.evaluateInfoSetupVolNavTMCScreenRotaryStatusBarTAMessageActiveCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!InfoScreenFactory.evaluateInfoSetupMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!InfoScreenFactory.evaluateInfoSetupMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (InfoScreenFactory.evaluateInfoMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (InfoScreenFactory.evaluateInfoMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (InfoScreenFactory.evaluateInfoMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditioninfoSetupVolTPScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(InfoScreenFactory.evaluateInfoSetupMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(InfoScreenFactory.evaluateInfoSetupMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(InfoScreenFactory.evaluateInfoSetupMainScreenSkNEAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(InfoScreenFactory.evaluateInfoSetupMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(InfoScreenFactory.evaluateInfoSetupMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!InfoScreenFactory.evaluateInfoSetupMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(InfoScreenFactory.evaluateInfoMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!InfoScreenFactory.evaluateInfoSetupMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!InfoScreenFactory.evaluateInfoSetupMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (InfoScreenFactory.evaluateInfoMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (InfoScreenFactory.evaluateInfoMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (InfoScreenFactory.evaluateInfoMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 100025: {
                ((RotaryWidgetEvolution)hMIViewArray[0]).setEnabled(!InfoScreenFactory.evaluateInfoSetupVolTPScreenRotaryDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioninfoTMCDetailScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(InfoScreenFactory.evaluateInfoMainScreenTpIconNoNaviInstalledAndTPMemoCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(InfoScreenFactory.evaluateInfoMainScreenTmcIconHUNavigationInstalledCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(InfoScreenFactory.evaluateInfoMainScreenSkSELabelHideIfNoNaviInstalledOrNARCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(InfoScreenFactory.evaluateInfoMainScreenSkSENavInstalledAndSHowInMapPossibleCondition());
                ((LabelWidget)hMIViewArray[4]).setVisible(!InfoScreenFactory.evaluateInfoMainScreenSkNWLabelHUVariantNARCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[5]).setEnabled(!InfoScreenFactory.evaluateInfoMainScreenSkNWHUVariantNARCondition());
                break;
            }
            case 33: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(InfoScreenFactory.evaluateInfoMainScreenSkSENavInstalledAndSHowInMapPossibleCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(InfoScreenFactory.evaluateInfoMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(InfoScreenFactory.evaluateInfoMainScreenTpIconNoNaviInstalledAndTPMemoCondition());
                break;
            }
            case 86: {
                if (InfoScreenFactory.evaluateInfoMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (InfoScreenFactory.evaluateInfoMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (InfoScreenFactory.evaluateInfoMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 50017: {
                ((ActionWidget)hMIViewArray[0]).setVisible(InfoScreenFactory.evaluateInfoTMCDetailScreenReturnButtonLastEntry2Condition());
                ((ActionWidget)hMIViewArray[1]).setVisible(!InfoScreenFactory.evaluateInfoTMCDetailScreenNextMessageLastEntryCondition());
                break;
            }
            case 50037: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(InfoScreenFactory.evaluateInfoMainScreenSkSENavInstalledAndSHowInMapPossibleCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioninfoTMCExtremeScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(InfoScreenFactory.evaluateInfoMainScreenTpIconNoNaviInstalledAndTPMemoCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(InfoScreenFactory.evaluateInfoMainScreenTmcIconHUNavigationInstalledCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(InfoScreenFactory.evaluateInfoMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(InfoScreenFactory.evaluateInfoMainScreenTpIconNoNaviInstalledAndTPMemoCondition());
                break;
            }
            case 86: {
                if (InfoScreenFactory.evaluateInfoMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (InfoScreenFactory.evaluateInfoMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (InfoScreenFactory.evaluateInfoMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditioninfoTMCNoMessageScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(InfoScreenFactory.evaluateInfoMainScreenTpIconNoNaviInstalledAndTPMemoCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(InfoScreenFactory.evaluateInfoMainScreenTmcIconHUNavigationInstalledCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(!InfoScreenFactory.evaluateInfoTMCNoMessageScreenSkNELabelInvisibleIfNoNaviIsInstalledORNARCondition());
                ((LabelWidget)hMIViewArray[3]).setVisible(!InfoScreenFactory.evaluateInfoMainScreenSkNWLabelHUVariantNARCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(!InfoScreenFactory.evaluateInfoMainScreenSkNWHUVariantNARCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(InfoScreenFactory.evaluateInfoMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(InfoScreenFactory.evaluateInfoMainScreenTpIconNoNaviInstalledAndTPMemoCondition());
                break;
            }
            case 86: {
                if (InfoScreenFactory.evaluateInfoMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (InfoScreenFactory.evaluateInfoMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (InfoScreenFactory.evaluateInfoMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditioninfoTMCNoMessageNARScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(InfoScreenFactory.evaluateInfoMainScreenTpIconNoNaviInstalledAndTPMemoCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(InfoScreenFactory.evaluateInfoMainScreenTmcIconHUNavigationInstalledCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(!InfoScreenFactory.evaluateInfoMainScreenSkNWLabelHUVariantNARCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!InfoScreenFactory.evaluateInfoMainScreenSkNWHUVariantNARCondition());
                ((MultilineLabelWidget)hMIViewArray[4]).setVisible(InfoScreenFactory.evaluateInfoTMCNoMessageNARScreenInfoTextHdUnitVisibleCondition());
                ((MultilineLabelWidget)hMIViewArray[5]).setVisible(InfoScreenFactory.evaluateInfoTMCNoMessageNARScreenInfoTextBasicShowInBasicCondition());
                ((MultilineLabelWidget)hMIViewArray[6]).setVisible(!InfoScreenFactory.evaluateInfoTMCNoMessageNARScreenInfoTextInvisibleCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(InfoScreenFactory.evaluateInfoMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(InfoScreenFactory.evaluateInfoMainScreenTpIconNoNaviInstalledAndTPMemoCondition());
                break;
            }
            case 86: {
                if (InfoScreenFactory.evaluateInfoMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (InfoScreenFactory.evaluateInfoMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (InfoScreenFactory.evaluateInfoMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 10166: {
                ((MultilineLabelWidget)hMIViewArray[0]).setVisible(InfoScreenFactory.evaluateInfoTMCNoMessageNARScreenInfoTextHdUnitVisibleCondition());
                ((MultilineLabelWidget)hMIViewArray[1]).setVisible(!InfoScreenFactory.evaluateInfoTMCNoMessageNARScreenInfoTextInvisibleCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioninfoTPMemoListScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(InfoScreenFactory.evaluateInfoMainScreenTpIconNoNaviInstalledAndTPMemoCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(InfoScreenFactory.evaluateInfoMainScreenTmcIconHUNavigationInstalledCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(!InfoScreenFactory.evaluateInfoTMCNoMessageScreenSkNELabelInvisibleIfNoNaviIsInstalledORNARCondition());
                ((LabelWidget)hMIViewArray[3]).setVisible(InfoScreenFactory.evaluateInfoTPMemoNoMessageScreenSkNWLabelHUNavigationInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(InfoScreenFactory.evaluateInfoTPMemoNoMessageScreenSkNWHUNavigationInstalledCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(InfoScreenFactory.evaluateInfoMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(InfoScreenFactory.evaluateInfoMainScreenTpIconNoNaviInstalledAndTPMemoCondition());
                break;
            }
            case 86: {
                if (InfoScreenFactory.evaluateInfoMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (InfoScreenFactory.evaluateInfoMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (InfoScreenFactory.evaluateInfoMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditioninfoTPMemoNoMessageScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(InfoScreenFactory.evaluateInfoMainScreenTpIconNoNaviInstalledAndTPMemoCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(InfoScreenFactory.evaluateInfoMainScreenTmcIconHUNavigationInstalledCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(!InfoScreenFactory.evaluateInfoTMCNoMessageScreenSkNELabelInvisibleIfNoNaviIsInstalledORNARCondition());
                ((LabelWidget)hMIViewArray[3]).setVisible(InfoScreenFactory.evaluateInfoTPMemoNoMessageScreenSkNWLabelHUNavigationInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(InfoScreenFactory.evaluateInfoTPMemoNoMessageScreenSkNWHUNavigationInstalledCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(InfoScreenFactory.evaluateInfoMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(InfoScreenFactory.evaluateInfoMainScreenTpIconNoNaviInstalledAndTPMemoCondition());
                break;
            }
            case 86: {
                if (InfoScreenFactory.evaluateInfoMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (InfoScreenFactory.evaluateInfoMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (InfoScreenFactory.evaluateInfoMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditioninfoTPMemoRecordingScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(InfoScreenFactory.evaluateInfoMainScreenTpIconNoNaviInstalledAndTPMemoCondition());
                ((ChoiceImageCellWidget)hMIViewArray[1]).setVisible(InfoScreenFactory.evaluateInfoMainScreenTmcIconHUNavigationInstalledCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(!InfoScreenFactory.evaluateInfoTMCNoMessageScreenSkNELabelInvisibleIfNoNaviIsInstalledORNARCondition());
                ((LabelWidget)hMIViewArray[3]).setVisible(InfoScreenFactory.evaluateInfoTPMemoNoMessageScreenSkNWLabelHUNavigationInstalledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(InfoScreenFactory.evaluateInfoTPMemoNoMessageScreenSkNWHUNavigationInstalledCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(InfoScreenFactory.evaluateInfoMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(InfoScreenFactory.evaluateInfoMainScreenTpIconNoNaviInstalledAndTPMemoCondition());
                break;
            }
            case 86: {
                if (InfoScreenFactory.evaluateInfoMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (InfoScreenFactory.evaluateInfoMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (InfoScreenFactory.evaluateInfoMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditioninfoTrafficFlowScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(InfoScreenFactory.evaluateInfoMainScreenSkSELabelHideIfNoNaviInstalledOrNARCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(InfoScreenFactory.evaluateInfoMainScreenSkSENavInstalledAndSHowInMapPossibleCondition());
                ((ImageCellWidget)hMIViewArray[2]).setVisible(InfoScreenFactory.evaluateInfoMainScreenTpIconNoNaviInstalledAndTPMemoCondition());
                ((ChoiceImageCellWidget)hMIViewArray[3]).setVisible(InfoScreenFactory.evaluateInfoMainScreenTmcIconHUNavigationInstalledCondition());
                ((LabelWidget)hMIViewArray[4]).setVisible(!InfoScreenFactory.evaluateInfoMainScreenSkNWLabelHUVariantNARCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[5]).setEnabled(!InfoScreenFactory.evaluateInfoMainScreenSkNWHUVariantNARCondition());
                break;
            }
            case 33: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(InfoScreenFactory.evaluateInfoMainScreenSkSENavInstalledAndSHowInMapPossibleCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(InfoScreenFactory.evaluateInfoTrafficFlowScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 72: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(InfoScreenFactory.evaluateInfoMainScreenTpIconNoNaviInstalledAndTPMemoCondition());
                break;
            }
            case 86: {
                if (InfoScreenFactory.evaluateInfoTrafficFlowScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (InfoScreenFactory.evaluateInfoTrafficFlowScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (InfoScreenFactory.evaluateInfoTrafficFlowScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 50037: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(InfoScreenFactory.evaluateInfoMainScreenSkSENavInstalledAndSHowInMapPossibleCondition());
                break;
            }
            default:
        }
    }

    static {
        refWidgets = new AbstractWidget[39];
    }
}

