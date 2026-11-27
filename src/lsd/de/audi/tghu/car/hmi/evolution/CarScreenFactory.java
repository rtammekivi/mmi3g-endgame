/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.car.hmi.evolution;

import de.audi.atip.base.Framework;
import de.audi.atip.hmi.HMIService;
import de.audi.atip.hmi.model.ChoiceModel;
import de.audi.atip.hmi.model.HMIModel;
import de.audi.atip.hmi.model.LabelModel;
import de.audi.atip.hmi.model.RangeModel;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.atip.hmi.view.HMIView;
import de.audi.atip.hmi.view.Screen;
import de.audi.atip.sysapp.SysConst;
import de.audi.tghu.car.hmi.evolution.CarScreenBag1;
import de.audi.tghu.car.hmi.evolution.CarScreenBag2;
import de.audi.tghu.car.hmi.evolution.CarScreenBag3;
import de.audi.tghu.car.hmi.evolution.CarScreenBag4;
import de.audi.tghu.car.hmi.evolution.CarScreenBag5;
import de.audi.tghu.car.hmi.evolution.CarScreenBag6;
import de.audi.tghu.car.hmi.evolution.FontFactory;
import de.audi.tghu.fwhmi.HMITerminalRegistry;
import de.audi.tghu.hmi.view.ATIPFont;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.ActionWidget;
import de.audi.tghu.hmi.view.ChoiceImageCellWidget;
import de.audi.tghu.hmi.view.ChoiceImageWidget;
import de.audi.tghu.hmi.view.ChoiceLabelCellWidget;
import de.audi.tghu.hmi.view.ChoiceLabelWidget;
import de.audi.tghu.hmi.view.ClockCellWidget;
import de.audi.tghu.hmi.view.ComboBoxWidget;
import de.audi.tghu.hmi.view.DecoratorWidget;
import de.audi.tghu.hmi.view.FontLoader;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.ImageCellWidget;
import de.audi.tghu.hmi.view.LabelCellWidget;
import de.audi.tghu.hmi.view.LabelWidget;
import de.audi.tghu.hmi.view.MultilineLabelWidget;
import de.audi.tghu.hmi.view.RotaryActionWidget;
import de.audi.tghu.hmi.view.ScreenWidget;
import de.audi.tghu.hmi.view.SoftKeyWidgetClimate;
import de.audi.tghu.hmi.view.SubmenuWidget;
import de.audi.tghu.hmi.view.TemperatureCellWidget;
import de.audi.tghu.hmi.view.evolution.CommonWidgetTemplatesEvolution;
import de.audi.tghu.hmi.view.evolution.ImageRotaryWidgetEvolution;
import de.audi.tghu.hmi.view.evolution.RotaryWidgetEvolution;
import de.audi.tghu.hmi.view.evolution.SoftKeyWidgetEvolution;
import de.audi.tghu.hmi.view.evolution.StatusBarWidgetEvolution;
import de.audi.tghu.hmi.view.evolution.TimerWidgetEvolution;
import fi.hybrid.a2dg.SolidPaint;
import java.util.NoSuchElementException;

public class CarScreenFactory
extends AbstractScreenFactory {
    static SolidPaint[] paints = new SolidPaint[9];
    static SolidPaint[][] paintArrays = new SolidPaint[9][];
    private static HMIService hmiService;
    private static final int SIZE = 140;
    public static AbstractWidget[] refWidgets;
    private static final int MODULE_ID = 6;
    private static CarScreenFactory screenFactory;

    private static SolidPaint getPaint(int n) {
        if (paints[n] != null) {
            return paints[n];
        }
        switch (n) {
            case 0: {
                CarScreenFactory.paints[0] = new SolidPaint(-16777216);
                break;
            }
            case 1: {
                CarScreenFactory.paints[1] = new SolidPaint(-65536);
                break;
            }
            case 2: {
                CarScreenFactory.paints[2] = new SolidPaint(-8355712);
                break;
            }
            case 3: {
                CarScreenFactory.paints[3] = new SolidPaint(-1);
                break;
            }
            case 4: {
                CarScreenFactory.paints[4] = new SolidPaint(-6068120);
                break;
            }
            case 5: {
                CarScreenFactory.paints[5] = new SolidPaint(-11513776);
                break;
            }
            case 6: {
                CarScreenFactory.paints[6] = new SolidPaint(-1325400065);
                break;
            }
            case 7: {
                CarScreenFactory.paints[7] = new SolidPaint(-13726493);
                break;
            }
            case 8: {
                CarScreenFactory.paints[8] = new SolidPaint(-13789697);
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
                CarScreenFactory.paintArrays[0] = new SolidPaint[]{CarScreenFactory.getPaint(0), CarScreenFactory.getPaint(1), CarScreenFactory.getPaint(2), CarScreenFactory.getPaint(3)};
                break;
            }
            case 1: {
                CarScreenFactory.paintArrays[1] = new SolidPaint[]{CarScreenFactory.getPaint(0), CarScreenFactory.getPaint(4), CarScreenFactory.getPaint(5), CarScreenFactory.getPaint(1)};
                break;
            }
            case 2: {
                CarScreenFactory.paintArrays[2] = new SolidPaint[]{CarScreenFactory.getPaint(0), CarScreenFactory.getPaint(4), CarScreenFactory.getPaint(2), CarScreenFactory.getPaint(3)};
                break;
            }
            case 3: {
                CarScreenFactory.paintArrays[3] = new SolidPaint[]{CarScreenFactory.getPaint(0), CarScreenFactory.getPaint(0), CarScreenFactory.getPaint(2), CarScreenFactory.getPaint(3)};
                break;
            }
            case 4: {
                CarScreenFactory.paintArrays[4] = new SolidPaint[]{CarScreenFactory.getPaint(0), CarScreenFactory.getPaint(1), CarScreenFactory.getPaint(2), CarScreenFactory.getPaint(6)};
                break;
            }
            case 5: {
                CarScreenFactory.paintArrays[5] = new SolidPaint[]{CarScreenFactory.getPaint(0), CarScreenFactory.getPaint(4), CarScreenFactory.getPaint(4), CarScreenFactory.getPaint(4)};
                break;
            }
            case 6: {
                CarScreenFactory.paintArrays[6] = new SolidPaint[]{CarScreenFactory.getPaint(0), CarScreenFactory.getPaint(3), CarScreenFactory.getPaint(2), CarScreenFactory.getPaint(3)};
                break;
            }
            case 7: {
                CarScreenFactory.paintArrays[7] = new SolidPaint[]{CarScreenFactory.getPaint(0), CarScreenFactory.getPaint(7), CarScreenFactory.getPaint(2), CarScreenFactory.getPaint(3)};
                break;
            }
            case 8: {
                CarScreenFactory.paintArrays[8] = new SolidPaint[]{CarScreenFactory.getPaint(0), CarScreenFactory.getPaint(8), CarScreenFactory.getPaint(2), CarScreenFactory.getPaint(3)};
                break;
            }
            default: {
                Framework.getLogChannel("ScreenFactory").log(10000, "Invalid paint array id " + n + ".");
            }
        }
        return paintArrays[n];
    }

    private CarScreenFactory() {
        super(6, 140);
    }

    public static CarScreenFactory getInstance() {
        if (screenFactory == null) {
            screenFactory = new CarScreenFactory();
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
        return "HMICarEvolution";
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
            case 60001: {
                return CarScreenBag1.carNA(this);
            }
            case 60002: {
                return CarScreenBag1.carSystemMain(this);
            }
            case 60003: {
                return CarScreenBag1.carSystemProtectMain(this);
            }
            case 60004: {
                return CarScreenBag1.carSystemProtectError(this);
            }
            case 60005: {
                return CarScreenBag1.carSystemLock(this);
            }
            case 60006: {
                return CarScreenBag1.carSystemBatt(this);
            }
            case 60007: {
                return CarScreenBag1.carSystemWiper(this);
            }
            case 60008: {
                return CarScreenBag1.carSystemErrorIGN(this);
            }
            case 60009: {
                return CarScreenBag1.carSystemErrorV(this);
            }
            case 60010: {
                return CarScreenBag1.carACMain(this);
            }
            case 60011: {
                return CarScreenBag1.acAirDistributionFS(this);
            }
            case 60012: {
                return CarScreenBag1.acAirDistributionBFS(this);
            }
            case 60013: {
                return CarScreenBag1.acAirflowFS(this);
            }
            case 60014: {
                return CarScreenBag1.acAirflowBFS(this);
            }
            case 60015: {
                return CarScreenBag1.acSeatheaterFS(this);
            }
            case 60016: {
                return CarScreenBag1.acSeatheaterBFS(this);
            }
            case 60017: {
                return CarScreenBag1.acSeatventilationFS(this);
            }
            case 60018: {
                return CarScreenBag1.acSeatventilationBFS(this);
            }
            case 60019: {
                return CarScreenBag1.acTempFS(this);
            }
            case 60020: {
                return CarScreenBag1.acTempBFS(this);
            }
            case 60021: {
                return CarScreenBag1.carSystemAccMain(this);
            }
            case 60022: {
                return CarScreenBag1.carSystemAccError(this);
            }
            case 60023: {
                return CarScreenBag1.carSystemCabinLightD3(this);
            }
            case 60024: {
                return CarScreenBag2.carSystemCabinLightC6(this);
            }
            case 60025: {
                return CarScreenBag2.carSystemCabinLightHighway(this);
            }
            case 60026: {
                return CarScreenBag2.carSystemCabinLightCockpit(this);
            }
            case 60027: {
                return CarScreenBag2.carSystemCabinLightZusatz1(this);
            }
            case 60028: {
                return CarScreenBag2.carSystemCabinLightZusatz2(this);
            }
            case 60029: {
                return CarScreenBag2.carSystemCabinLightCity(this);
            }
            case 60030: {
                return CarScreenBag2.carSystemCabinLightFond(this);
            }
            case 60031: {
                return CarScreenBag2.carSystemExtlightSel(this);
            }
            case 60032: {
                return CarScreenBag2.carSystemExtlightCome(this);
            }
            case 60033: {
                return CarScreenBag2.carSystemWindowMain(this);
            }
            case 60034: {
                return CarScreenBag2.carSystemAutoopen(this);
            }
            case 60035: {
                return CarScreenBag2.carACSetupEkbtMain(this);
            }
            case 60036: {
                return CarScreenBag2.carACSetupEkbtMittel(this);
            }
            case 60037: {
                return CarScreenBag2.carSystemInstrMain(this);
            }
            case 60038: {
                return CarScreenBag2.carSystemInstrComp1(this);
            }
            case 60039: {
                return CarScreenBag2.carSystemInstrComp2(this);
            }
            case 60040: {
                return CarScreenBag2.carSystemInstrComp1Dlg(this);
            }
            case 60041: {
                return CarScreenBag2.carSystemInstrComp2Dlg(this);
            }
            case 60042: {
                return CarScreenBag2.carSystemInstrVLevel(this);
            }
            case 60043: {
                return CarScreenBag2.carSystemRdkMain(this);
            }
            case 60044: {
                return CarScreenBag2.carSystemRdkDisplay(this);
            }
            case 60045: {
                return CarScreenBag2.carSystemRdkDlg1(this);
            }
            case 60046: {
                return CarScreenBag2.carSystemRdkDlg3(this);
            }
            case 60047: {
                return CarScreenBag3.carSystemSIABelow(this);
            }
            case 60048: {
                return CarScreenBag3.carSystemSIAAbove(this);
            }
            case 60049: {
                return CarScreenBag3.carSystemSIAError2(this);
            }
            case 60050: {
                return CarScreenBag3.carSystemSeatSel(this);
            }
            case 60051: {
                return CarScreenBag3.carSystemSeatFL(this);
            }
            case 60052: {
                return CarScreenBag3.carSystemSeatFLDeaktiv(this);
            }
            case 60053: {
                return CarScreenBag3.carSystemSeatRL(this);
            }
            case 60054: {
                return CarScreenBag3.carSystemSeatRR(this);
            }
            case 60055: {
                return CarScreenBag3.carSystemSeatFR(this);
            }
            case 60056: {
                return CarScreenBag3.carSystemSeatFRComfort(this);
            }
            case 60057: {
                return CarScreenBag3.carSystemSeatFRSym(this);
            }
            case 60058: {
                return CarScreenBag3.carSystemSeatFLErr(this);
            }
            case 60059: {
                return CarScreenBag3.carSystemSeatFRErr(this);
            }
            case 60060: {
                return CarScreenBag3.carSystemSeatRLErr(this);
            }
            case 60061: {
                return CarScreenBag3.carSystemSeatRRErr(this);
            }
            case 60062: {
                return CarScreenBag3.carSystemApsMain(this);
            }
            case 60063: {
                return CarScreenBag3.carSystemApsVolF(this);
            }
            case 60064: {
                return CarScreenBag3.carSystemApsVolR(this);
            }
            case 60065: {
                return CarScreenBag3.carSystemApsFreqF(this);
            }
            case 60066: {
                return CarScreenBag3.carSystemApsFreqR(this);
            }
            case 60067: {
                return CarScreenBag3.carSetupMenuD3C6DELETEMEREF(this);
            }
            case 60068: {
                return CarScreenBag3.carSetupMenuSUV(this);
            }
            case 60069: {
                return CarScreenBag3.carSetupMessage(this);
            }
            case 60070: {
                return CarScreenBag4.carMainAirSuspensionD3C6(this);
            }
            case 60071: {
                return CarScreenBag4.carSystemPreview(this);
            }
            case 60072: {
                return CarScreenBag4.carSystemCharisma(this);
            }
            case 60073: {
                return CarScreenBag4.carSystemLaneassistMain(this);
            }
            case 60074: {
                return CarScreenBag4.carSystemSideassistMain(this);
            }
            case 60075: {
                return CarScreenBag4.carSystemSideassistBrightness(this);
            }
            case 60076: {
                return CarScreenBag4.carSystemOillevelD3C6Error(this);
            }
            case 60077: {
                return CarScreenBag4.carSystemOillevelD3C6Measurin(this);
            }
            case 60078: {
                return CarScreenBag4.carManual(this);
            }
            case 60079: {
                return CarScreenBag4.carOPS(this);
            }
            case 60080: {
                return CarScreenBag4.popinAirDistributionFS(this);
            }
            case 60081: {
                return CarScreenBag4.carSystemApsEntertain(this);
            }
            case 60082: {
                return CarScreenBag4.carSystemOillevelUniversal(this);
            }
            case 60083: {
                return CarScreenBag4.carSystemOillevelErrorExt(this);
            }
            case 60084: {
                return CarScreenBag4.carSystemOillevelMaxExt(this);
            }
            case 60085: {
                return CarScreenBag4.carSystemOillevelMinExt(this);
            }
            case 60086: {
                return CarScreenBag4.carSystemOillevelLowestExt(this);
            }
            case 60087: {
                return CarScreenBag4.carSystemOillevelMotorExt(this);
            }
            case 60088: {
                return CarScreenBag4.tmpRvc(this);
            }
            case 60089: {
                return CarScreenBag4.carSystemSIANormAboveTime(this);
            }
            case 60090: {
                return CarScreenBag4.carSystemSIANormAboveDist(this);
            }
            case 60091: {
                return CarScreenBag4.carSystemSIAExtMain(this);
            }
            case 60092: {
                return CarScreenBag4.carSystemSIAExtError2(this);
            }
            case 60093: {
                return CarScreenBag5.carSystemSIAExtReset(this);
            }
            case 60094: {
                return CarScreenBag5.carSystemSIAExtResetConfirm(this);
            }
            case 60095: {
                return CarScreenBag5.popinTempFS(this);
            }
            case 60096: {
                return CarScreenBag5.popinAirflowFS(this);
            }
            case 60097: {
                return CarScreenBag5.popinSeatventilationFS(this);
            }
            case 60098: {
                return CarScreenBag5.popinSeatheaterFS(this);
            }
            case 60099: {
                return CarScreenBag5.popinTempBFS(this);
            }
            case 60100: {
                return CarScreenBag5.popinSeatventilationBFS(this);
            }
            case 60101: {
                return CarScreenBag5.popinSeatheaterBFS(this);
            }
            case 60102: {
                return CarScreenBag5.popinAirflowBFS(this);
            }
            case 60103: {
                return CarScreenBag5.popinAirDistributionBFS(this);
            }
            case 60104: {
                return CarScreenBag5.popinAirDistributionBFSFond(this);
            }
            case 60105: {
                return CarScreenBag5.popinAirDistributionFSFond(this);
            }
            case 60106: {
                return CarScreenBag5.popinAirflowBFSFond(this);
            }
            case 60107: {
                return CarScreenBag5.popinAirflowFSFond(this);
            }
            case 60108: {
                return CarScreenBag5.popinSeatheaterBFSFond(this);
            }
            case 60109: {
                return CarScreenBag5.popinSeatheaterFSFond(this);
            }
            case 60110: {
                return CarScreenBag5.popinSeatventilationBFSFond(this);
            }
            case 60111: {
                return CarScreenBag5.popinSeatventilationFSFond(this);
            }
            case 60112: {
                return CarScreenBag5.popinTempBFSFond(this);
            }
            case 60113: {
                return CarScreenBag5.popinTempFSFond(this);
            }
            case 60114: {
                return CarScreenBag5.carMainAirSuspensionC6Allroad(this);
            }
            case 60115: {
                return CarScreenBag5.tmpApsRvc(this);
            }
            case 60117: {
                return CarScreenBag6.tmpOpsRvc2(this);
            }
            case 60118: {
                return CarScreenBag6.tmpOpsRvcLayer(this);
            }
            case 60119: {
                return CarScreenBag6.carTmpApsMain(this);
            }
            case 60120: {
                return CarScreenBag6.carTmpApsVolF(this);
            }
            case 60121: {
                return CarScreenBag6.carTmpApsVolR(this);
            }
            case 60122: {
                return CarScreenBag6.carTmpApsEntertain(this);
            }
            case 60123: {
                return CarScreenBag6.carTmpApsFreqR(this);
            }
            case 60124: {
                return CarScreenBag6.carTmpApsFreqF(this);
            }
            case 60125: {
                return CarScreenBag6.carMainAirSuspensionSUV(this);
            }
            case 60126: {
                return CarScreenBag6.carMainDamperControlMain(this);
            }
            case 60127: {
                return CarScreenBag6.carManualInsert(this);
            }
            case 60128: {
                return CarScreenBag6.popinSHLFS(this);
            }
            case 60129: {
                return CarScreenBag6.popinSHLFSFond(this);
            }
            case 60130: {
                return CarScreenBag6.popinSHLBFS(this);
            }
            case 60131: {
                return CarScreenBag6.popinSHLBFSFond(this);
            }
            case 60132: {
                return CarScreenBag6.carSystemWindowMain2(this);
            }
            case 60133: {
                return CarScreenBag6.carSystemSideassistBrightnessShort(this);
            }
            case 60134: {
                return CarScreenBag6.tempSideviewLeft(this);
            }
            case 60135: {
                return CarScreenBag6.tempSideviewRight(this);
            }
            case 60136: {
                return CarScreenBag6.carSystemRdkRka(this);
            }
            case 60137: {
                return CarScreenBag6.carSystemRdkRkaConfirm(this);
            }
            case 60138: {
                return CarScreenBag6.carSystemActiveLaneassistMain(this);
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
                ClockCellWidget clockCellWidget = new ClockCellWidget();
                clockCellWidget.setBitmaps(new int[]{8243, 8244});
                clockCellWidget.setAlignment(2, 0, 0, -1);
                clockCellWidget.setModelID(10);
                CarScreenFactory.refWidgets[1] = clockCellWidget;
                ChoiceImageCellWidget choiceImageCellWidget = new ChoiceImageCellWidget();
                choiceImageCellWidget.setBitmaps(new int[]{8041, 8245, 8246, 8247, 8248, 8249, 8250});
                choiceImageCellWidget.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget.setModelID(30235);
                CarScreenFactory.refWidgets[2] = choiceImageCellWidget;
                ChoiceImageCellWidget choiceImageCellWidget2 = new ChoiceImageCellWidget();
                choiceImageCellWidget2.setBitmaps(new int[]{8041, 8251, 8252, 8253, 8254, 8255, 8256});
                choiceImageCellWidget2.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget2.setModelID(110072);
                CarScreenFactory.refWidgets[3] = choiceImageCellWidget2;
                ChoiceImageCellWidget choiceImageCellWidget3 = new ChoiceImageCellWidget();
                choiceImageCellWidget3.setBitmaps(new int[]{8041, 8257, 8258});
                choiceImageCellWidget3.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget3.setModelID(30262);
                CarScreenFactory.refWidgets[4] = choiceImageCellWidget3;
                ChoiceImageCellWidget choiceImageCellWidget4 = new ChoiceImageCellWidget();
                choiceImageCellWidget4.setBitmaps(new int[]{8041, 8259});
                choiceImageCellWidget4.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget4.setModelID(30181);
                CarScreenFactory.refWidgets[5] = choiceImageCellWidget4;
                ChoiceImageCellWidget choiceImageCellWidget5 = new ChoiceImageCellWidget();
                choiceImageCellWidget5.setBitmaps(new int[]{8041, 8260, 8261, 8262, 8263});
                choiceImageCellWidget5.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget5.setModelID(30208);
                CarScreenFactory.refWidgets[6] = choiceImageCellWidget5;
                ChoiceImageCellWidget choiceImageCellWidget6 = new ChoiceImageCellWidget();
                choiceImageCellWidget6.setBitmaps(new int[]{8041, 8264});
                choiceImageCellWidget6.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget6.setModelID(100017);
                CarScreenFactory.refWidgets[7] = choiceImageCellWidget6;
                ChoiceImageCellWidget choiceImageCellWidget7 = new ChoiceImageCellWidget();
                choiceImageCellWidget7.setBitmaps(new int[]{8041, 8265, 8266});
                choiceImageCellWidget7.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget7.setModelID(30291);
                CarScreenFactory.refWidgets[8] = choiceImageCellWidget7;
                LabelCellWidget labelCellWidget = new LabelCellWidget();
                labelCellWidget.setFonts(FontFactory.getFonts(3));
                labelCellWidget.setModelID(73);
                CarScreenFactory.refWidgets[9] = labelCellWidget;
                ChoiceLabelCellWidget choiceLabelCellWidget = new ChoiceLabelCellWidget();
                choiceLabelCellWidget.setContent(new int[]{67012, 67013, 67014});
                choiceLabelCellWidget.setPaints(CarScreenFactory.getPaintArray(3));
                choiceLabelCellWidget.setFonts(FontFactory.getFonts(3));
                choiceLabelCellWidget.setModelID(69);
                choiceLabelCellWidget.setReplacementIDs(new int[]{68});
                CarScreenFactory.refWidgets[10] = choiceLabelCellWidget;
                ImageCellWidget imageCellWidget = new ImageCellWidget();
                imageCellWidget.setAlignment(2, 0, 0, -1);
                imageCellWidget.setBitmaps(new int[]{8066, 8567});
                LabelCellWidget labelCellWidget2 = new LabelCellWidget();
                labelCellWidget2.setTextId(67015);
                labelCellWidget2.setAlignment(2, 0, 0, -1);
                labelCellWidget2.setPaints(CarScreenFactory.getPaintArray(3));
                labelCellWidget2.setFonts(FontFactory.getFonts(3));
                ChoiceImageCellWidget choiceImageCellWidget8 = new ChoiceImageCellWidget();
                choiceImageCellWidget8.setBitmaps(new int[]{8064, 8064, 8064, 8064, 8065, 8065, 8065, 8065});
                choiceImageCellWidget8.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget8.setModelID(48);
                CarScreenFactory.refWidgets[11] = choiceImageCellWidget8;
                ChoiceLabelCellWidget choiceLabelCellWidget2 = new ChoiceLabelCellWidget();
                choiceLabelCellWidget2.setContent(new int[]{67012, 67016, 67012, 67017, 67012, 67012, 67012});
                choiceLabelCellWidget2.setAlignment(2, 0, 0, -1);
                choiceLabelCellWidget2.setPaints(CarScreenFactory.getPaintArray(3));
                choiceLabelCellWidget2.setFonts(FontFactory.getFonts(2));
                choiceLabelCellWidget2.setModelID(48);
                CarScreenFactory.refWidgets[12] = choiceLabelCellWidget2;
                TemperatureCellWidget temperatureCellWidget = new TemperatureCellWidget();
                temperatureCellWidget.setAlignment(2, 0, 0, -1);
                temperatureCellWidget.setModelID(85);
                CarScreenFactory.refWidgets[13] = temperatureCellWidget;
                ChoiceImageCellWidget choiceImageCellWidget9 = new ChoiceImageCellWidget();
                choiceImageCellWidget9.setBitmaps(new int[]{8041, 8563, 8564});
                choiceImageCellWidget9.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget9.setModelID(80794);
                CarScreenFactory.refWidgets[14] = choiceImageCellWidget9;
                StatusBarWidgetEvolution statusBarWidgetEvolution = new StatusBarWidgetEvolution(209, 422, 382, 33);
                statusBarWidgetEvolution.setBitmaps(new int[]{8037, 8242});
                statusBarWidgetEvolution.setSDSHelpTextIDs(new int[]{67010, 67011});
                statusBarWidgetEvolution.setPaints(CarScreenFactory.getPaintArray(2));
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
            case 15: {
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKNW(new int[]{-1, 8146, 8147, -1, 8148, -1, 8149, 8017, -1, 8150});
                softKeyWidgetEvolution.setEnabled(false);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 16: {
                LabelWidget labelWidget = CommonWidgetTemplatesEvolution.createEvolutionSKSWLabel(67007, CarScreenFactory.getPaintArray(1));
                labelWidget.setEnabled(false);
                labelWidget.setVisible(false);
                CarScreenFactory.refWidgets[17] = labelWidget;
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKSW(new int[]{-1, 8156, 8157, -1, 8158, -1, 8159, 8023, -1, 8160});
                softKeyWidgetEvolution.setEnabled(false);
                softKeyWidgetEvolution.add(labelWidget);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 18: {
                LabelWidget labelWidget = CommonWidgetTemplatesEvolution.createEvolutionSKSELabel(67008, CarScreenFactory.getPaintArray(1));
                labelWidget.setEnabled(false);
                labelWidget.setVisible(false);
                CarScreenFactory.refWidgets[19] = labelWidget;
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKSE(new int[]{-1, 8166, 8167, -1, 8168, -1, 8169, 8029, -1, 8170});
                softKeyWidgetEvolution.setEnabled(false);
                softKeyWidgetEvolution.add(labelWidget);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 20: {
                LabelWidget labelWidget = CommonWidgetTemplatesEvolution.createEvolutionSKNELabel(67009, CarScreenFactory.getPaintArray(1));
                CarScreenFactory.refWidgets[21] = labelWidget;
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKNE(new int[]{-1, 8176, 8177, 8178, 8179, -1, 8180, 8035, -1, 8181});
                softKeyWidgetEvolution.add(labelWidget);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 22: {
                LabelWidget labelWidget = new LabelWidget(11, 419, 208, 50);
                labelWidget.setAlignment(1, 5);
                labelWidget.setHighlighted(true);
                labelWidget.setTextId(67062);
                labelWidget.setPaints(CarScreenFactory.getPaintArray(1));
                labelWidget.setChainedAction(9, 1025);
                SoftKeyWidgetClimate softKeyWidgetClimate = new SoftKeyWidgetClimate(0, 240, 200, 205);
                softKeyWidgetClimate.setBitmaps(new int[]{-1, 68019, -1, -1, 68020});
                softKeyWidgetClimate.setListenEvent(10);
                softKeyWidgetClimate.setEvent(1068);
                softKeyWidgetClimate.add(labelWidget);
                abstractWidget = softKeyWidgetClimate;
                break;
            }
            case 23: {
                DecoratorWidget decoratorWidget = new DecoratorWidget(728, 336, 60, 65);
                decoratorWidget.setBitmaps(new int[]{68023, -1, -1, -1});
                decoratorWidget.setVisible(false);
                decoratorWidget.setDepth(1);
                LabelWidget labelWidget = new LabelWidget(580, 419, 208, 50);
                labelWidget.setAlignment(3, 5);
                labelWidget.setTextId(67063);
                labelWidget.setPaints(CarScreenFactory.getPaintArray(1));
                labelWidget.setChainedAction(9, 1025);
                labelWidget.setVisible(false);
                SoftKeyWidgetClimate softKeyWidgetClimate = new SoftKeyWidgetClimate(600, 240, 200, 205);
                softKeyWidgetClimate.setBitmaps(new int[]{-1, 68021, -1, -1, 68022});
                softKeyWidgetClimate.setListenEvent(12);
                softKeyWidgetClimate.setEvent(1067);
                softKeyWidgetClimate.add(decoratorWidget);
                softKeyWidgetClimate.add(labelWidget);
                abstractWidget = softKeyWidgetClimate;
                break;
            }
            case 24: {
                DecoratorWidget decoratorWidget = new DecoratorWidget(727, 145, 60, 60);
                decoratorWidget.setBitmaps(new int[]{68026, -1, -1, -1});
                decoratorWidget.setVisible(false);
                decoratorWidget.setDepth(1);
                LabelWidget labelWidget = new LabelWidget(578, 4, 208, 50);
                labelWidget.setAlignment(3, 5);
                labelWidget.setTextId(67064);
                labelWidget.setPaints(CarScreenFactory.getPaintArray(1));
                labelWidget.setChainedAction(9, 1025);
                labelWidget.setEnabled(false);
                labelWidget.setVisible(false);
                SoftKeyWidgetClimate softKeyWidgetClimate = new SoftKeyWidgetClimate(599, 45, 201, 195);
                softKeyWidgetClimate.setBitmaps(new int[]{-1, 68024, -1, -1, 68025});
                softKeyWidgetClimate.setListenEvent(11);
                softKeyWidgetClimate.setEvent(1065);
                softKeyWidgetClimate.add(decoratorWidget);
                softKeyWidgetClimate.add(labelWidget);
                abstractWidget = softKeyWidgetClimate;
                break;
            }
            case 25: {
                DecoratorWidget decoratorWidget = new DecoratorWidget(21, 336, 60, 65);
                decoratorWidget.setBitmaps(new int[]{68023, -1, -1, -1});
                decoratorWidget.setVisible(false);
                decoratorWidget.setDepth(1);
                LabelWidget labelWidget = CommonWidgetTemplatesEvolution.createEvolutionSKSWLabel(67063, CarScreenFactory.getPaintArray(1));
                labelWidget.setVisible(false);
                SoftKeyWidgetClimate softKeyWidgetClimate = new SoftKeyWidgetClimate(0, 240, 200, 205);
                softKeyWidgetClimate.setBitmaps(new int[]{-1, 68019, -1, -1, 68020});
                softKeyWidgetClimate.setListenEvent(10);
                softKeyWidgetClimate.setEvent(1068);
                softKeyWidgetClimate.add(decoratorWidget);
                softKeyWidgetClimate.add(labelWidget);
                abstractWidget = softKeyWidgetClimate;
                break;
            }
            case 26: {
                DecoratorWidget decoratorWidget = new DecoratorWidget(21, 145, 60, 60);
                decoratorWidget.setBitmaps(new int[]{68026, -1, -1, -1});
                decoratorWidget.setVisible(false);
                decoratorWidget.setDepth(1);
                LabelWidget labelWidget = CommonWidgetTemplatesEvolution.createEvolutionSKNWLabel(67064, CarScreenFactory.getPaintArray(1));
                labelWidget.setEnabled(false);
                labelWidget.setVisible(false);
                SoftKeyWidgetClimate softKeyWidgetClimate = new SoftKeyWidgetClimate(0, 45, 201, 195);
                softKeyWidgetClimate.setBitmaps(new int[]{-1, 68016, -1, -1, 68017});
                softKeyWidgetClimate.setListenEvent(9);
                softKeyWidgetClimate.setEvent(1066);
                softKeyWidgetClimate.add(decoratorWidget);
                softKeyWidgetClimate.add(labelWidget);
                abstractWidget = softKeyWidgetClimate;
                break;
            }
            case 27: {
                LabelWidget labelWidget = new LabelWidget(580, 419, 208, 50);
                labelWidget.setAlignment(3, 5);
                labelWidget.setHighlighted(true);
                labelWidget.setTextId(67062);
                labelWidget.setPaints(CarScreenFactory.getPaintArray(1));
                labelWidget.setChainedAction(9, 1025);
                SoftKeyWidgetClimate softKeyWidgetClimate = new SoftKeyWidgetClimate(600, 240, 200, 205);
                softKeyWidgetClimate.setBitmaps(new int[]{-1, 68021, -1, -1, 68022});
                softKeyWidgetClimate.setListenEvent(12);
                softKeyWidgetClimate.setEvent(1067);
                softKeyWidgetClimate.add(labelWidget);
                abstractWidget = softKeyWidgetClimate;
                break;
            }
            case 28: {
                LabelWidget labelWidget = CommonWidgetTemplatesEvolution.createEvolutionSKNWLabel(67061, CarScreenFactory.getPaintArray(1));
                labelWidget.setEnabled(false);
                DecoratorWidget decoratorWidget = new DecoratorWidget(21, 145, 50, 53);
                decoratorWidget.setBitmaps(new int[]{68018, -1, -1, -1});
                decoratorWidget.setDepth(1);
                SoftKeyWidgetClimate softKeyWidgetClimate = new SoftKeyWidgetClimate(0, 45, 201, 195);
                softKeyWidgetClimate.setBitmaps(new int[]{-1, 68016, -1, -1, 68017});
                softKeyWidgetClimate.setListenEvent(9);
                softKeyWidgetClimate.setEvent(1066);
                softKeyWidgetClimate.add(labelWidget);
                softKeyWidgetClimate.add(decoratorWidget);
                abstractWidget = softKeyWidgetClimate;
                break;
            }
            case 29: {
                LabelWidget labelWidget = new LabelWidget(578, 4, 208, 50);
                labelWidget.setAlignment(3, 5);
                labelWidget.setTextId(67061);
                labelWidget.setPaints(CarScreenFactory.getPaintArray(1));
                labelWidget.setChainedAction(9, 1025);
                labelWidget.setEnabled(false);
                DecoratorWidget decoratorWidget = new DecoratorWidget(727, 141, 50, 53);
                decoratorWidget.setBitmaps(new int[]{68018, -1, -1, -1});
                decoratorWidget.setDepth(1);
                SoftKeyWidgetClimate softKeyWidgetClimate = new SoftKeyWidgetClimate(599, 45, 201, 195);
                softKeyWidgetClimate.setBitmaps(new int[]{-1, 68024, -1, -1, 68025});
                softKeyWidgetClimate.setListenEvent(11);
                softKeyWidgetClimate.setEvent(1065);
                softKeyWidgetClimate.add(labelWidget);
                softKeyWidgetClimate.add(decoratorWidget);
                abstractWidget = softKeyWidgetClimate;
                break;
            }
            case 30: {
                LabelWidget labelWidget = CommonWidgetTemplatesEvolution.createEvolutionSKSWLabel(67007, CarScreenFactory.getPaintArray(1));
                labelWidget.setEnabled(false);
                CarScreenFactory.refWidgets[31] = labelWidget;
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKSW(new int[]{-1, 8156, 8157, -1, 8158, -1, 8159, 8023, -1, 8160});
                softKeyWidgetEvolution.add(labelWidget);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 32: {
                LabelWidget labelWidget = CommonWidgetTemplatesEvolution.createEvolutionSKSELabel(67008, CarScreenFactory.getPaintArray(1));
                labelWidget.setEnabled(false);
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKSE(new int[]{-1, 8166, 8167, -1, 8168, -1, 8169, 8029, -1, 8170});
                softKeyWidgetEvolution.add(labelWidget);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 33: {
                LabelWidget labelWidget = CommonWidgetTemplatesEvolution.createEvolutionSKNWLabel(67203, CarScreenFactory.getPaintArray(1));
                CarScreenFactory.refWidgets[34] = labelWidget;
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKNW(new int[]{-1, 8146, 8147, -1, 8148, -1, 8149, 8017, -1, 8150});
                softKeyWidgetEvolution.add(labelWidget);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 35: {
                LabelWidget labelWidget = CommonWidgetTemplatesEvolution.createEvolutionSKSWLabel(67204, CarScreenFactory.getPaintArray(1));
                labelWidget.setEnabled(false);
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKSW(new int[]{-1, 8156, 8157, -1, 8158, -1, 8159, 8023, -1, 8160});
                softKeyWidgetEvolution.add(labelWidget);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 36: {
                LabelWidget labelWidget = CommonWidgetTemplatesEvolution.createEvolutionSKSELabel(67205, CarScreenFactory.getPaintArray(1));
                labelWidget.setEnabled(false);
                CarScreenFactory.refWidgets[37] = labelWidget;
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKSE(new int[]{-1, 8166, 8167, -1, 8168, -1, 8169, 8029, -1, 8170});
                softKeyWidgetEvolution.add(labelWidget);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 38: {
                LabelWidget labelWidget = CommonWidgetTemplatesEvolution.createEvolutionSKNELabel(67206, CarScreenFactory.getPaintArray(1));
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKNE(new int[]{-1, 8176, 8177, 8178, 8179, -1, 8180, 8035, -1, 8181});
                softKeyWidgetEvolution.add(labelWidget);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 39: {
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKNE(new int[]{-1, 8176, 8177, 8178, 8179, -1, 8180, 8035, -1, 8181});
                softKeyWidgetEvolution.setEnabled(false);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 40: {
                LabelWidget labelWidget = CommonWidgetTemplatesEvolution.createEvolutionSKSWLabel(67294, CarScreenFactory.getPaintArray(1));
                labelWidget.setEnabled(false);
                SoftKeyWidgetEvolution softKeyWidgetEvolution = new SoftKeyWidgetEvolution(0, 240, 157, 204);
                softKeyWidgetEvolution.setBitmaps(new int[]{-1, 8156, 8157, -1, 8158, -1, 8159, 8023, -1, 8160});
                softKeyWidgetEvolution.setListenEvent(10);
                softKeyWidgetEvolution.setModelID(60133);
                softKeyWidgetEvolution.add(labelWidget);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 41: {
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKSE(new int[]{-1, 8166, 8167, -1, 8168, -1, 8169, 8029, -1, 8170});
                softKeyWidgetEvolution.setEnabled(false);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            default: {
                Framework.getLogChannel("ScreenFactory").log(10000, "Invalid reference widget id " + n + ".");
            }
        }
        CarScreenFactory.refWidgets[n] = abstractWidget;
        return abstractWidget;
    }

    private static boolean evaluateAcAirDistributionBFSScreenAutoAutoEinblenden3Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60001)).getValue() == 7;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateAcAirDistributionBFSScreenAirDistChoiceChoiceImageInvisibleCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60001)).getValue() == 7;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateAcAirDistributionFSScreenAutoAutoEinblendenCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60003)).getValue() == 7;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateAcAirDistributionFSScreenAirDistChoiceChoiceImageAusblendenCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60003)).getValue() == 7;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateAcAirflowBFSScreenAutoAutoEinblenden2Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60001)).getValue() == 7;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateAcAirflowBFSScreenAirDistChoiceChoiceImageInvisible22Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60001)).getValue() == 7;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateAcAirflowBFSScreenAuto2HideBFSCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60008)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateAcAirflowFSScreenAirDistChoiceChoiceImageAusblenden22Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60003)).getValue() == 7;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateAcAirflowFSScreenAutoAutoEinblenden22Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60003)).getValue() == 7;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateAcAirflowFSScreenAuto2HideFSCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60014)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateAcSeatheaterBFSScreenAutoAutoEinblenden333Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60001)).getValue() == 7;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateAcSeatheaterBFSScreenAirDistChoiceChoiceImageInvisible23Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60001)).getValue() == 7;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateAcSeatheaterFSScreenAirDistChoiceChoiceImageAusblenden23Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60003)).getValue() == 7;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateAcSeatheaterFSScreenAutoAutoEinblenden23Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60003)).getValue() == 7;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateAcSeatventilationBFSScreenAutoAutoEinblenden334Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60001)).getValue() == 7;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateAcSeatventilationBFSScreenAirDistChoiceChoiceImageInvisible24Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60001)).getValue() == 7;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateAcSeatventilationFSScreenAirDistChoiceChoiceImageAusblenden24Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60003)).getValue() == 7;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateAcSeatventilationFSScreenAutoAutoEinblenden24Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60003)).getValue() == 7;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateAcTempBFSScreenAutoAutoEinblenden325Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60001)).getValue() == 7;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateAcTempBFSScreenAirDistChoiceChoiceImageInvisible25Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60001)).getValue() == 7;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateAcTempBFSScreenTempLabelHide10Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60047)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateAcTempFSScreenAirDistChoiceChoiceImageAusblenden25Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60003)).getValue() == 7;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateAcTempFSScreenAutoAutoEinblenden25Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60003)).getValue() == 7;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateAcTempFSScreenTempLabelHide9Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60348)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarACMainScreenSkNELabelVisibleCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60351)).getValue() == 0 || SysConst.getSysConst(28) == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarACMainScreenSkNEGreyOutCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60351)).getValue() == 0 || SysConst.getSysConst(28) == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarACMainScreenSkSELabelHideCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60073)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarACMainScreenSkSEGreyoutCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60073)).getStatus() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarACSetupEkbtMainScreenEmptyLine3Enable5Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60023)).getValue() == 3 || ((ChoiceModel)CarScreenFactory.getModel(60023)).getValue() == 4;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarACSetupEkbtMainScreenEmptyLine2Enable4Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60023)).getValue() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarACSetupEkbtMainScreenEmptyLineEnable3Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60023)).getValue() == 1 || ((ChoiceModel)CarScreenFactory.getModel(60023)).getValue() == 4;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarACSetupEkbtMainScreenAirCirculationDisable6Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60025)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarACSetupEkbtMainScreenAirCirculationAirCirculationInvisibleCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60025)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarACSetupEkbtMainScreenAuxHeatingDisable21Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60026)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarACSetupEkbtMainScreenAuxHeatingHide91Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60026)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarACSetupEkbtMainScreenVentilationDisable25Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60027)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarACSetupEkbtMainScreenVentilationHide92Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60027)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarACSetupEkbtMainScreenFondControlHide104Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60030)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarACSetupEkbtMainScreenFondControlGreyOut12Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60030)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarACSetupEkbtMainScreenAddHeaterDisable32Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60031)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarACSetupEkbtMainScreenAddHeaterHide99Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60031)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarACSetupEkbtMainScreenMiddleDisable8Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60033)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarACSetupEkbtMainScreenMiddleHide90Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60033)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarACSetupEkbtMainScreenOpTimeDisable31Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60034)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarACSetupEkbtMainScreenOpTimeHide98Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60034)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarACSetupEkbtMainScreenSolarDisable29Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60036)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarACSetupEkbtMainScreenSolarHide96Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60036)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarACSetupEkbtMainScreenSynchronisationDisable7Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60037)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarACSetupEkbtMainScreenSynchronisationHide89Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60037)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarACSetupEkbtMainScreenTimer1Disable26Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60038)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarACSetupEkbtMainScreenTimer1Hide93Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60038)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarACSetupEkbtMainScreenTimer2Disable27Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60039)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarACSetupEkbtMainScreenTimer2Hide94Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60039)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarACSetupEkbtMainScreenTimer3Disable28Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60040)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarACSetupEkbtMainScreenTimer3Hide95Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60040)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarACSetupEkbtMainScreenTimerStatusDisable30Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60041)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarACSetupEkbtMainScreenTimerStatusTimerStatusInivisibleCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60041)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarACSetupEkbtMainScreenSkSWLabelCarLuftfederverbautCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60074)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarACSetupEkbtMainScreenSkSWCarLuftfederverbautCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60074)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarManualScreenTemperatureCellTemperatureVisibleCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(65)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarManualScreenTemperatureCellTemperatureShowValueCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(86)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarManualScreenTemperatureCellTemperatureShowLowCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(86)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarManualScreenTemperatureCellTemperatureShowHighCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(86)).getValue() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarManualScreenSkNELabelHideCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60351)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarManualScreenSkNEDisableCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60351)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarManualInsertScreenSkNELabelHidesklabelifbasicOrDisabledCondition() {
        try {
            return SysConst.getSysConst(28) == 2 || ((ChoiceModel)CarScreenFactory.getModel(60351)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarManualInsertScreenSkNEDisableskifbasicCondition() {
        try {
            return SysConst.getSysConst(28) == 2 || ((ChoiceModel)CarScreenFactory.getModel(60351)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarManualInsertScreenSkSWLabelCarLuftfederverbautCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60074)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarManualInsertScreenSkSWCarLuftfederverbautCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60074)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarNAScreenSkNELabelHideCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60351)).getValue() == 0 || SysConst.getSysConst(28) == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarNAScreenTemperatureCellTemperatureVisibleCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(65)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarNAScreenTemperatureCellTemperatureShowValueCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(86)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarNAScreenTemperatureCellTemperatureShowLowCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(86)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarNAScreenTemperatureCellTemperatureShowHighCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(86)).getValue() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarOPSScreenMuteSymbolInvisible292Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60111)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarOPSScreenDetectFrontCiHideCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60129)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarOPSScreenDetectRearCiHideCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60137)).getValue() > 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarOPSScreenBlackBarsFrontCiHideCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60137)).getValue() > 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarOPSScreenBlackBarsRearCiHideCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60137)).getValue() > 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarOPSScreenTrailerCiHideCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60137)).getValue() > 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarOPSScreenRearOuterFRHideCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60137)).getValue() > 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarOPSScreenRearOuterF1Hide2Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60137)).getValue() > 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarOPSScreenRearInnerFRHide3Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60137)).getValue() > 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarOPSScreenRearInnerFLHide4Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60137)).getValue() > 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarOPSScreenChoiceLabelInvisible37Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60167)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarOPSScreenSkNWDisabledCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60167)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarOPSScreenSkSELabelHideCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60346)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarOPSScreenSkSEDisableCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60346)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSetupMenuD3C6DELETEMEREFScreenSkSELabelEOLBluetoothpresentCondition() {
        try {
            return SysConst.getSysConst(43) == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSetupMenuD3C6DELETEMEREFScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition() {
        try {
            return SysConst.getSysConst(43) == 1 && ((ChoiceModel)CarScreenFactory.getModel(61)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSetupMenuD3C6DELETEMEREFScreenSkNEAppSettingsInitializedCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(61)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSetupMenuD3C6DELETEMEREFScreenSkSWAppSettingsInitializedCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(61)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSetupMenuD3C6DELETEMEREFScreenSkNWLabelTimeSettingsSoftkeygreyoutCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(79)).getStatus() == 0 || ((ChoiceModel)CarScreenFactory.getModel(61)).getValue() != 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSetupMenuD3C6DELETEMEREFScreenSkNWLabelTimeSettingsSoftleyhideCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(79)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSetupMenuD3C6DELETEMEREFScreenSkNWTimeSettingsSoftkeygreyoutCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(79)).getStatus() == 0 || ((ChoiceModel)CarScreenFactory.getModel(61)).getValue() != 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSetupMenuD3C6DELETEMEREFScreenCarJackCjEnabled2Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60147)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSetupMenuD3C6DELETEMEREFScreenCarJackCjVisible2Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60147)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSetupMenuD3C6DELETEMEREFScreenTrailerTrailerDisabledCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60150)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSetupMenuD3C6DELETEMEREFScreenTrailerTrailerVisibleCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60150)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSetupMenuSUVScreenCarJackCjEnabledCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60147)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSetupMenuSUVScreenCarJackCjVisibleCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60147)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSetupMenuSUVScreenLoadingLoadingModeOnCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60352)).getValue() == 0 || ((ChoiceModel)CarScreenFactory.getModel(60149)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSetupMenuSUVScreenLoadingGreyOutCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60149)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSetupMenuSUVScreenTrailerTrailerDisabled2Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60150)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSetupMenuSUVScreenTrailerTrailerVisible2Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60150)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemAccMainScreenDriveProgramDisabled7Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60153)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemAccMainScreenDriveProgramInvisible4Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60153)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemAccMainScreenGongVolumeDisabled6Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60155)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemAccMainScreenGongVolumeInvisible2Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60155)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemAccMainScreenStandardTimeBreakDisable13Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60157)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemAccMainScreenStandardTimeBreakInvisible3Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60157)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemActiveLaneassistMainScreenSteeringAutoCorrectDisabledCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60393)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemActiveLaneassistMainScreenSteeringAutoCorrectInvisibleCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60393)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemActiveLaneassistMainScreenVibrationSettingsHCDisabledCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60394)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemActiveLaneassistMainScreenVibrationSettingsHCInvisibleCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60394)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemApsEntertainScreenLightGreyOutCondition() {
        try {
            return ((RangeModel)CarScreenFactory.getModel(100022)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemApsMainScreenDisplayAPSHideCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60160)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemApsMainScreenDisplayAPSGreyout12Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60160)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemApsMainScreenEntertainmentHide5Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60162)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemApsMainScreenEntertainmentGreyOut5Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60162)).getStatus() == 0 || ((RangeModel)CarScreenFactory.getModel(100022)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemApsMainScreenFreqFHide22Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60165)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemApsMainScreenFreqFGreyOut2Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60165)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemApsMainScreenVolFHide1Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60165)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemApsMainScreenVolFGrey1Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60165)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemApsMainScreenFreqRHide4Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60168)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemApsMainScreenFreqRGreyOut4Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60168)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemApsMainScreenVolRHide32Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60168)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemApsMainScreenVolRGreyout3Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60168)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemAutoopenScreenBdoorsDisabled16Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60173)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemAutoopenScreenBdoorsInvisible13Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60173)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemAutoopenScreenFdoorsDisabled15Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60175)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemAutoopenScreenFdoorsInvisible12Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60175)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemAutoopenScreenSunroofDisabled17Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60177)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemAutoopenScreenSunroofInvisible14Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60177)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemCabinLightD3ScreenOffHide29Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60184)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemCabinLightD3ScreenOffGreyout29Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60184)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemCabinLightD3ScreenOffSelection6Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60085)).getValue() == 7;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemCabinLightD3ScreenAdd2Hide28Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60179)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemCabinLightD3ScreenAdd2Greyout28Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60179)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemCabinLightD3ScreenAdd2Selection5Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60085)).getValue() == 6;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemCabinLightD3ScreenAdd1Hide27Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60178)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemCabinLightD3ScreenAdd1Greyout27Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60178)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemCabinLightD3ScreenAdd1Selection7Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60085)).getValue() == 5;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemCabinLightD3ScreenFondHide26Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60182)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemCabinLightD3ScreenFondGreyout26Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60182)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemCabinLightD3ScreenFondSelection4Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60085)).getValue() == 4;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemCabinLightD3ScreenCockpitHide25Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60181)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemCabinLightD3ScreenCockpitGreyout25Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60181)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemCabinLightD3ScreenCockpitSelection3Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60085)).getValue() == 3;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemCabinLightD3ScreenCityHide24Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60180)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemCabinLightD3ScreenCityGreyout24Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60180)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemCabinLightD3ScreenCitySelection2Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60085)).getValue() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemCabinLightD3ScreenHighwayHide23Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60183)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemCabinLightD3ScreenHighwayGreyout23Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60183)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemCabinLightD3ScreenHighwaySelectionCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60085)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemCharismaScreenAdSteeringAdStEnableCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60187)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemCharismaScreenAdSteeringAdStEVisibleCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60187)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemCharismaScreenDampingDampEnabledCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60190)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemCharismaScreenDampingDampVisibleCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60190)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemCharismaScreenDriveDriveEnableCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60192)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemCharismaScreenDriveDriveVisibleCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60192)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemCharismaScreenEngineAndDriveEngineEnabledCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60194)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemCharismaScreenEngineAndDriveEngineVisibleCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60194)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemCharismaScreenSportDiffSportDiffEnableCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60197)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemCharismaScreenSportDiffSportDiffVisibleCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60197)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemCharismaScreenSteeringSteeringEnabledCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60199)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemCharismaScreenSteeringSteeringVisibleCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60199)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemCharismaScreenAccAccEnableCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60388)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemCharismaScreenAccAccVisibleCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60388)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemCharismaScreenSoundSoundEnableCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60390)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemCharismaScreenSoundSoundVisibleCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60390)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemCharismaScreenActiveSeatActiveSeatEnableCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60403)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemCharismaScreenActiveSeatActiveSeatVisibleCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60403)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemCharismaScreenSteeringLightSteeringLightEnableCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60405)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemCharismaScreenSteeringLightSteeringLightVisibleCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60405)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemCharismaScreenAmbientLightAmbientLightEnableCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60408)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemCharismaScreenAmbientLightAmbientLightVisibleCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60408)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemCharismaScreenBeltPretensionerBeltPretensionerEnableCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60410)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemCharismaScreenBeltPretensionerBeltPrestensionerVisibleCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60410)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemExtlightComeScreenOffHide2Condition() {
        try {
            return ((LabelModel)CarScreenFactory.getModel(60208)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemExtlightComeScreenCurrValueHide1Condition() {
        try {
            return ((LabelModel)CarScreenFactory.getModel(60208)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemExtlightSelScreenComingHomeHide17Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60202)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemExtlightSelScreenComingHomeGreyout17Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60202)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemExtlightSelScreenDayDrivingLightHide21Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60203)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemExtlightSelScreenDayDrivingLightGreyout21Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60203)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemExtlightSelScreenLeavingHomeHide18Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60204)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemExtlightSelScreenLeavingHomeGreyout18Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60204)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemExtlightSelScreenLongDistanceLightHide20Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60205)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemExtlightSelScreenLongDistanceLightGreyout20Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60205)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemExtlightSelScreenSwitchOnTimeHide19Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60206)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemExtlightSelScreenSwitchOnTimeGreyout19Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60206)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemExtlightSelScreenTouristLightHide22Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60207)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemExtlightSelScreenTouristLightGreyout22Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60207)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemInstrComp1ScreenRangeDisableCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60365)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemInstrComp1ScreenRangeVisibleCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60365)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemInstrComp1ScreenDrvTimeDisable1Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60367)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemInstrComp1ScreenDrvTimeHide1Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60367)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemInstrComp1ScreenAvgConsumptionDisabel2Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60369)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemInstrComp1ScreenAvgConsumptionHide2Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60369)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemInstrComp1ScreenAvgSpeedDisableCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60371)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemInstrComp1ScreenAvgSpeedHideCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60371)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemInstrComp1ScreenDrivingRouteInvisibleCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60373)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemInstrComp1ScreenDrivingRouteDisableCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60373)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemInstrComp1ScreenConsumptionEnabled5Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60375)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemInstrComp1ScreenConsumptionHide5Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60375)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemInstrComp2ScreenRangeDisableCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60366)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemInstrComp2ScreenRangeHideCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60366)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemInstrComp2ScreenDrvTimeDisable2Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60368)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemInstrComp2ScreenDrvTimeHide2Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60368)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemInstrComp2ScreenAvgConsumptionDisable3Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60370)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemInstrComp2ScreenAvgConsumptionHide3Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60370)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemInstrComp2ScreenAvgSpeedDisable4Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60372)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemInstrComp2ScreenAvgSpeedHide4Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60372)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemInstrComp2ScreenDrivingRouteHide5Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60374)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemInstrComp2ScreenDrivingRouteDisable5Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60374)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemInstrComp2ScreenConsumptionDisable6Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60376)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemInstrComp2ScreenConsumptionHideCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60376)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemInstrMainScreenComp1Comp1EnabledCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60231)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemInstrMainScreenComp1Comp1VisibleCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60231)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemInstrMainScreenComp2Comp2EnabledCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60232)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemInstrMainScreenComp2Comp2VisibleCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60232)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemInstrMainScreenGearRecommGearDisabledCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60233)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemInstrMainScreenGearRecommGearVisibleCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60233)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemInstrMainScreenVlevelVLevelDisableCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60236)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemInstrMainScreenVlevelVLevelVisibleCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60236)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemInstrVLevelScreenCurrentSettingOffShowMetrics2Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60215)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemInstrVLevelScreenCurrentSettingShowMetricsCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60215)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemLaneassistMainScreenVibrationSettingsDisabled11Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60241)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemLaneassistMainScreenVibrationSettingsInvisible8Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60241)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemLaneassistMainScreenWarningTimeDisabled10Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60243)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemLaneassistMainScreenWarningTimeInvisible7Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60243)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemLockScreenAutoLockHide38Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60244)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemLockScreenAutoLockGreyout38Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60244)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemLockScreenCoDriverHide34Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60246)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemLockScreenCoDriverGreyout34Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60246)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemLockScreenBackLeftHide35Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60247)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemLockScreenBackLeftGreyout35Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60247)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemLockScreenBackRightHide36Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60248)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemLockScreenBackRightGreyout36Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60248)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemLockScreenHatchHide37Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60249)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemLockScreenHatchGreyout37Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60249)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemLockScreenHornAckHide86Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60250)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemLockScreenHornAckGreyout46Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60250)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemLockScreenMirrorLockHide100Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60254)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemLockScreenMirrorLockGreyout69Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60254)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemLockScreenRearLockHideCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60256)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemLockScreenRearLockGreyoutCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60256)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemLockScreenSingleLockHide85Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60257)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemLockScreenSingleLockGreyout45Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60257)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition() {
        try {
            return SysConst.getSysConst(28) == 2 || ((ChoiceModel)CarScreenFactory.getModel(60351)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemMainScreenSkNEDisableskifbasicCondition() {
        try {
            return SysConst.getSysConst(28) == 2 || ((ChoiceModel)CarScreenFactory.getModel(60351)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemMainScreenSkSWLabelCarLuftfederverbautCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60074)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemMainScreenSkSWCarLuftfederverbautCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60074)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemMainScreenAccAccEnabledCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60259)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemMainScreenAccAccVisibleCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60259)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemMainScreenAmbLightsAmbLightsEnabledCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60260)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemMainScreenAmbLightsAmbLightsVisibleCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60260)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemMainScreenApsApsEnabledCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60261)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemMainScreenApsApsVisibleCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60261)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemMainScreenAudiDriveSelectAudiDriveSelectEnabledCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60262)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemMainScreenAudiDriveSelectAudiDriveSelectVisibleCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60262)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemMainScreenAudiLaneAssistAudiLaneAssistEnabledCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60263)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemMainScreenAudiLaneAssistAudiLaneAssistVisibleCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60263)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemMainScreenAudiPreviewAudiPreviewEnabledCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60264)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemMainScreenAudiPreviewAudiPreviewVisibleCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60264)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemMainScreenAudiSideAssistAudiSideAssistEnabledCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60265)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemMainScreenAudiSideAssistAudiSideAssistVisibleCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60265)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemMainScreenBatterieBatterieEnabledCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60266)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemMainScreenBatterieBatterieVisibleCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60266)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemMainScreenCombiCombiEnabledCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60267)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemMainScreenCombiCombiVisibleCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60267)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemMainScreenExtLightExtLightEnabledCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60268)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemMainScreenExtLightExtLightVisibleCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60268)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemMainScreenLockLockEnabledCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60269)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemMainScreenLockLockVisibleCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60269)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemMainScreenOilOilEnabledCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60270)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemMainScreenOilOilVisibleCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60270)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemMainScreenProtectProtectEnabledCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60271)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemMainScreenProtectProctectVisibleCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60271)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemMainScreenRdkRdkEnabledCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60272)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemMainScreenRdkRdkVisibleCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60272)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemMainScreenSeatSeatEnabledCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60273)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemMainScreenSeatSeatVisibleCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60273)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemMainScreenSiaSiaEnabledCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60274)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemMainScreenSiaSiaVisibleCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60274)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemMainScreenWindowWindowEnabledCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60275)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemMainScreenWindowWindowVisibleCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60275)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemMainScreenWiperWiperEnabledCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60276)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemMainScreenWiperWiperVisibleCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60276)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemMainScreenSkSELabelInvisibleSKKlimaCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60345)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemMainScreenSkSEDisableClimaSKCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60345)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemMainScreenPauseHideCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60395)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemMainScreenPauseGreyoutCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60395)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemMainScreenActiveLaneAssistActiveLaneAssistEnabledCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60397)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemMainScreenActiveLaneAssistActiveLaneAssistVisibleCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60397)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemPreviewScreenApvSystemDisabled8Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60291)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemPreviewScreenApvSystemInvisible5Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60291)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemPreviewScreenPreWarningDisabled9Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60293)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemPreviewScreenPreWarningInvisible6Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60293)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemRdkMainScreenShowPressureHide13Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60294)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemRdkMainScreenShowPressureGreyout13Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60294)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemRdkMainScreenSavePressureHide14Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60297)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemRdkMainScreenSavePressureGreyout14Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60297)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemRdkMainScreenWheelChangeHide15Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60298)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemRdkMainScreenWheelChangeGreyout15Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60298)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemSIAExtMainScreenMessage4Hide2Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60318)).getValue() == 0 || ((ChoiceModel)CarScreenFactory.getModel(60315)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemSIAExtMainScreenMessageHide88Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60318)).getValue() == 1 || ((ChoiceModel)CarScreenFactory.getModel(60315)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemSIAExtMainScreenMessage3Hide42Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60317)).getValue() == 0 || ((ChoiceModel)CarScreenFactory.getModel(60316)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemSIAExtMainScreenMessage2Hide3Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60317)).getValue() == 1 || ((ChoiceModel)CarScreenFactory.getModel(60316)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemSIAExtMainScreenChangeOilHideoiCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60344)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemSIAExtMainScreenChangeOilDisableOiCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60344)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemSeatFLScreenRemoteKeyManManualModeCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60307)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemSeatFLScreenRemoteKeyAutoAutoModeCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60307)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemSeatFRScreenComfortDisableCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60349)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemSeatFRScreenComfortHideCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60349)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemSeatFRScreenSymmetrieDisable2Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60350)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemSeatFRScreenSymmetrieHide2Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60350)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemSeatFRScreenFrseatFrSeatRVisibleCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60387)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemSeatFRScreenFrseatFrSeatREnabledCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60387)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemSeatRLScreenFrseatFrSeatVIsibleCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60335)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemSeatRLScreenFrseatFrSeatEnabledCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60335)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemSeatRRScreenFrseatFrSeatRVisibleCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60336)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemSeatRRScreenFrseatFrSeatREnabledCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60336)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemSeatSelScreenFrontrightHide31Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60300)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemSeatSelScreenFrontrightGreyout31Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60300)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemSeatSelScreenFrontleftHide30Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60301)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemSeatSelScreenFrontleftGreyout30Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60301)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemSeatSelScreenRearleftHide32Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60308)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemSeatSelScreenRearleftGreyout32Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60308)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemSeatSelScreenRearrightHide33Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60309)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemSeatSelScreenRearrightGreyout33Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60309)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemSideassistMainScreenBrightnessDisabled12Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60327)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemSideassistMainScreenBrightnessInvisible9Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60327)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemSideassistMainScreenWarningTimeDisabled13Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60329)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemSideassistMainScreenWarningTimeInvisibileCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60329)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemWindowMainScreenComfortDisable33Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60331)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemWindowMainScreenComfortVisible4Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60331)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemWindowMainScreenCurtainDisable14Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60333)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemWindowMainScreenCurtainVisible3Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60333)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemWindowMain2ScreenBdoorsDisabled16Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60173)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemWindowMain2ScreenBdoorsInvisible13Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60173)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemWindowMain2ScreenFdoorsDisabled15Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60175)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemWindowMain2ScreenFdoorsInvisible12Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60175)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemWindowMain2ScreenSunroofDisabled17Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60177)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemWindowMain2ScreenSunroofInvisible14Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60177)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemWiperScreenWiperSettingsHide16Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60330)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarSystemWiperScreenWiperSettingsGreyout16Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60330)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarTmpApsMainScreenEntertainmentGreyOutEntertainCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60162)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarTmpApsMainScreenEntertainmentHideentertainCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60162)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarTmpApsMainScreenFreqFHidef2Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60165)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarTmpApsMainScreenFreqFGreyoutf2Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60165)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarTmpApsMainScreenVolFHidef1Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60165)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarTmpApsMainScreenVolFGreyOutF1Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60165)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarTmpApsMainScreenFreqRGreyOutr2Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60168)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarTmpApsMainScreenFreqRHider2Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60168)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarTmpApsMainScreenVolRHider1Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60168)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateCarTmpApsMainScreenVolRGreyOutr1Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60168)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluatePopinAirDistributionBFSFondScreenAirDistributionD3ShowOnlyIfQ7Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60383)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluatePopinAirDistributionBFSFondScreenAirDistributionShowItCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60383)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluatePopinAirDistributionFSFondScreenAirDistributionD3ShowIfQ7Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60383)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluatePopinAirDistributionFSFondScreenAirDistributionShowItCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60383)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluatePopinAirflowBFSScreenTextAutoHideTextAuto2Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60008)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluatePopinAirflowBFSFondScreenTextAutoHidebfs2Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60007)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluatePopinAirflowFSScreenTextAutoHideTextAutoCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60014)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluatePopinAirflowFSFondScreenTextAutoHidebfsCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60013)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluatePopinSeatventilationBFSScreenSeatVentilationQ7VisibleInQ7Condition() {
        try {
            return SysConst.getSysConst(30) == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluatePopinSeatventilationBFSScreenSeatVentilationInvisibleInQ7Condition() {
        try {
            return SysConst.getSysConst(30) == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluatePopinSeatventilationBFSFondScreenSeatVentilationQ7VisibleInQ7Condition() {
        try {
            return SysConst.getSysConst(30) == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluatePopinSeatventilationBFSFondScreenSeatVentilationInvisibleInQ7Condition() {
        try {
            return SysConst.getSysConst(30) == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluatePopinSeatventilationFSScreenSeatVentilationQ7VisibleInQ7Condition() {
        try {
            return SysConst.getSysConst(30) == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluatePopinSeatventilationFSScreenSeatVentilationInvisibleInQ7Condition() {
        try {
            return SysConst.getSysConst(30) == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluatePopinSeatventilationFSFondScreenSeatVentilationQ7VisibleInQ7Condition() {
        try {
            return SysConst.getSysConst(30) == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluatePopinSeatventilationFSFondScreenSeatVentilationInvisibleInQ7Condition() {
        try {
            return SysConst.getSysConst(30) == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluatePopinTempBFSScreenTempHighLowHideHighLowCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60047)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluatePopinTempBFSScreenTempTextShowTemperatureCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60047)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluatePopinTempBFSFondScreenTempHighLowHideHighLowBFSFondCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60046)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluatePopinTempBFSFondScreenTempTextShowTemperatureBFSFondCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60046)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluatePopinTempFSScreenTempHighLowHideTempHighLowCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60348)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluatePopinTempFSScreenTempTextShowTempTextCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60348)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluatePopinTempFSFondScreenTempHighLowHideTempHighLowFSFondCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60049)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluatePopinTempFSFondScreenTempTextShowTempTextFSFondCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60049)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTmpApsRvcScreenMuteSymbolVisible28Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60111)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTmpApsRvcScreenChoiceLabelNotAvailableCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60167)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTmpApsRvcScreenSkNWDisableCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60167)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTmpOpsRvc2ScreenMuteSymbolInvisible30Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60111)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTmpOpsRvc2ScreenChoiceLabelNotAvailable2Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60167)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTmpOpsRvc2ScreenSkNWDisableCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60167)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTmpOpsRvcLayerScreenMuteSymbolInvisible31Condition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60111)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTmpOpsRvcLayerScreenBarsFrontHideCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60129)).getValue() == 0 && ((ChoiceModel)CarScreenFactory.getModel(60385)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTmpOpsRvcLayerScreenBarsRearCiHideCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60137)).getValue() > 0 || ((ChoiceModel)CarScreenFactory.getModel(60385)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTmpOpsRvcLayerScreenDetectRearCiHideCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60137)).getValue() > 0 || ((ChoiceModel)CarScreenFactory.getModel(60385)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTmpOpsRvcLayerScreenChoiceLabelNotAvailableCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60167)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTmpOpsRvcLayerScreenSkNWDisableCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60167)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTmpOpsRvcLayerScreenSkSELabelHideCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60346)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTmpOpsRvcLayerScreenSkSEGreyOuteCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60346)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTmpOpsRvcLayerScreenOpsCarHideifnotreadyCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60385)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTmpOpsRvcLayerScreenDetectFrontHideCondition() {
        try {
            return ((ChoiceModel)CarScreenFactory.getModel(60385)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    public void executeCondition(int n, int n2, HMIView[] hMIViewArray) {
        switch (n2) {
            case 60012: {
                this.executeConditionacAirDistributionBFSScreen(n, hMIViewArray);
                break;
            }
            case 60011: {
                this.executeConditionacAirDistributionFSScreen(n, hMIViewArray);
                break;
            }
            case 60014: {
                this.executeConditionacAirflowBFSScreen(n, hMIViewArray);
                break;
            }
            case 60013: {
                this.executeConditionacAirflowFSScreen(n, hMIViewArray);
                break;
            }
            case 60016: {
                this.executeConditionacSeatheaterBFSScreen(n, hMIViewArray);
                break;
            }
            case 60015: {
                this.executeConditionacSeatheaterFSScreen(n, hMIViewArray);
                break;
            }
            case 60018: {
                this.executeConditionacSeatventilationBFSScreen(n, hMIViewArray);
                break;
            }
            case 60017: {
                this.executeConditionacSeatventilationFSScreen(n, hMIViewArray);
                break;
            }
            case 60020: {
                this.executeConditionacTempBFSScreen(n, hMIViewArray);
                break;
            }
            case 60019: {
                this.executeConditionacTempFSScreen(n, hMIViewArray);
                break;
            }
            case 60010: {
                this.executeConditioncarACMainScreen(n, hMIViewArray);
                break;
            }
            case 60035: {
                this.executeConditioncarACSetupEkbtMainScreen(n, hMIViewArray);
                break;
            }
            case 60036: {
                this.executeConditioncarACSetupEkbtMittelScreen(n, hMIViewArray);
                break;
            }
            case 60114: {
                this.executeConditioncarMainAirSuspensionC6AllroadScreen(n, hMIViewArray);
                break;
            }
            case 60070: {
                this.executeConditioncarMainAirSuspensionD3C6Screen(n, hMIViewArray);
                break;
            }
            case 60125: {
                this.executeConditioncarMainAirSuspensionSUVScreen(n, hMIViewArray);
                break;
            }
            case 60126: {
                this.executeConditioncarMainDamperControlMainScreen(n, hMIViewArray);
                break;
            }
            case 60078: {
                this.executeConditioncarManualScreen(n, hMIViewArray);
                break;
            }
            case 60127: {
                this.executeConditioncarManualInsertScreen(n, hMIViewArray);
                break;
            }
            case 60001: {
                this.executeConditioncarNAScreen(n, hMIViewArray);
                break;
            }
            case 60079: {
                this.executeConditioncarOPSScreen(n, hMIViewArray);
                break;
            }
            case 60067: {
                this.executeConditioncarSetupMenuD3C6DELETEMEREFScreen(n, hMIViewArray);
                break;
            }
            case 60068: {
                this.executeConditioncarSetupMenuSUVScreen(n, hMIViewArray);
                break;
            }
            case 60069: {
                this.executeConditioncarSetupMessageScreen(n, hMIViewArray);
                break;
            }
            case 60022: {
                this.executeConditioncarSystemAccErrorScreen(n, hMIViewArray);
                break;
            }
            case 60021: {
                this.executeConditioncarSystemAccMainScreen(n, hMIViewArray);
                break;
            }
            case 60138: {
                this.executeConditioncarSystemActiveLaneassistMainScreen(n, hMIViewArray);
                break;
            }
            case 60081: {
                this.executeConditioncarSystemApsEntertainScreen(n, hMIViewArray);
                break;
            }
            case 60065: {
                this.executeConditioncarSystemApsFreqFScreen(n, hMIViewArray);
                break;
            }
            case 60066: {
                this.executeConditioncarSystemApsFreqRScreen(n, hMIViewArray);
                break;
            }
            case 60062: {
                this.executeConditioncarSystemApsMainScreen(n, hMIViewArray);
                break;
            }
            case 60063: {
                this.executeConditioncarSystemApsVolFScreen(n, hMIViewArray);
                break;
            }
            case 60064: {
                this.executeConditioncarSystemApsVolRScreen(n, hMIViewArray);
                break;
            }
            case 60034: {
                this.executeConditioncarSystemAutoopenScreen(n, hMIViewArray);
                break;
            }
            case 60006: {
                this.executeConditioncarSystemBattScreen(n, hMIViewArray);
                break;
            }
            case 60024: {
                this.executeConditioncarSystemCabinLightC6Screen(n, hMIViewArray);
                break;
            }
            case 60029: {
                this.executeConditioncarSystemCabinLightCityScreen(n, hMIViewArray);
                break;
            }
            case 60026: {
                this.executeConditioncarSystemCabinLightCockpitScreen(n, hMIViewArray);
                break;
            }
            case 60023: {
                this.executeConditioncarSystemCabinLightD3Screen(n, hMIViewArray);
                break;
            }
            case 60030: {
                this.executeConditioncarSystemCabinLightFondScreen(n, hMIViewArray);
                break;
            }
            case 60025: {
                this.executeConditioncarSystemCabinLightHighwayScreen(n, hMIViewArray);
                break;
            }
            case 60027: {
                this.executeConditioncarSystemCabinLightZusatz1Screen(n, hMIViewArray);
                break;
            }
            case 60028: {
                this.executeConditioncarSystemCabinLightZusatz2Screen(n, hMIViewArray);
                break;
            }
            case 60072: {
                this.executeConditioncarSystemCharismaScreen(n, hMIViewArray);
                break;
            }
            case 60008: {
                this.executeConditioncarSystemErrorIGNScreen(n, hMIViewArray);
                break;
            }
            case 60009: {
                this.executeConditioncarSystemErrorVScreen(n, hMIViewArray);
                break;
            }
            case 60032: {
                this.executeConditioncarSystemExtlightComeScreen(n, hMIViewArray);
                break;
            }
            case 60031: {
                this.executeConditioncarSystemExtlightSelScreen(n, hMIViewArray);
                break;
            }
            case 60038: {
                this.executeConditioncarSystemInstrComp1Screen(n, hMIViewArray);
                break;
            }
            case 60040: {
                this.executeConditioncarSystemInstrComp1DlgScreen(n, hMIViewArray);
                break;
            }
            case 60039: {
                this.executeConditioncarSystemInstrComp2Screen(n, hMIViewArray);
                break;
            }
            case 60041: {
                this.executeConditioncarSystemInstrComp2DlgScreen(n, hMIViewArray);
                break;
            }
            case 60037: {
                this.executeConditioncarSystemInstrMainScreen(n, hMIViewArray);
                break;
            }
            case 60042: {
                this.executeConditioncarSystemInstrVLevelScreen(n, hMIViewArray);
                break;
            }
            case 60073: {
                this.executeConditioncarSystemLaneassistMainScreen(n, hMIViewArray);
                break;
            }
            case 60005: {
                this.executeConditioncarSystemLockScreen(n, hMIViewArray);
                break;
            }
            case 60002: {
                this.executeConditioncarSystemMainScreen(n, hMIViewArray);
                break;
            }
            case 60076: {
                this.executeConditioncarSystemOillevelD3C6ErrorScreen(n, hMIViewArray);
                break;
            }
            case 60077: {
                this.executeConditioncarSystemOillevelD3C6MeasurinScreen(n, hMIViewArray);
                break;
            }
            case 60083: {
                this.executeConditioncarSystemOillevelErrorExtScreen(n, hMIViewArray);
                break;
            }
            case 60086: {
                this.executeConditioncarSystemOillevelLowestExtScreen(n, hMIViewArray);
                break;
            }
            case 60084: {
                this.executeConditioncarSystemOillevelMaxExtScreen(n, hMIViewArray);
                break;
            }
            case 60085: {
                this.executeConditioncarSystemOillevelMinExtScreen(n, hMIViewArray);
                break;
            }
            case 60087: {
                this.executeConditioncarSystemOillevelMotorExtScreen(n, hMIViewArray);
                break;
            }
            case 60082: {
                this.executeConditioncarSystemOillevelUniversalScreen(n, hMIViewArray);
                break;
            }
            case 60071: {
                this.executeConditioncarSystemPreviewScreen(n, hMIViewArray);
                break;
            }
            case 60004: {
                this.executeConditioncarSystemProtectErrorScreen(n, hMIViewArray);
                break;
            }
            case 60003: {
                this.executeConditioncarSystemProtectMainScreen(n, hMIViewArray);
                break;
            }
            case 60044: {
                this.executeConditioncarSystemRdkDisplayScreen(n, hMIViewArray);
                break;
            }
            case 60045: {
                this.executeConditioncarSystemRdkDlg1Screen(n, hMIViewArray);
                break;
            }
            case 60046: {
                this.executeConditioncarSystemRdkDlg3Screen(n, hMIViewArray);
                break;
            }
            case 60043: {
                this.executeConditioncarSystemRdkMainScreen(n, hMIViewArray);
                break;
            }
            case 60136: {
                this.executeConditioncarSystemRdkRkaScreen(n, hMIViewArray);
                break;
            }
            case 60137: {
                this.executeConditioncarSystemRdkRkaConfirmScreen(n, hMIViewArray);
                break;
            }
            case 60048: {
                this.executeConditioncarSystemSIAAboveScreen(n, hMIViewArray);
                break;
            }
            case 60047: {
                this.executeConditioncarSystemSIABelowScreen(n, hMIViewArray);
                break;
            }
            case 60049: {
                this.executeConditioncarSystemSIAError2Screen(n, hMIViewArray);
                break;
            }
            case 60092: {
                this.executeConditioncarSystemSIAExtError2Screen(n, hMIViewArray);
                break;
            }
            case 60091: {
                this.executeConditioncarSystemSIAExtMainScreen(n, hMIViewArray);
                break;
            }
            case 60093: {
                this.executeConditioncarSystemSIAExtResetScreen(n, hMIViewArray);
                break;
            }
            case 60094: {
                this.executeConditioncarSystemSIAExtResetConfirmScreen(n, hMIViewArray);
                break;
            }
            case 60090: {
                this.executeConditioncarSystemSIANormAboveDistScreen(n, hMIViewArray);
                break;
            }
            case 60089: {
                this.executeConditioncarSystemSIANormAboveTimeScreen(n, hMIViewArray);
                break;
            }
            case 60051: {
                this.executeConditioncarSystemSeatFLScreen(n, hMIViewArray);
                break;
            }
            case 60052: {
                this.executeConditioncarSystemSeatFLDeaktivScreen(n, hMIViewArray);
                break;
            }
            case 60058: {
                this.executeConditioncarSystemSeatFLErrScreen(n, hMIViewArray);
                break;
            }
            case 60055: {
                this.executeConditioncarSystemSeatFRScreen(n, hMIViewArray);
                break;
            }
            case 60056: {
                this.executeConditioncarSystemSeatFRComfortScreen(n, hMIViewArray);
                break;
            }
            case 60059: {
                this.executeConditioncarSystemSeatFRErrScreen(n, hMIViewArray);
                break;
            }
            case 60057: {
                this.executeConditioncarSystemSeatFRSymScreen(n, hMIViewArray);
                break;
            }
            case 60053: {
                this.executeConditioncarSystemSeatRLScreen(n, hMIViewArray);
                break;
            }
            case 60060: {
                this.executeConditioncarSystemSeatRLErrScreen(n, hMIViewArray);
                break;
            }
            case 60054: {
                this.executeConditioncarSystemSeatRRScreen(n, hMIViewArray);
                break;
            }
            case 60061: {
                this.executeConditioncarSystemSeatRRErrScreen(n, hMIViewArray);
                break;
            }
            case 60050: {
                this.executeConditioncarSystemSeatSelScreen(n, hMIViewArray);
                break;
            }
            case 60075: {
                this.executeConditioncarSystemSideassistBrightnessScreen(n, hMIViewArray);
                break;
            }
            case 60133: {
                this.executeConditioncarSystemSideassistBrightnessShortScreen(n, hMIViewArray);
                break;
            }
            case 60074: {
                this.executeConditioncarSystemSideassistMainScreen(n, hMIViewArray);
                break;
            }
            case 60033: {
                this.executeConditioncarSystemWindowMainScreen(n, hMIViewArray);
                break;
            }
            case 60132: {
                this.executeConditioncarSystemWindowMain2Screen(n, hMIViewArray);
                break;
            }
            case 60007: {
                this.executeConditioncarSystemWiperScreen(n, hMIViewArray);
                break;
            }
            case 60122: {
                this.executeConditioncarTmpApsEntertainScreen(n, hMIViewArray);
                break;
            }
            case 60124: {
                this.executeConditioncarTmpApsFreqFScreen(n, hMIViewArray);
                break;
            }
            case 60123: {
                this.executeConditioncarTmpApsFreqRScreen(n, hMIViewArray);
                break;
            }
            case 60119: {
                this.executeConditioncarTmpApsMainScreen(n, hMIViewArray);
                break;
            }
            case 60120: {
                this.executeConditioncarTmpApsVolFScreen(n, hMIViewArray);
                break;
            }
            case 60121: {
                this.executeConditioncarTmpApsVolRScreen(n, hMIViewArray);
                break;
            }
            case 60104: {
                this.executeConditionpopinAirDistributionBFSFondScreen(n, hMIViewArray);
                break;
            }
            case 60105: {
                this.executeConditionpopinAirDistributionFSFondScreen(n, hMIViewArray);
                break;
            }
            case 60102: {
                this.executeConditionpopinAirflowBFSScreen(n, hMIViewArray);
                break;
            }
            case 60106: {
                this.executeConditionpopinAirflowBFSFondScreen(n, hMIViewArray);
                break;
            }
            case 60096: {
                this.executeConditionpopinAirflowFSScreen(n, hMIViewArray);
                break;
            }
            case 60107: {
                this.executeConditionpopinAirflowFSFondScreen(n, hMIViewArray);
                break;
            }
            case 60100: {
                this.executeConditionpopinSeatventilationBFSScreen(n, hMIViewArray);
                break;
            }
            case 60110: {
                this.executeConditionpopinSeatventilationBFSFondScreen(n, hMIViewArray);
                break;
            }
            case 60097: {
                this.executeConditionpopinSeatventilationFSScreen(n, hMIViewArray);
                break;
            }
            case 60111: {
                this.executeConditionpopinSeatventilationFSFondScreen(n, hMIViewArray);
                break;
            }
            case 60099: {
                this.executeConditionpopinTempBFSScreen(n, hMIViewArray);
                break;
            }
            case 60112: {
                this.executeConditionpopinTempBFSFondScreen(n, hMIViewArray);
                break;
            }
            case 60095: {
                this.executeConditionpopinTempFSScreen(n, hMIViewArray);
                break;
            }
            case 60113: {
                this.executeConditionpopinTempFSFondScreen(n, hMIViewArray);
                break;
            }
            case 60115: {
                this.executeConditiontmpApsRvcScreen(n, hMIViewArray);
                break;
            }
            case 60117: {
                this.executeConditiontmpOpsRvc2Screen(n, hMIViewArray);
                break;
            }
            case 60118: {
                this.executeConditiontmpOpsRvcLayerScreen(n, hMIViewArray);
                break;
            }
            default:
        }
    }

    public void executeConditionacAirDistributionBFSScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 60001: {
                ((LabelWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateAcAirDistributionBFSScreenAutoAutoEinblenden3Condition());
                ((ChoiceImageWidget)hMIViewArray[1]).setVisible(!CarScreenFactory.evaluateAcAirDistributionBFSScreenAirDistChoiceChoiceImageInvisibleCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionacAirDistributionFSScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 60003: {
                ((LabelWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateAcAirDistributionFSScreenAutoAutoEinblendenCondition());
                ((ChoiceImageWidget)hMIViewArray[1]).setVisible(!CarScreenFactory.evaluateAcAirDistributionFSScreenAirDistChoiceChoiceImageAusblendenCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionacAirflowBFSScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 60001: {
                ((LabelWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateAcAirflowBFSScreenAutoAutoEinblenden2Condition());
                ((ChoiceImageWidget)hMIViewArray[1]).setVisible(!CarScreenFactory.evaluateAcAirflowBFSScreenAirDistChoiceChoiceImageInvisible22Condition());
                break;
            }
            case 60008: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateAcAirflowBFSScreenAuto2HideBFSCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionacAirflowFSScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 60003: {
                ((ChoiceImageWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateAcAirflowFSScreenAirDistChoiceChoiceImageAusblenden22Condition());
                ((LabelWidget)hMIViewArray[1]).setVisible(CarScreenFactory.evaluateAcAirflowFSScreenAutoAutoEinblenden22Condition());
                break;
            }
            case 60014: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateAcAirflowFSScreenAuto2HideFSCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionacSeatheaterBFSScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 60001: {
                ((LabelWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateAcSeatheaterBFSScreenAutoAutoEinblenden333Condition());
                ((ChoiceImageWidget)hMIViewArray[1]).setVisible(!CarScreenFactory.evaluateAcSeatheaterBFSScreenAirDistChoiceChoiceImageInvisible23Condition());
                break;
            }
            default:
        }
    }

    public void executeConditionacSeatheaterFSScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 60003: {
                ((ChoiceImageWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateAcSeatheaterFSScreenAirDistChoiceChoiceImageAusblenden23Condition());
                ((LabelWidget)hMIViewArray[1]).setVisible(CarScreenFactory.evaluateAcSeatheaterFSScreenAutoAutoEinblenden23Condition());
                break;
            }
            default:
        }
    }

    public void executeConditionacSeatventilationBFSScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 60001: {
                ((LabelWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateAcSeatventilationBFSScreenAutoAutoEinblenden334Condition());
                ((ChoiceImageWidget)hMIViewArray[1]).setVisible(!CarScreenFactory.evaluateAcSeatventilationBFSScreenAirDistChoiceChoiceImageInvisible24Condition());
                break;
            }
            default:
        }
    }

    public void executeConditionacSeatventilationFSScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 60003: {
                ((ChoiceImageWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateAcSeatventilationFSScreenAirDistChoiceChoiceImageAusblenden24Condition());
                ((LabelWidget)hMIViewArray[1]).setVisible(CarScreenFactory.evaluateAcSeatventilationFSScreenAutoAutoEinblenden24Condition());
                break;
            }
            default:
        }
    }

    public void executeConditionacTempBFSScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 60001: {
                ((LabelWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateAcTempBFSScreenAutoAutoEinblenden325Condition());
                ((ChoiceImageWidget)hMIViewArray[1]).setVisible(!CarScreenFactory.evaluateAcTempBFSScreenAirDistChoiceChoiceImageInvisible25Condition());
                break;
            }
            case 60047: {
                ((LabelWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateAcTempBFSScreenTempLabelHide10Condition());
                break;
            }
            default:
        }
    }

    public void executeConditionacTempFSScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 60003: {
                ((ChoiceImageWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateAcTempFSScreenAirDistChoiceChoiceImageAusblenden25Condition());
                ((LabelWidget)hMIViewArray[1]).setVisible(CarScreenFactory.evaluateAcTempFSScreenAutoAutoEinblenden25Condition());
                break;
            }
            case 60348: {
                ((LabelWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateAcTempFSScreenTempLabelHide9Condition());
                break;
            }
            default:
        }
    }

    public void executeConditioncarACMainScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarACMainScreenSkNELabelVisibleCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarACMainScreenSkNEGreyOutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 60073: {
                ((LabelWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarACMainScreenSkSELabelHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(CarScreenFactory.evaluateCarACMainScreenSkSEGreyoutCondition());
                break;
            }
            case 60351: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarACMainScreenSkNELabelVisibleCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarACMainScreenSkNEGreyOutCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioncarACSetupEkbtMainScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 60023: {
                ((MultilineLabelWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarACSetupEkbtMainScreenEmptyLine3Enable5Condition());
                ((MultilineLabelWidget)hMIViewArray[1]).setVisible(CarScreenFactory.evaluateCarACSetupEkbtMainScreenEmptyLine2Enable4Condition());
                ((MultilineLabelWidget)hMIViewArray[2]).setVisible(CarScreenFactory.evaluateCarACSetupEkbtMainScreenEmptyLineEnable3Condition());
                break;
            }
            case 60025: {
                ((ComboBoxWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarACSetupEkbtMainScreenAirCirculationAirCirculationInvisibleCondition());
                ((ComboBoxWidget)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarACSetupEkbtMainScreenAirCirculationDisable6Condition());
                break;
            }
            case 60026: {
                ((ComboBoxWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarACSetupEkbtMainScreenAuxHeatingHide91Condition());
                ((ComboBoxWidget)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarACSetupEkbtMainScreenAuxHeatingDisable21Condition());
                break;
            }
            case 60027: {
                ((ComboBoxWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarACSetupEkbtMainScreenVentilationHide92Condition());
                ((ComboBoxWidget)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarACSetupEkbtMainScreenVentilationDisable25Condition());
                break;
            }
            case 60030: {
                ((ActionWidget)hMIViewArray[0]).setEnabled(!CarScreenFactory.evaluateCarACSetupEkbtMainScreenFondControlGreyOut12Condition());
                ((ActionWidget)hMIViewArray[1]).setVisible(!CarScreenFactory.evaluateCarACSetupEkbtMainScreenFondControlHide104Condition());
                break;
            }
            case 60031: {
                ((ComboBoxWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarACSetupEkbtMainScreenAddHeaterHide99Condition());
                ((ComboBoxWidget)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarACSetupEkbtMainScreenAddHeaterDisable32Condition());
                break;
            }
            case 60033: {
                ((RotaryActionWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarACSetupEkbtMainScreenMiddleHide90Condition());
                ((RotaryActionWidget)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarACSetupEkbtMainScreenMiddleDisable8Condition());
                break;
            }
            case 60034: {
                ((ComboBoxWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarACSetupEkbtMainScreenOpTimeHide98Condition());
                ((ComboBoxWidget)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarACSetupEkbtMainScreenOpTimeDisable31Condition());
                break;
            }
            case 60036: {
                ((ComboBoxWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarACSetupEkbtMainScreenSolarHide96Condition());
                ((ComboBoxWidget)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarACSetupEkbtMainScreenSolarDisable29Condition());
                break;
            }
            case 60037: {
                ((ComboBoxWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarACSetupEkbtMainScreenSynchronisationHide89Condition());
                ((ComboBoxWidget)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarACSetupEkbtMainScreenSynchronisationDisable7Condition());
                break;
            }
            case 60038: {
                ((TimerWidgetEvolution)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarACSetupEkbtMainScreenTimer1Hide93Condition());
                ((TimerWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarACSetupEkbtMainScreenTimer1Disable26Condition());
                break;
            }
            case 60039: {
                ((TimerWidgetEvolution)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarACSetupEkbtMainScreenTimer2Hide94Condition());
                ((TimerWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarACSetupEkbtMainScreenTimer2Disable27Condition());
                break;
            }
            case 60040: {
                ((TimerWidgetEvolution)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarACSetupEkbtMainScreenTimer3Hide95Condition());
                ((TimerWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarACSetupEkbtMainScreenTimer3Disable28Condition());
                break;
            }
            case 60041: {
                ((ComboBoxWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarACSetupEkbtMainScreenTimerStatusTimerStatusInivisibleCondition());
                ((ComboBoxWidget)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarACSetupEkbtMainScreenTimerStatusDisable30Condition());
                break;
            }
            case 60074: {
                ((LabelWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarACSetupEkbtMainScreenSkSWLabelCarLuftfederverbautCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(CarScreenFactory.evaluateCarACSetupEkbtMainScreenSkSWCarLuftfederverbautCondition());
                break;
            }
            case 60351: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioncarACSetupEkbtMittelScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 60074: {
                ((LabelWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarACSetupEkbtMainScreenSkSWLabelCarLuftfederverbautCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(CarScreenFactory.evaluateCarACSetupEkbtMainScreenSkSWCarLuftfederverbautCondition());
                break;
            }
            case 60351: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioncarMainAirSuspensionC6AllroadScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 60345: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkSELabelInvisibleSKKlimaCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkSEDisableClimaSKCondition());
                break;
            }
            case 60351: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioncarMainAirSuspensionD3C6Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 60345: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkSELabelInvisibleSKKlimaCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkSEDisableClimaSKCondition());
                break;
            }
            case 60351: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioncarMainAirSuspensionSUVScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 60345: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkSELabelInvisibleSKKlimaCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkSEDisableClimaSKCondition());
                break;
            }
            case 60351: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioncarMainDamperControlMainScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 60345: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkSELabelInvisibleSKKlimaCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkSEDisableClimaSKCondition());
                break;
            }
            case 60351: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioncarManualScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarManualScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (CarScreenFactory.evaluateCarManualScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (CarScreenFactory.evaluateCarManualScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (CarScreenFactory.evaluateCarManualScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 60345: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkSELabelInvisibleSKKlimaCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkSEDisableClimaSKCondition());
                break;
            }
            case 60351: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarManualScreenSkNELabelHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarManualScreenSkNEDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioncarManualInsertScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarManualInsertScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarManualInsertScreenSkNEDisableskifbasicCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 60074: {
                ((LabelWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarManualInsertScreenSkSWLabelCarLuftfederverbautCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(CarScreenFactory.evaluateCarManualInsertScreenSkSWCarLuftfederverbautCondition());
                break;
            }
            case 60345: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkSELabelInvisibleSKKlimaCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkSEDisableClimaSKCondition());
                break;
            }
            case 60351: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarManualInsertScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarManualInsertScreenSkNEDisableskifbasicCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioncarNAScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarNAScreenSkNELabelHideCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 60351: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarNAScreenSkNELabelHideCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioncarOPSScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 60111: {
                ((DecoratorWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarOPSScreenMuteSymbolInvisible292Condition());
                break;
            }
            case 60129: {
                ((ChoiceImageWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarOPSScreenDetectFrontCiHideCondition());
                break;
            }
            case 60137: {
                ((ChoiceImageWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarOPSScreenDetectRearCiHideCondition());
                ((ChoiceImageWidget)hMIViewArray[1]).setVisible(!CarScreenFactory.evaluateCarOPSScreenBlackBarsFrontCiHideCondition());
                ((ChoiceImageWidget)hMIViewArray[2]).setVisible(!CarScreenFactory.evaluateCarOPSScreenBlackBarsRearCiHideCondition());
                ((ChoiceImageWidget)hMIViewArray[3]).setVisible(CarScreenFactory.evaluateCarOPSScreenTrailerCiHideCondition());
                ((ChoiceImageWidget)hMIViewArray[4]).setVisible(!CarScreenFactory.evaluateCarOPSScreenRearOuterFRHideCondition());
                ((ChoiceImageWidget)hMIViewArray[5]).setVisible(!CarScreenFactory.evaluateCarOPSScreenRearOuterF1Hide2Condition());
                ((ChoiceImageWidget)hMIViewArray[6]).setVisible(!CarScreenFactory.evaluateCarOPSScreenRearInnerFRHide3Condition());
                ((ChoiceImageWidget)hMIViewArray[7]).setVisible(!CarScreenFactory.evaluateCarOPSScreenRearInnerFLHide4Condition());
                break;
            }
            case 60167: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarOPSScreenChoiceLabelInvisible37Condition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarOPSScreenSkNWDisabledCondition());
                break;
            }
            case 60346: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarOPSScreenSkSELabelHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarOPSScreenSkSEDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioncarSetupMenuD3C6DELETEMEREFScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarSetupMenuD3C6DELETEMEREFScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(CarScreenFactory.evaluateCarSetupMenuD3C6DELETEMEREFScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(CarScreenFactory.evaluateCarSetupMenuD3C6DELETEMEREFScreenSkNEAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(CarScreenFactory.evaluateCarSetupMenuD3C6DELETEMEREFScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(CarScreenFactory.evaluateCarSetupMenuD3C6DELETEMEREFScreenSkSWAppSettingsInitializedCondition());
                ((LabelWidget)hMIViewArray[3]).setEnabled(!CarScreenFactory.evaluateCarSetupMenuD3C6DELETEMEREFScreenSkNWLabelTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(!CarScreenFactory.evaluateCarSetupMenuD3C6DELETEMEREFScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSetupMenuD3C6DELETEMEREFScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((LabelWidget)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSetupMenuD3C6DELETEMEREFScreenSkNWLabelTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!CarScreenFactory.evaluateCarSetupMenuD3C6DELETEMEREFScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 60147: {
                ((ComboBoxWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSetupMenuD3C6DELETEMEREFScreenCarJackCjVisible2Condition());
                ((ComboBoxWidget)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSetupMenuD3C6DELETEMEREFScreenCarJackCjEnabled2Condition());
                break;
            }
            case 60150: {
                ((ComboBoxWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSetupMenuD3C6DELETEMEREFScreenTrailerTrailerVisibleCondition());
                ((ComboBoxWidget)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSetupMenuD3C6DELETEMEREFScreenTrailerTrailerDisabledCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioncarSetupMenuSUVScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarSetupMenuD3C6DELETEMEREFScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(CarScreenFactory.evaluateCarSetupMenuD3C6DELETEMEREFScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(CarScreenFactory.evaluateCarSetupMenuD3C6DELETEMEREFScreenSkNEAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(CarScreenFactory.evaluateCarSetupMenuD3C6DELETEMEREFScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(CarScreenFactory.evaluateCarSetupMenuD3C6DELETEMEREFScreenSkSWAppSettingsInitializedCondition());
                ((LabelWidget)hMIViewArray[3]).setEnabled(!CarScreenFactory.evaluateCarSetupMenuD3C6DELETEMEREFScreenSkNWLabelTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(!CarScreenFactory.evaluateCarSetupMenuD3C6DELETEMEREFScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSetupMenuD3C6DELETEMEREFScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((LabelWidget)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSetupMenuD3C6DELETEMEREFScreenSkNWLabelTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!CarScreenFactory.evaluateCarSetupMenuD3C6DELETEMEREFScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 60147: {
                ((ComboBoxWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSetupMenuSUVScreenCarJackCjVisibleCondition());
                ((ComboBoxWidget)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSetupMenuSUVScreenCarJackCjEnabledCondition());
                break;
            }
            case 60149: {
                ((ActionWidget)hMIViewArray[0]).setEnabled(!CarScreenFactory.evaluateCarSetupMenuSUVScreenLoadingGreyOutCondition());
                ((ActionWidget)hMIViewArray[1]).setVisible(!CarScreenFactory.evaluateCarSetupMenuSUVScreenLoadingLoadingModeOnCondition());
                break;
            }
            case 60150: {
                ((ComboBoxWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSetupMenuSUVScreenTrailerTrailerVisible2Condition());
                ((ComboBoxWidget)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSetupMenuSUVScreenTrailerTrailerDisabled2Condition());
                break;
            }
            case 60352: {
                ((ActionWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSetupMenuSUVScreenLoadingLoadingModeOnCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioncarSetupMessageScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarSetupMenuD3C6DELETEMEREFScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(CarScreenFactory.evaluateCarSetupMenuD3C6DELETEMEREFScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(CarScreenFactory.evaluateCarSetupMenuD3C6DELETEMEREFScreenSkNEAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(CarScreenFactory.evaluateCarSetupMenuD3C6DELETEMEREFScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(CarScreenFactory.evaluateCarSetupMenuD3C6DELETEMEREFScreenSkSWAppSettingsInitializedCondition());
                ((LabelWidget)hMIViewArray[3]).setEnabled(!CarScreenFactory.evaluateCarSetupMenuD3C6DELETEMEREFScreenSkNWLabelTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[4]).setEnabled(!CarScreenFactory.evaluateCarSetupMenuD3C6DELETEMEREFScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSetupMenuD3C6DELETEMEREFScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((LabelWidget)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSetupMenuD3C6DELETEMEREFScreenSkNWLabelTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!CarScreenFactory.evaluateCarSetupMenuD3C6DELETEMEREFScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditioncarSystemAccErrorScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 60074: {
                ((LabelWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarSystemMainScreenSkSWLabelCarLuftfederverbautCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(CarScreenFactory.evaluateCarSystemMainScreenSkSWCarLuftfederverbautCondition());
                break;
            }
            case 60345: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkSELabelInvisibleSKKlimaCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkSEDisableClimaSKCondition());
                break;
            }
            case 60351: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioncarSystemAccMainScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 60074: {
                ((LabelWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarSystemMainScreenSkSWLabelCarLuftfederverbautCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(CarScreenFactory.evaluateCarSystemMainScreenSkSWCarLuftfederverbautCondition());
                break;
            }
            case 60153: {
                ((ComboBoxWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemAccMainScreenDriveProgramInvisible4Condition());
                ((ComboBoxWidget)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemAccMainScreenDriveProgramDisabled7Condition());
                break;
            }
            case 60155: {
                ((ComboBoxWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemAccMainScreenGongVolumeInvisible2Condition());
                ((ComboBoxWidget)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemAccMainScreenGongVolumeDisabled6Condition());
                break;
            }
            case 60157: {
                ((ComboBoxWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemAccMainScreenStandardTimeBreakInvisible3Condition());
                ((ComboBoxWidget)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemAccMainScreenStandardTimeBreakDisable13Condition());
                break;
            }
            case 60345: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkSELabelInvisibleSKKlimaCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkSEDisableClimaSKCondition());
                break;
            }
            case 60351: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioncarSystemActiveLaneassistMainScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 60074: {
                ((LabelWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarSystemMainScreenSkSWLabelCarLuftfederverbautCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(CarScreenFactory.evaluateCarSystemMainScreenSkSWCarLuftfederverbautCondition());
                break;
            }
            case 60345: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkSELabelInvisibleSKKlimaCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkSEDisableClimaSKCondition());
                break;
            }
            case 60351: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            case 60393: {
                ((ComboBoxWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemActiveLaneassistMainScreenSteeringAutoCorrectInvisibleCondition());
                ((ComboBoxWidget)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemActiveLaneassistMainScreenSteeringAutoCorrectDisabledCondition());
                break;
            }
            case 60394: {
                ((ComboBoxWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemActiveLaneassistMainScreenVibrationSettingsHCInvisibleCondition());
                ((ComboBoxWidget)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemActiveLaneassistMainScreenVibrationSettingsHCDisabledCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioncarSystemApsEntertainScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 60074: {
                ((LabelWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarSystemMainScreenSkSWLabelCarLuftfederverbautCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(CarScreenFactory.evaluateCarSystemMainScreenSkSWCarLuftfederverbautCondition());
                break;
            }
            case 60345: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkSELabelInvisibleSKKlimaCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkSEDisableClimaSKCondition());
                break;
            }
            case 60351: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            case 100022: {
                ((RotaryWidgetEvolution)hMIViewArray[0]).setEnabled(!CarScreenFactory.evaluateCarSystemApsEntertainScreenLightGreyOutCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioncarSystemApsFreqFScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 60074: {
                ((LabelWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarSystemMainScreenSkSWLabelCarLuftfederverbautCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(CarScreenFactory.evaluateCarSystemMainScreenSkSWCarLuftfederverbautCondition());
                break;
            }
            case 60345: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkSELabelInvisibleSKKlimaCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkSEDisableClimaSKCondition());
                break;
            }
            case 60351: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioncarSystemApsFreqRScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 60074: {
                ((LabelWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarSystemMainScreenSkSWLabelCarLuftfederverbautCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(CarScreenFactory.evaluateCarSystemMainScreenSkSWCarLuftfederverbautCondition());
                break;
            }
            case 60345: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkSELabelInvisibleSKKlimaCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkSEDisableClimaSKCondition());
                break;
            }
            case 60351: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioncarSystemApsMainScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 60074: {
                ((LabelWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarSystemMainScreenSkSWLabelCarLuftfederverbautCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(CarScreenFactory.evaluateCarSystemMainScreenSkSWCarLuftfederverbautCondition());
                break;
            }
            case 60160: {
                ((ComboBoxWidget)hMIViewArray[0]).setEnabled(!CarScreenFactory.evaluateCarSystemApsMainScreenDisplayAPSGreyout12Condition());
                ((ComboBoxWidget)hMIViewArray[1]).setVisible(!CarScreenFactory.evaluateCarSystemApsMainScreenDisplayAPSHideCondition());
                break;
            }
            case 60162: {
                ((RotaryActionWidget)hMIViewArray[0]).setEnabled(!CarScreenFactory.evaluateCarSystemApsMainScreenEntertainmentGreyOut5Condition());
                ((RotaryActionWidget)hMIViewArray[1]).setVisible(!CarScreenFactory.evaluateCarSystemApsMainScreenEntertainmentHide5Condition());
                break;
            }
            case 60165: {
                ((RotaryActionWidget)hMIViewArray[0]).setEnabled(!CarScreenFactory.evaluateCarSystemApsMainScreenFreqFGreyOut2Condition());
                ((RotaryActionWidget)hMIViewArray[1]).setVisible(!CarScreenFactory.evaluateCarSystemApsMainScreenFreqFHide22Condition());
                ((RotaryActionWidget)hMIViewArray[2]).setEnabled(!CarScreenFactory.evaluateCarSystemApsMainScreenVolFGrey1Condition());
                ((RotaryActionWidget)hMIViewArray[3]).setVisible(!CarScreenFactory.evaluateCarSystemApsMainScreenVolFHide1Condition());
                break;
            }
            case 60168: {
                ((RotaryActionWidget)hMIViewArray[0]).setEnabled(!CarScreenFactory.evaluateCarSystemApsMainScreenFreqRGreyOut4Condition());
                ((RotaryActionWidget)hMIViewArray[1]).setVisible(!CarScreenFactory.evaluateCarSystemApsMainScreenFreqRHide4Condition());
                ((RotaryActionWidget)hMIViewArray[2]).setEnabled(!CarScreenFactory.evaluateCarSystemApsMainScreenVolRGreyout3Condition());
                ((RotaryActionWidget)hMIViewArray[3]).setVisible(!CarScreenFactory.evaluateCarSystemApsMainScreenVolRHide32Condition());
                break;
            }
            case 60345: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkSELabelInvisibleSKKlimaCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkSEDisableClimaSKCondition());
                break;
            }
            case 60351: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            case 100022: {
                ((RotaryActionWidget)hMIViewArray[0]).setEnabled(!CarScreenFactory.evaluateCarSystemApsMainScreenEntertainmentGreyOut5Condition());
                break;
            }
            default:
        }
    }

    public void executeConditioncarSystemApsVolFScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 60074: {
                ((LabelWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarSystemMainScreenSkSWLabelCarLuftfederverbautCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(CarScreenFactory.evaluateCarSystemMainScreenSkSWCarLuftfederverbautCondition());
                break;
            }
            case 60345: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkSELabelInvisibleSKKlimaCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkSEDisableClimaSKCondition());
                break;
            }
            case 60351: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioncarSystemApsVolRScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 60074: {
                ((LabelWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarSystemMainScreenSkSWLabelCarLuftfederverbautCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(CarScreenFactory.evaluateCarSystemMainScreenSkSWCarLuftfederverbautCondition());
                break;
            }
            case 60345: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkSELabelInvisibleSKKlimaCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkSEDisableClimaSKCondition());
                break;
            }
            case 60351: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioncarSystemAutoopenScreen(final int n, final HMIView[] array) {
        switch (n) {
            case -1: {
                ((LabelWidget)array[0]).setVisible(!evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)array[1]).setEnabled(!evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)array[0]).setVisible(evaluateCarNAScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (evaluateCarNAScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)array[0]).setFormat(2);
                }
                if (evaluateCarNAScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)array[1]).setFormat(1);
                }
                if (evaluateCarNAScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)array[2]).setFormat(0);
                    break;
                }
                break;
            }
            case 60074: {
                ((LabelWidget)array[0]).setVisible(evaluateCarSystemMainScreenSkSWLabelCarLuftfederverbautCondition());
                ((SoftKeyWidgetEvolution)array[1]).setEnabled(evaluateCarSystemMainScreenSkSWCarLuftfederverbautCondition());
                break;
            }
            case 60173: {
                ((ComboBoxWidget)array[0]).setVisible(!evaluateCarSystemAutoopenScreenBdoorsInvisible13Condition());
                ((ComboBoxWidget)array[1]).setEnabled(!evaluateCarSystemAutoopenScreenBdoorsDisabled16Condition());
                break;
            }
            case 60175: {
                ((ComboBoxWidget)array[0]).setVisible(!evaluateCarSystemAutoopenScreenFdoorsInvisible12Condition());
                ((ComboBoxWidget)array[1]).setEnabled(!evaluateCarSystemAutoopenScreenFdoorsDisabled15Condition());
                break;
            }
            case 60177: {
                ((ComboBoxWidget)array[0]).setVisible(!evaluateCarSystemAutoopenScreenSunroofInvisible14Condition());
                if (evaluateCarSystemAutoopenScreenSunroofDisabled17Condition()) {
                    break;
                }
                break;
            }
            case 60345: {
                ((LabelWidget)array[0]).setVisible(!evaluateCarSystemMainScreenSkSELabelInvisibleSKKlimaCondition());
                ((SoftKeyWidgetEvolution)array[1]).setEnabled(!evaluateCarSystemMainScreenSkSEDisableClimaSKCondition());
                break;
            }
            case 60351: {
                ((LabelWidget)array[0]).setVisible(!evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)array[1]).setEnabled(!evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioncarSystemBattScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 60074: {
                ((LabelWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarSystemMainScreenSkSWLabelCarLuftfederverbautCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(CarScreenFactory.evaluateCarSystemMainScreenSkSWCarLuftfederverbautCondition());
                break;
            }
            case 60345: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkSELabelInvisibleSKKlimaCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkSEDisableClimaSKCondition());
                break;
            }
            case 60351: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioncarSystemCabinLightC6Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 60074: {
                ((LabelWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarSystemMainScreenSkSWLabelCarLuftfederverbautCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(CarScreenFactory.evaluateCarSystemMainScreenSkSWCarLuftfederverbautCondition());
                break;
            }
            case 60345: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkSELabelInvisibleSKKlimaCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkSEDisableClimaSKCondition());
                break;
            }
            case 60351: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioncarSystemCabinLightCityScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 60074: {
                ((LabelWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarSystemMainScreenSkSWLabelCarLuftfederverbautCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(CarScreenFactory.evaluateCarSystemMainScreenSkSWCarLuftfederverbautCondition());
                break;
            }
            case 60345: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkSELabelInvisibleSKKlimaCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkSEDisableClimaSKCondition());
                break;
            }
            case 60351: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioncarSystemCabinLightCockpitScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 60074: {
                ((LabelWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarSystemMainScreenSkSWLabelCarLuftfederverbautCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(CarScreenFactory.evaluateCarSystemMainScreenSkSWCarLuftfederverbautCondition());
                break;
            }
            case 60345: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkSELabelInvisibleSKKlimaCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkSEDisableClimaSKCondition());
                break;
            }
            case 60351: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioncarSystemCabinLightD3Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 60074: {
                ((LabelWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarSystemMainScreenSkSWLabelCarLuftfederverbautCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(CarScreenFactory.evaluateCarSystemMainScreenSkSWCarLuftfederverbautCondition());
                break;
            }
            case 60085: {
                ((ActionWidget)hMIViewArray[0]).setSelected(CarScreenFactory.evaluateCarSystemCabinLightD3ScreenOffSelection6Condition());
                ((RotaryActionWidget)hMIViewArray[1]).setSelected(CarScreenFactory.evaluateCarSystemCabinLightD3ScreenAdd2Selection5Condition());
                ((RotaryActionWidget)hMIViewArray[2]).setSelected(CarScreenFactory.evaluateCarSystemCabinLightD3ScreenAdd1Selection7Condition());
                ((RotaryActionWidget)hMIViewArray[3]).setSelected(CarScreenFactory.evaluateCarSystemCabinLightD3ScreenFondSelection4Condition());
                ((RotaryActionWidget)hMIViewArray[4]).setSelected(CarScreenFactory.evaluateCarSystemCabinLightD3ScreenCockpitSelection3Condition());
                ((RotaryActionWidget)hMIViewArray[5]).setSelected(CarScreenFactory.evaluateCarSystemCabinLightD3ScreenCitySelection2Condition());
                ((RotaryActionWidget)hMIViewArray[6]).setSelected(CarScreenFactory.evaluateCarSystemCabinLightD3ScreenHighwaySelectionCondition());
                break;
            }
            case 60178: {
                ((RotaryActionWidget)hMIViewArray[0]).setEnabled(!CarScreenFactory.evaluateCarSystemCabinLightD3ScreenAdd1Greyout27Condition());
                ((RotaryActionWidget)hMIViewArray[1]).setVisible(!CarScreenFactory.evaluateCarSystemCabinLightD3ScreenAdd1Hide27Condition());
                break;
            }
            case 60179: {
                ((RotaryActionWidget)hMIViewArray[0]).setEnabled(!CarScreenFactory.evaluateCarSystemCabinLightD3ScreenAdd2Greyout28Condition());
                ((RotaryActionWidget)hMIViewArray[1]).setVisible(!CarScreenFactory.evaluateCarSystemCabinLightD3ScreenAdd2Hide28Condition());
                break;
            }
            case 60180: {
                ((RotaryActionWidget)hMIViewArray[0]).setEnabled(!CarScreenFactory.evaluateCarSystemCabinLightD3ScreenCityGreyout24Condition());
                ((RotaryActionWidget)hMIViewArray[1]).setVisible(!CarScreenFactory.evaluateCarSystemCabinLightD3ScreenCityHide24Condition());
                break;
            }
            case 60181: {
                ((RotaryActionWidget)hMIViewArray[0]).setEnabled(!CarScreenFactory.evaluateCarSystemCabinLightD3ScreenCockpitGreyout25Condition());
                ((RotaryActionWidget)hMIViewArray[1]).setVisible(!CarScreenFactory.evaluateCarSystemCabinLightD3ScreenCockpitHide25Condition());
                break;
            }
            case 60182: {
                ((RotaryActionWidget)hMIViewArray[0]).setEnabled(!CarScreenFactory.evaluateCarSystemCabinLightD3ScreenFondGreyout26Condition());
                ((RotaryActionWidget)hMIViewArray[1]).setVisible(!CarScreenFactory.evaluateCarSystemCabinLightD3ScreenFondHide26Condition());
                break;
            }
            case 60183: {
                ((RotaryActionWidget)hMIViewArray[0]).setEnabled(!CarScreenFactory.evaluateCarSystemCabinLightD3ScreenHighwayGreyout23Condition());
                ((RotaryActionWidget)hMIViewArray[1]).setVisible(!CarScreenFactory.evaluateCarSystemCabinLightD3ScreenHighwayHide23Condition());
                break;
            }
            case 60184: {
                ((ActionWidget)hMIViewArray[0]).setEnabled(!CarScreenFactory.evaluateCarSystemCabinLightD3ScreenOffGreyout29Condition());
                ((ActionWidget)hMIViewArray[1]).setVisible(!CarScreenFactory.evaluateCarSystemCabinLightD3ScreenOffHide29Condition());
                break;
            }
            case 60345: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkSELabelInvisibleSKKlimaCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkSEDisableClimaSKCondition());
                break;
            }
            case 60351: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioncarSystemCabinLightFondScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 60074: {
                ((LabelWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarSystemMainScreenSkSWLabelCarLuftfederverbautCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(CarScreenFactory.evaluateCarSystemMainScreenSkSWCarLuftfederverbautCondition());
                break;
            }
            case 60345: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkSELabelInvisibleSKKlimaCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkSEDisableClimaSKCondition());
                break;
            }
            case 60351: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioncarSystemCabinLightHighwayScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 60074: {
                ((LabelWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarSystemMainScreenSkSWLabelCarLuftfederverbautCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(CarScreenFactory.evaluateCarSystemMainScreenSkSWCarLuftfederverbautCondition());
                break;
            }
            case 60345: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkSELabelInvisibleSKKlimaCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkSEDisableClimaSKCondition());
                break;
            }
            case 60351: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioncarSystemCabinLightZusatz1Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 60074: {
                ((LabelWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarSystemMainScreenSkSWLabelCarLuftfederverbautCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(CarScreenFactory.evaluateCarSystemMainScreenSkSWCarLuftfederverbautCondition());
                break;
            }
            case 60345: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkSELabelInvisibleSKKlimaCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkSEDisableClimaSKCondition());
                break;
            }
            case 60351: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioncarSystemCabinLightZusatz2Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 60074: {
                ((LabelWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarSystemMainScreenSkSWLabelCarLuftfederverbautCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(CarScreenFactory.evaluateCarSystemMainScreenSkSWCarLuftfederverbautCondition());
                break;
            }
            case 60345: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkSELabelInvisibleSKKlimaCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkSEDisableClimaSKCondition());
                break;
            }
            case 60351: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioncarSystemCharismaScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 60074: {
                ((LabelWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarSystemMainScreenSkSWLabelCarLuftfederverbautCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(CarScreenFactory.evaluateCarSystemMainScreenSkSWCarLuftfederverbautCondition());
                break;
            }
            case 60187: {
                ((ComboBoxWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemCharismaScreenAdSteeringAdStEVisibleCondition());
                ((ComboBoxWidget)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemCharismaScreenAdSteeringAdStEnableCondition());
                break;
            }
            case 60190: {
                ((ComboBoxWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemCharismaScreenDampingDampVisibleCondition());
                ((ComboBoxWidget)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemCharismaScreenDampingDampEnabledCondition());
                break;
            }
            case 60192: {
                ((ComboBoxWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemCharismaScreenDriveDriveVisibleCondition());
                ((ComboBoxWidget)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemCharismaScreenDriveDriveEnableCondition());
                break;
            }
            case 60194: {
                ((ComboBoxWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemCharismaScreenEngineAndDriveEngineVisibleCondition());
                ((ComboBoxWidget)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemCharismaScreenEngineAndDriveEngineEnabledCondition());
                break;
            }
            case 60197: {
                ((ComboBoxWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemCharismaScreenSportDiffSportDiffVisibleCondition());
                ((ComboBoxWidget)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemCharismaScreenSportDiffSportDiffEnableCondition());
                break;
            }
            case 60199: {
                ((ComboBoxWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemCharismaScreenSteeringSteeringVisibleCondition());
                ((ComboBoxWidget)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemCharismaScreenSteeringSteeringEnabledCondition());
                break;
            }
            case 60345: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkSELabelInvisibleSKKlimaCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkSEDisableClimaSKCondition());
                break;
            }
            case 60351: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            case 60388: {
                ((ComboBoxWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemCharismaScreenAccAccVisibleCondition());
                ((ComboBoxWidget)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemCharismaScreenAccAccEnableCondition());
                break;
            }
            case 60390: {
                ((ComboBoxWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemCharismaScreenSoundSoundVisibleCondition());
                ((ComboBoxWidget)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemCharismaScreenSoundSoundEnableCondition());
                break;
            }
            case 60403: {
                ((ComboBoxWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemCharismaScreenActiveSeatActiveSeatVisibleCondition());
                ((ComboBoxWidget)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemCharismaScreenActiveSeatActiveSeatEnableCondition());
                break;
            }
            case 60405: {
                ((ComboBoxWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemCharismaScreenSteeringLightSteeringLightVisibleCondition());
                ((ComboBoxWidget)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemCharismaScreenSteeringLightSteeringLightEnableCondition());
                break;
            }
            case 60408: {
                ((ComboBoxWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemCharismaScreenAmbientLightAmbientLightVisibleCondition());
                ((ComboBoxWidget)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemCharismaScreenAmbientLightAmbientLightEnableCondition());
                break;
            }
            case 60410: {
                ((ComboBoxWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemCharismaScreenBeltPretensionerBeltPrestensionerVisibleCondition());
                ((ComboBoxWidget)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemCharismaScreenBeltPretensionerBeltPretensionerEnableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioncarSystemErrorIGNScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 60074: {
                ((LabelWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarSystemMainScreenSkSWLabelCarLuftfederverbautCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(CarScreenFactory.evaluateCarSystemMainScreenSkSWCarLuftfederverbautCondition());
                break;
            }
            case 60345: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkSELabelInvisibleSKKlimaCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkSEDisableClimaSKCondition());
                break;
            }
            case 60351: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioncarSystemErrorVScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 60074: {
                ((LabelWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarSystemMainScreenSkSWLabelCarLuftfederverbautCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(CarScreenFactory.evaluateCarSystemMainScreenSkSWCarLuftfederverbautCondition());
                break;
            }
            case 60345: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkSELabelInvisibleSKKlimaCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkSEDisableClimaSKCondition());
                break;
            }
            case 60351: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioncarSystemExtlightComeScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 60074: {
                ((LabelWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarSystemMainScreenSkSWLabelCarLuftfederverbautCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(CarScreenFactory.evaluateCarSystemMainScreenSkSWCarLuftfederverbautCondition());
                break;
            }
            case 60208: {
                ((LabelWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarSystemExtlightComeScreenOffHide2Condition());
                ((LabelWidget)hMIViewArray[1]).setVisible(!CarScreenFactory.evaluateCarSystemExtlightComeScreenCurrValueHide1Condition());
                break;
            }
            case 60345: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkSELabelInvisibleSKKlimaCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkSEDisableClimaSKCondition());
                break;
            }
            case 60351: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioncarSystemExtlightSelScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 60074: {
                ((LabelWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarSystemMainScreenSkSWLabelCarLuftfederverbautCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(CarScreenFactory.evaluateCarSystemMainScreenSkSWCarLuftfederverbautCondition());
                break;
            }
            case 60202: {
                ((RotaryActionWidget)hMIViewArray[0]).setEnabled(!CarScreenFactory.evaluateCarSystemExtlightSelScreenComingHomeGreyout17Condition());
                ((RotaryActionWidget)hMIViewArray[1]).setVisible(!CarScreenFactory.evaluateCarSystemExtlightSelScreenComingHomeHide17Condition());
                break;
            }
            case 60203: {
                ((ComboBoxWidget)hMIViewArray[0]).setEnabled(!CarScreenFactory.evaluateCarSystemExtlightSelScreenDayDrivingLightGreyout21Condition());
                ((ComboBoxWidget)hMIViewArray[1]).setVisible(!CarScreenFactory.evaluateCarSystemExtlightSelScreenDayDrivingLightHide21Condition());
                break;
            }
            case 60204: {
                ((ComboBoxWidget)hMIViewArray[0]).setEnabled(!CarScreenFactory.evaluateCarSystemExtlightSelScreenLeavingHomeGreyout18Condition());
                ((ComboBoxWidget)hMIViewArray[1]).setVisible(!CarScreenFactory.evaluateCarSystemExtlightSelScreenLeavingHomeHide18Condition());
                break;
            }
            case 60205: {
                ((ComboBoxWidget)hMIViewArray[0]).setEnabled(!CarScreenFactory.evaluateCarSystemExtlightSelScreenLongDistanceLightGreyout20Condition());
                ((ComboBoxWidget)hMIViewArray[1]).setVisible(!CarScreenFactory.evaluateCarSystemExtlightSelScreenLongDistanceLightHide20Condition());
                break;
            }
            case 60206: {
                ((ComboBoxWidget)hMIViewArray[0]).setEnabled(!CarScreenFactory.evaluateCarSystemExtlightSelScreenSwitchOnTimeGreyout19Condition());
                ((ComboBoxWidget)hMIViewArray[1]).setVisible(!CarScreenFactory.evaluateCarSystemExtlightSelScreenSwitchOnTimeHide19Condition());
                break;
            }
            case 60207: {
                ((ComboBoxWidget)hMIViewArray[0]).setEnabled(!CarScreenFactory.evaluateCarSystemExtlightSelScreenTouristLightGreyout22Condition());
                ((ComboBoxWidget)hMIViewArray[1]).setVisible(!CarScreenFactory.evaluateCarSystemExtlightSelScreenTouristLightHide22Condition());
                break;
            }
            case 60345: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkSELabelInvisibleSKKlimaCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkSEDisableClimaSKCondition());
                break;
            }
            case 60351: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioncarSystemInstrComp1Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 60074: {
                ((LabelWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarSystemMainScreenSkSWLabelCarLuftfederverbautCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(CarScreenFactory.evaluateCarSystemMainScreenSkSWCarLuftfederverbautCondition());
                break;
            }
            case 60345: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkSELabelInvisibleSKKlimaCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkSEDisableClimaSKCondition());
                break;
            }
            case 60351: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            case 60365: {
                ((ComboBoxWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemInstrComp1ScreenRangeVisibleCondition());
                ((ComboBoxWidget)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemInstrComp1ScreenRangeDisableCondition());
                break;
            }
            case 60367: {
                ((ComboBoxWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemInstrComp1ScreenDrvTimeHide1Condition());
                ((ComboBoxWidget)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemInstrComp1ScreenDrvTimeDisable1Condition());
                break;
            }
            case 60369: {
                ((ComboBoxWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemInstrComp1ScreenAvgConsumptionHide2Condition());
                ((ComboBoxWidget)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemInstrComp1ScreenAvgConsumptionDisabel2Condition());
                break;
            }
            case 60371: {
                ((ComboBoxWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemInstrComp1ScreenAvgSpeedHideCondition());
                ((ComboBoxWidget)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemInstrComp1ScreenAvgSpeedDisableCondition());
                break;
            }
            case 60373: {
                ((ComboBoxWidget)hMIViewArray[0]).setEnabled(!CarScreenFactory.evaluateCarSystemInstrComp1ScreenDrivingRouteDisableCondition());
                ((ComboBoxWidget)hMIViewArray[1]).setVisible(!CarScreenFactory.evaluateCarSystemInstrComp1ScreenDrivingRouteInvisibleCondition());
                break;
            }
            case 60375: {
                ((ComboBoxWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemInstrComp1ScreenConsumptionHide5Condition());
                ((ComboBoxWidget)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemInstrComp1ScreenConsumptionEnabled5Condition());
                break;
            }
            default:
        }
    }

    public void executeConditioncarSystemInstrComp1DlgScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 60074: {
                ((LabelWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarSystemMainScreenSkSWLabelCarLuftfederverbautCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(CarScreenFactory.evaluateCarSystemMainScreenSkSWCarLuftfederverbautCondition());
                break;
            }
            case 60345: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkSELabelInvisibleSKKlimaCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkSEDisableClimaSKCondition());
                break;
            }
            case 60351: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioncarSystemInstrComp2Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 60074: {
                ((LabelWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarSystemMainScreenSkSWLabelCarLuftfederverbautCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(CarScreenFactory.evaluateCarSystemMainScreenSkSWCarLuftfederverbautCondition());
                break;
            }
            case 60345: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkSELabelInvisibleSKKlimaCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkSEDisableClimaSKCondition());
                break;
            }
            case 60351: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            case 60366: {
                ((ComboBoxWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemInstrComp2ScreenRangeHideCondition());
                ((ComboBoxWidget)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemInstrComp2ScreenRangeDisableCondition());
                break;
            }
            case 60368: {
                ((ComboBoxWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemInstrComp2ScreenDrvTimeHide2Condition());
                ((ComboBoxWidget)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemInstrComp2ScreenDrvTimeDisable2Condition());
                break;
            }
            case 60370: {
                ((ComboBoxWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemInstrComp2ScreenAvgConsumptionHide3Condition());
                ((ComboBoxWidget)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemInstrComp2ScreenAvgConsumptionDisable3Condition());
                break;
            }
            case 60372: {
                ((ComboBoxWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemInstrComp2ScreenAvgSpeedHide4Condition());
                ((ComboBoxWidget)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemInstrComp2ScreenAvgSpeedDisable4Condition());
                break;
            }
            case 60374: {
                ((ComboBoxWidget)hMIViewArray[0]).setEnabled(!CarScreenFactory.evaluateCarSystemInstrComp2ScreenDrivingRouteDisable5Condition());
                ((ComboBoxWidget)hMIViewArray[1]).setVisible(!CarScreenFactory.evaluateCarSystemInstrComp2ScreenDrivingRouteHide5Condition());
                break;
            }
            case 60376: {
                ((ComboBoxWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemInstrComp2ScreenConsumptionHideCondition());
                ((ComboBoxWidget)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemInstrComp2ScreenConsumptionDisable6Condition());
                break;
            }
            default:
        }
    }

    public void executeConditioncarSystemInstrComp2DlgScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 60074: {
                ((LabelWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarSystemMainScreenSkSWLabelCarLuftfederverbautCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(CarScreenFactory.evaluateCarSystemMainScreenSkSWCarLuftfederverbautCondition());
                break;
            }
            case 60345: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkSELabelInvisibleSKKlimaCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkSEDisableClimaSKCondition());
                break;
            }
            case 60351: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioncarSystemInstrMainScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 60074: {
                ((LabelWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarSystemMainScreenSkSWLabelCarLuftfederverbautCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(CarScreenFactory.evaluateCarSystemMainScreenSkSWCarLuftfederverbautCondition());
                break;
            }
            case 60231: {
                ((SubmenuWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemInstrMainScreenComp1Comp1VisibleCondition());
                ((SubmenuWidget)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemInstrMainScreenComp1Comp1EnabledCondition());
                break;
            }
            case 60232: {
                ((SubmenuWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemInstrMainScreenComp2Comp2VisibleCondition());
                ((SubmenuWidget)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemInstrMainScreenComp2Comp2EnabledCondition());
                break;
            }
            case 60233: {
                ((ComboBoxWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemInstrMainScreenGearRecommGearVisibleCondition());
                ((ComboBoxWidget)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemInstrMainScreenGearRecommGearDisabledCondition());
                break;
            }
            case 60236: {
                ((RotaryActionWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemInstrMainScreenVlevelVLevelVisibleCondition());
                ((RotaryActionWidget)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemInstrMainScreenVlevelVLevelDisableCondition());
                break;
            }
            case 60345: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkSELabelInvisibleSKKlimaCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkSEDisableClimaSKCondition());
                break;
            }
            case 60351: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioncarSystemInstrVLevelScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 60074: {
                ((LabelWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarSystemMainScreenSkSWLabelCarLuftfederverbautCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(CarScreenFactory.evaluateCarSystemMainScreenSkSWCarLuftfederverbautCondition());
                break;
            }
            case 60215: {
                ((LabelWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarSystemInstrVLevelScreenCurrentSettingOffShowMetrics2Condition());
                ((LabelWidget)hMIViewArray[1]).setVisible(!CarScreenFactory.evaluateCarSystemInstrVLevelScreenCurrentSettingShowMetricsCondition());
                break;
            }
            case 60345: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkSELabelInvisibleSKKlimaCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkSEDisableClimaSKCondition());
                break;
            }
            case 60351: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioncarSystemLaneassistMainScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 60074: {
                ((LabelWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarSystemMainScreenSkSWLabelCarLuftfederverbautCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(CarScreenFactory.evaluateCarSystemMainScreenSkSWCarLuftfederverbautCondition());
                break;
            }
            case 60241: {
                ((ComboBoxWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemLaneassistMainScreenVibrationSettingsInvisible8Condition());
                ((ComboBoxWidget)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemLaneassistMainScreenVibrationSettingsDisabled11Condition());
                break;
            }
            case 60243: {
                ((ComboBoxWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemLaneassistMainScreenWarningTimeInvisible7Condition());
                ((ComboBoxWidget)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemLaneassistMainScreenWarningTimeDisabled10Condition());
                break;
            }
            case 60345: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkSELabelInvisibleSKKlimaCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkSEDisableClimaSKCondition());
                break;
            }
            case 60351: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioncarSystemLockScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 60074: {
                ((LabelWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarSystemMainScreenSkSWLabelCarLuftfederverbautCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(CarScreenFactory.evaluateCarSystemMainScreenSkSWCarLuftfederverbautCondition());
                break;
            }
            case 60244: {
                ((ComboBoxWidget)hMIViewArray[0]).setEnabled(!CarScreenFactory.evaluateCarSystemLockScreenAutoLockGreyout38Condition());
                ((ComboBoxWidget)hMIViewArray[1]).setVisible(!CarScreenFactory.evaluateCarSystemLockScreenAutoLockHide38Condition());
                break;
            }
            case 60246: {
                ((ComboBoxWidget)hMIViewArray[0]).setEnabled(!CarScreenFactory.evaluateCarSystemLockScreenCoDriverGreyout34Condition());
                ((ComboBoxWidget)hMIViewArray[1]).setVisible(!CarScreenFactory.evaluateCarSystemLockScreenCoDriverHide34Condition());
                break;
            }
            case 60247: {
                ((ComboBoxWidget)hMIViewArray[0]).setEnabled(!CarScreenFactory.evaluateCarSystemLockScreenBackLeftGreyout35Condition());
                ((ComboBoxWidget)hMIViewArray[1]).setVisible(!CarScreenFactory.evaluateCarSystemLockScreenBackLeftHide35Condition());
                break;
            }
            case 60248: {
                ((ComboBoxWidget)hMIViewArray[0]).setEnabled(!CarScreenFactory.evaluateCarSystemLockScreenBackRightGreyout36Condition());
                ((ComboBoxWidget)hMIViewArray[1]).setVisible(!CarScreenFactory.evaluateCarSystemLockScreenBackRightHide36Condition());
                break;
            }
            case 60249: {
                ((ComboBoxWidget)hMIViewArray[0]).setEnabled(!CarScreenFactory.evaluateCarSystemLockScreenHatchGreyout37Condition());
                ((ComboBoxWidget)hMIViewArray[1]).setVisible(!CarScreenFactory.evaluateCarSystemLockScreenHatchHide37Condition());
                break;
            }
            case 60250: {
                ((ComboBoxWidget)hMIViewArray[0]).setEnabled(!CarScreenFactory.evaluateCarSystemLockScreenHornAckGreyout46Condition());
                ((ComboBoxWidget)hMIViewArray[1]).setVisible(!CarScreenFactory.evaluateCarSystemLockScreenHornAckHide86Condition());
                break;
            }
            case 60254: {
                ((ComboBoxWidget)hMIViewArray[0]).setEnabled(!CarScreenFactory.evaluateCarSystemLockScreenMirrorLockGreyout69Condition());
                ((ComboBoxWidget)hMIViewArray[1]).setVisible(!CarScreenFactory.evaluateCarSystemLockScreenMirrorLockHide100Condition());
                break;
            }
            case 60256: {
                ((ComboBoxWidget)hMIViewArray[0]).setEnabled(!CarScreenFactory.evaluateCarSystemLockScreenRearLockGreyoutCondition());
                ((ComboBoxWidget)hMIViewArray[1]).setVisible(!CarScreenFactory.evaluateCarSystemLockScreenRearLockHideCondition());
                break;
            }
            case 60257: {
                ((ComboBoxWidget)hMIViewArray[0]).setEnabled(!CarScreenFactory.evaluateCarSystemLockScreenSingleLockGreyout45Condition());
                ((ComboBoxWidget)hMIViewArray[1]).setVisible(!CarScreenFactory.evaluateCarSystemLockScreenSingleLockHide85Condition());
                break;
            }
            case 60345: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkSELabelInvisibleSKKlimaCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkSEDisableClimaSKCondition());
                break;
            }
            case 60351: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioncarSystemMainScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 60074: {
                ((LabelWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarSystemMainScreenSkSWLabelCarLuftfederverbautCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(CarScreenFactory.evaluateCarSystemMainScreenSkSWCarLuftfederverbautCondition());
                break;
            }
            case 60259: {
                ((SubmenuWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenAccAccVisibleCondition());
                ((SubmenuWidget)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenAccAccEnabledCondition());
                break;
            }
            case 60260: {
                ((SubmenuWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenAmbLightsAmbLightsVisibleCondition());
                ((SubmenuWidget)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenAmbLightsAmbLightsEnabledCondition());
                break;
            }
            case 60261: {
                ((SubmenuWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenApsApsVisibleCondition());
                ((SubmenuWidget)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenApsApsEnabledCondition());
                break;
            }
            case 60262: {
                ((SubmenuWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenAudiDriveSelectAudiDriveSelectVisibleCondition());
                ((SubmenuWidget)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenAudiDriveSelectAudiDriveSelectEnabledCondition());
                break;
            }
            case 60263: {
                ((SubmenuWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenAudiLaneAssistAudiLaneAssistVisibleCondition());
                ((SubmenuWidget)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenAudiLaneAssistAudiLaneAssistEnabledCondition());
                break;
            }
            case 60264: {
                ((SubmenuWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenAudiPreviewAudiPreviewVisibleCondition());
                ((SubmenuWidget)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenAudiPreviewAudiPreviewEnabledCondition());
                break;
            }
            case 60265: {
                ((SubmenuWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenAudiSideAssistAudiSideAssistVisibleCondition());
                ((SubmenuWidget)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenAudiSideAssistAudiSideAssistEnabledCondition());
                break;
            }
            case 60266: {
                ((SubmenuWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenBatterieBatterieVisibleCondition());
                ((SubmenuWidget)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenBatterieBatterieEnabledCondition());
                break;
            }
            case 60267: {
                ((SubmenuWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenCombiCombiVisibleCondition());
                ((SubmenuWidget)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenCombiCombiEnabledCondition());
                break;
            }
            case 60268: {
                ((SubmenuWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenExtLightExtLightVisibleCondition());
                ((SubmenuWidget)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenExtLightExtLightEnabledCondition());
                break;
            }
            case 60269: {
                ((SubmenuWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenLockLockVisibleCondition());
                ((SubmenuWidget)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenLockLockEnabledCondition());
                break;
            }
            case 60270: {
                ((SubmenuWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenOilOilVisibleCondition());
                ((SubmenuWidget)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenOilOilEnabledCondition());
                break;
            }
            case 60271: {
                ((SubmenuWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenProtectProctectVisibleCondition());
                ((SubmenuWidget)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenProtectProtectEnabledCondition());
                break;
            }
            case 60272: {
                ((SubmenuWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenRdkRdkVisibleCondition());
                ((SubmenuWidget)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenRdkRdkEnabledCondition());
                break;
            }
            case 60273: {
                ((SubmenuWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSeatSeatVisibleCondition());
                ((SubmenuWidget)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSeatSeatEnabledCondition());
                break;
            }
            case 60274: {
                ((SubmenuWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSiaSiaVisibleCondition());
                ((SubmenuWidget)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSiaSiaEnabledCondition());
                break;
            }
            case 60275: {
                ((SubmenuWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenWindowWindowVisibleCondition());
                ((SubmenuWidget)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenWindowWindowEnabledCondition());
                break;
            }
            case 60276: {
                ((SubmenuWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenWiperWiperVisibleCondition());
                ((SubmenuWidget)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenWiperWiperEnabledCondition());
                break;
            }
            case 60345: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkSELabelInvisibleSKKlimaCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkSEDisableClimaSKCondition());
                break;
            }
            case 60351: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            case 60395: {
                ((ComboBoxWidget)hMIViewArray[0]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenPauseGreyoutCondition());
                ((ComboBoxWidget)hMIViewArray[1]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenPauseHideCondition());
                break;
            }
            case 60397: {
                ((SubmenuWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenActiveLaneAssistActiveLaneAssistVisibleCondition());
                ((SubmenuWidget)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenActiveLaneAssistActiveLaneAssistEnabledCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioncarSystemOillevelD3C6ErrorScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 60074: {
                ((LabelWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarSystemMainScreenSkSWLabelCarLuftfederverbautCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(CarScreenFactory.evaluateCarSystemMainScreenSkSWCarLuftfederverbautCondition());
                break;
            }
            case 60345: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkSELabelInvisibleSKKlimaCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkSEDisableClimaSKCondition());
                break;
            }
            case 60351: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioncarSystemOillevelD3C6MeasurinScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 60074: {
                ((LabelWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarSystemMainScreenSkSWLabelCarLuftfederverbautCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(CarScreenFactory.evaluateCarSystemMainScreenSkSWCarLuftfederverbautCondition());
                break;
            }
            case 60345: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkSELabelInvisibleSKKlimaCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkSEDisableClimaSKCondition());
                break;
            }
            case 60351: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioncarSystemOillevelErrorExtScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 60074: {
                ((LabelWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarSystemMainScreenSkSWLabelCarLuftfederverbautCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(CarScreenFactory.evaluateCarSystemMainScreenSkSWCarLuftfederverbautCondition());
                break;
            }
            case 60345: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkSELabelInvisibleSKKlimaCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkSEDisableClimaSKCondition());
                break;
            }
            case 60351: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioncarSystemOillevelLowestExtScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 60074: {
                ((LabelWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarSystemMainScreenSkSWLabelCarLuftfederverbautCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(CarScreenFactory.evaluateCarSystemMainScreenSkSWCarLuftfederverbautCondition());
                break;
            }
            case 60345: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkSELabelInvisibleSKKlimaCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkSEDisableClimaSKCondition());
                break;
            }
            case 60351: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioncarSystemOillevelMaxExtScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 60074: {
                ((LabelWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarSystemMainScreenSkSWLabelCarLuftfederverbautCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(CarScreenFactory.evaluateCarSystemMainScreenSkSWCarLuftfederverbautCondition());
                break;
            }
            case 60345: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkSELabelInvisibleSKKlimaCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkSEDisableClimaSKCondition());
                break;
            }
            case 60351: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioncarSystemOillevelMinExtScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 60074: {
                ((LabelWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarSystemMainScreenSkSWLabelCarLuftfederverbautCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(CarScreenFactory.evaluateCarSystemMainScreenSkSWCarLuftfederverbautCondition());
                break;
            }
            case 60345: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkSELabelInvisibleSKKlimaCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkSEDisableClimaSKCondition());
                break;
            }
            case 60351: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioncarSystemOillevelMotorExtScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 60074: {
                ((LabelWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarSystemMainScreenSkSWLabelCarLuftfederverbautCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(CarScreenFactory.evaluateCarSystemMainScreenSkSWCarLuftfederverbautCondition());
                break;
            }
            case 60345: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkSELabelInvisibleSKKlimaCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkSEDisableClimaSKCondition());
                break;
            }
            case 60351: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioncarSystemOillevelUniversalScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 60074: {
                ((LabelWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarSystemMainScreenSkSWLabelCarLuftfederverbautCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(CarScreenFactory.evaluateCarSystemMainScreenSkSWCarLuftfederverbautCondition());
                break;
            }
            case 60345: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkSELabelInvisibleSKKlimaCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkSEDisableClimaSKCondition());
                break;
            }
            case 60351: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioncarSystemPreviewScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 60074: {
                ((LabelWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarSystemMainScreenSkSWLabelCarLuftfederverbautCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(CarScreenFactory.evaluateCarSystemMainScreenSkSWCarLuftfederverbautCondition());
                break;
            }
            case 60291: {
                ((ComboBoxWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemPreviewScreenApvSystemInvisible5Condition());
                ((ComboBoxWidget)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemPreviewScreenApvSystemDisabled8Condition());
                break;
            }
            case 60293: {
                ((ComboBoxWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemPreviewScreenPreWarningInvisible6Condition());
                ((ComboBoxWidget)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemPreviewScreenPreWarningDisabled9Condition());
                break;
            }
            case 60345: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkSELabelInvisibleSKKlimaCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkSEDisableClimaSKCondition());
                break;
            }
            case 60351: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioncarSystemProtectErrorScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 60074: {
                ((LabelWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarSystemMainScreenSkSWLabelCarLuftfederverbautCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(CarScreenFactory.evaluateCarSystemMainScreenSkSWCarLuftfederverbautCondition());
                break;
            }
            case 60345: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkSELabelInvisibleSKKlimaCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkSEDisableClimaSKCondition());
                break;
            }
            case 60351: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioncarSystemProtectMainScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 60074: {
                ((LabelWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarSystemMainScreenSkSWLabelCarLuftfederverbautCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(CarScreenFactory.evaluateCarSystemMainScreenSkSWCarLuftfederverbautCondition());
                break;
            }
            case 60345: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkSELabelInvisibleSKKlimaCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkSEDisableClimaSKCondition());
                break;
            }
            case 60351: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioncarSystemRdkDisplayScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 60074: {
                ((LabelWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarSystemMainScreenSkSWLabelCarLuftfederverbautCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(CarScreenFactory.evaluateCarSystemMainScreenSkSWCarLuftfederverbautCondition());
                break;
            }
            case 60345: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkSELabelInvisibleSKKlimaCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkSEDisableClimaSKCondition());
                break;
            }
            case 60351: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioncarSystemRdkDlg1Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 60074: {
                ((LabelWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarSystemMainScreenSkSWLabelCarLuftfederverbautCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(CarScreenFactory.evaluateCarSystemMainScreenSkSWCarLuftfederverbautCondition());
                break;
            }
            case 60345: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkSELabelInvisibleSKKlimaCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkSEDisableClimaSKCondition());
                break;
            }
            case 60351: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioncarSystemRdkDlg3Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 60074: {
                ((LabelWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarSystemMainScreenSkSWLabelCarLuftfederverbautCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(CarScreenFactory.evaluateCarSystemMainScreenSkSWCarLuftfederverbautCondition());
                break;
            }
            case 60345: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkSELabelInvisibleSKKlimaCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkSEDisableClimaSKCondition());
                break;
            }
            case 60351: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioncarSystemRdkMainScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 60074: {
                ((LabelWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarSystemMainScreenSkSWLabelCarLuftfederverbautCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(CarScreenFactory.evaluateCarSystemMainScreenSkSWCarLuftfederverbautCondition());
                break;
            }
            case 60294: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(!CarScreenFactory.evaluateCarSystemRdkMainScreenShowPressureGreyout13Condition());
                ((SubmenuWidget)hMIViewArray[1]).setVisible(!CarScreenFactory.evaluateCarSystemRdkMainScreenShowPressureHide13Condition());
                break;
            }
            case 60297: {
                ((ActionWidget)hMIViewArray[0]).setEnabled(!CarScreenFactory.evaluateCarSystemRdkMainScreenSavePressureGreyout14Condition());
                ((ActionWidget)hMIViewArray[1]).setVisible(!CarScreenFactory.evaluateCarSystemRdkMainScreenSavePressureHide14Condition());
                break;
            }
            case 60298: {
                ((ActionWidget)hMIViewArray[0]).setEnabled(!CarScreenFactory.evaluateCarSystemRdkMainScreenWheelChangeGreyout15Condition());
                ((ActionWidget)hMIViewArray[1]).setVisible(!CarScreenFactory.evaluateCarSystemRdkMainScreenWheelChangeHide15Condition());
                break;
            }
            case 60345: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkSELabelInvisibleSKKlimaCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkSEDisableClimaSKCondition());
                break;
            }
            case 60351: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioncarSystemRdkRkaScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 60074: {
                ((LabelWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarSystemMainScreenSkSWLabelCarLuftfederverbautCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(CarScreenFactory.evaluateCarSystemMainScreenSkSWCarLuftfederverbautCondition());
                break;
            }
            case 60345: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkSELabelInvisibleSKKlimaCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkSEDisableClimaSKCondition());
                break;
            }
            case 60351: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioncarSystemRdkRkaConfirmScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 60074: {
                ((LabelWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarSystemMainScreenSkSWLabelCarLuftfederverbautCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(CarScreenFactory.evaluateCarSystemMainScreenSkSWCarLuftfederverbautCondition());
                break;
            }
            case 60345: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkSELabelInvisibleSKKlimaCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkSEDisableClimaSKCondition());
                break;
            }
            case 60351: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioncarSystemSIAAboveScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 60074: {
                ((LabelWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarSystemMainScreenSkSWLabelCarLuftfederverbautCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(CarScreenFactory.evaluateCarSystemMainScreenSkSWCarLuftfederverbautCondition());
                break;
            }
            case 60345: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkSELabelInvisibleSKKlimaCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkSEDisableClimaSKCondition());
                break;
            }
            case 60351: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioncarSystemSIABelowScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 60074: {
                ((LabelWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarSystemMainScreenSkSWLabelCarLuftfederverbautCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(CarScreenFactory.evaluateCarSystemMainScreenSkSWCarLuftfederverbautCondition());
                break;
            }
            case 60345: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkSELabelInvisibleSKKlimaCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkSEDisableClimaSKCondition());
                break;
            }
            case 60351: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioncarSystemSIAError2Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 60074: {
                ((LabelWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarSystemMainScreenSkSWLabelCarLuftfederverbautCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(CarScreenFactory.evaluateCarSystemMainScreenSkSWCarLuftfederverbautCondition());
                break;
            }
            case 60345: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkSELabelInvisibleSKKlimaCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkSEDisableClimaSKCondition());
                break;
            }
            case 60351: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioncarSystemSIAExtError2Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 60074: {
                ((LabelWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarSystemMainScreenSkSWLabelCarLuftfederverbautCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(CarScreenFactory.evaluateCarSystemMainScreenSkSWCarLuftfederverbautCondition());
                break;
            }
            case 60345: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkSELabelInvisibleSKKlimaCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkSEDisableClimaSKCondition());
                break;
            }
            case 60351: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioncarSystemSIAExtMainScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 60074: {
                ((LabelWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarSystemMainScreenSkSWLabelCarLuftfederverbautCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(CarScreenFactory.evaluateCarSystemMainScreenSkSWCarLuftfederverbautCondition());
                break;
            }
            case 60315: {
                ((MultilineLabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemSIAExtMainScreenMessage4Hide2Condition());
                ((MultilineLabelWidget)hMIViewArray[1]).setVisible(!CarScreenFactory.evaluateCarSystemSIAExtMainScreenMessageHide88Condition());
                break;
            }
            case 60316: {
                ((MultilineLabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemSIAExtMainScreenMessage3Hide42Condition());
                ((MultilineLabelWidget)hMIViewArray[1]).setVisible(!CarScreenFactory.evaluateCarSystemSIAExtMainScreenMessage2Hide3Condition());
                break;
            }
            case 60317: {
                ((MultilineLabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemSIAExtMainScreenMessage3Hide42Condition());
                ((MultilineLabelWidget)hMIViewArray[1]).setVisible(!CarScreenFactory.evaluateCarSystemSIAExtMainScreenMessage2Hide3Condition());
                break;
            }
            case 60318: {
                ((MultilineLabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemSIAExtMainScreenMessage4Hide2Condition());
                ((MultilineLabelWidget)hMIViewArray[1]).setVisible(!CarScreenFactory.evaluateCarSystemSIAExtMainScreenMessageHide88Condition());
                break;
            }
            case 60344: {
                ((ActionWidget)hMIViewArray[0]).setEnabled(!CarScreenFactory.evaluateCarSystemSIAExtMainScreenChangeOilDisableOiCondition());
                ((ActionWidget)hMIViewArray[1]).setVisible(!CarScreenFactory.evaluateCarSystemSIAExtMainScreenChangeOilHideoiCondition());
                break;
            }
            case 60345: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkSELabelInvisibleSKKlimaCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkSEDisableClimaSKCondition());
                break;
            }
            case 60351: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioncarSystemSIAExtResetScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 60074: {
                ((LabelWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarSystemMainScreenSkSWLabelCarLuftfederverbautCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(CarScreenFactory.evaluateCarSystemMainScreenSkSWCarLuftfederverbautCondition());
                break;
            }
            case 60345: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkSELabelInvisibleSKKlimaCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkSEDisableClimaSKCondition());
                break;
            }
            case 60351: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioncarSystemSIAExtResetConfirmScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 60074: {
                ((LabelWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarSystemMainScreenSkSWLabelCarLuftfederverbautCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(CarScreenFactory.evaluateCarSystemMainScreenSkSWCarLuftfederverbautCondition());
                break;
            }
            case 60345: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkSELabelInvisibleSKKlimaCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkSEDisableClimaSKCondition());
                break;
            }
            case 60351: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioncarSystemSIANormAboveDistScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 60074: {
                ((LabelWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarSystemMainScreenSkSWLabelCarLuftfederverbautCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(CarScreenFactory.evaluateCarSystemMainScreenSkSWCarLuftfederverbautCondition());
                break;
            }
            case 60345: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkSELabelInvisibleSKKlimaCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkSEDisableClimaSKCondition());
                break;
            }
            case 60351: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioncarSystemSIANormAboveTimeScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 60074: {
                ((LabelWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarSystemMainScreenSkSWLabelCarLuftfederverbautCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(CarScreenFactory.evaluateCarSystemMainScreenSkSWCarLuftfederverbautCondition());
                break;
            }
            case 60345: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkSELabelInvisibleSKKlimaCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkSEDisableClimaSKCondition());
                break;
            }
            case 60351: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioncarSystemSeatFLScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 60074: {
                ((LabelWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarSystemMainScreenSkSWLabelCarLuftfederverbautCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(CarScreenFactory.evaluateCarSystemMainScreenSkSWCarLuftfederverbautCondition());
                break;
            }
            case 60307: {
                ((ComboBoxWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarSystemSeatFLScreenRemoteKeyManManualModeCondition());
                ((ComboBoxWidget)hMIViewArray[1]).setVisible(CarScreenFactory.evaluateCarSystemSeatFLScreenRemoteKeyAutoAutoModeCondition());
                break;
            }
            case 60345: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkSELabelInvisibleSKKlimaCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkSEDisableClimaSKCondition());
                break;
            }
            case 60351: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioncarSystemSeatFLDeaktivScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 60074: {
                ((LabelWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarSystemMainScreenSkSWLabelCarLuftfederverbautCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(CarScreenFactory.evaluateCarSystemMainScreenSkSWCarLuftfederverbautCondition());
                break;
            }
            case 60345: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkSELabelInvisibleSKKlimaCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkSEDisableClimaSKCondition());
                break;
            }
            case 60351: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioncarSystemSeatFLErrScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 60074: {
                ((LabelWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarSystemMainScreenSkSWLabelCarLuftfederverbautCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(CarScreenFactory.evaluateCarSystemMainScreenSkSWCarLuftfederverbautCondition());
                break;
            }
            case 60345: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkSELabelInvisibleSKKlimaCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkSEDisableClimaSKCondition());
                break;
            }
            case 60351: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioncarSystemSeatFRScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 60074: {
                ((LabelWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarSystemMainScreenSkSWLabelCarLuftfederverbautCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(CarScreenFactory.evaluateCarSystemMainScreenSkSWCarLuftfederverbautCondition());
                break;
            }
            case 60345: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkSELabelInvisibleSKKlimaCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkSEDisableClimaSKCondition());
                break;
            }
            case 60349: {
                ((SubmenuWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemSeatFRScreenComfortHideCondition());
                ((SubmenuWidget)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemSeatFRScreenComfortDisableCondition());
                break;
            }
            case 60350: {
                ((SubmenuWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemSeatFRScreenSymmetrieHide2Condition());
                ((SubmenuWidget)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemSeatFRScreenSymmetrieDisable2Condition());
                break;
            }
            case 60351: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            case 60387: {
                ((ComboBoxWidget)hMIViewArray[0]).setEnabled(!CarScreenFactory.evaluateCarSystemSeatFRScreenFrseatFrSeatREnabledCondition());
                ((ComboBoxWidget)hMIViewArray[1]).setVisible(!CarScreenFactory.evaluateCarSystemSeatFRScreenFrseatFrSeatRVisibleCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioncarSystemSeatFRComfortScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 60074: {
                ((LabelWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarSystemMainScreenSkSWLabelCarLuftfederverbautCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(CarScreenFactory.evaluateCarSystemMainScreenSkSWCarLuftfederverbautCondition());
                break;
            }
            case 60345: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkSELabelInvisibleSKKlimaCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkSEDisableClimaSKCondition());
                break;
            }
            case 60351: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioncarSystemSeatFRErrScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 60074: {
                ((LabelWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarSystemMainScreenSkSWLabelCarLuftfederverbautCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(CarScreenFactory.evaluateCarSystemMainScreenSkSWCarLuftfederverbautCondition());
                break;
            }
            case 60345: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkSELabelInvisibleSKKlimaCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkSEDisableClimaSKCondition());
                break;
            }
            case 60351: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioncarSystemSeatFRSymScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 60074: {
                ((LabelWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarSystemMainScreenSkSWLabelCarLuftfederverbautCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(CarScreenFactory.evaluateCarSystemMainScreenSkSWCarLuftfederverbautCondition());
                break;
            }
            case 60345: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkSELabelInvisibleSKKlimaCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkSEDisableClimaSKCondition());
                break;
            }
            case 60351: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioncarSystemSeatRLScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 60074: {
                ((LabelWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarSystemMainScreenSkSWLabelCarLuftfederverbautCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(CarScreenFactory.evaluateCarSystemMainScreenSkSWCarLuftfederverbautCondition());
                break;
            }
            case 60335: {
                ((ComboBoxWidget)hMIViewArray[0]).setEnabled(!CarScreenFactory.evaluateCarSystemSeatRLScreenFrseatFrSeatEnabledCondition());
                ((ComboBoxWidget)hMIViewArray[1]).setVisible(!CarScreenFactory.evaluateCarSystemSeatRLScreenFrseatFrSeatVIsibleCondition());
                break;
            }
            case 60345: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkSELabelInvisibleSKKlimaCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkSEDisableClimaSKCondition());
                break;
            }
            case 60351: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioncarSystemSeatRLErrScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 60074: {
                ((LabelWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarSystemMainScreenSkSWLabelCarLuftfederverbautCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(CarScreenFactory.evaluateCarSystemMainScreenSkSWCarLuftfederverbautCondition());
                break;
            }
            case 60345: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkSELabelInvisibleSKKlimaCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkSEDisableClimaSKCondition());
                break;
            }
            case 60351: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioncarSystemSeatRRScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 60074: {
                ((LabelWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarSystemMainScreenSkSWLabelCarLuftfederverbautCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(CarScreenFactory.evaluateCarSystemMainScreenSkSWCarLuftfederverbautCondition());
                break;
            }
            case 60336: {
                ((ComboBoxWidget)hMIViewArray[0]).setEnabled(!CarScreenFactory.evaluateCarSystemSeatRRScreenFrseatFrSeatREnabledCondition());
                ((ComboBoxWidget)hMIViewArray[1]).setVisible(!CarScreenFactory.evaluateCarSystemSeatRRScreenFrseatFrSeatRVisibleCondition());
                break;
            }
            case 60345: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkSELabelInvisibleSKKlimaCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkSEDisableClimaSKCondition());
                break;
            }
            case 60351: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioncarSystemSeatRRErrScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 60074: {
                ((LabelWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarSystemMainScreenSkSWLabelCarLuftfederverbautCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(CarScreenFactory.evaluateCarSystemMainScreenSkSWCarLuftfederverbautCondition());
                break;
            }
            case 60345: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkSELabelInvisibleSKKlimaCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkSEDisableClimaSKCondition());
                break;
            }
            case 60351: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioncarSystemSeatSelScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 60074: {
                ((LabelWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarSystemMainScreenSkSWLabelCarLuftfederverbautCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(CarScreenFactory.evaluateCarSystemMainScreenSkSWCarLuftfederverbautCondition());
                break;
            }
            case 60300: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(!CarScreenFactory.evaluateCarSystemSeatSelScreenFrontrightGreyout31Condition());
                ((SubmenuWidget)hMIViewArray[1]).setVisible(!CarScreenFactory.evaluateCarSystemSeatSelScreenFrontrightHide31Condition());
                break;
            }
            case 60301: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(!CarScreenFactory.evaluateCarSystemSeatSelScreenFrontleftGreyout30Condition());
                ((SubmenuWidget)hMIViewArray[1]).setVisible(!CarScreenFactory.evaluateCarSystemSeatSelScreenFrontleftHide30Condition());
                break;
            }
            case 60308: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(!CarScreenFactory.evaluateCarSystemSeatSelScreenRearleftGreyout32Condition());
                ((SubmenuWidget)hMIViewArray[1]).setVisible(!CarScreenFactory.evaluateCarSystemSeatSelScreenRearleftHide32Condition());
                break;
            }
            case 60309: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(!CarScreenFactory.evaluateCarSystemSeatSelScreenRearrightGreyout33Condition());
                ((SubmenuWidget)hMIViewArray[1]).setVisible(!CarScreenFactory.evaluateCarSystemSeatSelScreenRearrightHide33Condition());
                break;
            }
            case 60345: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkSELabelInvisibleSKKlimaCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkSEDisableClimaSKCondition());
                break;
            }
            case 60351: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioncarSystemSideassistBrightnessScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 60074: {
                ((LabelWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarSystemMainScreenSkSWLabelCarLuftfederverbautCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(CarScreenFactory.evaluateCarSystemMainScreenSkSWCarLuftfederverbautCondition());
                break;
            }
            case 60345: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkSELabelInvisibleSKKlimaCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkSEDisableClimaSKCondition());
                break;
            }
            case 60351: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioncarSystemSideassistBrightnessShortScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 60074: {
                ((LabelWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarSystemMainScreenSkSWLabelCarLuftfederverbautCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(CarScreenFactory.evaluateCarSystemMainScreenSkSWCarLuftfederverbautCondition());
                break;
            }
            case 60345: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkSELabelInvisibleSKKlimaCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkSEDisableClimaSKCondition());
                break;
            }
            case 60351: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioncarSystemSideassistMainScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 60074: {
                ((LabelWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarSystemMainScreenSkSWLabelCarLuftfederverbautCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(CarScreenFactory.evaluateCarSystemMainScreenSkSWCarLuftfederverbautCondition());
                break;
            }
            case 60327: {
                ((RotaryActionWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemSideassistMainScreenBrightnessInvisible9Condition());
                ((RotaryActionWidget)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemSideassistMainScreenBrightnessDisabled12Condition());
                break;
            }
            case 60329: {
                ((ComboBoxWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemSideassistMainScreenWarningTimeInvisibileCondition());
                ((ComboBoxWidget)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemSideassistMainScreenWarningTimeDisabled13Condition());
                break;
            }
            case 60345: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkSELabelInvisibleSKKlimaCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkSEDisableClimaSKCondition());
                break;
            }
            case 60351: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioncarSystemWindowMainScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 60074: {
                ((LabelWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarSystemMainScreenSkSWLabelCarLuftfederverbautCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(CarScreenFactory.evaluateCarSystemMainScreenSkSWCarLuftfederverbautCondition());
                break;
            }
            case 60331: {
                ((SubmenuWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemWindowMainScreenComfortVisible4Condition());
                ((SubmenuWidget)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemWindowMainScreenComfortDisable33Condition());
                break;
            }
            case 60333: {
                ((ComboBoxWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemWindowMainScreenCurtainVisible3Condition());
                ((ComboBoxWidget)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemWindowMainScreenCurtainDisable14Condition());
                break;
            }
            case 60345: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkSELabelInvisibleSKKlimaCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkSEDisableClimaSKCondition());
                break;
            }
            case 60351: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioncarSystemWindowMain2Screen(final int n, final HMIView[] array) {
        switch (n) {
            case -1: {
                ((LabelWidget)array[0]).setVisible(!evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)array[1]).setEnabled(!evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)array[0]).setVisible(evaluateCarNAScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (evaluateCarNAScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)array[0]).setFormat(2);
                }
                if (evaluateCarNAScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)array[1]).setFormat(1);
                }
                if (evaluateCarNAScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)array[2]).setFormat(0);
                    break;
                }
                break;
            }
            case 60074: {
                ((LabelWidget)array[0]).setVisible(evaluateCarSystemMainScreenSkSWLabelCarLuftfederverbautCondition());
                ((SoftKeyWidgetEvolution)array[1]).setEnabled(evaluateCarSystemMainScreenSkSWCarLuftfederverbautCondition());
                break;
            }
            case 60173: {
                ((ComboBoxWidget)array[0]).setVisible(!evaluateCarSystemWindowMain2ScreenBdoorsInvisible13Condition());
                ((ComboBoxWidget)array[1]).setEnabled(!evaluateCarSystemWindowMain2ScreenBdoorsDisabled16Condition());
                break;
            }
            case 60175: {
                ((ComboBoxWidget)array[0]).setVisible(!evaluateCarSystemWindowMain2ScreenFdoorsInvisible12Condition());
                ((ComboBoxWidget)array[1]).setEnabled(!evaluateCarSystemWindowMain2ScreenFdoorsDisabled15Condition());
                break;
            }
            case 60177: {
                ((ComboBoxWidget)array[0]).setVisible(!evaluateCarSystemWindowMain2ScreenSunroofInvisible14Condition());
                if (evaluateCarSystemWindowMain2ScreenSunroofDisabled17Condition()) {
                    break;
                }
                break;
            }
            case 60345: {
                ((LabelWidget)array[0]).setVisible(!evaluateCarSystemMainScreenSkSELabelInvisibleSKKlimaCondition());
                ((SoftKeyWidgetEvolution)array[1]).setEnabled(!evaluateCarSystemMainScreenSkSEDisableClimaSKCondition());
                break;
            }
            case 60351: {
                ((LabelWidget)array[0]).setVisible(!evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)array[1]).setEnabled(!evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioncarSystemWiperScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 60074: {
                ((LabelWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarSystemMainScreenSkSWLabelCarLuftfederverbautCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(CarScreenFactory.evaluateCarSystemMainScreenSkSWCarLuftfederverbautCondition());
                break;
            }
            case 60330: {
                ((ComboBoxWidget)hMIViewArray[0]).setEnabled(!CarScreenFactory.evaluateCarSystemWiperScreenWiperSettingsGreyout16Condition());
                ((ComboBoxWidget)hMIViewArray[1]).setVisible(!CarScreenFactory.evaluateCarSystemWiperScreenWiperSettingsHide16Condition());
                break;
            }
            case 60345: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkSELabelInvisibleSKKlimaCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkSEDisableClimaSKCondition());
                break;
            }
            case 60351: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarSystemMainScreenSkNELabelHidesklabelifbasicOrDisabledCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarSystemMainScreenSkNEDisableskifbasicCondition());
                break;
            }
            default:
        }
    }

    public void executeConditioncarTmpApsEntertainScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditioncarTmpApsFreqFScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditioncarTmpApsFreqRScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditioncarTmpApsMainScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 60162: {
                ((RotaryActionWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarTmpApsMainScreenEntertainmentHideentertainCondition());
                ((RotaryActionWidget)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarTmpApsMainScreenEntertainmentGreyOutEntertainCondition());
                break;
            }
            case 60165: {
                ((RotaryActionWidget)hMIViewArray[0]).setEnabled(!CarScreenFactory.evaluateCarTmpApsMainScreenFreqFGreyoutf2Condition());
                ((RotaryActionWidget)hMIViewArray[1]).setVisible(!CarScreenFactory.evaluateCarTmpApsMainScreenFreqFHidef2Condition());
                ((RotaryActionWidget)hMIViewArray[2]).setEnabled(!CarScreenFactory.evaluateCarTmpApsMainScreenVolFGreyOutF1Condition());
                ((RotaryActionWidget)hMIViewArray[3]).setVisible(!CarScreenFactory.evaluateCarTmpApsMainScreenVolFHidef1Condition());
                break;
            }
            case 60168: {
                ((RotaryActionWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateCarTmpApsMainScreenFreqRHider2Condition());
                ((RotaryActionWidget)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateCarTmpApsMainScreenFreqRGreyOutr2Condition());
                ((RotaryActionWidget)hMIViewArray[2]).setEnabled(!CarScreenFactory.evaluateCarTmpApsMainScreenVolRGreyOutr1Condition());
                ((RotaryActionWidget)hMIViewArray[3]).setVisible(!CarScreenFactory.evaluateCarTmpApsMainScreenVolRHider1Condition());
                break;
            }
            default:
        }
    }

    public void executeConditioncarTmpApsVolFScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditioncarTmpApsVolRScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (CarScreenFactory.evaluateCarNAScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionpopinAirDistributionBFSFondScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 60383: {
                ((ImageRotaryWidgetEvolution)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluatePopinAirDistributionBFSFondScreenAirDistributionD3ShowOnlyIfQ7Condition());
                ((ImageRotaryWidgetEvolution)hMIViewArray[1]).setVisible(CarScreenFactory.evaluatePopinAirDistributionBFSFondScreenAirDistributionShowItCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionpopinAirDistributionFSFondScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 60383: {
                ((ImageRotaryWidgetEvolution)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluatePopinAirDistributionFSFondScreenAirDistributionD3ShowIfQ7Condition());
                ((ImageRotaryWidgetEvolution)hMIViewArray[1]).setVisible(CarScreenFactory.evaluatePopinAirDistributionFSFondScreenAirDistributionShowItCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionpopinAirflowBFSScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 60008: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluatePopinAirflowBFSScreenTextAutoHideTextAuto2Condition());
                break;
            }
            default:
        }
    }

    public void executeConditionpopinAirflowBFSFondScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 60007: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluatePopinAirflowBFSFondScreenTextAutoHidebfs2Condition());
                break;
            }
            default:
        }
    }

    public void executeConditionpopinAirflowFSScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 60014: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluatePopinAirflowFSScreenTextAutoHideTextAutoCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionpopinAirflowFSFondScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 60013: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluatePopinAirflowFSFondScreenTextAutoHidebfsCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionpopinSeatventilationBFSScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((RotaryWidgetEvolution)hMIViewArray[0]).setVisible(CarScreenFactory.evaluatePopinSeatventilationBFSScreenSeatVentilationQ7VisibleInQ7Condition());
                ((RotaryWidgetEvolution)hMIViewArray[1]).setVisible(!CarScreenFactory.evaluatePopinSeatventilationBFSScreenSeatVentilationInvisibleInQ7Condition());
                break;
            }
            default:
        }
    }

    public void executeConditionpopinSeatventilationBFSFondScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((RotaryWidgetEvolution)hMIViewArray[0]).setVisible(CarScreenFactory.evaluatePopinSeatventilationBFSFondScreenSeatVentilationQ7VisibleInQ7Condition());
                ((RotaryWidgetEvolution)hMIViewArray[1]).setVisible(!CarScreenFactory.evaluatePopinSeatventilationBFSFondScreenSeatVentilationInvisibleInQ7Condition());
                break;
            }
            default:
        }
    }

    public void executeConditionpopinSeatventilationFSScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((RotaryWidgetEvolution)hMIViewArray[0]).setVisible(CarScreenFactory.evaluatePopinSeatventilationFSScreenSeatVentilationQ7VisibleInQ7Condition());
                ((RotaryWidgetEvolution)hMIViewArray[1]).setVisible(!CarScreenFactory.evaluatePopinSeatventilationFSScreenSeatVentilationInvisibleInQ7Condition());
                break;
            }
            default:
        }
    }

    public void executeConditionpopinSeatventilationFSFondScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((RotaryWidgetEvolution)hMIViewArray[0]).setVisible(CarScreenFactory.evaluatePopinSeatventilationFSFondScreenSeatVentilationQ7VisibleInQ7Condition());
                ((RotaryWidgetEvolution)hMIViewArray[1]).setVisible(!CarScreenFactory.evaluatePopinSeatventilationFSFondScreenSeatVentilationInvisibleInQ7Condition());
                break;
            }
            default:
        }
    }

    public void executeConditionpopinTempBFSScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 60047: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluatePopinTempBFSScreenTempHighLowHideHighLowCondition());
                ((LabelWidget)hMIViewArray[1]).setVisible(CarScreenFactory.evaluatePopinTempBFSScreenTempTextShowTemperatureCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionpopinTempBFSFondScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 60046: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluatePopinTempBFSFondScreenTempHighLowHideHighLowBFSFondCondition());
                ((LabelWidget)hMIViewArray[1]).setVisible(CarScreenFactory.evaluatePopinTempBFSFondScreenTempTextShowTemperatureBFSFondCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionpopinTempFSScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 60348: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluatePopinTempFSScreenTempHighLowHideTempHighLowCondition());
                ((LabelWidget)hMIViewArray[1]).setVisible(CarScreenFactory.evaluatePopinTempFSScreenTempTextShowTempTextCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionpopinTempFSFondScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 60049: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluatePopinTempFSFondScreenTempHighLowHideTempHighLowFSFondCondition());
                ((LabelWidget)hMIViewArray[1]).setVisible(CarScreenFactory.evaluatePopinTempFSFondScreenTempTextShowTempTextFSFondCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontmpApsRvcScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 60111: {
                ((DecoratorWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateTmpApsRvcScreenMuteSymbolVisible28Condition());
                break;
            }
            case 60167: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateTmpApsRvcScreenChoiceLabelNotAvailableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateTmpApsRvcScreenSkNWDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontmpOpsRvc2Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 60111: {
                ((DecoratorWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateTmpOpsRvc2ScreenMuteSymbolInvisible30Condition());
                break;
            }
            case 60167: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateTmpOpsRvc2ScreenChoiceLabelNotAvailable2Condition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateTmpOpsRvc2ScreenSkNWDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontmpOpsRvcLayerScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 60111: {
                ((DecoratorWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateTmpOpsRvcLayerScreenMuteSymbolInvisible31Condition());
                break;
            }
            case 60129: {
                ((DecoratorWidget)hMIViewArray[0]).setVisible(CarScreenFactory.evaluateTmpOpsRvcLayerScreenBarsFrontHideCondition());
                break;
            }
            case 60137: {
                ((ChoiceImageWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateTmpOpsRvcLayerScreenBarsRearCiHideCondition());
                ((ChoiceImageWidget)hMIViewArray[1]).setVisible(!CarScreenFactory.evaluateTmpOpsRvcLayerScreenDetectRearCiHideCondition());
                break;
            }
            case 60167: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateTmpOpsRvcLayerScreenChoiceLabelNotAvailableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateTmpOpsRvcLayerScreenSkNWDisableCondition());
                break;
            }
            case 60346: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateTmpOpsRvcLayerScreenSkSELabelHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!CarScreenFactory.evaluateTmpOpsRvcLayerScreenSkSEGreyOuteCondition());
                break;
            }
            case 60385: {
                ((ChoiceImageWidget)hMIViewArray[0]).setVisible(!CarScreenFactory.evaluateTmpOpsRvcLayerScreenBarsRearCiHideCondition());
                ((DecoratorWidget)hMIViewArray[1]).setVisible(CarScreenFactory.evaluateTmpOpsRvcLayerScreenBarsFrontHideCondition());
                ((ChoiceImageWidget)hMIViewArray[2]).setVisible(CarScreenFactory.evaluateTmpOpsRvcLayerScreenOpsCarHideifnotreadyCondition());
                ((ChoiceImageWidget)hMIViewArray[3]).setVisible(!CarScreenFactory.evaluateTmpOpsRvcLayerScreenDetectRearCiHideCondition());
                ((DecoratorWidget)hMIViewArray[4]).setVisible(CarScreenFactory.evaluateTmpOpsRvcLayerScreenDetectFrontHideCondition());
                break;
            }
            default:
        }
    }

    static {
        refWidgets = new AbstractWidget[42];
    }
}

