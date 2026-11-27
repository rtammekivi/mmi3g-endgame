/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.swdl.hmi.evolution;

import de.audi.atip.base.Framework;
import de.audi.atip.hmi.HMIService;
import de.audi.atip.hmi.model.ButtonModel;
import de.audi.atip.hmi.model.ChoiceModel;
import de.audi.atip.hmi.model.HMIModel;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.atip.hmi.view.HMIView;
import de.audi.atip.hmi.view.Screen;
import de.audi.atip.sysapp.SysConst;
import de.audi.tghu.fwhmi.HMITerminalRegistry;
import de.audi.tghu.hmi.view.ATIPFont;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.ActionWidget;
import de.audi.tghu.hmi.view.ComboBoxWidget;
import de.audi.tghu.hmi.view.FontLoader;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.LabelWidget;
import de.audi.tghu.hmi.view.MultilineLabelWidget;
import de.audi.tghu.hmi.view.ScreenWidget;
import de.audi.tghu.hmi.view.SubmenuWidget;
import de.audi.tghu.hmi.view.evolution.CommonWidgetTemplatesEvolution;
import de.audi.tghu.hmi.view.evolution.SoftKeyWidgetEvolution;
import de.audi.tghu.swdl.hmi.evolution.SWDLScreenBag1;
import de.audi.tghu.swdl.hmi.evolution.SWDLScreenBag2;
import de.audi.tghu.swdl.hmi.evolution.SWDLScreenBag3;
import de.audi.tghu.swdl.hmi.evolution.SWDLScreenBag4;
import fi.hybrid.a2dg.SolidPaint;
import java.util.NoSuchElementException;

public class SWDLScreenFactory
extends AbstractScreenFactory {
    static SolidPaint[] paints = new SolidPaint[7];
    static SolidPaint[][] paintArrays = new SolidPaint[3][];
    private static HMIService hmiService;
    private static final int SIZE = 84;
    public static AbstractWidget[] refWidgets;
    private static final int MODULE_ID = 17;
    private static SWDLScreenFactory screenFactory;

    private static SolidPaint getPaint(int n) {
        if (paints[n] != null) {
            return paints[n];
        }
        switch (n) {
            case 0: {
                SWDLScreenFactory.paints[0] = new SolidPaint(-16777216);
                break;
            }
            case 1: {
                SWDLScreenFactory.paints[1] = new SolidPaint(-65536);
                break;
            }
            case 2: {
                SWDLScreenFactory.paints[2] = new SolidPaint(-8355712);
                break;
            }
            case 3: {
                SWDLScreenFactory.paints[3] = new SolidPaint(-1);
                break;
            }
            case 4: {
                SWDLScreenFactory.paints[4] = new SolidPaint(-6068120);
                break;
            }
            case 5: {
                SWDLScreenFactory.paints[5] = new SolidPaint(-11513776);
                break;
            }
            case 6: {
                SWDLScreenFactory.paints[6] = new SolidPaint(-15532544);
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
                SWDLScreenFactory.paintArrays[0] = new SolidPaint[]{SWDLScreenFactory.getPaint(0), SWDLScreenFactory.getPaint(1), SWDLScreenFactory.getPaint(2), SWDLScreenFactory.getPaint(3)};
                break;
            }
            case 1: {
                SWDLScreenFactory.paintArrays[1] = new SolidPaint[]{SWDLScreenFactory.getPaint(0), SWDLScreenFactory.getPaint(4), SWDLScreenFactory.getPaint(5), SWDLScreenFactory.getPaint(1)};
                break;
            }
            case 2: {
                SWDLScreenFactory.paintArrays[2] = new SolidPaint[]{SWDLScreenFactory.getPaint(0), SWDLScreenFactory.getPaint(1), SWDLScreenFactory.getPaint(2), SWDLScreenFactory.getPaint(3), SWDLScreenFactory.getPaint(0), SWDLScreenFactory.getPaint(6), SWDLScreenFactory.getPaint(2), SWDLScreenFactory.getPaint(3)};
                break;
            }
            default: {
                Framework.getLogChannel("ScreenFactory").log(10000, "Invalid paint array id " + n + ".");
            }
        }
        return paintArrays[n];
    }

    private SWDLScreenFactory() {
        super(17, 84);
    }

    public static SWDLScreenFactory getInstance() {
        if (screenFactory == null) {
            screenFactory = new SWDLScreenFactory();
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
        return "HMISWDLEvolution";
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
            case 170001: {
                return SWDLScreenBag1.swdlWaitForReg(this);
            }
            case 170002: {
                return SWDLScreenBag1.swdlSelectMedium(this);
            }
            case 170003: {
                return SWDLScreenBag1.swdlReadReleaseInfo(this);
            }
            case 170004: {
                return SWDLScreenBag1.swdlErrRelease(this);
            }
            case 170005: {
                return SWDLScreenBag1.swdlReadMetaInfo(this);
            }
            case 170006: {
                return SWDLScreenBag1.swdlErrMeta(this);
            }
            case 170007: {
                return SWDLScreenBag1.swdlSelectRelease(this);
            }
            case 170008: {
                return SWDLScreenBag1.swdlSelectUpdate(this);
            }
            case 170009: {
                return SWDLScreenBag1.swdlSelectComp(this);
            }
            case 170010: {
                return SWDLScreenBag1.swdlSelectModule(this);
            }
            case 170011: {
                return SWDLScreenBag1.swdlSelectLang(this);
            }
            case 170012: {
                return SWDLScreenBag1.swdlSelectAppBl(this);
            }
            case 170013: {
                return SWDLScreenBag1.swdlProgress(this);
            }
            case 170014: {
                return SWDLScreenBag1.swdlReboot(this);
            }
            case 170015: {
                return SWDLScreenBag1.swdlStartAbortDownload(this);
            }
            case 170016: {
                return SWDLScreenBag1.swdlListIncompDev(this);
            }
            case 170017: {
                return SWDLScreenBag1.swdlDlDetails(this);
            }
            case 170018: {
                return SWDLScreenBag1.swdlInconsistentUpdate(this);
            }
            case 170019: {
                return SWDLScreenBag1.swdlSummary(this);
            }
            case 170020: {
                return SWDLScreenBag1.swdlSummaryMod(this);
            }
            case 170021: {
                return SWDLScreenBag1.swdlSummaryModDetail(this);
            }
            case 170022: {
                return SWDLScreenBag2.swdlSummaryModText(this);
            }
            case 170023: {
                return SWDLScreenBag2.swdlRestartApplication(this);
            }
            case 170024: {
                return SWDLScreenBag2.swdlWaitForLostDevices(this);
            }
            case 170025: {
                return SWDLScreenBag2.swdlReadMetaProgress(this);
            }
            case 170026: {
                return SWDLScreenBag2.swdlSummaryChanged(this);
            }
            case 170027: {
                return SWDLScreenBag2.swdlStartVersionUpload(this);
            }
            case 170028: {
                return SWDLScreenBag2.swdlVersionUploadResult(this);
            }
            case 170029: {
                return SWDLScreenBag2.swdlIpEdit(this);
            }
            case 170030: {
                return SWDLScreenBag2.swdlLogOverview(this);
            }
            case 170031: {
                return SWDLScreenBag2.swdlLogGeneral(this);
            }
            case 170032: {
                return SWDLScreenBag2.swdlLogUnusualEvents(this);
            }
            case 170033: {
                return SWDLScreenBag2.swdlLogDownloads(this);
            }
            case 170034: {
                return SWDLScreenBag2.swdlLogPreSelectComp(this);
            }
            case 170035: {
                return SWDLScreenBag2.swdlLogPreSelectModule(this);
            }
            case 170036: {
                return SWDLScreenBag2.swdlLogPreSelectAppBl(this);
            }
            case 170037: {
                return SWDLScreenBag2.swdlUnusualEventsDetails(this);
            }
            case 170038: {
                return SWDLScreenBag2.swdlSummaryFileDetails(this);
            }
            case 170039: {
                return SWDLScreenBag2.swdlLogPostSelectAppBl(this);
            }
            case 170040: {
                return SWDLScreenBag2.swdlLogPostSelectModule(this);
            }
            case 170041: {
                return SWDLScreenBag2.swdlLogDeviceErrors(this);
            }
            case 170042: {
                return SWDLScreenBag2.swdlPopup(this);
            }
            case 170043: {
                return SWDLScreenBag3.swdlSummaryDeviceErrors(this);
            }
            case 170044: {
                return SWDLScreenBag3.swdlModeMain(this);
            }
            case 170045: {
                return SWDLScreenBag3.swdlModeSystemMain(this);
            }
            case 170046: {
                return SWDLScreenBag3.swdlModeMostConfig(this);
            }
            case 170047: {
                return SWDLScreenBag3.swdlModeApplConfig(this);
            }
            case 170048: {
                return SWDLScreenBag3.swdlWidgetTools(this);
            }
            case 170049: {
                return SWDLScreenBag3.swdlModeApplConfigSwConfig(this);
            }
            case 170050: {
                return SWDLScreenBag3.swdlModeApplConfigAuthor(this);
            }
            case 170051: {
                return SWDLScreenBag3.swdlModeApplConfigBundles(this);
            }
            case 170052: {
                return SWDLScreenBag3.swdlModeMostConfigDevice(this);
            }
            case 170053: {
                return SWDLScreenBag3.swdlModeOnOffDetail(this);
            }
            case 170054: {
                return SWDLScreenBag3.swdlModeMostDetail(this);
            }
            case 170055: {
                return SWDLScreenBag3.swdlModeMostDetailFblocks(this);
            }
            case 170056: {
                return SWDLScreenBag3.swdlSettingsMain(this);
            }
            case 170057: {
                return SWDLScreenBag3.swdlSettingsChooseMedia(this);
            }
            case 170058: {
                return SWDLScreenBag3.swdlSettingsProgressIndication(this);
            }
            case 170059: {
                return SWDLScreenBag3.swdlSettingsImportResult(this);
            }
            case 170060: {
                return SWDLScreenBag3.abbreviation(this);
            }
            case 170061: {
                return SWDLScreenBag3.animationSettings(this);
            }
            case 170062: {
                return SWDLScreenBag3.animationCombo2Cols(this);
            }
            case 170063: {
                return SWDLScreenBag3.animationCombo3Cols(this);
            }
            case 170064: {
                return SWDLScreenBag4.animationCombo4Cols(this);
            }
            case 170065: {
                return SWDLScreenBag4.animationCombo5Cols(this);
            }
            case 170066: {
                return SWDLScreenBag4.animationCombo6Cols(this);
            }
            case 170067: {
                return SWDLScreenBag4.testImage(this);
            }
            case 170068: {
                return SWDLScreenBag4.textViewer(this);
            }
            case 170070: {
                return SWDLScreenBag4.tempSystemDecryptActivateProgress(this);
            }
            case 170071: {
                return SWDLScreenBag4.tempSystemDecryptMain(this);
            }
            case 170072: {
                return SWDLScreenBag4.tempSystemDecryptActivateOk(this);
            }
            case 170073: {
                return SWDLScreenBag4.tempSystemDecryptSpell(this);
            }
            case 170074: {
                return SWDLScreenBag4.tempSystemDecryptSpellErr(this);
            }
            case 170075: {
                return SWDLScreenBag4.swdlModeParam(this);
            }
            case 170076: {
                return SWDLScreenBag4.engModeIrcMain(this);
            }
            case 170077: {
                return SWDLScreenBag4.engModeIIrcTrigger(this);
            }
            case 170078: {
                return SWDLScreenBag4.engModeIIrcInit(this);
            }
            case 170079: {
                return SWDLScreenBag4.engModeIIrcSave(this);
            }
            case 170080: {
                return SWDLScreenBag4.engModeIIrcInitConfirm(this);
            }
            case 170081: {
                return SWDLScreenBag4.engModeIIrcSaveConfirm(this);
            }
            case 170082: {
                return SWDLScreenBag4.swdlInterruptSingle(this);
            }
            case 170083: {
                return SWDLScreenBag4.swdlModeDeveloperMenu(this);
            }
        }
        return this.createDefaultScreen(n);
    }

    public static AbstractWidget getRefWidget(int n) {
        if (refWidgets[n] != null) {
            return refWidgets[n];
        }
        SoftKeyWidgetEvolution softKeyWidgetEvolution = null;
        switch (n) {
            case 0: {
                LabelWidget labelWidget = CommonWidgetTemplatesEvolution.createEvolutionSKSELabel(177273, SWDLScreenFactory.getPaintArray(1));
                labelWidget.setEnabled(false);
                SoftKeyWidgetEvolution softKeyWidgetEvolution2 = CommonWidgetTemplatesEvolution.createEvolutionSKSE(new int[]{-1, 8166, 8167, -1, 8168, -1, 8169, 8029, -1, 8170});
                softKeyWidgetEvolution2.add(labelWidget);
                softKeyWidgetEvolution = softKeyWidgetEvolution2;
                break;
            }
            case 1: {
                LabelWidget labelWidget = CommonWidgetTemplatesEvolution.createEvolutionSKSWLabel(177276, SWDLScreenFactory.getPaintArray(1));
                labelWidget.setEnabled(false);
                SoftKeyWidgetEvolution softKeyWidgetEvolution3 = CommonWidgetTemplatesEvolution.createEvolutionSKSW(new int[]{-1, 8156, 8157, -1, 8158, -1, 8159, 8023, -1, 8160});
                softKeyWidgetEvolution3.add(labelWidget);
                softKeyWidgetEvolution = softKeyWidgetEvolution3;
                break;
            }
            case 2: {
                SoftKeyWidgetEvolution softKeyWidgetEvolution4 = CommonWidgetTemplatesEvolution.createEvolutionSKSE(new int[]{-1, 8166, 8167, -1, 8168, -1, 8169, 8029, -1, 8170});
                softKeyWidgetEvolution4.setEnabled(false);
                softKeyWidgetEvolution = softKeyWidgetEvolution4;
                break;
            }
            default: {
                Framework.getLogChannel("ScreenFactory").log(10000, "Invalid reference widget id " + n + ".");
            }
        }
        SWDLScreenFactory.refWidgets[n] = softKeyWidgetEvolution;
        return softKeyWidgetEvolution;
    }

    private static boolean evaluateAnimationSettingsScreenMaxStep6Visible2Condition() {
        try {
            return ((ChoiceModel)SWDLScreenFactory.getModel(170036)).getValue() == 5;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateAnimationSettingsScreenMaxStep4Ausblenden9Condition() {
        try {
            return ((ChoiceModel)SWDLScreenFactory.getModel(170036)).getValue() == 3;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateAnimationSettingsScreenMaxStep3Ausblenden8Condition() {
        try {
            return ((ChoiceModel)SWDLScreenFactory.getModel(170036)).getValue() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateAnimationSettingsScreenMaxStep2Ausblenden6Condition() {
        try {
            return ((ChoiceModel)SWDLScreenFactory.getModel(170036)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateAnimationSettingsScreenMaxStep1Ausblenden4Condition() {
        try {
            return ((ChoiceModel)SWDLScreenFactory.getModel(170036)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateAnimationSettingsScreenMinStep6Ausblenden2Condition() {
        try {
            return ((ChoiceModel)SWDLScreenFactory.getModel(170036)).getValue() == 5;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateAnimationSettingsScreenMinStep4Ausblenden7Condition() {
        try {
            return ((ChoiceModel)SWDLScreenFactory.getModel(170036)).getValue() == 3;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateAnimationSettingsScreenMinStep3Ausblenden5Condition() {
        try {
            return ((ChoiceModel)SWDLScreenFactory.getModel(170036)).getValue() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateAnimationSettingsScreenMinStep2Ausblenden3Condition() {
        try {
            return ((ChoiceModel)SWDLScreenFactory.getModel(170036)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateAnimationSettingsScreenMinStep1AusblendenCondition() {
        try {
            return ((ChoiceModel)SWDLScreenFactory.getModel(170036)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateAnimationSettingsScreenFactorVisible14Condition() {
        try {
            return ((ChoiceModel)SWDLScreenFactory.getModel(170036)).getValue() == 4;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateAnimationSettingsScreenMaxDuration6Visible22Condition() {
        try {
            return ((ChoiceModel)SWDLScreenFactory.getModel(170036)).getValue() == 5;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateAnimationSettingsScreenMaxDuration5Visible21Condition() {
        try {
            return ((ChoiceModel)SWDLScreenFactory.getModel(170036)).getValue() == 4;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateAnimationSettingsScreenMaxDuration4Visible20Condition() {
        try {
            return ((ChoiceModel)SWDLScreenFactory.getModel(170036)).getValue() == 3;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateAnimationSettingsScreenMaxDuration3Visible19Condition() {
        try {
            return ((ChoiceModel)SWDLScreenFactory.getModel(170036)).getValue() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateAnimationSettingsScreenMaxDuration2Visible18Condition() {
        try {
            return ((ChoiceModel)SWDLScreenFactory.getModel(170036)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateAnimationSettingsScreenMaxDurationVisible11Condition() {
        try {
            return ((ChoiceModel)SWDLScreenFactory.getModel(170036)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateAnimationSettingsScreenMinDuration6Visible17Condition() {
        try {
            return ((ChoiceModel)SWDLScreenFactory.getModel(170036)).getValue() == 5;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateAnimationSettingsScreenMinDuration5Visible13Condition() {
        try {
            return ((ChoiceModel)SWDLScreenFactory.getModel(170036)).getValue() == 4;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateAnimationSettingsScreenMinDuration4Visible12Condition() {
        try {
            return ((ChoiceModel)SWDLScreenFactory.getModel(170036)).getValue() == 3;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateAnimationSettingsScreenMinDuration3Visible10Condition() {
        try {
            return ((ChoiceModel)SWDLScreenFactory.getModel(170036)).getValue() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateAnimationSettingsScreenMinDuration2Visible7Condition() {
        try {
            return ((ChoiceModel)SWDLScreenFactory.getModel(170036)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateAnimationSettingsScreenMinDurationVisible8Condition() {
        try {
            return ((ChoiceModel)SWDLScreenFactory.getModel(170036)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateSwdlModeApplConfigScreenDeveloperMenuHideCondition() {
        try {
            return ((ChoiceModel)SWDLScreenFactory.getModel(170171)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateSwdlModeMainScreenSkNWLabelHideforBasicCondition() {
        try {
            return SysConst.getSysConst(28) == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateSwdlModeMainScreenSkNWDisableForBasicAndIfAdrExportInProgressCondition() {
        try {
            return SysConst.getSysConst(28) == 2 || ((ChoiceModel)SWDLScreenFactory.getModel(70211)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateSwdlModeMainScreenSkSEDisableifcustUpdateinprogressCondition() {
        try {
            return ((ChoiceModel)SWDLScreenFactory.getModel(67)).getValue() > 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateSwdlPopupScreenCalcelDlVisible23Condition() {
        try {
            return ((ChoiceModel)SWDLScreenFactory.getModel(170092)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateSwdlPopupScreenContinueDlVisible26Condition() {
        try {
            return ((ChoiceModel)SWDLScreenFactory.getModel(170094)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateSwdlPopupScreenInterruptDlHide3newCondition() {
        try {
            return ((ChoiceModel)SWDLScreenFactory.getModel(170097)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateSwdlPopupScreenOkButtonVisible27Condition() {
        try {
            return ((ChoiceModel)SWDLScreenFactory.getModel(170099)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateSwdlPopupScreenRetryDlHide102Condition() {
        try {
            return ((ChoiceModel)SWDLScreenFactory.getModel(170101)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateSwdlPopupScreenSkipDlHide299Condition() {
        try {
            return ((ChoiceModel)SWDLScreenFactory.getModel(170103)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateSwdlSelectAppBlScreenMessageHide87Condition() {
        try {
            return ((ChoiceModel)SWDLScreenFactory.getModel(170090)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateSwdlSelectCompScreenStartDownloadEnableStartDownloadCondition() {
        try {
            return ((ButtonModel)SWDLScreenFactory.getModel(170057)).getStatus() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateSwdlSelectUpdateScreenUserDefinedGreyout7Condition() {
        try {
            return ((ChoiceModel)SWDLScreenFactory.getModel(170146)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateSwdlSettingsImportResultScreenExportFailExportFailCondition() {
        try {
            return ((ChoiceModel)SWDLScreenFactory.getModel(170127)).getValue() == 3;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateSwdlSettingsImportResultScreenImportFailImportfailCondition() {
        try {
            return ((ChoiceModel)SWDLScreenFactory.getModel(170127)).getValue() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateSwdlSettingsImportResultScreenExportSuccessExportsuccessCondition() {
        try {
            return ((ChoiceModel)SWDLScreenFactory.getModel(170127)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateSwdlSettingsImportResultScreenImportSuccessImportsuccessCondition() {
        try {
            return ((ChoiceModel)SWDLScreenFactory.getModel(170127)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateSwdlSettingsMainScreenAnImportImport2Condition() {
        try {
            return ((ChoiceModel)SWDLScreenFactory.getModel(170126)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateSwdlSettingsMainScreenNoImportImportCondition() {
        try {
            return ((ChoiceModel)SWDLScreenFactory.getModel(170126)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateSwdlSummaryScreenRetryGreyout9Condition() {
        try {
            return ((ChoiceModel)SWDLScreenFactory.getModel(170138)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTempSystemDecryptActivateOkScreenInfoTextErrorValue2Condition() {
        try {
            return ((ChoiceModel)SWDLScreenFactory.getModel(170127)).getValue() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTempSystemDecryptActivateOkScreenInfoTextValue0Condition() {
        try {
            return ((ChoiceModel)SWDLScreenFactory.getModel(170127)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    public void executeCondition(int n, int n2, HMIView[] hMIViewArray) {
        switch (n2) {
            case 170061: {
                this.executeConditionanimationSettingsScreen(n, hMIViewArray);
                break;
            }
            case 170047: {
                this.executeConditionswdlModeApplConfigScreen(n, hMIViewArray);
                break;
            }
            case 170044: {
                this.executeConditionswdlModeMainScreen(n, hMIViewArray);
                break;
            }
            case 170042: {
                this.executeConditionswdlPopupScreen(n, hMIViewArray);
                break;
            }
            case 170012: {
                this.executeConditionswdlSelectAppBlScreen(n, hMIViewArray);
                break;
            }
            case 170009: {
                this.executeConditionswdlSelectCompScreen(n, hMIViewArray);
                break;
            }
            case 170008: {
                this.executeConditionswdlSelectUpdateScreen(n, hMIViewArray);
                break;
            }
            case 170059: {
                this.executeConditionswdlSettingsImportResultScreen(n, hMIViewArray);
                break;
            }
            case 170056: {
                this.executeConditionswdlSettingsMainScreen(n, hMIViewArray);
                break;
            }
            case 170019: {
                this.executeConditionswdlSummaryScreen(n, hMIViewArray);
                break;
            }
            case 170072: {
                this.executeConditiontempSystemDecryptActivateOkScreen(n, hMIViewArray);
                break;
            }
            default:
        }
    }

    public void executeConditionanimationSettingsScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 170036: {
                ((ComboBoxWidget)hMIViewArray[0]).setVisible(SWDLScreenFactory.evaluateAnimationSettingsScreenMaxStep6Visible2Condition());
                ((ComboBoxWidget)hMIViewArray[1]).setVisible(SWDLScreenFactory.evaluateAnimationSettingsScreenMaxStep4Ausblenden9Condition());
                ((ComboBoxWidget)hMIViewArray[2]).setVisible(SWDLScreenFactory.evaluateAnimationSettingsScreenMaxStep3Ausblenden8Condition());
                ((ComboBoxWidget)hMIViewArray[3]).setVisible(SWDLScreenFactory.evaluateAnimationSettingsScreenMaxStep2Ausblenden6Condition());
                ((ComboBoxWidget)hMIViewArray[4]).setVisible(SWDLScreenFactory.evaluateAnimationSettingsScreenMaxStep1Ausblenden4Condition());
                ((ComboBoxWidget)hMIViewArray[5]).setVisible(SWDLScreenFactory.evaluateAnimationSettingsScreenMinStep6Ausblenden2Condition());
                ((ComboBoxWidget)hMIViewArray[6]).setVisible(SWDLScreenFactory.evaluateAnimationSettingsScreenMinStep4Ausblenden7Condition());
                ((ComboBoxWidget)hMIViewArray[7]).setVisible(SWDLScreenFactory.evaluateAnimationSettingsScreenMinStep3Ausblenden5Condition());
                ((ComboBoxWidget)hMIViewArray[8]).setVisible(SWDLScreenFactory.evaluateAnimationSettingsScreenMinStep2Ausblenden3Condition());
                ((ComboBoxWidget)hMIViewArray[9]).setVisible(SWDLScreenFactory.evaluateAnimationSettingsScreenMinStep1AusblendenCondition());
                ((ComboBoxWidget)hMIViewArray[10]).setVisible(!SWDLScreenFactory.evaluateAnimationSettingsScreenFactorVisible14Condition());
                ((ComboBoxWidget)hMIViewArray[11]).setVisible(SWDLScreenFactory.evaluateAnimationSettingsScreenMaxDuration6Visible22Condition());
                ((ComboBoxWidget)hMIViewArray[12]).setVisible(SWDLScreenFactory.evaluateAnimationSettingsScreenMaxDuration5Visible21Condition());
                ((ComboBoxWidget)hMIViewArray[13]).setVisible(SWDLScreenFactory.evaluateAnimationSettingsScreenMaxDuration4Visible20Condition());
                ((ComboBoxWidget)hMIViewArray[14]).setVisible(SWDLScreenFactory.evaluateAnimationSettingsScreenMaxDuration3Visible19Condition());
                ((ComboBoxWidget)hMIViewArray[15]).setVisible(SWDLScreenFactory.evaluateAnimationSettingsScreenMaxDuration2Visible18Condition());
                ((ComboBoxWidget)hMIViewArray[16]).setVisible(SWDLScreenFactory.evaluateAnimationSettingsScreenMaxDurationVisible11Condition());
                ((ComboBoxWidget)hMIViewArray[17]).setVisible(SWDLScreenFactory.evaluateAnimationSettingsScreenMinDuration6Visible17Condition());
                ((ComboBoxWidget)hMIViewArray[18]).setVisible(SWDLScreenFactory.evaluateAnimationSettingsScreenMinDuration5Visible13Condition());
                ((ComboBoxWidget)hMIViewArray[19]).setVisible(SWDLScreenFactory.evaluateAnimationSettingsScreenMinDuration4Visible12Condition());
                ((ComboBoxWidget)hMIViewArray[20]).setVisible(SWDLScreenFactory.evaluateAnimationSettingsScreenMinDuration3Visible10Condition());
                ((ComboBoxWidget)hMIViewArray[21]).setVisible(SWDLScreenFactory.evaluateAnimationSettingsScreenMinDuration2Visible7Condition());
                ((ComboBoxWidget)hMIViewArray[22]).setVisible(SWDLScreenFactory.evaluateAnimationSettingsScreenMinDurationVisible8Condition());
                break;
            }
            default:
        }
    }

    public void executeConditionswdlModeApplConfigScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 170171: {
                ((SubmenuWidget)hMIViewArray[0]).setVisible(!SWDLScreenFactory.evaluateSwdlModeApplConfigScreenDeveloperMenuHideCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionswdlModeMainScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SWDLScreenFactory.evaluateSwdlModeMainScreenSkNWLabelHideforBasicCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!SWDLScreenFactory.evaluateSwdlModeMainScreenSkNWDisableForBasicAndIfAdrExportInProgressCondition());
                break;
            }
            case 67: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!SWDLScreenFactory.evaluateSwdlModeMainScreenSkSEDisableifcustUpdateinprogressCondition());
                break;
            }
            case 70211: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!SWDLScreenFactory.evaluateSwdlModeMainScreenSkNWDisableForBasicAndIfAdrExportInProgressCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionswdlPopupScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 170092: {
                ((ActionWidget)hMIViewArray[0]).setVisible(!SWDLScreenFactory.evaluateSwdlPopupScreenCalcelDlVisible23Condition());
                break;
            }
            case 170094: {
                ((ActionWidget)hMIViewArray[0]).setVisible(!SWDLScreenFactory.evaluateSwdlPopupScreenContinueDlVisible26Condition());
                break;
            }
            case 170097: {
                ((ActionWidget)hMIViewArray[0]).setVisible(!SWDLScreenFactory.evaluateSwdlPopupScreenInterruptDlHide3newCondition());
                break;
            }
            case 170099: {
                ((ActionWidget)hMIViewArray[0]).setVisible(!SWDLScreenFactory.evaluateSwdlPopupScreenOkButtonVisible27Condition());
                break;
            }
            case 170101: {
                ((ActionWidget)hMIViewArray[0]).setVisible(!SWDLScreenFactory.evaluateSwdlPopupScreenRetryDlHide102Condition());
                break;
            }
            case 170103: {
                ((ActionWidget)hMIViewArray[0]).setVisible(!SWDLScreenFactory.evaluateSwdlPopupScreenSkipDlHide299Condition());
                break;
            }
            default:
        }
    }

    public void executeConditionswdlSelectAppBlScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 170090: {
                ((MultilineLabelWidget)hMIViewArray[0]).setVisible(!SWDLScreenFactory.evaluateSwdlSelectAppBlScreenMessageHide87Condition());
                break;
            }
            default:
        }
    }

    public void executeConditionswdlSelectCompScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 170057: {
                ((ActionWidget)hMIViewArray[0]).setEnabled(SWDLScreenFactory.evaluateSwdlSelectCompScreenStartDownloadEnableStartDownloadCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionswdlSelectUpdateScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 170146: {
                ((ActionWidget)hMIViewArray[0]).setEnabled(!SWDLScreenFactory.evaluateSwdlSelectUpdateScreenUserDefinedGreyout7Condition());
                break;
            }
            default:
        }
    }

    public void executeConditionswdlSettingsImportResultScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 170127: {
                ((MultilineLabelWidget)hMIViewArray[0]).setVisible(SWDLScreenFactory.evaluateSwdlSettingsImportResultScreenExportFailExportFailCondition());
                ((MultilineLabelWidget)hMIViewArray[1]).setVisible(SWDLScreenFactory.evaluateSwdlSettingsImportResultScreenImportFailImportfailCondition());
                ((MultilineLabelWidget)hMIViewArray[2]).setVisible(SWDLScreenFactory.evaluateSwdlSettingsImportResultScreenExportSuccessExportsuccessCondition());
                ((MultilineLabelWidget)hMIViewArray[3]).setVisible(SWDLScreenFactory.evaluateSwdlSettingsImportResultScreenImportSuccessImportsuccessCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionswdlSettingsMainScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 170126: {
                ((MultilineLabelWidget)hMIViewArray[0]).setVisible(SWDLScreenFactory.evaluateSwdlSettingsMainScreenAnImportImport2Condition());
                ((MultilineLabelWidget)hMIViewArray[1]).setVisible(SWDLScreenFactory.evaluateSwdlSettingsMainScreenNoImportImportCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionswdlSummaryScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 170138: {
                ((ActionWidget)hMIViewArray[0]).setEnabled(!SWDLScreenFactory.evaluateSwdlSummaryScreenRetryGreyout9Condition());
                break;
            }
            default:
        }
    }

    public void executeConditiontempSystemDecryptActivateOkScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 170127: {
                ((MultilineLabelWidget)hMIViewArray[0]).setVisible(SWDLScreenFactory.evaluateTempSystemDecryptActivateOkScreenInfoTextErrorValue2Condition());
                ((MultilineLabelWidget)hMIViewArray[1]).setVisible(SWDLScreenFactory.evaluateTempSystemDecryptActivateOkScreenInfoTextValue0Condition());
                break;
            }
            default:
        }
    }

    static {
        refWidgets = new AbstractWidget[3];
    }
}

