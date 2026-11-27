/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.phone.hmi.evolution;

import de.audi.atip.base.Framework;
import de.audi.atip.hmi.HMIService;
import de.audi.atip.hmi.model.BufferedListModel;
import de.audi.atip.hmi.model.ChoiceModel;
import de.audi.atip.hmi.model.HMIModel;
import de.audi.atip.hmi.model.LabelModel;
import de.audi.atip.hmi.model.ListModel;
import de.audi.atip.hmi.model.RangeModel;
import de.audi.atip.hmi.model.SpellerModel;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.atip.hmi.view.HMIView;
import de.audi.atip.hmi.view.Screen;
import de.audi.atip.sysapp.SysConst;
import de.audi.tghu.fwhmi.HMITerminalRegistry;
import de.audi.tghu.hmi.view.ATIPFont;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.ActionChoiceLabelWidget;
import de.audi.tghu.hmi.view.ActionWidget;
import de.audi.tghu.hmi.view.CheckBoxWidget;
import de.audi.tghu.hmi.view.ChoiceImageCellWidget;
import de.audi.tghu.hmi.view.ChoiceLabelCellWidget;
import de.audi.tghu.hmi.view.ChoiceLabelWidget;
import de.audi.tghu.hmi.view.ClockCellWidget;
import de.audi.tghu.hmi.view.ComboBoxWidget;
import de.audi.tghu.hmi.view.ContainerCellWidget;
import de.audi.tghu.hmi.view.DecoratorWidget;
import de.audi.tghu.hmi.view.FontLoader;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.ImageCellWidget;
import de.audi.tghu.hmi.view.LabelCellWidget;
import de.audi.tghu.hmi.view.LabelWidget;
import de.audi.tghu.hmi.view.MenuWidgetInfiniteSDS;
import de.audi.tghu.hmi.view.MenuWidgetSDS;
import de.audi.tghu.hmi.view.MultilineLabelWidget;
import de.audi.tghu.hmi.view.ScreenWidget;
import de.audi.tghu.hmi.view.SubmenuWidget;
import de.audi.tghu.hmi.view.TemperatureCellWidget;
import de.audi.tghu.hmi.view.evolution.CommonWidgetTemplatesEvolution;
import de.audi.tghu.hmi.view.evolution.ProgressWidgetEvolution;
import de.audi.tghu.hmi.view.evolution.RotaryWidgetEvolution;
import de.audi.tghu.hmi.view.evolution.SoftKeyWidgetEvolution;
import de.audi.tghu.hmi.view.evolution.SpellerRendererEuropeEvolution;
import de.audi.tghu.hmi.view.evolution.StatusBarWidgetEvolution;
import de.audi.tghu.hmi.view.evolution.TextfieldWidgetEvolution;
import de.audi.tghu.phone.hmi.evolution.FontFactory;
import de.audi.tghu.phone.hmi.evolution.PhoneScreenBag1;
import de.audi.tghu.phone.hmi.evolution.PhoneScreenBag10;
import de.audi.tghu.phone.hmi.evolution.PhoneScreenBag11;
import de.audi.tghu.phone.hmi.evolution.PhoneScreenBag12;
import de.audi.tghu.phone.hmi.evolution.PhoneScreenBag2;
import de.audi.tghu.phone.hmi.evolution.PhoneScreenBag3;
import de.audi.tghu.phone.hmi.evolution.PhoneScreenBag4;
import de.audi.tghu.phone.hmi.evolution.PhoneScreenBag5;
import de.audi.tghu.phone.hmi.evolution.PhoneScreenBag6;
import de.audi.tghu.phone.hmi.evolution.PhoneScreenBag7;
import de.audi.tghu.phone.hmi.evolution.PhoneScreenBag8;
import de.audi.tghu.phone.hmi.evolution.PhoneScreenBag9;
import fi.hybrid.a2dg.SolidPaint;
import java.util.NoSuchElementException;

public class PhoneScreenFactory
extends AbstractScreenFactory {
    static SolidPaint[] paints = new SolidPaint[7];
    static SolidPaint[][] paintArrays = new SolidPaint[7][];
    private static HMIService hmiService;
    private static final int SIZE = 311;
    public static AbstractWidget[] refWidgets;
    private static final int MODULE_ID = 3;
    private static PhoneScreenFactory screenFactory;

    private static SolidPaint getPaint(int n) {
        if (paints[n] != null) {
            return paints[n];
        }
        switch (n) {
            case 0: {
                PhoneScreenFactory.paints[0] = new SolidPaint(-16777216);
                break;
            }
            case 1: {
                PhoneScreenFactory.paints[1] = new SolidPaint(-15532544);
                break;
            }
            case 2: {
                PhoneScreenFactory.paints[2] = new SolidPaint(-8355712);
                break;
            }
            case 3: {
                PhoneScreenFactory.paints[3] = new SolidPaint(-1);
                break;
            }
            case 4: {
                PhoneScreenFactory.paints[4] = new SolidPaint(-9006489);
                break;
            }
            case 5: {
                PhoneScreenFactory.paints[5] = new SolidPaint(-11513776);
                break;
            }
            case 6: {
                PhoneScreenFactory.paints[6] = new SolidPaint(-16711936);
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
                PhoneScreenFactory.paintArrays[0] = new SolidPaint[]{PhoneScreenFactory.getPaint(0), PhoneScreenFactory.getPaint(1), PhoneScreenFactory.getPaint(2), PhoneScreenFactory.getPaint(3)};
                break;
            }
            case 1: {
                PhoneScreenFactory.paintArrays[1] = new SolidPaint[]{PhoneScreenFactory.getPaint(0), PhoneScreenFactory.getPaint(4), PhoneScreenFactory.getPaint(5), PhoneScreenFactory.getPaint(6)};
                break;
            }
            case 2: {
                PhoneScreenFactory.paintArrays[2] = new SolidPaint[]{PhoneScreenFactory.getPaint(0), PhoneScreenFactory.getPaint(4), PhoneScreenFactory.getPaint(2), PhoneScreenFactory.getPaint(3)};
                break;
            }
            case 3: {
                PhoneScreenFactory.paintArrays[3] = new SolidPaint[]{PhoneScreenFactory.getPaint(0), PhoneScreenFactory.getPaint(0), PhoneScreenFactory.getPaint(2), PhoneScreenFactory.getPaint(3)};
                break;
            }
            case 4: {
                PhoneScreenFactory.paintArrays[4] = new SolidPaint[]{PhoneScreenFactory.getPaint(0), PhoneScreenFactory.getPaint(3), PhoneScreenFactory.getPaint(2), PhoneScreenFactory.getPaint(3)};
                break;
            }
            case 5: {
                PhoneScreenFactory.paintArrays[5] = new SolidPaint[]{PhoneScreenFactory.getPaint(0), PhoneScreenFactory.getPaint(6), PhoneScreenFactory.getPaint(2), PhoneScreenFactory.getPaint(3)};
                break;
            }
            case 6: {
                PhoneScreenFactory.paintArrays[6] = new SolidPaint[]{PhoneScreenFactory.getPaint(0), PhoneScreenFactory.getPaint(4), PhoneScreenFactory.getPaint(4), PhoneScreenFactory.getPaint(4)};
                break;
            }
            default: {
                Framework.getLogChannel("ScreenFactory").log(10000, "Invalid paint array id " + n + ".");
            }
        }
        return paintArrays[n];
    }

    private PhoneScreenFactory() {
        super(3, 311);
    }

    public static PhoneScreenFactory getInstance() {
        if (screenFactory == null) {
            screenFactory = new PhoneScreenFactory();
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
        return "HMIPhoneEvolution";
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
            case 30001: {
                return PhoneScreenBag1.telMemMain(this);
            }
            case 30002: {
                return PhoneScreenBag1.telInitWait(this);
            }
            case 30003: {
                return PhoneScreenBag1.telPinWrong(this);
            }
            case 30004: {
                return PhoneScreenBag1.telPinBlocked(this);
            }
            case 30005: {
                return PhoneScreenBag1.telDisconnectSingle(this);
            }
            case 30006: {
                return PhoneScreenBag1.telConnectedSingle(this);
            }
            case 30007: {
                return PhoneScreenBag1.telDialingSingle(this);
            }
            case 30008: {
                return PhoneScreenBag1.telPinEdit(this);
            }
            case 30009: {
                return PhoneScreenBag1.telNumberEditSingle(this);
            }
            case 30010: {
                return PhoneScreenBag1.telNoConnectionMsg(this);
            }
            case 30011: {
                return PhoneScreenBag1.telMemAdrList(this);
            }
            case 30012: {
                return PhoneScreenBag1.telPukEdit(this);
            }
            case 30013: {
                return PhoneScreenBag1.telPukWrong(this);
            }
            case 30014: {
                return PhoneScreenBag1.telPinNew1(this);
            }
            case 30015: {
                return PhoneScreenBag1.telPinNew2(this);
            }
            case 30016: {
                return PhoneScreenBag1.telPukBlocked(this);
            }
            case 30017: {
                return PhoneScreenBag1.telSosDlg(this);
            }
            case 30018: {
                return PhoneScreenBag1.telSosConnecting(this);
            }
            case 30020: {
                return PhoneScreenBag1.telSosNoConnection(this);
            }
            case 30021: {
                return PhoneScreenBag1.telSosConnected(this);
            }
            case 30022: {
                return PhoneScreenBag1.telNwmScan(this);
            }
            case 30023: {
                return PhoneScreenBag1.telNotInstalled(this);
            }
            case 30024: {
                return PhoneScreenBag1.telOff(this);
            }
            case 30025: {
                return PhoneScreenBag1.telNotConnected(this);
            }
            case 30026: {
                return PhoneScreenBag1.telSimNotAttached(this);
            }
            case 30027: {
                return PhoneScreenBag2.telNotFunctional(this);
            }
            case 30028: {
                return PhoneScreenBag2.telMeOff(this);
            }
            case 30029: {
                return PhoneScreenBag2.telTempOff(this);
            }
            case 30030: {
                return PhoneScreenBag2.telPinSave(this);
            }
            case 30031: {
                return PhoneScreenBag2.telPinSaveConfirm(this);
            }
            case 30032: {
                return PhoneScreenBag2.telErrorNAPhone(this);
            }
            case 30033: {
                return PhoneScreenBag2.telErrorNANet(this);
            }
            case 30034: {
                return PhoneScreenBag2.telSimNotReady(this);
            }
            case 30035: {
                return PhoneScreenBag2.telSimNotAvailable(this);
            }
            case 30036: {
                return PhoneScreenBag2.telSimNotFunctional(this);
            }
            case 30037: {
                return PhoneScreenBag2.telNumberEditConnectedSingle(this);
            }
            case 30038: {
                return PhoneScreenBag2.telAutomaticRedialSingle(this);
            }
            case 30039: {
                return PhoneScreenBag2.telOptionsConnectedSingle(this);
            }
            case 30040: {
                return PhoneScreenBag2.telDisconnectMp2(this);
            }
            case 30041: {
                return PhoneScreenBag2.telNumberEditHoldMp2(this);
            }
            case 30042: {
                return PhoneScreenBag2.telBuildConnMp2(this);
            }
            case 30043: {
                return PhoneScreenBag2.telConnectedMp2(this);
            }
            case 30044: {
                return PhoneScreenBag2.telAutomaticRedialMp2(this);
            }
            case 30045: {
                return PhoneScreenBag2.telNoConnectionMp2Msg(this);
            }
            case 30046: {
                return PhoneScreenBag2.telSetupPhoneMain(this);
            }
            case 30047: {
                return PhoneScreenBag2.telMemReceived(this);
            }
            case 30048: {
                return PhoneScreenBag2.telMemMissed(this);
            }
            case 30049: {
                return PhoneScreenBag2.telMemDialed(this);
            }
            case 30050: {
                return PhoneScreenBag2.telMemCallregisterNA(this);
            }
            case 30051: {
                return PhoneScreenBag2.telSetupMain(this);
            }
            case 30052: {
                return PhoneScreenBag3.telNumberEditConnectedMp2(this);
            }
            case 30053: {
                return PhoneScreenBag3.telOptionsMp21(this);
            }
            case 30054: {
                return PhoneScreenBag3.telOptionsHoldMp2(this);
            }
            case 30056: {
                return PhoneScreenBag3.telSetupVoiceMailboxMain(this);
            }
            case 30057: {
                return PhoneScreenBag3.telSetupVoiceMailboxEdit(this);
            }
            case 30058: {
                return PhoneScreenBag3.telIncomingCall11(this);
            }
            case 30059: {
                return PhoneScreenBag3.telIncomingCall21(this);
            }
            case 30060: {
                return PhoneScreenBag3.telIncomingCall3Off(this);
            }
            case 30061: {
                return PhoneScreenBag3.telIncomingCall4Off(this);
            }
            case 30073: {
                return PhoneScreenBag3.telMemAdrSearch(this);
            }
            case 30074: {
                return PhoneScreenBag3.telMemAdrNum(this);
            }
            case 30075: {
                return PhoneScreenBag3.telMemDisconnect(this);
            }
            case 30077: {
                return PhoneScreenBag3.telSetupSecurityMain(this);
            }
            case 30078: {
                return PhoneScreenBag3.telSetupBarringMain(this);
            }
            case 30079: {
                return PhoneScreenBag3.telSetupBarringOut(this);
            }
            case 30080: {
                return PhoneScreenBag3.telSetupBarringIn(this);
            }
            case 30081: {
                return PhoneScreenBag3.telSetupBarringOutAll(this);
            }
            case 30082: {
                return PhoneScreenBag3.telSetupBarringOutInt(this);
            }
            case 30083: {
                return PhoneScreenBag3.telSetupBarringOutIntAbroad(this);
            }
            case 30084: {
                return PhoneScreenBag3.telSetupBarringInAll(this);
            }
            case 30085: {
                return PhoneScreenBag3.telSetupBaringInAbroad(this);
            }
            case 30086: {
                return PhoneScreenBag3.telSetupBarringActivateMain(this);
            }
            case 30087: {
                return PhoneScreenBag3.telSetupBarringCancelMain(this);
            }
            case 30088: {
                return PhoneScreenBag3.telSetupBarringActivateReq(this);
            }
            case 30089: {
                return PhoneScreenBag3.telSetupBarringCancelReq(this);
            }
            case 30090: {
                return PhoneScreenBag4.telSetupBarringActivateError(this);
            }
            case 30091: {
                return PhoneScreenBag4.telSetupBarringActivated(this);
            }
            case 30092: {
                return PhoneScreenBag4.telSetupBarringCancelError(this);
            }
            case 30093: {
                return PhoneScreenBag4.telSetupBarringCanceled(this);
            }
            case 30094: {
                return PhoneScreenBag4.telSetupBarringCheckReq(this);
            }
            case 30095: {
                return PhoneScreenBag4.telSetupBarringCheckError(this);
            }
            case 30096: {
                return PhoneScreenBag4.telSetupBarringCheckNotActive(this);
            }
            case 30097: {
                return PhoneScreenBag4.telSetupBarringCheckActive(this);
            }
            case 30098: {
                return PhoneScreenBag4.telConnectedCC1(this);
            }
            case 30099: {
                return PhoneScreenBag4.telNumberEditConnectedCC1(this);
            }
            case 30100: {
                return PhoneScreenBag4.telDisconnectCC(this);
            }
            case 30101: {
                return PhoneScreenBag4.telNumberEditHoldCC(this);
            }
            case 30102: {
                return PhoneScreenBag4.telBuildConnCC(this);
            }
            case 30103: {
                return PhoneScreenBag4.telConnectedCC2(this);
            }
            case 30104: {
                return PhoneScreenBag4.telNumberEditConnectedCC2(this);
            }
            case 30105: {
                return PhoneScreenBag4.telSetupBarringCancelAllReq(this);
            }
            case 30106: {
                return PhoneScreenBag4.telSetupBarringCancelAllError(this);
            }
            case 30107: {
                return PhoneScreenBag4.telSetupBarringCancelledAll(this);
            }
            case 30108: {
                return PhoneScreenBag4.telSetupBarringCancelAllMain(this);
            }
            case 30109: {
                return PhoneScreenBag4.telOptionsCCConnected1(this);
            }
            case 30110: {
                return PhoneScreenBag4.telOptionsCCConnected2(this);
            }
            case 30111: {
                return PhoneScreenBag4.telOptionsCCConnected3(this);
            }
            case 30112: {
                return PhoneScreenBag4.telOptionsCCMembersMain(this);
            }
            case 30113: {
                return PhoneScreenBag4.telOptionsCCMembersOpt(this);
            }
            case 30114: {
                return PhoneScreenBag4.telSetupCallMain(this);
            }
            case 30115: {
                return PhoneScreenBag5.telSetupCallNumber(this);
            }
            case 30116: {
                return PhoneScreenBag5.telSetupNumberCheckReq(this);
            }
            case 30117: {
                return PhoneScreenBag5.telSetupNumberCheckError(this);
            }
            case 30118: {
                return PhoneScreenBag5.telSetupNumberCheckActive(this);
            }
            case 30119: {
                return PhoneScreenBag5.telSetupNumberCheckNotActive(this);
            }
            case 30120: {
                return PhoneScreenBag5.telSetupNumberActivateReq(this);
            }
            case 30121: {
                return PhoneScreenBag5.telSetupNumberActivateError(this);
            }
            case 30122: {
                return PhoneScreenBag5.telSetupNumberActivated(this);
            }
            case 30123: {
                return PhoneScreenBag5.telSetupNumberCancelReq(this);
            }
            case 30124: {
                return PhoneScreenBag5.telSetupNumberCancelError(this);
            }
            case 30125: {
                return PhoneScreenBag5.telSetupNumberCanceled(this);
            }
            case 30126: {
                return PhoneScreenBag5.telSetupNumberNetReq(this);
            }
            case 30127: {
                return PhoneScreenBag5.telSetupNumberNetError(this);
            }
            case 30128: {
                return PhoneScreenBag5.telSetupNumberNetDep(this);
            }
            case 30129: {
                return PhoneScreenBag5.telSetupSecurityPinCurrent(this);
            }
            case 30130: {
                return PhoneScreenBag5.telSetupSecurityPinNew1(this);
            }
            case 30131: {
                return PhoneScreenBag5.telSetupSecurityPinNew2(this);
            }
            case 30132: {
                return PhoneScreenBag5.telSetupSecurityPinErr1(this);
            }
            case 30133: {
                return PhoneScreenBag5.telSetupSecurityPinErr2(this);
            }
            case 30134: {
                return PhoneScreenBag5.telSetupSecurityPinErr3(this);
            }
            case 30135: {
                return PhoneScreenBag5.telSetupSecurityPinChanged(this);
            }
            case 30136: {
                return PhoneScreenBag5.telSetupSecurityPinSaved(this);
            }
            case 30137: {
                return PhoneScreenBag5.telSetupSecurityPinSave(this);
            }
            case 30138: {
                return PhoneScreenBag5.telSetupSecurityPinStatus(this);
            }
            case 30139: {
                return PhoneScreenBag5.telSetupSecurityPinEntryErr(this);
            }
            case 30140: {
                return PhoneScreenBag6.telSetupSecurityPinActive(this);
            }
            case 30141: {
                return PhoneScreenBag6.telSetupSecurityPinNotActive(this);
            }
            case 30142: {
                return PhoneScreenBag6.telSetupSecurityPinEntryWait(this);
            }
            case 30143: {
                return PhoneScreenBag6.telServiceCodeRequest(this);
            }
            case 30144: {
                return PhoneScreenBag6.telServiceCodeSuccess(this);
            }
            case 30145: {
                return PhoneScreenBag6.telServiceCodeFailed(this);
            }
            case 30146: {
                return PhoneScreenBag6.telServiceCodeUnstructured(this);
            }
            case 30147: {
                return PhoneScreenBag6.telServiceCodeStructured1(this);
            }
            case 30148: {
                return PhoneScreenBag6.telServiceCodeStructured2(this);
            }
            case 30149: {
                return PhoneScreenBag6.telServiceCodeStructured3(this);
            }
            case 30150: {
                return PhoneScreenBag6.telServiceCodeStructured4(this);
            }
            case 30151: {
                return PhoneScreenBag6.telMemAdrNa(this);
            }
            case 30152: {
                return PhoneScreenBag6.telMemSaveAdrList(this);
            }
            case 30153: {
                return PhoneScreenBag6.telMemSaveAdrSearch(this);
            }
            case 30154: {
                return PhoneScreenBag6.telMemSaveAdrForm(this);
            }
            case 30155: {
                return PhoneScreenBag6.telMemSaveAdrEdit(this);
            }
            case 30156: {
                return PhoneScreenBag6.telMemSaveAdrEntryFull(this);
            }
            case 30157: {
                return PhoneScreenBag6.telMemSaveAdrSuccess(this);
            }
            case 30158: {
                return PhoneScreenBag6.telScontactErr(this);
            }
            case 30159: {
                return PhoneScreenBag6.telSeccoRequired(this);
            }
            case 30160: {
                return PhoneScreenBag6.telSeccoBlocked(this);
            }
            case 30161: {
                return PhoneScreenBag6.telOptionsSingleTransfer(this);
            }
            case 30162: {
                return PhoneScreenBag6.telOptionsMp22(this);
            }
            case 30163: {
                return PhoneScreenBag6.telOptionsCCTransfer(this);
            }
            case 30164: {
                return PhoneScreenBag6.telOptionsMP2Transfer(this);
            }
            case 30165: {
                return PhoneScreenBag7.telPukPinWrong(this);
            }
            case 30166: {
                return PhoneScreenBag7.telSetupPhoneTone(this);
            }
            case 30167: {
                return PhoneScreenBag7.telSetupSwitchOffMain(this);
            }
            case 30168: {
                return PhoneScreenBag7.telSetupPhoneFactoryMain(this);
            }
            case 30169: {
                return PhoneScreenBag7.telSetupPhoneFactoryWait(this);
            }
            case 30170: {
                return PhoneScreenBag7.telSetupPhoneFactoryErr(this);
            }
            case 30171: {
                return PhoneScreenBag7.telSetupPhoneFactoryOk(this);
            }
            case 30172: {
                return PhoneScreenBag7.telSetupCallWaiting(this);
            }
            case 30173: {
                return PhoneScreenBag7.telSetupWaitingCheckReq(this);
            }
            case 30174: {
                return PhoneScreenBag7.telSetupWaitingCheckError(this);
            }
            case 30175: {
                return PhoneScreenBag7.telSetupWaitingCheckNotActive(this);
            }
            case 30176: {
                return PhoneScreenBag7.telSetupWaitingCheckActive(this);
            }
            case 30177: {
                return PhoneScreenBag7.telSetupWaitingCancelReq(this);
            }
            case 30178: {
                return PhoneScreenBag7.telSetupWaitingCancelError(this);
            }
            case 30179: {
                return PhoneScreenBag7.telSetupWaitingCanceled(this);
            }
            case 30180: {
                return PhoneScreenBag7.telSetupWaitingActivatelReq(this);
            }
            case 30181: {
                return PhoneScreenBag7.telSetupWaitingActivateError(this);
            }
            case 30182: {
                return PhoneScreenBag7.telSetupWaitingActivated(this);
            }
            case 30183: {
                return PhoneScreenBag7.telSetupDivertMain(this);
            }
            case 30184: {
                return PhoneScreenBag7.telSetupDivertVoice(this);
            }
            case 30185: {
                return PhoneScreenBag7.telSetupDivertCancelAllReq(this);
            }
            case 30187: {
                return PhoneScreenBag7.telSetupDivertCancelledAll(this);
            }
            case 30188: {
                return PhoneScreenBag7.telSetupDivertData(this);
            }
            case 30189: {
                return PhoneScreenBag7.telSetupDivertAllvoice(this);
            }
            case 30190: {
                return PhoneScreenBag7.telSetupDivertIfbusy(this);
            }
            case 30191: {
                return PhoneScreenBag8.telSetupDivertFax(this);
            }
            case 30192: {
                return PhoneScreenBag8.telSetupDivertNotreach(this);
            }
            case 30194: {
                return PhoneScreenBag8.telMemAdrNumOptionsMain(this);
            }
            case 30195: {
                return PhoneScreenBag8.telMemAdrNumDelete1(this);
            }
            case 30196: {
                return PhoneScreenBag8.telMemAdrNumEdit(this);
            }
            case 30197: {
                return PhoneScreenBag8.telMemAdrNumDelete2(this);
            }
            case 30198: {
                return PhoneScreenBag8.telSetupDivertCancelReq(this);
            }
            case 30199: {
                return PhoneScreenBag8.telSetupDivertCheckReq(this);
            }
            case 30200: {
                return PhoneScreenBag8.telSetupDivertActivateReq(this);
            }
            case 30201: {
                return PhoneScreenBag8.telSetupDivertCancelled(this);
            }
            case 30202: {
                return PhoneScreenBag8.telSetupDivertChecked1(this);
            }
            case 30203: {
                return PhoneScreenBag8.telSetupDivertChecked2(this);
            }
            case 30204: {
                return PhoneScreenBag8.telSetupDivertActivated(this);
            }
            case 30205: {
                return PhoneScreenBag8.telSetupDivertNoReplyStatus(this);
            }
            case 30206: {
                return PhoneScreenBag8.telSetupDivertActivateEdit(this);
            }
            case 30207: {
                return PhoneScreenBag8.telMemAdrNumEditMain(this);
            }
            case 30208: {
                return PhoneScreenBag8.telSetupNetMain(this);
            }
            case 30209: {
                return PhoneScreenBag8.telSetupNetSearch(this);
            }
            case 30210: {
                return PhoneScreenBag8.telSetupNetSearchManual(this);
            }
            case 30211: {
                return PhoneScreenBag8.telSetupNetStatus1(this);
            }
            case 30212: {
                return PhoneScreenBag8.telSetupNetStatus2(this);
            }
            case 30213: {
                return PhoneScreenBag8.telSetupNetStatus3(this);
            }
            case 30214: {
                return PhoneScreenBag8.telSetupNetRequest(this);
            }
            case 30215: {
                return PhoneScreenBag8.telMemAdrNumEditImport(this);
            }
            case 30216: {
                return PhoneScreenBag8.telMemAdrNumEditEmpty(this);
            }
            case 30217: {
                return PhoneScreenBag9.telMemAdrNumEditList(this);
            }
            case 30218: {
                return PhoneScreenBag9.telSetupVoiceMailboxList(this);
            }
            case 30219: {
                return PhoneScreenBag9.telSetupVoiceMailboxSearch(this);
            }
            case 30220: {
                return PhoneScreenBag9.telSetupVoiceMailboxNumbers(this);
            }
            case 30221: {
                return PhoneScreenBag9.telPin2(this);
            }
            case 30222: {
                return PhoneScreenBag9.telPuk2(this);
            }
            case 30223: {
                return PhoneScreenBag9.telPuk2Blocked(this);
            }
            case 30224: {
                return PhoneScreenBag9.telSmsListMainInbox(this);
            }
            case 30225: {
                return PhoneScreenBag9.telSmsMain(this);
            }
            case 30226: {
                return PhoneScreenBag9.telSmsListDetail(this);
            }
            case 30227: {
                return PhoneScreenBag9.telMemCallMain(this);
            }
            case 30228: {
                return PhoneScreenBag9.telMemDialedNa(this);
            }
            case 30229: {
                return PhoneScreenBag9.telMemCallOptionsMain(this);
            }
            case 30230: {
                return PhoneScreenBag9.telMemCallOptionsDelete1(this);
            }
            case 30231: {
                return PhoneScreenBag9.telMemCallOptionsDelete2(this);
            }
            case 30232: {
                return PhoneScreenBag9.telMemCallDeleteMain(this);
            }
            case 30233: {
                return PhoneScreenBag9.telMemCallDeleteDialed1(this);
            }
            case 30234: {
                return PhoneScreenBag9.telMemCallDeleteMissed1(this);
            }
            case 30235: {
                return PhoneScreenBag9.telMemCallDeleteRecieved1(this);
            }
            case 30236: {
                return PhoneScreenBag9.telMemCallDeleteDialed2(this);
            }
            case 30237: {
                return PhoneScreenBag9.telMemCallDeleteMissed2(this);
            }
            case 30238: {
                return PhoneScreenBag9.telMemCallDeleteRecieved2(this);
            }
            case 30239: {
                return PhoneScreenBag9.telMemCallDeleteAll1(this);
            }
            case 30240: {
                return PhoneScreenBag9.telMemCallDeleteAll2(this);
            }
            case 30241: {
                return PhoneScreenBag9.telSmsListDetailNa(this);
            }
            case 30242: {
                return PhoneScreenBag10.telSmsTemplatesMain(this);
            }
            case 30243: {
                return PhoneScreenBag10.telSmsTemplatesDetail(this);
            }
            case 30244: {
                return PhoneScreenBag10.telSmsSendOkSaveError(this);
            }
            case 30245: {
                return PhoneScreenBag10.telSmsSendEdit(this);
            }
            case 30246: {
                return PhoneScreenBag10.telSmsSendList(this);
            }
            case 30247: {
                return PhoneScreenBag10.telSmsSendSearch(this);
            }
            case 30248: {
                return PhoneScreenBag10.telSmsSendNumbers(this);
            }
            case 30249: {
                return PhoneScreenBag10.telSmsSendWait(this);
            }
            case 30250: {
                return PhoneScreenBag10.telSmsSendOk(this);
            }
            case 30251: {
                return PhoneScreenBag10.telSmsSendError(this);
            }
            case 30252: {
                return PhoneScreenBag10.telSetupPhoneInfo(this);
            }
            case 30253: {
                return PhoneScreenBag10.telSetupPhoneVolume(this);
            }
            case 30254: {
                return PhoneScreenBag10.telSetupSmsMain(this);
            }
            case 30255: {
                return PhoneScreenBag10.telSetupSmsMemory(this);
            }
            case 30256: {
                return PhoneScreenBag10.telSmsListOptionsMain(this);
            }
            case 30257: {
                return PhoneScreenBag10.telSmsListDelete1(this);
            }
            case 30258: {
                return PhoneScreenBag10.telSmsListDeleteOK(this);
            }
            case 30259: {
                return PhoneScreenBag10.telSmsListNumber(this);
            }
            case 30260: {
                return PhoneScreenBag10.telSmsListAnswerMain(this);
            }
            case 30261: {
                return PhoneScreenBag10.telSmsListAnswerTemplate(this);
            }
            case 30262: {
                return PhoneScreenBag10.telSetupSmsServiceEdit(this);
            }
            case 30263: {
                return PhoneScreenBag10.telSetupSmsServiceList(this);
            }
            case 30264: {
                return PhoneScreenBag10.telSmsServiceSearch(this);
            }
            case 30265: {
                return PhoneScreenBag10.telSmsServiceNumbers(this);
            }
            case 30266: {
                return PhoneScreenBag10.telSmsDeleteMain(this);
            }
            case 30267: {
                return PhoneScreenBag11.telSmsDeleteInbox1(this);
            }
            case 30268: {
                return PhoneScreenBag11.telSmsDeleteOutbox1(this);
            }
            case 30269: {
                return PhoneScreenBag11.telSmsDeleteTemplates1(this);
            }
            case 30270: {
                return PhoneScreenBag11.telSmsDeleteAll1(this);
            }
            case 30271: {
                return PhoneScreenBag11.telSmsDeleteAllOK(this);
            }
            case 30272: {
                return PhoneScreenBag11.telSmsDeleteTemplates2(this);
            }
            case 30273: {
                return PhoneScreenBag11.telSmsDeleteOutboxOK(this);
            }
            case 30274: {
                return PhoneScreenBag11.telSmsDeleteInboxOK(this);
            }
            case 30275: {
                return PhoneScreenBag11.telPhoneReconnect(this);
            }
            case 30276: {
                return PhoneScreenBag11.telSmsListMainOutbox(this);
            }
            case 30277: {
                return PhoneScreenBag11.telSmsListDetailStatusreport(this);
            }
            case 30278: {
                return PhoneScreenBag11.telNadNotFunc(this);
            }
            case 30279: {
                return PhoneScreenBag11.telSetupNumberCheckNet(this);
            }
            case 30280: {
                return PhoneScreenBag11.telIncomingCall12(this);
            }
            case 30281: {
                return PhoneScreenBag11.telIncomingCall22(this);
            }
            case 30282: {
                return PhoneScreenBag11.telBtErr(this);
            }
            case 30283: {
                return PhoneScreenBag11.telErrorSystemBusy(this);
            }
            case 30284: {
                return PhoneScreenBag11.telErrorAll(this);
            }
            case 30286: {
                return PhoneScreenBag11.telSmsListDeleteWait(this);
            }
            case 30287: {
                return PhoneScreenBag11.telSmsListDeleteNOK(this);
            }
            case 30288: {
                return PhoneScreenBag11.telSetupDivertNoRepl(this);
            }
            case 30289: {
                return PhoneScreenBag11.telMemAdrDownloadFinished(this);
            }
            case 30290: {
                return PhoneScreenBag11.telSetupSecurityPinWait(this);
            }
            case 30291: {
                return PhoneScreenBag11.telSmsListDetailNaWait(this);
            }
            case 30292: {
                return PhoneScreenBag11.telSmsListDetailNaOK(this);
            }
            case 30293: {
                return PhoneScreenBag12.telSmsListDetailNaNOK(this);
            }
            case 30294: {
                return PhoneScreenBag12.telSmsDeleteInboxNOK(this);
            }
            case 30295: {
                return PhoneScreenBag12.telSmsDeleteInboxWait(this);
            }
            case 30296: {
                return PhoneScreenBag12.telSmsDeleteOutboxNOK(this);
            }
            case 30297: {
                return PhoneScreenBag12.telSmsDeleteOutboxWait(this);
            }
            case 30298: {
                return PhoneScreenBag12.telSmsDeleteAllNOK(this);
            }
            case 30299: {
                return PhoneScreenBag12.telSmsDeleteAllWait(this);
            }
            case 30300: {
                return PhoneScreenBag12.telSmsSendSearchCN(this);
            }
            case 30301: {
                return PhoneScreenBag12.telSmsSendSearchJP(this);
            }
            case 30302: {
                return PhoneScreenBag12.telMemAdrSearchJP(this);
            }
            case 30303: {
                return PhoneScreenBag12.telMemAdrSearchCN(this);
            }
            case 30304: {
                return PhoneScreenBag12.telMemSaveAdrEditJP(this);
            }
            case 30305: {
                return PhoneScreenBag12.telMemSaveAdrEditCN(this);
            }
            case 30306: {
                return PhoneScreenBag12.telMemSaveAdrSearchCN(this);
            }
            case 30307: {
                return PhoneScreenBag12.telMemSaveAdrSearchJP(this);
            }
            case 30308: {
                return PhoneScreenBag12.telSetupSecurityPinErr(this);
            }
            case 30309: {
                return PhoneScreenBag12.telNumberEditConnectedSingleSOS(this);
            }
            case 30310: {
                return PhoneScreenBag12.telSetupPhoneCallVolume(this);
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
                LabelWidget labelWidget = new LabelWidget(11, 4, 208, 50);
                labelWidget.setAlignment(1, 5);
                labelWidget.setHighlighted(true);
                labelWidget.setTextId(37031);
                labelWidget.setPaints(PhoneScreenFactory.getPaintArray(1));
                labelWidget.setChainedAction(9, 1025);
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKNW(new int[]{-1, 8013, 8014, -1, 8015, -1, 8016, 8017, -1, 8018});
                softKeyWidgetEvolution.add(labelWidget);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 1: {
                ChoiceLabelWidget choiceLabelWidget = new ChoiceLabelWidget(581, 419, 208, 50);
                choiceLabelWidget.setContent(new int[]{37033, 37034});
                choiceLabelWidget.setAlignment(3, 5);
                choiceLabelWidget.setPaints(PhoneScreenFactory.getPaintArray(1));
                choiceLabelWidget.setModelID(30048);
                choiceLabelWidget.setChainedAction(9, 1025);
                choiceLabelWidget.setDepth(0);
                PhoneScreenFactory.refWidgets[2] = choiceLabelWidget;
                DecoratorWidget decoratorWidget = new DecoratorWidget(742, 346, 40, 57);
                decoratorWidget.setBitmaps(new int[]{38002, 38002, 38018, 38003});
                decoratorWidget.setChainedAction(9, 1025);
                decoratorWidget.setDepth(9);
                SoftKeyWidgetEvolution softKeyWidgetEvolution = new SoftKeyWidgetEvolution(643, 240, 157, 204);
                softKeyWidgetEvolution.setBitmaps(new int[]{-1, 8025, 8026, -1, 8027, -1, 8028, 8029, -1, 8030});
                softKeyWidgetEvolution.setListenEvent(12);
                softKeyWidgetEvolution.setImmediateResponse(true);
                softKeyWidgetEvolution.setEvent(30058);
                softKeyWidgetEvolution.setEnabled(false);
                softKeyWidgetEvolution.add(choiceLabelWidget);
                softKeyWidgetEvolution.add(decoratorWidget);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 3: {
                LabelWidget labelWidget = CommonWidgetTemplatesEvolution.createEvolutionSKNELabel(37035, PhoneScreenFactory.getPaintArray(1));
                PhoneScreenFactory.refWidgets[4] = labelWidget;
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKNE(new int[]{-1, 8031, 8032, -1, 8033, -1, 8034, 8035, -1, 8036});
                softKeyWidgetEvolution.setEnabled(false);
                softKeyWidgetEvolution.add(labelWidget);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 5: {
                ImageCellWidget imageCellWidget = new ImageCellWidget();
                imageCellWidget.setAlignment(2, 0, 0, -1);
                imageCellWidget.setBitmaps(new int[]{38004});
                PhoneScreenFactory.refWidgets[6] = imageCellWidget;
                ChoiceLabelCellWidget choiceLabelCellWidget = new ChoiceLabelCellWidget();
                choiceLabelCellWidget.setContent(new int[]{37036, 37037, 37038, 37039});
                choiceLabelCellWidget.setAlignment(2, 0, 0, -1);
                choiceLabelCellWidget.setFonts(FontFactory.getFonts(1));
                choiceLabelCellWidget.setModelID(30218);
                choiceLabelCellWidget.setReplacementIDs(new int[]{30216});
                PhoneScreenFactory.refWidgets[7] = choiceLabelCellWidget;
                ProgressWidgetEvolution progressWidgetEvolution = new ProgressWidgetEvolution(203, 4, 0, 0);
                progressWidgetEvolution.setBitmaps(new int[]{8541});
                progressWidgetEvolution.setBaseRadius(13.0f);
                progressWidgetEvolution.setTime(2000);
                progressWidgetEvolution.setAbbreviationAllowed(false);
                progressWidgetEvolution.setModelID(70121);
                PhoneScreenFactory.refWidgets[8] = progressWidgetEvolution;
                ContainerCellWidget containerCellWidget = new ContainerCellWidget(203, 4, 390, 50);
                containerCellWidget.setAlignment(2, 0, 0, 0);
                containerCellWidget.add(imageCellWidget);
                containerCellWidget.add(choiceLabelCellWidget);
                containerCellWidget.add(progressWidgetEvolution);
                abstractWidget = containerCellWidget;
                break;
            }
            case 9: {
                ClockCellWidget clockCellWidget = new ClockCellWidget();
                clockCellWidget.setBitmaps(new int[]{8243, 8244});
                clockCellWidget.setAlignment(2, 0, 0, -1);
                clockCellWidget.setModelID(10);
                PhoneScreenFactory.refWidgets[10] = clockCellWidget;
                ChoiceImageCellWidget choiceImageCellWidget = new ChoiceImageCellWidget();
                choiceImageCellWidget.setBitmaps(new int[]{8041, 8042, 8043, 8044, 8045, 8046, 8047});
                choiceImageCellWidget.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget.setModelID(30235);
                PhoneScreenFactory.refWidgets[11] = choiceImageCellWidget;
                ChoiceImageCellWidget choiceImageCellWidget2 = new ChoiceImageCellWidget();
                choiceImageCellWidget2.setBitmaps(new int[]{8041, 8048, 8049, 8050, 8051, 8052, 8053});
                choiceImageCellWidget2.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget2.setModelID(110072);
                PhoneScreenFactory.refWidgets[12] = choiceImageCellWidget2;
                ChoiceImageCellWidget choiceImageCellWidget3 = new ChoiceImageCellWidget();
                choiceImageCellWidget3.setBitmaps(new int[]{8041, 8054, 8055});
                choiceImageCellWidget3.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget3.setModelID(30262);
                PhoneScreenFactory.refWidgets[13] = choiceImageCellWidget3;
                ChoiceImageCellWidget choiceImageCellWidget4 = new ChoiceImageCellWidget();
                choiceImageCellWidget4.setBitmaps(new int[]{8041, 8056});
                choiceImageCellWidget4.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget4.setModelID(30181);
                PhoneScreenFactory.refWidgets[14] = choiceImageCellWidget4;
                ChoiceImageCellWidget choiceImageCellWidget5 = new ChoiceImageCellWidget();
                choiceImageCellWidget5.setBitmaps(new int[]{8041, 8057, 8058, 8059, 8060});
                choiceImageCellWidget5.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget5.setModelID(30208);
                PhoneScreenFactory.refWidgets[15] = choiceImageCellWidget5;
                ChoiceImageCellWidget choiceImageCellWidget6 = new ChoiceImageCellWidget();
                choiceImageCellWidget6.setBitmaps(new int[]{8041, 8061});
                choiceImageCellWidget6.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget6.setModelID(100017);
                PhoneScreenFactory.refWidgets[16] = choiceImageCellWidget6;
                ChoiceImageCellWidget choiceImageCellWidget7 = new ChoiceImageCellWidget();
                choiceImageCellWidget7.setBitmaps(new int[]{8041, 8062, 8063});
                choiceImageCellWidget7.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget7.setModelID(30291);
                PhoneScreenFactory.refWidgets[17] = choiceImageCellWidget7;
                LabelCellWidget labelCellWidget = new LabelCellWidget();
                labelCellWidget.setFonts(FontFactory.getFonts(3));
                labelCellWidget.setModelID(73);
                PhoneScreenFactory.refWidgets[18] = labelCellWidget;
                ChoiceLabelCellWidget choiceLabelCellWidget = new ChoiceLabelCellWidget();
                choiceLabelCellWidget.setContent(new int[]{37042, 37043, 37044});
                choiceLabelCellWidget.setPaints(PhoneScreenFactory.getPaintArray(3));
                choiceLabelCellWidget.setFonts(FontFactory.getFonts(3));
                choiceLabelCellWidget.setModelID(69);
                choiceLabelCellWidget.setReplacementIDs(new int[]{68});
                PhoneScreenFactory.refWidgets[19] = choiceLabelCellWidget;
                ImageCellWidget imageCellWidget = new ImageCellWidget();
                imageCellWidget.setAlignment(2, 0, 0, -1);
                imageCellWidget.setBitmaps(new int[]{8066, 8567});
                LabelCellWidget labelCellWidget2 = new LabelCellWidget();
                labelCellWidget2.setTextId(37045);
                labelCellWidget2.setAlignment(2, 0, 0, -1);
                labelCellWidget2.setPaints(PhoneScreenFactory.getPaintArray(3));
                labelCellWidget2.setFonts(FontFactory.getFonts(3));
                ChoiceImageCellWidget choiceImageCellWidget8 = new ChoiceImageCellWidget();
                choiceImageCellWidget8.setBitmaps(new int[]{8064, 8064, 8064, 8064, 8065, 8065, 8065, 8065});
                choiceImageCellWidget8.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget8.setModelID(48);
                PhoneScreenFactory.refWidgets[20] = choiceImageCellWidget8;
                ChoiceLabelCellWidget choiceLabelCellWidget2 = new ChoiceLabelCellWidget();
                choiceLabelCellWidget2.setContent(new int[]{37042, 37046, 37042, 37047, 37042, 37042, 37042});
                choiceLabelCellWidget2.setAlignment(2, 0, 0, -1);
                choiceLabelCellWidget2.setPaints(PhoneScreenFactory.getPaintArray(3));
                choiceLabelCellWidget2.setFonts(FontFactory.getFonts(2));
                choiceLabelCellWidget2.setModelID(48);
                PhoneScreenFactory.refWidgets[21] = choiceLabelCellWidget2;
                TemperatureCellWidget temperatureCellWidget = new TemperatureCellWidget();
                temperatureCellWidget.setAlignment(2, 0, 0, -1);
                temperatureCellWidget.setModelID(85);
                PhoneScreenFactory.refWidgets[22] = temperatureCellWidget;
                ChoiceImageCellWidget choiceImageCellWidget9 = new ChoiceImageCellWidget();
                choiceImageCellWidget9.setBitmaps(new int[]{8041, 8559, 8560});
                choiceImageCellWidget9.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget9.setModelID(80794);
                PhoneScreenFactory.refWidgets[23] = choiceImageCellWidget9;
                StatusBarWidgetEvolution statusBarWidgetEvolution = new StatusBarWidgetEvolution(209, 422, 382, 33);
                statusBarWidgetEvolution.setBitmaps(new int[]{8037, 8038});
                statusBarWidgetEvolution.setSDSHelpTextIDs(new int[]{37040, 37041});
                statusBarWidgetEvolution.setPaints(PhoneScreenFactory.getPaintArray(2));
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
            case 24: {
                LabelWidget labelWidget = CommonWidgetTemplatesEvolution.getEvolutionTitleLabel(37048);
                labelWidget.setFonts(FontFactory.getFonts(1));
                abstractWidget = labelWidget;
                break;
            }
            case 25: {
                LabelWidget labelWidget = CommonWidgetTemplatesEvolution.createEvolutionSKNWLabel(37031, PhoneScreenFactory.getPaintArray(1));
                labelWidget.setEnabled(false);
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKNW(new int[]{-1, 8013, 8014, -1, 8015, -1, 8016, 8017, -1, 8018});
                softKeyWidgetEvolution.setEnabled(false);
                softKeyWidgetEvolution.add(labelWidget);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 26: {
                LabelWidget labelWidget = CommonWidgetTemplatesEvolution.createEvolutionSKSWLabel(37032, PhoneScreenFactory.getPaintArray(1));
                labelWidget.setEnabled(false);
                DecoratorWidget decoratorWidget = new DecoratorWidget(14, 380, 61, 22);
                decoratorWidget.setBitmaps(new int[]{38000, 38000, 38020, 38001});
                decoratorWidget.setChainedAction(9, 1025);
                decoratorWidget.setDepth(9);
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKSW(new int[]{-1, 8019, 8020, -1, 8021, -1, 8022, 8023, -1, 8024});
                softKeyWidgetEvolution.setEnabled(false);
                softKeyWidgetEvolution.add(labelWidget);
                softKeyWidgetEvolution.add(decoratorWidget);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 27: {
                LabelWidget labelWidget = CommonWidgetTemplatesEvolution.createEvolutionSKNELabel(37035, PhoneScreenFactory.getPaintArray(1));
                labelWidget.setEnabled(false);
                PhoneScreenFactory.refWidgets[28] = labelWidget;
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKNE(new int[]{-1, 8031, 8032, -1, 8033, -1, 8034, 8035, -1, 8036});
                softKeyWidgetEvolution.setEnabled(false);
                softKeyWidgetEvolution.add(labelWidget);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 29: {
                LabelWidget labelWidget = CommonWidgetTemplatesEvolution.createEvolutionSKSELabel(37051, PhoneScreenFactory.getPaintArray(1));
                labelWidget.setEnabled(false);
                PhoneScreenFactory.refWidgets[30] = labelWidget;
                DecoratorWidget decoratorWidget = new DecoratorWidget(742, 346, 40, 57);
                decoratorWidget.setBitmaps(new int[]{38002, 38002, 38018, 38003});
                decoratorWidget.setChainedAction(9, 1025);
                decoratorWidget.setDepth(9);
                SoftKeyWidgetEvolution softKeyWidgetEvolution = new SoftKeyWidgetEvolution(643, 240, 157, 204);
                softKeyWidgetEvolution.setBitmaps(new int[]{-1, 8025, 8026, -1, 8027, -1, 8028, 8029, -1, 8030});
                softKeyWidgetEvolution.setListenEvent(12);
                softKeyWidgetEvolution.setImmediateResponse(true);
                softKeyWidgetEvolution.setEvent(134);
                softKeyWidgetEvolution.add(labelWidget);
                softKeyWidgetEvolution.add(decoratorWidget);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 31: {
                LabelWidget labelWidget = CommonWidgetTemplatesEvolution.createEvolutionSKNWLabel(37031, PhoneScreenFactory.getPaintArray(1));
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKNW(new int[]{-1, 8013, 8014, -1, 8015, -1, 8016, 8017, -1, 8018});
                softKeyWidgetEvolution.add(labelWidget);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 32: {
                ImageCellWidget imageCellWidget = new ImageCellWidget();
                imageCellWidget.setAlignment(2, 0, 0, -1);
                imageCellWidget.setBitmaps(new int[]{38004});
                PhoneScreenFactory.refWidgets[33] = imageCellWidget;
                ChoiceLabelCellWidget choiceLabelCellWidget = new ChoiceLabelCellWidget();
                choiceLabelCellWidget.setContent(new int[]{37036, 37037, 37038, 37039});
                choiceLabelCellWidget.setAlignment(2, 0, 0, -1);
                choiceLabelCellWidget.setFonts(FontFactory.getFonts(1));
                choiceLabelCellWidget.setModelID(30218);
                choiceLabelCellWidget.setReplacementIDs(new int[]{30216});
                PhoneScreenFactory.refWidgets[34] = choiceLabelCellWidget;
                ProgressWidgetEvolution progressWidgetEvolution = new ProgressWidgetEvolution(203, 4, 0, 0);
                progressWidgetEvolution.setBitmaps(new int[]{8541});
                progressWidgetEvolution.setBaseRadius(13.0f);
                progressWidgetEvolution.setTime(2000);
                progressWidgetEvolution.setModelID(70121);
                PhoneScreenFactory.refWidgets[35] = progressWidgetEvolution;
                ContainerCellWidget containerCellWidget = new ContainerCellWidget(203, 4, 390, 50);
                containerCellWidget.setAlignment(2, 0, 0, 0);
                containerCellWidget.add(imageCellWidget);
                containerCellWidget.add(choiceLabelCellWidget);
                containerCellWidget.add(progressWidgetEvolution);
                abstractWidget = containerCellWidget;
                break;
            }
            case 36: {
                LabelWidget labelWidget = CommonWidgetTemplatesEvolution.createEvolutionSKSELabel(37051, PhoneScreenFactory.getPaintArray(1));
                labelWidget.setEnabled(false);
                PhoneScreenFactory.refWidgets[37] = labelWidget;
                DecoratorWidget decoratorWidget = new DecoratorWidget(742, 346, 40, 57);
                decoratorWidget.setBitmaps(new int[]{38002, 38002, 38018, 38003});
                decoratorWidget.setChainedAction(9, 1025);
                decoratorWidget.setDepth(9);
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKSE(new int[]{-1, 8025, 8026, -1, 8027, -1, 8028, 8029, -1, 8030});
                softKeyWidgetEvolution.add(labelWidget);
                softKeyWidgetEvolution.add(decoratorWidget);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 38: {
                LabelWidget labelWidget = CommonWidgetTemplatesEvolution.createEvolutionSKSELabel(37051, PhoneScreenFactory.getPaintArray(1));
                labelWidget.setEnabled(false);
                PhoneScreenFactory.refWidgets[39] = labelWidget;
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKSE(new int[]{-1, 8025, 8026, -1, 8027, -1, 8028, 8029, -1, 8030});
                softKeyWidgetEvolution.setEnabled(false);
                softKeyWidgetEvolution.add(labelWidget);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 40: {
                LabelWidget labelWidget = CommonWidgetTemplatesEvolution.createEvolutionSKSELabel(37034, PhoneScreenFactory.getPaintArray(1));
                labelWidget.setEnabled(false);
                DecoratorWidget decoratorWidget = new DecoratorWidget(742, 346, 40, 57);
                decoratorWidget.setBitmaps(new int[]{38002, 38002, 38018, 38003});
                decoratorWidget.setChainedAction(9, 1025);
                decoratorWidget.setDepth(9);
                SoftKeyWidgetEvolution softKeyWidgetEvolution = new SoftKeyWidgetEvolution(643, 240, 157, 204);
                softKeyWidgetEvolution.setBitmaps(new int[]{-1, 8025, 8026, -1, 8027, -1, 8028, 8029, -1, 8030});
                softKeyWidgetEvolution.setListenEvent(12);
                softKeyWidgetEvolution.setImmediateResponse(true);
                softKeyWidgetEvolution.setEvent(134);
                softKeyWidgetEvolution.add(labelWidget);
                softKeyWidgetEvolution.add(decoratorWidget);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 41: {
                LabelWidget labelWidget = CommonWidgetTemplatesEvolution.createEvolutionSKSELabel(37034, PhoneScreenFactory.getPaintArray(1));
                DecoratorWidget decoratorWidget = new DecoratorWidget(742, 346, 40, 57);
                decoratorWidget.setBitmaps(new int[]{38002, 38002, 38018, 38003});
                decoratorWidget.setChainedAction(9, 1025);
                decoratorWidget.setDepth(9);
                SoftKeyWidgetEvolution softKeyWidgetEvolution = new SoftKeyWidgetEvolution(643, 240, 157, 204);
                softKeyWidgetEvolution.setBitmaps(new int[]{-1, 8025, 8026, -1, 8027, -1, 8028, 8029, -1, 8030});
                softKeyWidgetEvolution.setListenEvent(12);
                softKeyWidgetEvolution.setImmediateResponse(true);
                softKeyWidgetEvolution.setEvent(134);
                softKeyWidgetEvolution.setEnabled(false);
                softKeyWidgetEvolution.add(labelWidget);
                softKeyWidgetEvolution.add(decoratorWidget);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 42: {
                LabelWidget labelWidget = CommonWidgetTemplatesEvolution.createEvolutionSKNWLabel(37137, PhoneScreenFactory.getPaintArray(1));
                PhoneScreenFactory.refWidgets[43] = labelWidget;
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKNW(new int[]{-1, 8013, 8014, -1, 8015, -1, 8016, 8017, -1, 8018});
                softKeyWidgetEvolution.setEnabled(false);
                softKeyWidgetEvolution.add(labelWidget);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 44: {
                LabelWidget labelWidget = CommonWidgetTemplatesEvolution.createEvolutionSKSWLabel(37138, PhoneScreenFactory.getPaintArray(1));
                SoftKeyWidgetEvolution softKeyWidgetEvolution = new SoftKeyWidgetEvolution(0, 240, 157, 204);
                softKeyWidgetEvolution.setBitmaps(new int[]{-1, 8019, 8020, -1, 8021, -1, 8022, 8023, -1, 8024});
                softKeyWidgetEvolution.setListenEvent(10);
                softKeyWidgetEvolution.setImmediateResponse(true);
                softKeyWidgetEvolution.setEvent(133);
                softKeyWidgetEvolution.add(labelWidget);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 45: {
                LabelWidget labelWidget = CommonWidgetTemplatesEvolution.createEvolutionSKSELabel(37139, PhoneScreenFactory.getPaintArray(1));
                PhoneScreenFactory.refWidgets[46] = labelWidget;
                SoftKeyWidgetEvolution softKeyWidgetEvolution = new SoftKeyWidgetEvolution(643, 240, 157, 204);
                softKeyWidgetEvolution.setBitmaps(new int[]{-1, 8025, 8026, -1, 8027, -1, 8028, 8029, -1, 8030});
                softKeyWidgetEvolution.setListenEvent(12);
                softKeyWidgetEvolution.setImmediateResponse(true);
                softKeyWidgetEvolution.setEvent(134);
                softKeyWidgetEvolution.add(labelWidget);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 47: {
                LabelWidget labelWidget = CommonWidgetTemplatesEvolution.createEvolutionSKNELabel(37140, PhoneScreenFactory.getPaintArray(1));
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKNE(new int[]{-1, 8031, 8032, -1, 8033, -1, 8034, 8035, -1, 8036});
                softKeyWidgetEvolution.add(labelWidget);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 48: {
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKNW(new int[]{-1, 8013, 8014, -1, 8015, -1, 8016, 8017, -1, 8018});
                softKeyWidgetEvolution.setEnabled(false);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 49: {
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKNE(new int[]{-1, 8031, 8032, -1, 8033, -1, 8034, 8035, -1, 8036});
                softKeyWidgetEvolution.setEnabled(false);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 50: {
                LabelWidget labelWidget = new LabelWidget(11, 4, 208, 50);
                labelWidget.setAlignment(1, 5);
                labelWidget.setHighlighted(true);
                labelWidget.setTextId(37031);
                labelWidget.setPaints(PhoneScreenFactory.getPaintArray(1));
                labelWidget.setChainedAction(9, 1025);
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKNW(new int[]{-1, 8013, 8014, -1, 8015, -1, 8016, 8017, -1, 8018});
                softKeyWidgetEvolution.setEnabled(false);
                softKeyWidgetEvolution.add(labelWidget);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 51: {
                LabelWidget labelWidget = CommonWidgetTemplatesEvolution.createEvolutionSKNELabel(37035, PhoneScreenFactory.getPaintArray(1));
                SoftKeyWidgetEvolution softKeyWidgetEvolution = CommonWidgetTemplatesEvolution.createEvolutionSKNE(new int[]{-1, 8031, 8032, -1, 8033, -1, 8034, 8035, -1, 8036});
                softKeyWidgetEvolution.add(labelWidget);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            case 52: {
                ChoiceLabelWidget choiceLabelWidget = new ChoiceLabelWidget(581, 419, 208, 50);
                choiceLabelWidget.setContent(new int[]{37033, 37034});
                choiceLabelWidget.setAlignment(3, 5);
                choiceLabelWidget.setPaints(PhoneScreenFactory.getPaintArray(1));
                choiceLabelWidget.setModelID(30048);
                choiceLabelWidget.setChainedAction(9, 1025);
                choiceLabelWidget.setDepth(0);
                PhoneScreenFactory.refWidgets[53] = choiceLabelWidget;
                DecoratorWidget decoratorWidget = new DecoratorWidget(742, 346, 40, 57);
                decoratorWidget.setBitmaps(new int[]{38002, 38002, 38018, 38003});
                decoratorWidget.setChainedAction(9, 1025);
                decoratorWidget.setDepth(9);
                SoftKeyWidgetEvolution softKeyWidgetEvolution = new SoftKeyWidgetEvolution(643, 240, 157, 204);
                softKeyWidgetEvolution.setBitmaps(new int[]{-1, 8025, 8026, -1, 8027, -1, 8028, 8029, -1, 8030});
                softKeyWidgetEvolution.setListenEvent(12);
                softKeyWidgetEvolution.setImmediateResponse(true);
                softKeyWidgetEvolution.setEvent(30058);
                softKeyWidgetEvolution.add(choiceLabelWidget);
                softKeyWidgetEvolution.add(decoratorWidget);
                abstractWidget = softKeyWidgetEvolution;
                break;
            }
            default: {
                Framework.getLogChannel("ScreenFactory").log(10000, "Invalid reference widget id " + n + ".");
            }
        }
        PhoneScreenFactory.refWidgets[n] = abstractWidget;
        return abstractWidget;
    }

    private static boolean evaluateTelAutomaticRedialMp2ScreenSkSWDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelAutomaticRedialMp2ScreenNameUnknownHide64Condition() {
        try {
            return ((LabelModel)PhoneScreenFactory.getModel(30151)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelAutomaticRedialMp2ScreenNameHide65Condition() {
        try {
            return ((LabelModel)PhoneScreenFactory.getModel(30151)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelAutomaticRedialSingleScreenSkSWDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelAutomaticRedialSingleScreenNameUnknownHide52Condition() {
        try {
            return ((LabelModel)PhoneScreenFactory.getModel(30151)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelAutomaticRedialSingleScreenNameHide53Condition() {
        try {
            return ((LabelModel)PhoneScreenFactory.getModel(30151)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelBuildConnMp2ScreenNameHide61Condition() {
        try {
            return ((LabelModel)PhoneScreenFactory.getModel(30146)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelBuildConnMp2ScreenNameUnknownHide60Condition() {
        try {
            return ((LabelModel)PhoneScreenFactory.getModel(30146)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelConnectedMp2ScreenNameUnknownHide62Condition() {
        try {
            return ((LabelModel)PhoneScreenFactory.getModel(30013)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelConnectedMp2ScreenNameHide63Condition() {
        try {
            return ((LabelModel)PhoneScreenFactory.getModel(30013)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelConnectedSingleScreenNameUnknownHide44Condition() {
        try {
            return ((LabelModel)PhoneScreenFactory.getModel(30013)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelConnectedSingleScreenNameHide45Condition() {
        try {
            return ((LabelModel)PhoneScreenFactory.getModel(30013)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelDialingSingleScreenNameUnknownHide46Condition() {
        try {
            return ((LabelModel)PhoneScreenFactory.getModel(30146)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelDialingSingleScreenNameHide47Condition() {
        try {
            return ((LabelModel)PhoneScreenFactory.getModel(30146)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelDisconnectMp2ScreenNameUnknownHide56Condition() {
        try {
            return ((LabelModel)PhoneScreenFactory.getModel(30151)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelDisconnectMp2ScreenNameHide57Condition() {
        try {
            return ((LabelModel)PhoneScreenFactory.getModel(30151)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelDisconnectSingleScreenNameUnknownHide43Condition() {
        try {
            return ((LabelModel)PhoneScreenFactory.getModel(30151)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelDisconnectSingleScreenNameHide42Condition() {
        try {
            return ((LabelModel)PhoneScreenFactory.getModel(30151)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelIncomingCall11ScreenNameUnknownHide76Condition() {
        try {
            return ((LabelModel)PhoneScreenFactory.getModel(30171)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelIncomingCall11ScreenSubTitleHide77Condition() {
        try {
            return ((LabelModel)PhoneScreenFactory.getModel(30171)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelIncomingCall12ScreenNameUnknownHide762Condition() {
        try {
            return ((LabelModel)PhoneScreenFactory.getModel(30171)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelIncomingCall12ScreenSubTitleHide772Condition() {
        try {
            return ((LabelModel)PhoneScreenFactory.getModel(30171)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelIncomingCall21ScreenConnectedLabelHide79Condition() {
        try {
            return ((LabelModel)PhoneScreenFactory.getModel(30013)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelIncomingCall21ScreenConnectedLabelUnknownHide78Condition() {
        try {
            return ((LabelModel)PhoneScreenFactory.getModel(30013)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelIncomingCall21ScreenSubTitleHide7722Condition() {
        try {
            return ((LabelModel)PhoneScreenFactory.getModel(30171)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelIncomingCall21ScreenNameUnknownHide7622Condition() {
        try {
            return ((LabelModel)PhoneScreenFactory.getModel(30171)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelIncomingCall22ScreenConnectedLabelHide792Condition() {
        try {
            return ((LabelModel)PhoneScreenFactory.getModel(30013)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelIncomingCall22ScreenConnectedLabelUnknownHide782Condition() {
        try {
            return ((LabelModel)PhoneScreenFactory.getModel(30013)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelIncomingCall22ScreenSubTitleHide77222Condition() {
        try {
            return ((LabelModel)PhoneScreenFactory.getModel(30171)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelIncomingCall22ScreenNameUnknownHide76222Condition() {
        try {
            return ((LabelModel)PhoneScreenFactory.getModel(30171)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelIncomingCall3OffScreenNameUnknownHide762423Condition() {
        try {
            return ((LabelModel)PhoneScreenFactory.getModel(30171)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelIncomingCall3OffScreenSubTitleHide7723Condition() {
        try {
            return ((LabelModel)PhoneScreenFactory.getModel(30171)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelIncomingCall3OffScreenOnHoldUnknownHide80Condition() {
        try {
            return ((LabelModel)PhoneScreenFactory.getModel(30195)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelIncomingCall3OffScreenOnHoldHide81Condition() {
        try {
            return ((LabelModel)PhoneScreenFactory.getModel(30195)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelIncomingCall4OffScreenConnectedLabelUnknownHide83Condition() {
        try {
            return ((LabelModel)PhoneScreenFactory.getModel(30013)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelIncomingCall4OffScreenConnectedLabelHide84Condition() {
        try {
            return ((LabelModel)PhoneScreenFactory.getModel(30013)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelIncomingCall4OffScreenNameUnknownHide762422Condition() {
        try {
            return ((LabelModel)PhoneScreenFactory.getModel(30171)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelIncomingCall4OffScreenSubTitleHide7724Condition() {
        try {
            return ((LabelModel)PhoneScreenFactory.getModel(30171)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelIncomingCall4OffScreenOnHoldUnknownHide8022Condition() {
        try {
            return ((LabelModel)PhoneScreenFactory.getModel(30195)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelIncomingCall4OffScreenOnHoldHide82Condition() {
        try {
            return ((LabelModel)PhoneScreenFactory.getModel(30195)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelInitWaitScreenSkNELabelEOLNADpresentCondition() {
        try {
            return SysConst.getSysConst(56) == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelInitWaitScreenSkSELabelHideifNoNadCondition() {
        try {
            return SysConst.getSysConst(56) == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelInitWaitScreenSkSELabelOnOffModeCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30214)).getValue() == 14;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelInitWaitScreenSkSEOnOffModeCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30214)).getValue() == 14;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemAdrDownloadFinishedScreenSkSWDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemAdrListScreenMenuInfiniteSDSListImagesshownCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(48)).getValue() == 2 || ((ChoiceModel)PhoneScreenFactory.getModel(48)).getValue() == 4 || ((ChoiceModel)PhoneScreenFactory.getModel(48)).getValue() == 6 || ((ChoiceModel)PhoneScreenFactory.getModel(48)).getValue() == 7;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemAdrListScreenSkSEGreyoutskCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0 && ((ChoiceModel)PhoneScreenFactory.getModel(30015)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemAdrListScreenSkSWDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemAdrListScreenImageCellRoamingCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30224)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemAdrListScreenSearchEntryGreyOutCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30316)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemAdrNaScreenSkSWDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemAdrNumScreenSkSWDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemAdrNumScreenSkSESelectedNumberCondition() {
        try {
            return ((LabelModel)PhoneScreenFactory.getModel(30229)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemAdrNumDelete1ScreenSkSWDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemAdrNumDelete2ScreenSkSWDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemAdrNumEditScreenSkSWDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemAdrNumEditEmptyScreenSkSWDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemAdrNumEditImportScreenSkSWDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemAdrNumEditListScreenSkSWDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemAdrNumEditMainScreenSkSWDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemAdrNumOptionsMainScreenSkSWDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemAdrNumOptionsMainScreenAddNumberNumberListGT4Condition() {
        try {
            return ((ListModel)PhoneScreenFactory.getModel(30320)).getLength() > 4;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemAdrSearchScreenSkSEGreyoutskDialCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemAdrSearchScreenSkSWDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemAdrSearchCNScreenSkSEGreyoutskDialCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemAdrSearchCNScreenSkSWDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemAdrSearchJPScreenSkSEGreyoutskDialCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemAdrSearchJPScreenSkSWDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemCallDeleteAll1ScreenSkSWDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemCallDeleteAll2ScreenSkSWDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemCallDeleteDialed1ScreenSkSWCallNotActiveCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemCallDeleteDialed2ScreenSkSWDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemCallDeleteMainScreenSkSWDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemCallDeleteMainScreenDeleteCalllistGreyout49Condition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30111)).getValue() == 0 && ((ChoiceModel)PhoneScreenFactory.getModel(30105)).getValue() == 0 && ((ChoiceModel)PhoneScreenFactory.getModel(30108)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemCallDeleteMainScreenDialedNumbersGreyout50Condition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30105)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemCallDeleteMainScreenMissedCallsGreyout57Condition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30108)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemCallDeleteMainScreenRecievedCallsGreyout58Condition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30111)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemCallDeleteMissed1ScreenSkSWDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemCallDeleteMissed2ScreenSkSWDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemCallDeleteRecieved1ScreenSkSWDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemCallDeleteRecieved2ScreenSkSWDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemCallMainScreenDeleteCallListsGreyOutIfAllEmptyCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30111)).getValue() == 0 && ((ChoiceModel)PhoneScreenFactory.getModel(30105)).getValue() == 0 && ((ChoiceModel)PhoneScreenFactory.getModel(30108)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemCallMainScreenDeleteCallListsEOLNADpresentCondition() {
        try {
            return SysConst.getSysConst(56) == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemCallMainScreenSkSEDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemCallMainScreenSkSWDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemCallMainScreenDialedNumbersGreyout8Condition() {
        try {
            return ((BufferedListModel)PhoneScreenFactory.getModel(30103)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemCallMainScreenMissedCallsGreyout2Condition() {
        try {
            return ((BufferedListModel)PhoneScreenFactory.getModel(30106)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemCallMainScreenRecievedCallsGreyout3Condition() {
        try {
            return ((BufferedListModel)PhoneScreenFactory.getModel(30109)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemCallOptionsDelete1ScreenSkSWDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemCallOptionsDelete2ScreenSkSWDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemCallOptionsMainScreenSkSWDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemCallOptionsMainScreenSkSEDisable362Condition() {
        try {
            return ((LabelModel)PhoneScreenFactory.getModel(30229)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemCallOptionsMainScreenStoreGreyoutCondition() {
        try {
            return ((LabelModel)PhoneScreenFactory.getModel(30229)).getLength() == 0 || ((ChoiceModel)PhoneScreenFactory.getModel(30363)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemCallOptionsMainScreenCallGreyOut6Condition() {
        try {
            return ((LabelModel)PhoneScreenFactory.getModel(30229)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemCallOptionsMainScreenDeleteDisable37Condition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30337)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemCallregisterNAScreenSkSEDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemCallregisterNAScreenSkSWDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemDialedScreenMenuSDSListImagesshownCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(48)).getValue() == 2 || ((ChoiceModel)PhoneScreenFactory.getModel(48)).getValue() == 4 || ((ChoiceModel)PhoneScreenFactory.getModel(48)).getValue() == 6 || ((ChoiceModel)PhoneScreenFactory.getModel(48)).getValue() == 7;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemDialedScreenSkSWDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemDialedScreenSkSEGreyOutIfUnknownCondition() {
        try {
            return ((LabelModel)PhoneScreenFactory.getModel(30229)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemDialedNaScreenSkSEDisableIfNoCallCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemDialedNaScreenSkSWDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemMainScreenSkNELabelEOLNADpresentCondition() {
        try {
            return SysConst.getSysConst(56) == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemMainScreenSkNEGreyoutSKNECondition() {
        try {
            return SysConst.getSysConst(56) == 0 || ((ChoiceModel)PhoneScreenFactory.getModel(30338)).getValue() != 1 || ((ChoiceModel)PhoneScreenFactory.getModel(30353)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemMainScreenDeleteCallListsGreyOutIfAllEmptyCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30111)).getValue() == 0 && ((ChoiceModel)PhoneScreenFactory.getModel(30105)).getValue() == 0 && ((ChoiceModel)PhoneScreenFactory.getModel(30108)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemMainScreenDeleteCallListsEOLNADpresentCondition() {
        try {
            return SysConst.getSysConst(56) == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(65)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(86)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(86)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(86)).getValue() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemMainScreenSkSENoNumberToDIalCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemMainScreenSkSWDisableIfNoActiveCallCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemMainScreenDialedNumbersGreyout8Condition() {
        try {
            return ((BufferedListModel)PhoneScreenFactory.getModel(30103)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemMainScreenMissedCallsGreyout2Condition() {
        try {
            return ((BufferedListModel)PhoneScreenFactory.getModel(30106)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemMainScreenRecievedCallsGreyout3Condition() {
        try {
            return ((BufferedListModel)PhoneScreenFactory.getModel(30109)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemMainScreenSaveAdrGreyoutSaveAdrCondition() {
        try {
            return ((LabelModel)PhoneScreenFactory.getModel(30191)).getLength() == 0 || ((ChoiceModel)PhoneScreenFactory.getModel(30363)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemMainScreenImageCellRoamingCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30224)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemMainScreenAddressbookAbookReadyCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30363)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemMissedScreenMenuSDSListImagesshownCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(48)).getValue() == 2 || ((ChoiceModel)PhoneScreenFactory.getModel(48)).getValue() == 4 || ((ChoiceModel)PhoneScreenFactory.getModel(48)).getValue() == 6 || ((ChoiceModel)PhoneScreenFactory.getModel(48)).getValue() == 7;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemMissedScreenSkSWDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemMissedScreenSkSEGreyOut11Condition() {
        try {
            return ((LabelModel)PhoneScreenFactory.getModel(30229)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemReceivedScreenMenuSDSListImagesshownCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(48)).getValue() == 2 || ((ChoiceModel)PhoneScreenFactory.getModel(48)).getValue() == 4 || ((ChoiceModel)PhoneScreenFactory.getModel(48)).getValue() == 6 || ((ChoiceModel)PhoneScreenFactory.getModel(48)).getValue() == 7;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemReceivedScreenSkSWDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemReceivedScreenSkSEGreyOutMissedCondition() {
        try {
            return ((LabelModel)PhoneScreenFactory.getModel(30229)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemSaveAdrEditScreenSkSWDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemSaveAdrEditScreenSkSENonumberCondition() {
        try {
            return ((LabelModel)PhoneScreenFactory.getModel(30229)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemSaveAdrEditCNScreenSkSWDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemSaveAdrEditCNScreenSkSENonumberCondition() {
        try {
            return ((LabelModel)PhoneScreenFactory.getModel(30229)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemSaveAdrEditJPScreenSkSWDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemSaveAdrEditJPScreenSkSENonumberCondition() {
        try {
            return ((LabelModel)PhoneScreenFactory.getModel(30229)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemSaveAdrEntryFullScreenSkSWDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemSaveAdrFormScreenSkSWDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemSaveAdrFormScreenEditAbookDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30332)).getValue() == 1 || ((ChoiceModel)PhoneScreenFactory.getModel(30318)).getValue() == 0 && ((ChoiceModel)PhoneScreenFactory.getModel(30354)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemSaveAdrFormScreenSaveEntryGreyoutCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30332)).getValue() == 1 || ((ChoiceModel)PhoneScreenFactory.getModel(30318)).getValue() == 0 && ((ChoiceModel)PhoneScreenFactory.getModel(30354)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemSaveAdrFormScreenCategoryGreyout3Condition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30332)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemSaveAdrFormScreenTypeGreyout2Condition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30332)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemSaveAdrFormScreenFirstnameGreyout2Condition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30332)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemSaveAdrListScreenSkSWDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemSaveAdrListScreenSkSESelectedNumberCondition() {
        try {
            return ((LabelModel)PhoneScreenFactory.getModel(30229)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemSaveAdrListScreenNewEntryGreyOut100Condition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30318)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemSaveAdrSearchScreenSkSWDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemSaveAdrSearchScreenSkSESelectedCondition() {
        try {
            return ((LabelModel)PhoneScreenFactory.getModel(30229)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemSaveAdrSearchCNScreenSkSWDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemSaveAdrSearchCNScreenSkSESelectedCondition() {
        try {
            return ((LabelModel)PhoneScreenFactory.getModel(30229)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemSaveAdrSearchJPScreenSkSWDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemSaveAdrSearchJPScreenSkSESelectedCondition() {
        try {
            return ((LabelModel)PhoneScreenFactory.getModel(30229)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelMemSaveAdrSuccessScreenSkSWDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelNadNotFuncScreenSkNELabelEOLNADpresentCondition() {
        try {
            return SysConst.getSysConst(56) == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelNoConnectionMp2MsgScreenNameHide67Condition() {
        try {
            return ((LabelModel)PhoneScreenFactory.getModel(30151)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelNoConnectionMp2MsgScreenNameUnknownHide66Condition() {
        try {
            return ((LabelModel)PhoneScreenFactory.getModel(30151)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelNoConnectionMsgScreenNameUnknownHide48Condition() {
        try {
            return ((LabelModel)PhoneScreenFactory.getModel(30151)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelNoConnectionMsgScreenNameHide49Condition() {
        try {
            return ((LabelModel)PhoneScreenFactory.getModel(30151)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelNumberEditConnectedCC1ScreenMicOffMicOff22Condition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30182)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelNumberEditConnectedCC1ScreenDurationLabelMicOn2Condition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30182)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelNumberEditConnectedCC1ScreenSpellerRendererPrivacyMode7Condition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30215)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelNumberEditConnectedCC2ScreenMicOffMicOff23Condition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30182)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelNumberEditConnectedCC2ScreenDurationLabelMicOn3Condition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30182)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelNumberEditConnectedCC2ScreenSpellerRendererPrivacyMode6Condition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30215)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelNumberEditConnectedMp2ScreenNameLabelUnknownHide69Condition() {
        try {
            return ((LabelModel)PhoneScreenFactory.getModel(30013)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelNumberEditConnectedMp2ScreenNameLabelHide68Condition() {
        try {
            return ((LabelModel)PhoneScreenFactory.getModel(30013)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelNumberEditConnectedMp2ScreenMicOffMicOff2Condition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30182)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelNumberEditConnectedMp2ScreenDurationLabelMicOnCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30182)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelNumberEditConnectedMp2ScreenNameHoldUnknownHide71Condition() {
        try {
            return ((LabelModel)PhoneScreenFactory.getModel(30195)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelNumberEditConnectedMp2ScreenNameHoldHide70Condition() {
        try {
            return ((LabelModel)PhoneScreenFactory.getModel(30195)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelNumberEditConnectedMp2ScreenSpellerRendererPrivacyMode5Condition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30215)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelNumberEditConnectedSingleScreenNameLabelUnknownHide50Condition() {
        try {
            return ((LabelModel)PhoneScreenFactory.getModel(30013)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelNumberEditConnectedSingleScreenNameLabelHide51Condition() {
        try {
            return ((LabelModel)PhoneScreenFactory.getModel(30013)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelNumberEditConnectedSingleScreenMicOffMicOffCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30182)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelNumberEditConnectedSingleScreenDurationLabelMiconCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30182)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelNumberEditConnectedSingleScreenSpellerRendererPrivacyMode4Condition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30215)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelNumberEditConnectedSingleSOSScreenSpellerRendererPrivacyMode4Condition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30215)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelNumberEditHoldCCScreenSpellerRendererPrivacyMode3Condition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30215)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelNumberEditHoldMp2ScreenNameLabelUnknownHide59Condition() {
        try {
            return ((LabelModel)PhoneScreenFactory.getModel(30195)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelNumberEditHoldMp2ScreenNameLabelHide58Condition() {
        try {
            return ((LabelModel)PhoneScreenFactory.getModel(30195)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelNumberEditHoldMp2ScreenSpellerRendererPrivacyMode2Condition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30215)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelNumberEditSingleScreenSpellerRendererPrivacyModeCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30215)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelNwmScanScreenSkSELabelHideWithoutNADCondition() {
        try {
            return SysConst.getSysConst(56) == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelOffScreenTelephoneOnHide103Condition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30214)).getValue() == 13;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelOptionsCCConnected1ScreenHandsFreeEOLNADpresentCondition() {
        try {
            return SysConst.getSysConst(56) == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelOptionsCCConnected1ScreenHandsFreeGreyOut44Condition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30338)).getValue() == 0 || ((ListModel)PhoneScreenFactory.getModel(30047)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelOptionsCCConnected1ScreenMuteDemuteLabelGreyout7777Condition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30338)).getValue() == 0 && ((ChoiceModel)PhoneScreenFactory.getModel(30162)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelOptionsCCConnected1ScreenHoldConferenceGreyOut1Condition() {
        try {
            return (((ChoiceModel)PhoneScreenFactory.getModel(30308)).getValue() == 0 || ((ChoiceModel)PhoneScreenFactory.getModel(30305)).getValue() == 0) && ((ChoiceModel)PhoneScreenFactory.getModel(30338)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelOptionsCCConnected2ScreenHandsFreeEOLNADpresentCondition() {
        try {
            return SysConst.getSysConst(56) == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelOptionsCCConnected2ScreenHandsFreeGreyOut7Condition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30338)).getValue() == 0 || ((ListModel)PhoneScreenFactory.getModel(30047)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelOptionsCCConnected2ScreenDialNumberGreyout56Condition() {
        try {
            return ((LabelModel)PhoneScreenFactory.getModel(30191)).getLength() == 0 || (((ChoiceModel)PhoneScreenFactory.getModel(30308)).getValue() == 0 || ((ChoiceModel)PhoneScreenFactory.getModel(30305)).getValue() == 0) && ((ChoiceModel)PhoneScreenFactory.getModel(30338)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelOptionsCCConnected2ScreenResumeConferenceGreyOut23Condition() {
        try {
            return (((ChoiceModel)PhoneScreenFactory.getModel(30308)).getValue() == 0 || ((ChoiceModel)PhoneScreenFactory.getModel(30305)).getValue() == 0) && ((ChoiceModel)PhoneScreenFactory.getModel(30338)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelOptionsCCConnected3ScreenHandsFreeEOLNADpresentCondition() {
        try {
            return SysConst.getSysConst(56) == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelOptionsCCConnected3ScreenHandsFreeGreyOut8Condition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30338)).getValue() == 0 || ((ListModel)PhoneScreenFactory.getModel(30047)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelOptionsCCConnected3ScreenMuteDemuteLabelGreyout67Condition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30162)).getValue() == 1 && ((ChoiceModel)PhoneScreenFactory.getModel(30338)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelOptionsCCConnected3ScreenSwapCallsGreyOutMakelnCondition() {
        try {
            return (((ChoiceModel)PhoneScreenFactory.getModel(30308)).getValue() == 0 || ((ChoiceModel)PhoneScreenFactory.getModel(30305)).getValue() == 0) && ((ChoiceModel)PhoneScreenFactory.getModel(30338)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelOptionsCCConnected3ScreenConferenceGreyOutCOnfCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30338)).getValue() == 0 && ((ChoiceModel)PhoneScreenFactory.getModel(30306)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelOptionsConnectedSingleScreenHandsFreeEOLNADpresentCondition() {
        try {
            return SysConst.getSysConst(56) == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelOptionsConnectedSingleScreenHandsFreeGreyOutCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30338)).getValue() == 0 || ((ListModel)PhoneScreenFactory.getModel(30047)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelOptionsConnectedSingleScreenNameUnknownHide54Condition() {
        try {
            return ((LabelModel)PhoneScreenFactory.getModel(30013)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelOptionsConnectedSingleScreenSubTitleHide55Condition() {
        try {
            return ((LabelModel)PhoneScreenFactory.getModel(30013)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelOptionsConnectedSingleScreenMuteDemuteMicrophoneGreyout64Condition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30338)).getValue() == 0 && ((ChoiceModel)PhoneScreenFactory.getModel(30162)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelOptionsConnectedSingleScreenDialNumberGreyout54Condition() {
        try {
            return ((LabelModel)PhoneScreenFactory.getModel(30191)).getLength() == 0 || (((ChoiceModel)PhoneScreenFactory.getModel(30308)).getValue() == 0 || ((ChoiceModel)PhoneScreenFactory.getModel(30305)).getValue() == 0) && ((ChoiceModel)PhoneScreenFactory.getModel(30338)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelOptionsConnectedSingleScreenHoldCallGreyOut2Condition() {
        try {
            return (((ChoiceModel)PhoneScreenFactory.getModel(30308)).getValue() == 0 || ((ChoiceModel)PhoneScreenFactory.getModel(30305)).getValue() == 0) && ((ChoiceModel)PhoneScreenFactory.getModel(30338)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelOptionsHoldMp2ScreenHandsFreeEOLNADpresentCondition() {
        try {
            return SysConst.getSysConst(56) == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelOptionsHoldMp2ScreenHandsFreeGreyOut22Condition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30338)).getValue() == 0 || ((ListModel)PhoneScreenFactory.getModel(30047)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelOptionsHoldMp2ScreenDialDisabledialbuttonCondition() {
        try {
            return ((SpellerModel)PhoneScreenFactory.getModel(30190)).getText().equals("");
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelOptionsHoldMp2ScreenNameUnknownHide74Condition() {
        try {
            return ((LabelModel)PhoneScreenFactory.getModel(30195)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelOptionsHoldMp2ScreenSubTitleHide75Condition() {
        try {
            return ((LabelModel)PhoneScreenFactory.getModel(30195)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelOptionsMp21ScreenHandsFreeEOLNADpresentCondition() {
        try {
            return SysConst.getSysConst(56) == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelOptionsMp21ScreenHandsFreeGreyOut4Condition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30338)).getValue() == 0 || ((ListModel)PhoneScreenFactory.getModel(30047)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelOptionsMp21ScreenDialGreyout55Condition() {
        try {
            return ((LabelModel)PhoneScreenFactory.getModel(30191)).getLength() == 0 || (((ChoiceModel)PhoneScreenFactory.getModel(30308)).getValue() == 0 || ((ChoiceModel)PhoneScreenFactory.getModel(30305)).getValue() == 0) && ((ChoiceModel)PhoneScreenFactory.getModel(30338)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelOptionsMp21ScreenNameUnknownHide73Condition() {
        try {
            return ((LabelModel)PhoneScreenFactory.getModel(30195)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelOptionsMp21ScreenNameHide72Condition() {
        try {
            return ((LabelModel)PhoneScreenFactory.getModel(30195)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelOptionsMp21ScreenGetHeldCallGreyOutCr2Condition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30308)).getValue() == 0 || ((ChoiceModel)PhoneScreenFactory.getModel(30305)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelOptionsMp22ScreenHandsFreeEOLNADpresentCondition() {
        try {
            return SysConst.getSysConst(56) == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelOptionsMp22ScreenHandsFreeGreyOut5Condition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30338)).getValue() == 0 || ((ListModel)PhoneScreenFactory.getModel(30047)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelOptionsMp22ScreenMuteDemuteLabelGreyout65Condition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30162)).getValue() == 1 && ((ChoiceModel)PhoneScreenFactory.getModel(30338)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelOptionsMp22ScreenSwapCallsGreyOutCr3Condition() {
        try {
            return (((ChoiceModel)PhoneScreenFactory.getModel(30305)).getValue() == 0 || ((ChoiceModel)PhoneScreenFactory.getModel(30308)).getValue() == 0) && ((ChoiceModel)PhoneScreenFactory.getModel(30338)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelOptionsMp22ScreenJoinConferenceGreyOutCrCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30306)).getValue() == 0 && ((ChoiceModel)PhoneScreenFactory.getModel(30338)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelPhoneReconnectScreenReceiverRightEnabledEOLNADpresentCondition() {
        try {
            return SysConst.getSysConst(56) == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelPhoneReconnectScreenSkSELabelHideCondition() {
        try {
            return SysConst.getSysConst(56) == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelPhoneReconnectScreenSkSEHideFOrSmalBasicCondition() {
        try {
            return SysConst.getSysConst(56) == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelPinEditScreenPinChoiceLabelHideif63Condition() {
        try {
            return ((LabelModel)PhoneScreenFactory.getModel(30210)).getText().equals("63");
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelPinWrongScreenSkSELabelHide101Condition() {
        try {
            return SysConst.getSysConst(56) == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelPinWrongScreenSkSEHideFOrSmalBasicCondition() {
        try {
            return SysConst.getSysConst(56) == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelServiceCodeFailedScreenSkSWDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelServiceCodeRequestScreenSkSWDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelServiceCodeStructured1ScreenSkSWDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelServiceCodeStructured2ScreenSkSWDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelServiceCodeStructured3ScreenSkSWDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelServiceCodeStructured4ScreenSkSWDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelServiceCodeStructured4ScreenSnetworkdependentShow3Condition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30094)).getValue() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelServiceCodeStructured4ScreenSdeactivatedShow2Condition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30094)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelServiceCodeStructured4ScreenSactivatedShow1Condition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30094)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelServiceCodeSuccessScreenSkSWDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelServiceCodeUnstructuredScreenSkSWDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSetupCallMainScreenCallInfoGreyoutCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30095)).getValue() == 0 && ((ChoiceModel)PhoneScreenFactory.getModel(30338)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSetupCallMainScreenCallInfoEOLNADpresentCondition() {
        try {
            return SysConst.getSysConst(56) == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSetupCallMainScreenThreeWayChoiceHidefornonnarCondition() {
        try {
            return SysConst.getSysConst(29) == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSetupCallMainScreenOwnNumberSendingGreyout3Condition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30338)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSetupCallMainScreenOwnNumberSendingEOLNADpresentCondition() {
        try {
            return SysConst.getSysConst(56) == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSetupCallMainScreenCallWaitingGreyout2Condition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30338)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSetupCallMainScreenCallWaitingEOLNADpresentCondition() {
        try {
            return SysConst.getSysConst(56) == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSetupCallMainScreenCallOrderingGreyOutCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30338)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSetupMainScreenNetworkSelectionGreyoutCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30214)).getValue() == 3 || ((ChoiceModel)PhoneScreenFactory.getModel(30338)).getValue() == 2 || ((ChoiceModel)PhoneScreenFactory.getModel(30338)).getValue() == 0 || ((ChoiceModel)PhoneScreenFactory.getModel(30176)).getValue() > 0 || ((ChoiceModel)PhoneScreenFactory.getModel(30095)).getValue() > 0 || ((ChoiceModel)PhoneScreenFactory.getModel(30214)).getValue() == 14;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSetupMainScreenNetworkSelectionEOLNADpresentCondition() {
        try {
            return SysConst.getSysConst(56) == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSetupMainScreenCallDivertingAusCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30214)).getValue() == 3 || ((ChoiceModel)PhoneScreenFactory.getModel(30338)).getValue() == 2 || ((ChoiceModel)PhoneScreenFactory.getModel(30338)).getValue() == 0 || ((ChoiceModel)PhoneScreenFactory.getModel(30176)).getValue() > 0 || ((ChoiceModel)PhoneScreenFactory.getModel(30095)).getValue() > 0 || ((ChoiceModel)PhoneScreenFactory.getModel(30214)).getValue() == 14;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSetupMainScreenCallDivertingEOLNADpresentCondition() {
        try {
            return SysConst.getSysConst(56) == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSetupMainScreenSmsSetupGreyoutCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30214)).getValue() == 3 || ((ChoiceModel)PhoneScreenFactory.getModel(30338)).getValue() == 0 || ((ChoiceModel)PhoneScreenFactory.getModel(30338)).getValue() == 2 || ((ChoiceModel)PhoneScreenFactory.getModel(30176)).getValue() > 0 || ((ChoiceModel)PhoneScreenFactory.getModel(30214)).getValue() == 14 || ((ChoiceModel)PhoneScreenFactory.getModel(30353)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSetupMainScreenSmsSetupEOLNADpresentCondition() {
        try {
            return SysConst.getSysConst(56) == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSetupMainScreenSecurityDisabledCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30214)).getValue() == 3 || ((ChoiceModel)PhoneScreenFactory.getModel(30338)).getValue() == 0 || ((ChoiceModel)PhoneScreenFactory.getModel(30338)).getValue() == 2 || ((ChoiceModel)PhoneScreenFactory.getModel(30095)).getValue() > 0 || ((ChoiceModel)PhoneScreenFactory.getModel(30214)).getValue() == 14 || ((ChoiceModel)PhoneScreenFactory.getModel(30176)).getValue() != 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSetupMainScreenSecurityEOLNADpresentCondition() {
        try {
            return SysConst.getSysConst(56) == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSetupMainScreenSwitchOnHideIfNoNadCondition() {
        try {
            return SysConst.getSysConst(56) == 0 || ((ChoiceModel)PhoneScreenFactory.getModel(30214)).getValue() != 3 || ((ChoiceModel)PhoneScreenFactory.getModel(30214)).getValue() == 13 || ((ChoiceModel)PhoneScreenFactory.getModel(30214)).getValue() == 14;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSetupMainScreenSwitchOffHideifNoNadCondition() {
        try {
            return SysConst.getSysConst(56) == 0 || ((ChoiceModel)PhoneScreenFactory.getModel(30214)).getValue() == 3 || ((ChoiceModel)PhoneScreenFactory.getModel(30214)).getValue() == 13;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSetupMainScreenCallBarringAusCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30214)).getValue() == 3 || ((ChoiceModel)PhoneScreenFactory.getModel(30338)).getValue() == 2 || ((ChoiceModel)PhoneScreenFactory.getModel(30338)).getValue() == 0 || ((ChoiceModel)PhoneScreenFactory.getModel(30176)).getValue() > 0 || ((ChoiceModel)PhoneScreenFactory.getModel(30095)).getValue() > 0 || ((ChoiceModel)PhoneScreenFactory.getModel(30214)).getValue() == 14;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSetupMainScreenPhoneSettingsGreyoutCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30095)).getValue() > 0 || ((ChoiceModel)PhoneScreenFactory.getModel(30214)).getValue() == 3 || ((ChoiceModel)PhoneScreenFactory.getModel(30214)).getValue() == 14;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSetupMainScreenVoiceMailboxAusCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30214)).getValue() == 3 || ((ChoiceModel)PhoneScreenFactory.getModel(30338)).getValue() == 2 || ((ChoiceModel)PhoneScreenFactory.getModel(30346)).getValue() == 0 || ((ChoiceModel)PhoneScreenFactory.getModel(30176)).getValue() > 0 || ((ChoiceModel)PhoneScreenFactory.getModel(30176)).getValue() < 0 || ((ChoiceModel)PhoneScreenFactory.getModel(30214)).getValue() == 14;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSetupMainScreenCallRelatedAusgrauenCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30214)).getValue() == 3 || ((ChoiceModel)PhoneScreenFactory.getModel(30176)).getValue() != 0 || ((ChoiceModel)PhoneScreenFactory.getModel(30214)).getValue() == 14;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSetupNetMainScreenNetworkSelectionGreyoutautoodercallstateidleCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30184)).getValue() == 0 || ((ChoiceModel)PhoneScreenFactory.getModel(30095)).getValue() > 0 || ((ChoiceModel)PhoneScreenFactory.getModel(30176)).getValue() > 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSetupNetMainScreenNetworkLabelForbiddenForbiddenCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30208)).getValue() == 4;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSetupNetMainScreenNetworkLabelRoamingRoaming2Condition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30208)).getValue() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSetupNetMainScreenNetworkLabelNormalCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30208)).getValue() != 2 && ((ChoiceModel)PhoneScreenFactory.getModel(30208)).getValue() != 4;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSetupPhoneCallVolumeScreenVolumeDisableCondition() {
        try {
            return ((RangeModel)PhoneScreenFactory.getModel(100029)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition() {
        try {
            return SysConst.getSysConst(43) == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition() {
        try {
            return SysConst.getSysConst(43) == 1 && ((ChoiceModel)PhoneScreenFactory.getModel(61)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSetupPhoneMainScreenShutDownDelayHideIfNoNadAvailableCondition() {
        try {
            return SysConst.getSysConst(56) == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSetupPhoneMainScreenIdNummerHideIfNoNadCondition() {
        try {
            return SysConst.getSysConst(56) == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSetupPhoneMainScreenRingToneGreyoutCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30338)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSetupPhoneMainScreenRingToneEOLNADpresentCondition() {
        try {
            return SysConst.getSysConst(56) == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(61)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(61)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(79)).getStatus() == 0 || ((ChoiceModel)PhoneScreenFactory.getModel(61)).getValue() != 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(79)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSetupPhoneMainScreenTelVolumeGreyOutCondition() {
        try {
            return ((RangeModel)PhoneScreenFactory.getModel(100026)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSetupPhoneMainScreenTelCallVolumeGreyOutCondition() {
        try {
            return ((RangeModel)PhoneScreenFactory.getModel(100029)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSetupPhoneVolumeScreenSubTitleDisable23Condition() {
        try {
            return ((RangeModel)PhoneScreenFactory.getModel(39)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSetupPhoneVolumeScreenVolumeDisableCondition() {
        try {
            return ((RangeModel)PhoneScreenFactory.getModel(100026)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSetupVoiceMailboxListScreenSearchEntryGrayoutCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30316)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSimNotAttachedScreenSearchMobileGreyoutifnobtCondition() {
        try {
            return SysConst.getSysConst(43) == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsDeleteAll1ScreenSkSEDisableifnocallCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsDeleteAll1ScreenSkSWDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsDeleteAllNOKScreenSkSEDisabelIfNoCallCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsDeleteAllNOKScreenSkSWDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsDeleteAllOKScreenSkSEDisabelIfNoCallCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsDeleteAllOKScreenSkSWDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsDeleteAllWaitScreenSkSEDisabelIfNoCallCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsDeleteAllWaitScreenSkSWDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsDeleteInbox1ScreenSkSEDisabelNoCallCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsDeleteInbox1ScreenSkSWDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsDeleteInboxNOKScreenSkSEDisableNoCallCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsDeleteInboxNOKScreenSkSWDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsDeleteInboxOKScreenSkSEDisableNoCallCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsDeleteInboxOKScreenSkSWDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsDeleteInboxWaitScreenSkSEDisableNoCallCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsDeleteInboxWaitScreenSkSWDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsDeleteMainScreenSkSEDisableNoCallCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsDeleteMainScreenSkSWDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsDeleteMainScreenDeleteMessageGreyOutIfEmptyCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30259)).getValue() == 1 && ((ChoiceModel)PhoneScreenFactory.getModel(30249)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsDeleteMainScreenInboxGreyout1032Condition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30249)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsDeleteMainScreenOutboxGreyout1132Condition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30259)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsDeleteOutbox1ScreenSkSEDisableNoCallCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsDeleteOutbox1ScreenSkSWDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsDeleteOutboxNOKScreenSkSEDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsDeleteOutboxNOKScreenSkSWDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsDeleteOutboxOKScreenSkSEDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsDeleteOutboxOKScreenSkSWDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsDeleteOutboxWaitScreenSkSEDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsDeleteOutboxWaitScreenSkSWDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsDeleteTemplates1ScreenSkSEDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsDeleteTemplates1ScreenSkSWDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsDeleteTemplates2ScreenSkSEDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsDeleteTemplates2ScreenSkSWDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsListAnswerMainScreenSkSEDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsListAnswerMainScreenSkSWDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsListAnswerTemplateScreenSkSEDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsListAnswerTemplateScreenSkSWDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsListDelete1ScreenSkSEDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsListDelete1ScreenSkSWDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsListDeleteNOKScreenSkSEDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsListDeleteNOKScreenSkSWDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsListDeleteOKScreenSkSEDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsListDeleteOKScreenSkSWDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsListDeleteWaitScreenSkSEDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsListDeleteWaitScreenSkSWDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsListDetailScreenSkSEDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsListDetailScreenSkSWDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsListDetailNaScreenSkSEDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsListDetailNaScreenSkSWDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsListDetailNaNOKScreenSkSEDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsListDetailNaNOKScreenSkSWDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsListDetailNaOKScreenSkSEDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsListDetailNaOKScreenSkSWDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsListDetailNaWaitScreenSkSEDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsListDetailNaWaitScreenSkSWDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsListDetailStatusreportScreenSkSEDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsListDetailStatusreportScreenSkSWDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsListMainInboxScreenSkSEGreyOutCondition() {
        try {
            return ((LabelModel)PhoneScreenFactory.getModel(30229)).getLength() == 0 && ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsListMainInboxScreenSkSWDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsListMainOutboxScreenSkSEGreyOutCondition() {
        try {
            return ((LabelModel)PhoneScreenFactory.getModel(30229)).getLength() == 0 && ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsListMainOutboxScreenSkSWDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsListNumberScreenSkSEDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsListNumberScreenSkSWDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsListOptionsMainScreenSkSEDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsListOptionsMainScreenSkSWDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsListOptionsMainScreenCallGreyout4Condition() {
        try {
            return (((ChoiceModel)PhoneScreenFactory.getModel(30095)).getValue() == 0 || ((ChoiceModel)PhoneScreenFactory.getModel(30095)).getValue() == 5 || ((ChoiceModel)PhoneScreenFactory.getModel(30095)).getValue() == 14) && ((ChoiceModel)PhoneScreenFactory.getModel(30251)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsListOptionsMainScreenCallHideSOP1OutboxCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30274)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsListOptionsMainScreenStoreTemplateStatusReportCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30251)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsListOptionsMainScreenExtractNumberGreyOutCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30251)).getValue() == 1 || ((ListModel)PhoneScreenFactory.getModel(30254)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsListOptionsMainScreenReplyGreyOutforReportCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30251)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsListOptionsMainScreenReplyHideforSop22Condition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30274)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsMainScreenSkSEDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsMainScreenSkSWDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsMainScreenDeleteMessageGreyOutIfAllListsEmptyCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30259)).getValue() == 1 && ((ChoiceModel)PhoneScreenFactory.getModel(30249)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsMainScreenInboxGreyout10Condition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30249)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsMainScreenOutboxGreyout11Condition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30259)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsSendEditScreenSkSESelNumberemptyCondition() {
        try {
            return ((LabelModel)PhoneScreenFactory.getModel(30229)).getLength() == 0 || ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsSendEditScreenSkSWDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsSendErrorScreenSkSEDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsSendErrorScreenSkSWDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsSendListScreenSkSESelectedNumberCondition() {
        try {
            return ((LabelModel)PhoneScreenFactory.getModel(30229)).getLength() == 0 && ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsSendListScreenSkSWDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsSendNumbersScreenSkSESelNumberCondition() {
        try {
            return ((LabelModel)PhoneScreenFactory.getModel(30229)).getLength() == 0 && ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsSendNumbersScreenSkSWDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsSendOkScreenSkSEDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsSendOkScreenSkSWDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsSendOkSaveErrorScreenSkSEDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsSendOkSaveErrorScreenSkSWDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsSendSearchScreenSkSEDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsSendSearchScreenSkSWDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsSendSearchCNScreenSkSEDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsSendSearchCNScreenSkSWDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsSendSearchJPScreenSkSEDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsSendSearchJPScreenSkSWDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsSendWaitScreenSkSEDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsSendWaitScreenSkSWDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsTemplatesDetailScreenSkSEDisablenocallCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsTemplatesDetailScreenSkSWDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsTemplatesDetailScreenDeleteGreyout44Condition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30278)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsTemplatesMainScreenSkSEDisableifnocallCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSmsTemplatesMainScreenSkSWDisableCondition() {
        try {
            return ((ChoiceModel)PhoneScreenFactory.getModel(30048)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSosDlgScreenSkSELabelHide102Condition() {
        try {
            return SysConst.getSysConst(52) == 1 || SysConst.getSysConst(52) == 2 || SysConst.getSysConst(52) == 3;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateTelSosDlgScreenSkSENotBasicCondition() {
        try {
            return SysConst.getSysConst(52) == 1 || SysConst.getSysConst(52) == 2 || SysConst.getSysConst(52) == 3;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    public void executeCondition(int n, int n2, HMIView[] hMIViewArray) {
        switch (n2) {
            case 30044: {
                this.executeConditiontelAutomaticRedialMp2Screen(n, hMIViewArray);
                break;
            }
            case 30038: {
                this.executeConditiontelAutomaticRedialSingleScreen(n, hMIViewArray);
                break;
            }
            case 30282: {
                this.executeConditiontelBtErrScreen(n, hMIViewArray);
                break;
            }
            case 30102: {
                this.executeConditiontelBuildConnCCScreen(n, hMIViewArray);
                break;
            }
            case 30042: {
                this.executeConditiontelBuildConnMp2Screen(n, hMIViewArray);
                break;
            }
            case 30098: {
                this.executeConditiontelConnectedCC1Screen(n, hMIViewArray);
                break;
            }
            case 30103: {
                this.executeConditiontelConnectedCC2Screen(n, hMIViewArray);
                break;
            }
            case 30043: {
                this.executeConditiontelConnectedMp2Screen(n, hMIViewArray);
                break;
            }
            case 30006: {
                this.executeConditiontelConnectedSingleScreen(n, hMIViewArray);
                break;
            }
            case 30007: {
                this.executeConditiontelDialingSingleScreen(n, hMIViewArray);
                break;
            }
            case 30100: {
                this.executeConditiontelDisconnectCCScreen(n, hMIViewArray);
                break;
            }
            case 30040: {
                this.executeConditiontelDisconnectMp2Screen(n, hMIViewArray);
                break;
            }
            case 30005: {
                this.executeConditiontelDisconnectSingleScreen(n, hMIViewArray);
                break;
            }
            case 30284: {
                this.executeConditiontelErrorAllScreen(n, hMIViewArray);
                break;
            }
            case 30033: {
                this.executeConditiontelErrorNANetScreen(n, hMIViewArray);
                break;
            }
            case 30032: {
                this.executeConditiontelErrorNAPhoneScreen(n, hMIViewArray);
                break;
            }
            case 30283: {
                this.executeConditiontelErrorSystemBusyScreen(n, hMIViewArray);
                break;
            }
            case 30058: {
                this.executeConditiontelIncomingCall11Screen(n, hMIViewArray);
                break;
            }
            case 30280: {
                this.executeConditiontelIncomingCall12Screen(n, hMIViewArray);
                break;
            }
            case 30059: {
                this.executeConditiontelIncomingCall21Screen(n, hMIViewArray);
                break;
            }
            case 30281: {
                this.executeConditiontelIncomingCall22Screen(n, hMIViewArray);
                break;
            }
            case 30060: {
                this.executeConditiontelIncomingCall3OffScreen(n, hMIViewArray);
                break;
            }
            case 30061: {
                this.executeConditiontelIncomingCall4OffScreen(n, hMIViewArray);
                break;
            }
            case 30002: {
                this.executeConditiontelInitWaitScreen(n, hMIViewArray);
                break;
            }
            case 30028: {
                this.executeConditiontelMeOffScreen(n, hMIViewArray);
                break;
            }
            case 30289: {
                this.executeConditiontelMemAdrDownloadFinishedScreen(n, hMIViewArray);
                break;
            }
            case 30011: {
                this.executeConditiontelMemAdrListScreen(n, hMIViewArray);
                break;
            }
            case 30151: {
                this.executeConditiontelMemAdrNaScreen(n, hMIViewArray);
                break;
            }
            case 30074: {
                this.executeConditiontelMemAdrNumScreen(n, hMIViewArray);
                break;
            }
            case 30195: {
                this.executeConditiontelMemAdrNumDelete1Screen(n, hMIViewArray);
                break;
            }
            case 30197: {
                this.executeConditiontelMemAdrNumDelete2Screen(n, hMIViewArray);
                break;
            }
            case 30196: {
                this.executeConditiontelMemAdrNumEditScreen(n, hMIViewArray);
                break;
            }
            case 30216: {
                this.executeConditiontelMemAdrNumEditEmptyScreen(n, hMIViewArray);
                break;
            }
            case 30215: {
                this.executeConditiontelMemAdrNumEditImportScreen(n, hMIViewArray);
                break;
            }
            case 30217: {
                this.executeConditiontelMemAdrNumEditListScreen(n, hMIViewArray);
                break;
            }
            case 30207: {
                this.executeConditiontelMemAdrNumEditMainScreen(n, hMIViewArray);
                break;
            }
            case 30194: {
                this.executeConditiontelMemAdrNumOptionsMainScreen(n, hMIViewArray);
                break;
            }
            case 30073: {
                this.executeConditiontelMemAdrSearchScreen(n, hMIViewArray);
                break;
            }
            case 30303: {
                this.executeConditiontelMemAdrSearchCNScreen(n, hMIViewArray);
                break;
            }
            case 30302: {
                this.executeConditiontelMemAdrSearchJPScreen(n, hMIViewArray);
                break;
            }
            case 30239: {
                this.executeConditiontelMemCallDeleteAll1Screen(n, hMIViewArray);
                break;
            }
            case 30240: {
                this.executeConditiontelMemCallDeleteAll2Screen(n, hMIViewArray);
                break;
            }
            case 30233: {
                this.executeConditiontelMemCallDeleteDialed1Screen(n, hMIViewArray);
                break;
            }
            case 30236: {
                this.executeConditiontelMemCallDeleteDialed2Screen(n, hMIViewArray);
                break;
            }
            case 30232: {
                this.executeConditiontelMemCallDeleteMainScreen(n, hMIViewArray);
                break;
            }
            case 30234: {
                this.executeConditiontelMemCallDeleteMissed1Screen(n, hMIViewArray);
                break;
            }
            case 30237: {
                this.executeConditiontelMemCallDeleteMissed2Screen(n, hMIViewArray);
                break;
            }
            case 30235: {
                this.executeConditiontelMemCallDeleteRecieved1Screen(n, hMIViewArray);
                break;
            }
            case 30238: {
                this.executeConditiontelMemCallDeleteRecieved2Screen(n, hMIViewArray);
                break;
            }
            case 30227: {
                this.executeConditiontelMemCallMainScreen(n, hMIViewArray);
                break;
            }
            case 30230: {
                this.executeConditiontelMemCallOptionsDelete1Screen(n, hMIViewArray);
                break;
            }
            case 30231: {
                this.executeConditiontelMemCallOptionsDelete2Screen(n, hMIViewArray);
                break;
            }
            case 30229: {
                this.executeConditiontelMemCallOptionsMainScreen(n, hMIViewArray);
                break;
            }
            case 30050: {
                this.executeConditiontelMemCallregisterNAScreen(n, hMIViewArray);
                break;
            }
            case 30049: {
                this.executeConditiontelMemDialedScreen(n, hMIViewArray);
                break;
            }
            case 30228: {
                this.executeConditiontelMemDialedNaScreen(n, hMIViewArray);
                break;
            }
            case 30075: {
                this.executeConditiontelMemDisconnectScreen(n, hMIViewArray);
                break;
            }
            case 30001: {
                this.executeConditiontelMemMainScreen(n, hMIViewArray);
                break;
            }
            case 30048: {
                this.executeConditiontelMemMissedScreen(n, hMIViewArray);
                break;
            }
            case 30047: {
                this.executeConditiontelMemReceivedScreen(n, hMIViewArray);
                break;
            }
            case 30155: {
                this.executeConditiontelMemSaveAdrEditScreen(n, hMIViewArray);
                break;
            }
            case 30305: {
                this.executeConditiontelMemSaveAdrEditCNScreen(n, hMIViewArray);
                break;
            }
            case 30304: {
                this.executeConditiontelMemSaveAdrEditJPScreen(n, hMIViewArray);
                break;
            }
            case 30156: {
                this.executeConditiontelMemSaveAdrEntryFullScreen(n, hMIViewArray);
                break;
            }
            case 30154: {
                this.executeConditiontelMemSaveAdrFormScreen(n, hMIViewArray);
                break;
            }
            case 30152: {
                this.executeConditiontelMemSaveAdrListScreen(n, hMIViewArray);
                break;
            }
            case 30153: {
                this.executeConditiontelMemSaveAdrSearchScreen(n, hMIViewArray);
                break;
            }
            case 30306: {
                this.executeConditiontelMemSaveAdrSearchCNScreen(n, hMIViewArray);
                break;
            }
            case 30307: {
                this.executeConditiontelMemSaveAdrSearchJPScreen(n, hMIViewArray);
                break;
            }
            case 30157: {
                this.executeConditiontelMemSaveAdrSuccessScreen(n, hMIViewArray);
                break;
            }
            case 30278: {
                this.executeConditiontelNadNotFuncScreen(n, hMIViewArray);
                break;
            }
            case 30045: {
                this.executeConditiontelNoConnectionMp2MsgScreen(n, hMIViewArray);
                break;
            }
            case 30010: {
                this.executeConditiontelNoConnectionMsgScreen(n, hMIViewArray);
                break;
            }
            case 30025: {
                this.executeConditiontelNotConnectedScreen(n, hMIViewArray);
                break;
            }
            case 30027: {
                this.executeConditiontelNotFunctionalScreen(n, hMIViewArray);
                break;
            }
            case 30023: {
                this.executeConditiontelNotInstalledScreen(n, hMIViewArray);
                break;
            }
            case 30099: {
                this.executeConditiontelNumberEditConnectedCC1Screen(n, hMIViewArray);
                break;
            }
            case 30104: {
                this.executeConditiontelNumberEditConnectedCC2Screen(n, hMIViewArray);
                break;
            }
            case 30052: {
                this.executeConditiontelNumberEditConnectedMp2Screen(n, hMIViewArray);
                break;
            }
            case 30037: {
                this.executeConditiontelNumberEditConnectedSingleScreen(n, hMIViewArray);
                break;
            }
            case 30309: {
                this.executeConditiontelNumberEditConnectedSingleSOSScreen(n, hMIViewArray);
                break;
            }
            case 30101: {
                this.executeConditiontelNumberEditHoldCCScreen(n, hMIViewArray);
                break;
            }
            case 30041: {
                this.executeConditiontelNumberEditHoldMp2Screen(n, hMIViewArray);
                break;
            }
            case 30009: {
                this.executeConditiontelNumberEditSingleScreen(n, hMIViewArray);
                break;
            }
            case 30022: {
                this.executeConditiontelNwmScanScreen(n, hMIViewArray);
                break;
            }
            case 30024: {
                this.executeConditiontelOffScreen(n, hMIViewArray);
                break;
            }
            case 30109: {
                this.executeConditiontelOptionsCCConnected1Screen(n, hMIViewArray);
                break;
            }
            case 30110: {
                this.executeConditiontelOptionsCCConnected2Screen(n, hMIViewArray);
                break;
            }
            case 30111: {
                this.executeConditiontelOptionsCCConnected3Screen(n, hMIViewArray);
                break;
            }
            case 30112: {
                this.executeConditiontelOptionsCCMembersMainScreen(n, hMIViewArray);
                break;
            }
            case 30113: {
                this.executeConditiontelOptionsCCMembersOptScreen(n, hMIViewArray);
                break;
            }
            case 30163: {
                this.executeConditiontelOptionsCCTransferScreen(n, hMIViewArray);
                break;
            }
            case 30039: {
                this.executeConditiontelOptionsConnectedSingleScreen(n, hMIViewArray);
                break;
            }
            case 30054: {
                this.executeConditiontelOptionsHoldMp2Screen(n, hMIViewArray);
                break;
            }
            case 30164: {
                this.executeConditiontelOptionsMP2TransferScreen(n, hMIViewArray);
                break;
            }
            case 30053: {
                this.executeConditiontelOptionsMp21Screen(n, hMIViewArray);
                break;
            }
            case 30162: {
                this.executeConditiontelOptionsMp22Screen(n, hMIViewArray);
                break;
            }
            case 30161: {
                this.executeConditiontelOptionsSingleTransferScreen(n, hMIViewArray);
                break;
            }
            case 30275: {
                this.executeConditiontelPhoneReconnectScreen(n, hMIViewArray);
                break;
            }
            case 30221: {
                this.executeConditiontelPin2Screen(n, hMIViewArray);
                break;
            }
            case 30004: {
                this.executeConditiontelPinBlockedScreen(n, hMIViewArray);
                break;
            }
            case 30008: {
                this.executeConditiontelPinEditScreen(n, hMIViewArray);
                break;
            }
            case 30014: {
                this.executeConditiontelPinNew1Screen(n, hMIViewArray);
                break;
            }
            case 30015: {
                this.executeConditiontelPinNew2Screen(n, hMIViewArray);
                break;
            }
            case 30030: {
                this.executeConditiontelPinSaveScreen(n, hMIViewArray);
                break;
            }
            case 30031: {
                this.executeConditiontelPinSaveConfirmScreen(n, hMIViewArray);
                break;
            }
            case 30003: {
                this.executeConditiontelPinWrongScreen(n, hMIViewArray);
                break;
            }
            case 30222: {
                this.executeConditiontelPuk2Screen(n, hMIViewArray);
                break;
            }
            case 30223: {
                this.executeConditiontelPuk2BlockedScreen(n, hMIViewArray);
                break;
            }
            case 30016: {
                this.executeConditiontelPukBlockedScreen(n, hMIViewArray);
                break;
            }
            case 30012: {
                this.executeConditiontelPukEditScreen(n, hMIViewArray);
                break;
            }
            case 30165: {
                this.executeConditiontelPukPinWrongScreen(n, hMIViewArray);
                break;
            }
            case 30013: {
                this.executeConditiontelPukWrongScreen(n, hMIViewArray);
                break;
            }
            case 30158: {
                this.executeConditiontelScontactErrScreen(n, hMIViewArray);
                break;
            }
            case 30160: {
                this.executeConditiontelSeccoBlockedScreen(n, hMIViewArray);
                break;
            }
            case 30159: {
                this.executeConditiontelSeccoRequiredScreen(n, hMIViewArray);
                break;
            }
            case 30145: {
                this.executeConditiontelServiceCodeFailedScreen(n, hMIViewArray);
                break;
            }
            case 30143: {
                this.executeConditiontelServiceCodeRequestScreen(n, hMIViewArray);
                break;
            }
            case 30147: {
                this.executeConditiontelServiceCodeStructured1Screen(n, hMIViewArray);
                break;
            }
            case 30148: {
                this.executeConditiontelServiceCodeStructured2Screen(n, hMIViewArray);
                break;
            }
            case 30149: {
                this.executeConditiontelServiceCodeStructured3Screen(n, hMIViewArray);
                break;
            }
            case 30150: {
                this.executeConditiontelServiceCodeStructured4Screen(n, hMIViewArray);
                break;
            }
            case 30144: {
                this.executeConditiontelServiceCodeSuccessScreen(n, hMIViewArray);
                break;
            }
            case 30146: {
                this.executeConditiontelServiceCodeUnstructuredScreen(n, hMIViewArray);
                break;
            }
            case 30085: {
                this.executeConditiontelSetupBaringInAbroadScreen(n, hMIViewArray);
                break;
            }
            case 30090: {
                this.executeConditiontelSetupBarringActivateErrorScreen(n, hMIViewArray);
                break;
            }
            case 30086: {
                this.executeConditiontelSetupBarringActivateMainScreen(n, hMIViewArray);
                break;
            }
            case 30088: {
                this.executeConditiontelSetupBarringActivateReqScreen(n, hMIViewArray);
                break;
            }
            case 30091: {
                this.executeConditiontelSetupBarringActivatedScreen(n, hMIViewArray);
                break;
            }
            case 30106: {
                this.executeConditiontelSetupBarringCancelAllErrorScreen(n, hMIViewArray);
                break;
            }
            case 30108: {
                this.executeConditiontelSetupBarringCancelAllMainScreen(n, hMIViewArray);
                break;
            }
            case 30105: {
                this.executeConditiontelSetupBarringCancelAllReqScreen(n, hMIViewArray);
                break;
            }
            case 30092: {
                this.executeConditiontelSetupBarringCancelErrorScreen(n, hMIViewArray);
                break;
            }
            case 30087: {
                this.executeConditiontelSetupBarringCancelMainScreen(n, hMIViewArray);
                break;
            }
            case 30089: {
                this.executeConditiontelSetupBarringCancelReqScreen(n, hMIViewArray);
                break;
            }
            case 30093: {
                this.executeConditiontelSetupBarringCanceledScreen(n, hMIViewArray);
                break;
            }
            case 30107: {
                this.executeConditiontelSetupBarringCancelledAllScreen(n, hMIViewArray);
                break;
            }
            case 30097: {
                this.executeConditiontelSetupBarringCheckActiveScreen(n, hMIViewArray);
                break;
            }
            case 30095: {
                this.executeConditiontelSetupBarringCheckErrorScreen(n, hMIViewArray);
                break;
            }
            case 30096: {
                this.executeConditiontelSetupBarringCheckNotActiveScreen(n, hMIViewArray);
                break;
            }
            case 30094: {
                this.executeConditiontelSetupBarringCheckReqScreen(n, hMIViewArray);
                break;
            }
            case 30080: {
                this.executeConditiontelSetupBarringInScreen(n, hMIViewArray);
                break;
            }
            case 30084: {
                this.executeConditiontelSetupBarringInAllScreen(n, hMIViewArray);
                break;
            }
            case 30078: {
                this.executeConditiontelSetupBarringMainScreen(n, hMIViewArray);
                break;
            }
            case 30079: {
                this.executeConditiontelSetupBarringOutScreen(n, hMIViewArray);
                break;
            }
            case 30081: {
                this.executeConditiontelSetupBarringOutAllScreen(n, hMIViewArray);
                break;
            }
            case 30082: {
                this.executeConditiontelSetupBarringOutIntScreen(n, hMIViewArray);
                break;
            }
            case 30083: {
                this.executeConditiontelSetupBarringOutIntAbroadScreen(n, hMIViewArray);
                break;
            }
            case 30114: {
                this.executeConditiontelSetupCallMainScreen(n, hMIViewArray);
                break;
            }
            case 30115: {
                this.executeConditiontelSetupCallNumberScreen(n, hMIViewArray);
                break;
            }
            case 30172: {
                this.executeConditiontelSetupCallWaitingScreen(n, hMIViewArray);
                break;
            }
            case 30206: {
                this.executeConditiontelSetupDivertActivateEditScreen(n, hMIViewArray);
                break;
            }
            case 30200: {
                this.executeConditiontelSetupDivertActivateReqScreen(n, hMIViewArray);
                break;
            }
            case 30204: {
                this.executeConditiontelSetupDivertActivatedScreen(n, hMIViewArray);
                break;
            }
            case 30189: {
                this.executeConditiontelSetupDivertAllvoiceScreen(n, hMIViewArray);
                break;
            }
            case 30185: {
                this.executeConditiontelSetupDivertCancelAllReqScreen(n, hMIViewArray);
                break;
            }
            case 30198: {
                this.executeConditiontelSetupDivertCancelReqScreen(n, hMIViewArray);
                break;
            }
            case 30201: {
                this.executeConditiontelSetupDivertCancelledScreen(n, hMIViewArray);
                break;
            }
            case 30187: {
                this.executeConditiontelSetupDivertCancelledAllScreen(n, hMIViewArray);
                break;
            }
            case 30199: {
                this.executeConditiontelSetupDivertCheckReqScreen(n, hMIViewArray);
                break;
            }
            case 30202: {
                this.executeConditiontelSetupDivertChecked1Screen(n, hMIViewArray);
                break;
            }
            case 30203: {
                this.executeConditiontelSetupDivertChecked2Screen(n, hMIViewArray);
                break;
            }
            case 30188: {
                this.executeConditiontelSetupDivertDataScreen(n, hMIViewArray);
                break;
            }
            case 30191: {
                this.executeConditiontelSetupDivertFaxScreen(n, hMIViewArray);
                break;
            }
            case 30190: {
                this.executeConditiontelSetupDivertIfbusyScreen(n, hMIViewArray);
                break;
            }
            case 30183: {
                this.executeConditiontelSetupDivertMainScreen(n, hMIViewArray);
                break;
            }
            case 30288: {
                this.executeConditiontelSetupDivertNoReplScreen(n, hMIViewArray);
                break;
            }
            case 30205: {
                this.executeConditiontelSetupDivertNoReplyStatusScreen(n, hMIViewArray);
                break;
            }
            case 30192: {
                this.executeConditiontelSetupDivertNotreachScreen(n, hMIViewArray);
                break;
            }
            case 30184: {
                this.executeConditiontelSetupDivertVoiceScreen(n, hMIViewArray);
                break;
            }
            case 30051: {
                this.executeConditiontelSetupMainScreen(n, hMIViewArray);
                break;
            }
            case 30208: {
                this.executeConditiontelSetupNetMainScreen(n, hMIViewArray);
                break;
            }
            case 30214: {
                this.executeConditiontelSetupNetRequestScreen(n, hMIViewArray);
                break;
            }
            case 30209: {
                this.executeConditiontelSetupNetSearchScreen(n, hMIViewArray);
                break;
            }
            case 30210: {
                this.executeConditiontelSetupNetSearchManualScreen(n, hMIViewArray);
                break;
            }
            case 30211: {
                this.executeConditiontelSetupNetStatus1Screen(n, hMIViewArray);
                break;
            }
            case 30212: {
                this.executeConditiontelSetupNetStatus2Screen(n, hMIViewArray);
                break;
            }
            case 30213: {
                this.executeConditiontelSetupNetStatus3Screen(n, hMIViewArray);
                break;
            }
            case 30121: {
                this.executeConditiontelSetupNumberActivateErrorScreen(n, hMIViewArray);
                break;
            }
            case 30120: {
                this.executeConditiontelSetupNumberActivateReqScreen(n, hMIViewArray);
                break;
            }
            case 30122: {
                this.executeConditiontelSetupNumberActivatedScreen(n, hMIViewArray);
                break;
            }
            case 30124: {
                this.executeConditiontelSetupNumberCancelErrorScreen(n, hMIViewArray);
                break;
            }
            case 30123: {
                this.executeConditiontelSetupNumberCancelReqScreen(n, hMIViewArray);
                break;
            }
            case 30125: {
                this.executeConditiontelSetupNumberCanceledScreen(n, hMIViewArray);
                break;
            }
            case 30118: {
                this.executeConditiontelSetupNumberCheckActiveScreen(n, hMIViewArray);
                break;
            }
            case 30117: {
                this.executeConditiontelSetupNumberCheckErrorScreen(n, hMIViewArray);
                break;
            }
            case 30279: {
                this.executeConditiontelSetupNumberCheckNetScreen(n, hMIViewArray);
                break;
            }
            case 30119: {
                this.executeConditiontelSetupNumberCheckNotActiveScreen(n, hMIViewArray);
                break;
            }
            case 30116: {
                this.executeConditiontelSetupNumberCheckReqScreen(n, hMIViewArray);
                break;
            }
            case 30128: {
                this.executeConditiontelSetupNumberNetDepScreen(n, hMIViewArray);
                break;
            }
            case 30127: {
                this.executeConditiontelSetupNumberNetErrorScreen(n, hMIViewArray);
                break;
            }
            case 30126: {
                this.executeConditiontelSetupNumberNetReqScreen(n, hMIViewArray);
                break;
            }
            case 30310: {
                this.executeConditiontelSetupPhoneCallVolumeScreen(n, hMIViewArray);
                break;
            }
            case 30170: {
                this.executeConditiontelSetupPhoneFactoryErrScreen(n, hMIViewArray);
                break;
            }
            case 30168: {
                this.executeConditiontelSetupPhoneFactoryMainScreen(n, hMIViewArray);
                break;
            }
            case 30171: {
                this.executeConditiontelSetupPhoneFactoryOkScreen(n, hMIViewArray);
                break;
            }
            case 30169: {
                this.executeConditiontelSetupPhoneFactoryWaitScreen(n, hMIViewArray);
                break;
            }
            case 30252: {
                this.executeConditiontelSetupPhoneInfoScreen(n, hMIViewArray);
                break;
            }
            case 30046: {
                this.executeConditiontelSetupPhoneMainScreen(n, hMIViewArray);
                break;
            }
            case 30166: {
                this.executeConditiontelSetupPhoneToneScreen(n, hMIViewArray);
                break;
            }
            case 30253: {
                this.executeConditiontelSetupPhoneVolumeScreen(n, hMIViewArray);
                break;
            }
            case 30077: {
                this.executeConditiontelSetupSecurityMainScreen(n, hMIViewArray);
                break;
            }
            case 30140: {
                this.executeConditiontelSetupSecurityPinActiveScreen(n, hMIViewArray);
                break;
            }
            case 30135: {
                this.executeConditiontelSetupSecurityPinChangedScreen(n, hMIViewArray);
                break;
            }
            case 30129: {
                this.executeConditiontelSetupSecurityPinCurrentScreen(n, hMIViewArray);
                break;
            }
            case 30139: {
                this.executeConditiontelSetupSecurityPinEntryErrScreen(n, hMIViewArray);
                break;
            }
            case 30142: {
                this.executeConditiontelSetupSecurityPinEntryWaitScreen(n, hMIViewArray);
                break;
            }
            case 30308: {
                this.executeConditiontelSetupSecurityPinErrScreen(n, hMIViewArray);
                break;
            }
            case 30132: {
                this.executeConditiontelSetupSecurityPinErr1Screen(n, hMIViewArray);
                break;
            }
            case 30133: {
                this.executeConditiontelSetupSecurityPinErr2Screen(n, hMIViewArray);
                break;
            }
            case 30134: {
                this.executeConditiontelSetupSecurityPinErr3Screen(n, hMIViewArray);
                break;
            }
            case 30130: {
                this.executeConditiontelSetupSecurityPinNew1Screen(n, hMIViewArray);
                break;
            }
            case 30131: {
                this.executeConditiontelSetupSecurityPinNew2Screen(n, hMIViewArray);
                break;
            }
            case 30141: {
                this.executeConditiontelSetupSecurityPinNotActiveScreen(n, hMIViewArray);
                break;
            }
            case 30137: {
                this.executeConditiontelSetupSecurityPinSaveScreen(n, hMIViewArray);
                break;
            }
            case 30136: {
                this.executeConditiontelSetupSecurityPinSavedScreen(n, hMIViewArray);
                break;
            }
            case 30138: {
                this.executeConditiontelSetupSecurityPinStatusScreen(n, hMIViewArray);
                break;
            }
            case 30290: {
                this.executeConditiontelSetupSecurityPinWaitScreen(n, hMIViewArray);
                break;
            }
            case 30254: {
                this.executeConditiontelSetupSmsMainScreen(n, hMIViewArray);
                break;
            }
            case 30255: {
                this.executeConditiontelSetupSmsMemoryScreen(n, hMIViewArray);
                break;
            }
            case 30262: {
                this.executeConditiontelSetupSmsServiceEditScreen(n, hMIViewArray);
                break;
            }
            case 30263: {
                this.executeConditiontelSetupSmsServiceListScreen(n, hMIViewArray);
                break;
            }
            case 30167: {
                this.executeConditiontelSetupSwitchOffMainScreen(n, hMIViewArray);
                break;
            }
            case 30057: {
                this.executeConditiontelSetupVoiceMailboxEditScreen(n, hMIViewArray);
                break;
            }
            case 30218: {
                this.executeConditiontelSetupVoiceMailboxListScreen(n, hMIViewArray);
                break;
            }
            case 30056: {
                this.executeConditiontelSetupVoiceMailboxMainScreen(n, hMIViewArray);
                break;
            }
            case 30220: {
                this.executeConditiontelSetupVoiceMailboxNumbersScreen(n, hMIViewArray);
                break;
            }
            case 30219: {
                this.executeConditiontelSetupVoiceMailboxSearchScreen(n, hMIViewArray);
                break;
            }
            case 30181: {
                this.executeConditiontelSetupWaitingActivateErrorScreen(n, hMIViewArray);
                break;
            }
            case 30182: {
                this.executeConditiontelSetupWaitingActivatedScreen(n, hMIViewArray);
                break;
            }
            case 30180: {
                this.executeConditiontelSetupWaitingActivatelReqScreen(n, hMIViewArray);
                break;
            }
            case 30178: {
                this.executeConditiontelSetupWaitingCancelErrorScreen(n, hMIViewArray);
                break;
            }
            case 30177: {
                this.executeConditiontelSetupWaitingCancelReqScreen(n, hMIViewArray);
                break;
            }
            case 30179: {
                this.executeConditiontelSetupWaitingCanceledScreen(n, hMIViewArray);
                break;
            }
            case 30176: {
                this.executeConditiontelSetupWaitingCheckActiveScreen(n, hMIViewArray);
                break;
            }
            case 30174: {
                this.executeConditiontelSetupWaitingCheckErrorScreen(n, hMIViewArray);
                break;
            }
            case 30175: {
                this.executeConditiontelSetupWaitingCheckNotActiveScreen(n, hMIViewArray);
                break;
            }
            case 30173: {
                this.executeConditiontelSetupWaitingCheckReqScreen(n, hMIViewArray);
                break;
            }
            case 30026: {
                this.executeConditiontelSimNotAttachedScreen(n, hMIViewArray);
                break;
            }
            case 30035: {
                this.executeConditiontelSimNotAvailableScreen(n, hMIViewArray);
                break;
            }
            case 30036: {
                this.executeConditiontelSimNotFunctionalScreen(n, hMIViewArray);
                break;
            }
            case 30034: {
                this.executeConditiontelSimNotReadyScreen(n, hMIViewArray);
                break;
            }
            case 30270: {
                this.executeConditiontelSmsDeleteAll1Screen(n, hMIViewArray);
                break;
            }
            case 30298: {
                this.executeConditiontelSmsDeleteAllNOKScreen(n, hMIViewArray);
                break;
            }
            case 30271: {
                this.executeConditiontelSmsDeleteAllOKScreen(n, hMIViewArray);
                break;
            }
            case 30299: {
                this.executeConditiontelSmsDeleteAllWaitScreen(n, hMIViewArray);
                break;
            }
            case 30267: {
                this.executeConditiontelSmsDeleteInbox1Screen(n, hMIViewArray);
                break;
            }
            case 30294: {
                this.executeConditiontelSmsDeleteInboxNOKScreen(n, hMIViewArray);
                break;
            }
            case 30274: {
                this.executeConditiontelSmsDeleteInboxOKScreen(n, hMIViewArray);
                break;
            }
            case 30295: {
                this.executeConditiontelSmsDeleteInboxWaitScreen(n, hMIViewArray);
                break;
            }
            case 30266: {
                this.executeConditiontelSmsDeleteMainScreen(n, hMIViewArray);
                break;
            }
            case 30268: {
                this.executeConditiontelSmsDeleteOutbox1Screen(n, hMIViewArray);
                break;
            }
            case 30296: {
                this.executeConditiontelSmsDeleteOutboxNOKScreen(n, hMIViewArray);
                break;
            }
            case 30273: {
                this.executeConditiontelSmsDeleteOutboxOKScreen(n, hMIViewArray);
                break;
            }
            case 30297: {
                this.executeConditiontelSmsDeleteOutboxWaitScreen(n, hMIViewArray);
                break;
            }
            case 30269: {
                this.executeConditiontelSmsDeleteTemplates1Screen(n, hMIViewArray);
                break;
            }
            case 30272: {
                this.executeConditiontelSmsDeleteTemplates2Screen(n, hMIViewArray);
                break;
            }
            case 30260: {
                this.executeConditiontelSmsListAnswerMainScreen(n, hMIViewArray);
                break;
            }
            case 30261: {
                this.executeConditiontelSmsListAnswerTemplateScreen(n, hMIViewArray);
                break;
            }
            case 30257: {
                this.executeConditiontelSmsListDelete1Screen(n, hMIViewArray);
                break;
            }
            case 30287: {
                this.executeConditiontelSmsListDeleteNOKScreen(n, hMIViewArray);
                break;
            }
            case 30258: {
                this.executeConditiontelSmsListDeleteOKScreen(n, hMIViewArray);
                break;
            }
            case 30286: {
                this.executeConditiontelSmsListDeleteWaitScreen(n, hMIViewArray);
                break;
            }
            case 30226: {
                this.executeConditiontelSmsListDetailScreen(n, hMIViewArray);
                break;
            }
            case 30241: {
                this.executeConditiontelSmsListDetailNaScreen(n, hMIViewArray);
                break;
            }
            case 30293: {
                this.executeConditiontelSmsListDetailNaNOKScreen(n, hMIViewArray);
                break;
            }
            case 30292: {
                this.executeConditiontelSmsListDetailNaOKScreen(n, hMIViewArray);
                break;
            }
            case 30291: {
                this.executeConditiontelSmsListDetailNaWaitScreen(n, hMIViewArray);
                break;
            }
            case 30277: {
                this.executeConditiontelSmsListDetailStatusreportScreen(n, hMIViewArray);
                break;
            }
            case 30224: {
                this.executeConditiontelSmsListMainInboxScreen(n, hMIViewArray);
                break;
            }
            case 30276: {
                this.executeConditiontelSmsListMainOutboxScreen(n, hMIViewArray);
                break;
            }
            case 30259: {
                this.executeConditiontelSmsListNumberScreen(n, hMIViewArray);
                break;
            }
            case 30256: {
                this.executeConditiontelSmsListOptionsMainScreen(n, hMIViewArray);
                break;
            }
            case 30225: {
                this.executeConditiontelSmsMainScreen(n, hMIViewArray);
                break;
            }
            case 30245: {
                this.executeConditiontelSmsSendEditScreen(n, hMIViewArray);
                break;
            }
            case 30251: {
                this.executeConditiontelSmsSendErrorScreen(n, hMIViewArray);
                break;
            }
            case 30246: {
                this.executeConditiontelSmsSendListScreen(n, hMIViewArray);
                break;
            }
            case 30248: {
                this.executeConditiontelSmsSendNumbersScreen(n, hMIViewArray);
                break;
            }
            case 30250: {
                this.executeConditiontelSmsSendOkScreen(n, hMIViewArray);
                break;
            }
            case 30244: {
                this.executeConditiontelSmsSendOkSaveErrorScreen(n, hMIViewArray);
                break;
            }
            case 30247: {
                this.executeConditiontelSmsSendSearchScreen(n, hMIViewArray);
                break;
            }
            case 30300: {
                this.executeConditiontelSmsSendSearchCNScreen(n, hMIViewArray);
                break;
            }
            case 30301: {
                this.executeConditiontelSmsSendSearchJPScreen(n, hMIViewArray);
                break;
            }
            case 30249: {
                this.executeConditiontelSmsSendWaitScreen(n, hMIViewArray);
                break;
            }
            case 30265: {
                this.executeConditiontelSmsServiceNumbersScreen(n, hMIViewArray);
                break;
            }
            case 30264: {
                this.executeConditiontelSmsServiceSearchScreen(n, hMIViewArray);
                break;
            }
            case 30243: {
                this.executeConditiontelSmsTemplatesDetailScreen(n, hMIViewArray);
                break;
            }
            case 30242: {
                this.executeConditiontelSmsTemplatesMainScreen(n, hMIViewArray);
                break;
            }
            case 30021: {
                this.executeConditiontelSosConnectedScreen(n, hMIViewArray);
                break;
            }
            case 30018: {
                this.executeConditiontelSosConnectingScreen(n, hMIViewArray);
                break;
            }
            case 30017: {
                this.executeConditiontelSosDlgScreen(n, hMIViewArray);
                break;
            }
            case 30020: {
                this.executeConditiontelSosNoConnectionScreen(n, hMIViewArray);
                break;
            }
            case 30029: {
                this.executeConditiontelTempOffScreen(n, hMIViewArray);
                break;
            }
            default:
        }
    }

    public void executeConditiontelAutomaticRedialMp2Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenSkNELabelEOLNADpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelAutomaticRedialMp2ScreenSkSWDisableCondition());
                break;
            }
            case 30151: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelAutomaticRedialMp2ScreenNameUnknownHide64Condition());
                ((LabelWidget)hMIViewArray[1]).setVisible(!PhoneScreenFactory.evaluateTelAutomaticRedialMp2ScreenNameHide65Condition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            case 30338: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 30353: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelAutomaticRedialSingleScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenSkNELabelEOLNADpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelAutomaticRedialSingleScreenSkSWDisableCondition());
                break;
            }
            case 30151: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelAutomaticRedialSingleScreenNameUnknownHide52Condition());
                ((LabelWidget)hMIViewArray[1]).setVisible(!PhoneScreenFactory.evaluateTelAutomaticRedialSingleScreenNameHide53Condition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            case 30338: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 30353: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelBtErrScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelPinWrongScreenSkSELabelHide101Condition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelPinWrongScreenSkSEHideFOrSmalBasicCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(PhoneScreenFactory.evaluateTelInitWaitScreenSkNELabelEOLNADpresentCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelBuildConnCCScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenSkNELabelEOLNADpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            case 30338: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 30353: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelBuildConnMp2Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenSkNELabelEOLNADpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30146: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelBuildConnMp2ScreenNameHide61Condition());
                ((LabelWidget)hMIViewArray[1]).setVisible(PhoneScreenFactory.evaluateTelBuildConnMp2ScreenNameUnknownHide60Condition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            case 30338: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 30353: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelConnectedCC1Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenSkNELabelEOLNADpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            case 30338: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 30353: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelConnectedCC2Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenSkNELabelEOLNADpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            case 30338: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 30353: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelConnectedMp2Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenSkNELabelEOLNADpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30013: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelConnectedMp2ScreenNameUnknownHide62Condition());
                ((LabelWidget)hMIViewArray[1]).setVisible(!PhoneScreenFactory.evaluateTelConnectedMp2ScreenNameHide63Condition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            case 30338: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 30353: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelConnectedSingleScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenSkNELabelEOLNADpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30013: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelConnectedSingleScreenNameUnknownHide44Condition());
                ((LabelWidget)hMIViewArray[1]).setVisible(!PhoneScreenFactory.evaluateTelConnectedSingleScreenNameHide45Condition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            case 30338: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 30353: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelDialingSingleScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenSkNELabelEOLNADpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30146: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelDialingSingleScreenNameUnknownHide46Condition());
                ((LabelWidget)hMIViewArray[1]).setVisible(!PhoneScreenFactory.evaluateTelDialingSingleScreenNameHide47Condition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            case 30338: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 30353: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelDisconnectCCScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenSkNELabelEOLNADpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            case 30338: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 30353: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelDisconnectMp2Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenSkNELabelEOLNADpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30151: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelDisconnectMp2ScreenNameUnknownHide56Condition());
                ((LabelWidget)hMIViewArray[1]).setVisible(!PhoneScreenFactory.evaluateTelDisconnectMp2ScreenNameHide57Condition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            case 30338: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 30353: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelDisconnectSingleScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenSkNELabelEOLNADpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30151: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelDisconnectSingleScreenNameUnknownHide43Condition());
                ((LabelWidget)hMIViewArray[1]).setVisible(!PhoneScreenFactory.evaluateTelDisconnectSingleScreenNameHide42Condition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            case 30338: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 30353: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelErrorAllScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelInitWaitScreenSkNELabelEOLNADpresentCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelErrorNANetScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelInitWaitScreenSkNELabelEOLNADpresentCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelErrorNAPhoneScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelInitWaitScreenSkNELabelEOLNADpresentCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelErrorSystemBusyScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelInitWaitScreenSkNELabelEOLNADpresentCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelIncomingCall11Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30171: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelIncomingCall11ScreenNameUnknownHide76Condition());
                ((LabelWidget)hMIViewArray[1]).setVisible(!PhoneScreenFactory.evaluateTelIncomingCall11ScreenSubTitleHide77Condition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelIncomingCall12Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30171: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelIncomingCall12ScreenNameUnknownHide762Condition());
                ((LabelWidget)hMIViewArray[1]).setVisible(!PhoneScreenFactory.evaluateTelIncomingCall12ScreenSubTitleHide772Condition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelIncomingCall21Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30013: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelIncomingCall21ScreenConnectedLabelHide79Condition());
                ((LabelWidget)hMIViewArray[1]).setVisible(PhoneScreenFactory.evaluateTelIncomingCall21ScreenConnectedLabelUnknownHide78Condition());
                break;
            }
            case 30171: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelIncomingCall21ScreenSubTitleHide7722Condition());
                ((LabelWidget)hMIViewArray[1]).setVisible(PhoneScreenFactory.evaluateTelIncomingCall21ScreenNameUnknownHide7622Condition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelIncomingCall22Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30013: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelIncomingCall22ScreenConnectedLabelHide792Condition());
                ((LabelWidget)hMIViewArray[1]).setVisible(PhoneScreenFactory.evaluateTelIncomingCall22ScreenConnectedLabelUnknownHide782Condition());
                break;
            }
            case 30171: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelIncomingCall22ScreenSubTitleHide77222Condition());
                ((LabelWidget)hMIViewArray[1]).setVisible(PhoneScreenFactory.evaluateTelIncomingCall22ScreenNameUnknownHide76222Condition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelIncomingCall3OffScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30171: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelIncomingCall3OffScreenNameUnknownHide762423Condition());
                ((LabelWidget)hMIViewArray[1]).setVisible(!PhoneScreenFactory.evaluateTelIncomingCall3OffScreenSubTitleHide7723Condition());
                break;
            }
            case 30195: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelIncomingCall3OffScreenOnHoldUnknownHide80Condition());
                ((LabelWidget)hMIViewArray[1]).setVisible(!PhoneScreenFactory.evaluateTelIncomingCall3OffScreenOnHoldHide81Condition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelIncomingCall4OffScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30013: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelIncomingCall4OffScreenConnectedLabelUnknownHide83Condition());
                ((LabelWidget)hMIViewArray[1]).setVisible(!PhoneScreenFactory.evaluateTelIncomingCall4OffScreenConnectedLabelHide84Condition());
                break;
            }
            case 30171: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelIncomingCall4OffScreenNameUnknownHide762422Condition());
                ((LabelWidget)hMIViewArray[1]).setVisible(!PhoneScreenFactory.evaluateTelIncomingCall4OffScreenSubTitleHide7724Condition());
                break;
            }
            case 30195: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelIncomingCall4OffScreenOnHoldUnknownHide8022Condition());
                ((LabelWidget)hMIViewArray[1]).setVisible(!PhoneScreenFactory.evaluateTelIncomingCall4OffScreenOnHoldHide82Condition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelInitWaitScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelInitWaitScreenSkNELabelEOLNADpresentCondition());
                ((LabelWidget)hMIViewArray[1]).setVisible(PhoneScreenFactory.evaluateTelInitWaitScreenSkSELabelHideifNoNadCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30214: {
                ((LabelWidget)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelInitWaitScreenSkSELabelOnOffModeCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelInitWaitScreenSkSEOnOffModeCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelMeOffScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelNwmScanScreenSkSELabelHideWithoutNADCondition());
                ((LabelWidget)hMIViewArray[1]).setVisible(PhoneScreenFactory.evaluateTelInitWaitScreenSkNELabelEOLNADpresentCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelMemAdrDownloadFinishedScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenSkNELabelEOLNADpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemAdrDownloadFinishedScreenSkSWDisableCondition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemAdrListScreenImageCellRoamingCondition());
                break;
            }
            case 30338: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 30353: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelMemAdrListScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenSkNELabelEOLNADpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 48: {
                ((MenuWidgetInfiniteSDS)hMIViewArray[0]).setSDSSymbolsVisible(PhoneScreenFactory.evaluateTelMemAdrListScreenMenuInfiniteSDSListImagesshownCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30015: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemAdrListScreenSkSEGreyoutskCondition());
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemAdrListScreenSkSEGreyoutskCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemAdrListScreenSkSWDisableCondition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemAdrListScreenImageCellRoamingCondition());
                break;
            }
            case 30316: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemAdrListScreenSearchEntryGreyOutCondition());
                break;
            }
            case 30338: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 30353: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelMemAdrNaScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenSkNELabelEOLNADpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemAdrNaScreenSkSWDisableCondition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemAdrListScreenImageCellRoamingCondition());
                break;
            }
            case 30338: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 30353: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelMemAdrNumScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenSkNELabelEOLNADpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemAdrNumScreenSkSWDisableCondition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemAdrListScreenImageCellRoamingCondition());
                break;
            }
            case 30229: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemAdrNumScreenSkSESelectedNumberCondition());
                break;
            }
            case 30338: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 30353: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelMemAdrNumDelete1Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenSkNELabelEOLNADpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemAdrNumDelete1ScreenSkSWDisableCondition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemAdrListScreenImageCellRoamingCondition());
                break;
            }
            case 30338: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 30353: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelMemAdrNumDelete2Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenSkNELabelEOLNADpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemAdrNumDelete2ScreenSkSWDisableCondition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemAdrListScreenImageCellRoamingCondition());
                break;
            }
            case 30338: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 30353: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelMemAdrNumEditScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenSkNELabelEOLNADpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemAdrNumEditScreenSkSWDisableCondition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemAdrListScreenImageCellRoamingCondition());
                break;
            }
            case 30338: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 30353: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelMemAdrNumEditEmptyScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenSkNELabelEOLNADpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemAdrNumEditEmptyScreenSkSWDisableCondition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemAdrListScreenImageCellRoamingCondition());
                break;
            }
            case 30338: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 30353: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelMemAdrNumEditImportScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenSkNELabelEOLNADpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemAdrNumEditImportScreenSkSWDisableCondition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemAdrListScreenImageCellRoamingCondition());
                break;
            }
            case 30338: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 30353: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelMemAdrNumEditListScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenSkNELabelEOLNADpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemAdrNumEditListScreenSkSWDisableCondition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemAdrListScreenImageCellRoamingCondition());
                break;
            }
            case 30338: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 30353: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelMemAdrNumEditMainScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenSkNELabelEOLNADpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemAdrNumEditMainScreenSkSWDisableCondition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemAdrListScreenImageCellRoamingCondition());
                break;
            }
            case 30338: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 30353: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelMemAdrNumOptionsMainScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenSkNELabelEOLNADpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemAdrNumOptionsMainScreenSkSWDisableCondition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemAdrListScreenImageCellRoamingCondition());
                break;
            }
            case 30320: {
                ((ActionWidget)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemAdrNumOptionsMainScreenAddNumberNumberListGT4Condition());
                break;
            }
            case 30338: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 30353: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelMemAdrSearchScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenSkNELabelEOLNADpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemAdrSearchScreenSkSEGreyoutskDialCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemAdrSearchScreenSkSWDisableCondition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemAdrListScreenImageCellRoamingCondition());
                break;
            }
            case 30338: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 30353: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelMemAdrSearchCNScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenSkNELabelEOLNADpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemAdrSearchCNScreenSkSEGreyoutskDialCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemAdrSearchCNScreenSkSWDisableCondition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemAdrListScreenImageCellRoamingCondition());
                break;
            }
            case 30338: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 30353: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelMemAdrSearchJPScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenSkNELabelEOLNADpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemAdrSearchJPScreenSkSEGreyoutskDialCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemAdrSearchJPScreenSkSWDisableCondition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemAdrListScreenImageCellRoamingCondition());
                break;
            }
            case 30338: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 30353: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelMemCallDeleteAll1Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenSkNELabelEOLNADpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemCallMainScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemCallDeleteAll1ScreenSkSWDisableCondition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            case 30338: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 30353: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelMemCallDeleteAll2Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenSkNELabelEOLNADpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemCallMainScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemCallDeleteAll2ScreenSkSWDisableCondition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            case 30338: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 30353: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelMemCallDeleteDialed1Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenSkNELabelEOLNADpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemCallMainScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemCallDeleteDialed1ScreenSkSWCallNotActiveCondition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            case 30338: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 30353: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelMemCallDeleteDialed2Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenSkNELabelEOLNADpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemCallMainScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemCallDeleteDialed2ScreenSkSWDisableCondition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            case 30338: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 30353: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelMemCallDeleteMainScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenSkNELabelEOLNADpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemCallMainScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemCallDeleteMainScreenSkSWDisableCondition());
                break;
            }
            case 30105: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemCallDeleteMainScreenDeleteCalllistGreyout49Condition());
                ((SubmenuWidget)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemCallDeleteMainScreenDialedNumbersGreyout50Condition());
                break;
            }
            case 30108: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemCallDeleteMainScreenDeleteCalllistGreyout49Condition());
                ((SubmenuWidget)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemCallDeleteMainScreenMissedCallsGreyout57Condition());
                break;
            }
            case 30111: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemCallDeleteMainScreenDeleteCalllistGreyout49Condition());
                ((SubmenuWidget)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemCallDeleteMainScreenRecievedCallsGreyout58Condition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            case 30338: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 30353: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelMemCallDeleteMissed1Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenSkNELabelEOLNADpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemCallMainScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemCallDeleteMissed1ScreenSkSWDisableCondition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            case 30338: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 30353: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelMemCallDeleteMissed2Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenSkNELabelEOLNADpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemCallMainScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemCallDeleteMissed2ScreenSkSWDisableCondition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            case 30338: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 30353: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelMemCallDeleteRecieved1Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenSkNELabelEOLNADpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemCallMainScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemCallDeleteRecieved1ScreenSkSWDisableCondition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            case 30338: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 30353: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelMemCallDeleteRecieved2Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenSkNELabelEOLNADpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemCallMainScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemCallDeleteRecieved2ScreenSkSWDisableCondition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            case 30338: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 30353: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelMemCallMainScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenSkNELabelEOLNADpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                ((SubmenuWidget)hMIViewArray[2]).setVisible(PhoneScreenFactory.evaluateTelMemCallMainScreenDeleteCallListsEOLNADpresentCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemCallMainScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemCallMainScreenSkSWDisableCondition());
                break;
            }
            case 30103: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemCallMainScreenDialedNumbersGreyout8Condition());
                break;
            }
            case 30105: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemCallMainScreenDeleteCallListsGreyOutIfAllEmptyCondition());
                break;
            }
            case 30106: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemCallMainScreenMissedCallsGreyout2Condition());
                break;
            }
            case 30108: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemCallMainScreenDeleteCallListsGreyOutIfAllEmptyCondition());
                break;
            }
            case 30109: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemCallMainScreenRecievedCallsGreyout3Condition());
                break;
            }
            case 30111: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemCallMainScreenDeleteCallListsGreyOutIfAllEmptyCondition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            case 30338: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 30353: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelMemCallOptionsDelete1Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenSkNELabelEOLNADpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemCallMainScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemCallOptionsDelete1ScreenSkSWDisableCondition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            case 30338: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 30353: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelMemCallOptionsDelete2Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenSkNELabelEOLNADpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemCallMainScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemCallOptionsDelete2ScreenSkSWDisableCondition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            case 30338: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 30353: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelMemCallOptionsMainScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenSkNELabelEOLNADpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemCallOptionsMainScreenSkSWDisableCondition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            case 30229: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemCallOptionsMainScreenSkSEDisable362Condition());
                ((SubmenuWidget)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemCallOptionsMainScreenStoreGreyoutCondition());
                ((ActionWidget)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelMemCallOptionsMainScreenCallGreyOut6Condition());
                break;
            }
            case 30337: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemCallOptionsMainScreenDeleteDisable37Condition());
                break;
            }
            case 30338: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 30353: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 30363: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemCallOptionsMainScreenStoreGreyoutCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelMemCallregisterNAScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenSkNELabelEOLNADpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemCallregisterNAScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemCallregisterNAScreenSkSWDisableCondition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            case 30338: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 30353: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelMemDialedScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenSkNELabelEOLNADpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 48: {
                ((MenuWidgetSDS)hMIViewArray[0]).setSDSSymbolsVisible(PhoneScreenFactory.evaluateTelMemDialedScreenMenuSDSListImagesshownCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemDialedScreenSkSWDisableCondition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            case 30229: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemDialedScreenSkSEGreyOutIfUnknownCondition());
                break;
            }
            case 30338: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 30353: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelMemDialedNaScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenSkNELabelEOLNADpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemDialedNaScreenSkSEDisableIfNoCallCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemDialedNaScreenSkSWDisableCondition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            case 30338: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 30353: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelMemDisconnectScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenSkNELabelEOLNADpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            case 30338: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 30353: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelMemMainScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenSkNELabelEOLNADpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                ((SubmenuWidget)hMIViewArray[2]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenDeleteCallListsEOLNADpresentCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkSENoNumberToDIalCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkSWDisableIfNoActiveCallCondition());
                break;
            }
            case 30103: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenDialedNumbersGreyout8Condition());
                break;
            }
            case 30105: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenDeleteCallListsGreyOutIfAllEmptyCondition());
                break;
            }
            case 30106: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenMissedCallsGreyout2Condition());
                break;
            }
            case 30108: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenDeleteCallListsGreyOutIfAllEmptyCondition());
                break;
            }
            case 30109: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenRecievedCallsGreyout3Condition());
                break;
            }
            case 30111: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenDeleteCallListsGreyOutIfAllEmptyCondition());
                break;
            }
            case 30191: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSaveAdrGreyoutSaveAdrCondition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            case 30338: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 30353: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 30363: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSaveAdrGreyoutSaveAdrCondition());
                ((SubmenuWidget)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelMemMainScreenAddressbookAbookReadyCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelMemMissedScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenSkNELabelEOLNADpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 48: {
                ((MenuWidgetSDS)hMIViewArray[0]).setSDSSymbolsVisible(PhoneScreenFactory.evaluateTelMemMissedScreenMenuSDSListImagesshownCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMissedScreenSkSWDisableCondition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            case 30229: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMissedScreenSkSEGreyOut11Condition());
                break;
            }
            case 30338: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 30353: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelMemReceivedScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenSkNELabelEOLNADpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 48: {
                ((MenuWidgetSDS)hMIViewArray[0]).setSDSSymbolsVisible(PhoneScreenFactory.evaluateTelMemReceivedScreenMenuSDSListImagesshownCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemReceivedScreenSkSWDisableCondition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            case 30229: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemReceivedScreenSkSEGreyOutMissedCondition());
                break;
            }
            case 30338: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 30353: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelMemSaveAdrEditScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenSkNELabelEOLNADpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemSaveAdrEditScreenSkSWDisableCondition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            case 30229: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemSaveAdrEditScreenSkSENonumberCondition());
                break;
            }
            case 30338: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 30353: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelMemSaveAdrEditCNScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenSkNELabelEOLNADpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemSaveAdrEditCNScreenSkSWDisableCondition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            case 30229: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemSaveAdrEditCNScreenSkSENonumberCondition());
                break;
            }
            case 30338: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 30353: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelMemSaveAdrEditJPScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenSkNELabelEOLNADpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemSaveAdrEditJPScreenSkSWDisableCondition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            case 30229: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemSaveAdrEditJPScreenSkSENonumberCondition());
                break;
            }
            case 30338: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 30353: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelMemSaveAdrEntryFullScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenSkNELabelEOLNADpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemSaveAdrEntryFullScreenSkSWDisableCondition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            case 30338: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 30353: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelMemSaveAdrFormScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenSkNELabelEOLNADpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemSaveAdrFormScreenSkSWDisableCondition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            case 30318: {
                ((ActionWidget)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemSaveAdrFormScreenEditAbookDisableCondition());
                ((ActionWidget)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemSaveAdrFormScreenSaveEntryGreyoutCondition());
                break;
            }
            case 30332: {
                ((ActionWidget)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemSaveAdrFormScreenEditAbookDisableCondition());
                ((ActionWidget)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemSaveAdrFormScreenSaveEntryGreyoutCondition());
                ((ComboBoxWidget)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelMemSaveAdrFormScreenCategoryGreyout3Condition());
                ((ComboBoxWidget)hMIViewArray[3]).setEnabled(!PhoneScreenFactory.evaluateTelMemSaveAdrFormScreenTypeGreyout2Condition());
                ((TextfieldWidgetEvolution)hMIViewArray[4]).setEnabled(!PhoneScreenFactory.evaluateTelMemSaveAdrFormScreenFirstnameGreyout2Condition());
                break;
            }
            case 30338: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 30353: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 30354: {
                ((ActionWidget)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemSaveAdrFormScreenEditAbookDisableCondition());
                ((ActionWidget)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemSaveAdrFormScreenSaveEntryGreyoutCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelMemSaveAdrListScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenSkNELabelEOLNADpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemSaveAdrListScreenSkSWDisableCondition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            case 30229: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemSaveAdrListScreenSkSESelectedNumberCondition());
                break;
            }
            case 30318: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemSaveAdrListScreenNewEntryGreyOut100Condition());
                break;
            }
            case 30338: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 30353: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelMemSaveAdrSearchScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenSkNELabelEOLNADpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemSaveAdrSearchScreenSkSWDisableCondition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            case 30229: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemSaveAdrSearchScreenSkSESelectedCondition());
                break;
            }
            case 30338: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 30353: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelMemSaveAdrSearchCNScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenSkNELabelEOLNADpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemSaveAdrSearchCNScreenSkSWDisableCondition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            case 30229: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemSaveAdrSearchCNScreenSkSESelectedCondition());
                break;
            }
            case 30338: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 30353: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelMemSaveAdrSearchJPScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenSkNELabelEOLNADpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemSaveAdrSearchJPScreenSkSWDisableCondition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            case 30229: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemSaveAdrSearchJPScreenSkSESelectedCondition());
                break;
            }
            case 30338: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 30353: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelMemSaveAdrSuccessScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenSkNELabelEOLNADpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemSaveAdrSuccessScreenSkSWDisableCondition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            case 30338: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 30353: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelNadNotFuncScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelNadNotFuncScreenSkNELabelEOLNADpresentCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelNoConnectionMp2MsgScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenSkNELabelEOLNADpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30151: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelNoConnectionMp2MsgScreenNameHide67Condition());
                ((LabelWidget)hMIViewArray[1]).setVisible(PhoneScreenFactory.evaluateTelNoConnectionMp2MsgScreenNameUnknownHide66Condition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            case 30338: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 30353: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelNoConnectionMsgScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenSkNELabelEOLNADpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30151: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelNoConnectionMsgScreenNameUnknownHide48Condition());
                ((LabelWidget)hMIViewArray[1]).setVisible(!PhoneScreenFactory.evaluateTelNoConnectionMsgScreenNameHide49Condition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            case 30338: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 30353: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelNotConnectedScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelNotFunctionalScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelPinWrongScreenSkSELabelHide101Condition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelPinWrongScreenSkSEHideFOrSmalBasicCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(PhoneScreenFactory.evaluateTelInitWaitScreenSkNELabelEOLNADpresentCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelNotInstalledScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelNwmScanScreenSkSELabelHideWithoutNADCondition());
                ((LabelWidget)hMIViewArray[1]).setVisible(PhoneScreenFactory.evaluateTelInitWaitScreenSkNELabelEOLNADpresentCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelNumberEditConnectedCC1Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenSkNELabelEOLNADpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30182: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelNumberEditConnectedCC1ScreenMicOffMicOff22Condition());
                ((LabelWidget)hMIViewArray[1]).setVisible(PhoneScreenFactory.evaluateTelNumberEditConnectedCC1ScreenDurationLabelMicOn2Condition());
                break;
            }
            case 30215: {
                if (PhoneScreenFactory.evaluateTelNumberEditConnectedCC1ScreenSpellerRendererPrivacyMode7Condition()) {
                    ((SpellerRendererEuropeEvolution)hMIViewArray[0]).setCamouflage(1);
                    break;
                }
                ((SpellerRendererEuropeEvolution)hMIViewArray[0]).setCamouflage(-1);
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            case 30338: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 30353: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelNumberEditConnectedCC2Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenSkNELabelEOLNADpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30182: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelNumberEditConnectedCC2ScreenMicOffMicOff23Condition());
                ((LabelWidget)hMIViewArray[1]).setVisible(PhoneScreenFactory.evaluateTelNumberEditConnectedCC2ScreenDurationLabelMicOn3Condition());
                break;
            }
            case 30215: {
                if (PhoneScreenFactory.evaluateTelNumberEditConnectedCC2ScreenSpellerRendererPrivacyMode6Condition()) {
                    ((SpellerRendererEuropeEvolution)hMIViewArray[0]).setCamouflage(1);
                    break;
                }
                ((SpellerRendererEuropeEvolution)hMIViewArray[0]).setCamouflage(-1);
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            case 30338: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 30353: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelNumberEditConnectedMp2Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenSkNELabelEOLNADpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30013: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelNumberEditConnectedMp2ScreenNameLabelUnknownHide69Condition());
                ((LabelWidget)hMIViewArray[1]).setVisible(!PhoneScreenFactory.evaluateTelNumberEditConnectedMp2ScreenNameLabelHide68Condition());
                break;
            }
            case 30182: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelNumberEditConnectedMp2ScreenMicOffMicOff2Condition());
                ((LabelWidget)hMIViewArray[1]).setVisible(PhoneScreenFactory.evaluateTelNumberEditConnectedMp2ScreenDurationLabelMicOnCondition());
                break;
            }
            case 30195: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelNumberEditConnectedMp2ScreenNameHoldUnknownHide71Condition());
                ((LabelWidget)hMIViewArray[1]).setVisible(!PhoneScreenFactory.evaluateTelNumberEditConnectedMp2ScreenNameHoldHide70Condition());
                break;
            }
            case 30215: {
                if (PhoneScreenFactory.evaluateTelNumberEditConnectedMp2ScreenSpellerRendererPrivacyMode5Condition()) {
                    ((SpellerRendererEuropeEvolution)hMIViewArray[0]).setCamouflage(1);
                    break;
                }
                ((SpellerRendererEuropeEvolution)hMIViewArray[0]).setCamouflage(-1);
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            case 30338: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 30353: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelNumberEditConnectedSingleScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenSkNELabelEOLNADpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30013: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelNumberEditConnectedSingleScreenNameLabelUnknownHide50Condition());
                ((LabelWidget)hMIViewArray[1]).setVisible(!PhoneScreenFactory.evaluateTelNumberEditConnectedSingleScreenNameLabelHide51Condition());
                break;
            }
            case 30182: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelNumberEditConnectedSingleScreenMicOffMicOffCondition());
                ((LabelWidget)hMIViewArray[1]).setVisible(PhoneScreenFactory.evaluateTelNumberEditConnectedSingleScreenDurationLabelMiconCondition());
                break;
            }
            case 30215: {
                if (PhoneScreenFactory.evaluateTelNumberEditConnectedSingleScreenSpellerRendererPrivacyMode4Condition()) {
                    ((SpellerRendererEuropeEvolution)hMIViewArray[0]).setCamouflage(1);
                    break;
                }
                ((SpellerRendererEuropeEvolution)hMIViewArray[0]).setCamouflage(-1);
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            case 30338: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 30353: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelNumberEditConnectedSingleSOSScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSosDlgScreenSkSELabelHide102Condition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSosDlgScreenSkSENotBasicCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenSkNELabelEOLNADpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30215: {
                if (PhoneScreenFactory.evaluateTelNumberEditConnectedSingleSOSScreenSpellerRendererPrivacyMode4Condition()) {
                    ((SpellerRendererEuropeEvolution)hMIViewArray[0]).setCamouflage(1);
                    break;
                }
                ((SpellerRendererEuropeEvolution)hMIViewArray[0]).setCamouflage(-1);
                break;
            }
            case 30338: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 30353: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelNumberEditHoldCCScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenSkNELabelEOLNADpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30215: {
                if (PhoneScreenFactory.evaluateTelNumberEditHoldCCScreenSpellerRendererPrivacyMode3Condition()) {
                    ((SpellerRendererEuropeEvolution)hMIViewArray[0]).setCamouflage(1);
                    break;
                }
                ((SpellerRendererEuropeEvolution)hMIViewArray[0]).setCamouflage(-1);
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            case 30338: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 30353: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelNumberEditHoldMp2Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenSkNELabelEOLNADpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30195: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelNumberEditHoldMp2ScreenNameLabelUnknownHide59Condition());
                ((LabelWidget)hMIViewArray[1]).setVisible(!PhoneScreenFactory.evaluateTelNumberEditHoldMp2ScreenNameLabelHide58Condition());
                break;
            }
            case 30215: {
                if (PhoneScreenFactory.evaluateTelNumberEditHoldMp2ScreenSpellerRendererPrivacyMode2Condition()) {
                    ((SpellerRendererEuropeEvolution)hMIViewArray[0]).setCamouflage(1);
                    break;
                }
                ((SpellerRendererEuropeEvolution)hMIViewArray[0]).setCamouflage(-1);
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            case 30338: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 30353: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelNumberEditSingleScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenSkNELabelEOLNADpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30215: {
                if (PhoneScreenFactory.evaluateTelNumberEditSingleScreenSpellerRendererPrivacyModeCondition()) {
                    ((SpellerRendererEuropeEvolution)hMIViewArray[0]).setCamouflage(1);
                    break;
                }
                ((SpellerRendererEuropeEvolution)hMIViewArray[0]).setCamouflage(-1);
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            case 30338: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 30353: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelNwmScanScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelInitWaitScreenSkNELabelEOLNADpresentCondition());
                ((LabelWidget)hMIViewArray[1]).setVisible(PhoneScreenFactory.evaluateTelNwmScanScreenSkSELabelHideWithoutNADCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelOffScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelPinWrongScreenSkSELabelHide101Condition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelPinWrongScreenSkSEHideFOrSmalBasicCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(PhoneScreenFactory.evaluateTelInitWaitScreenSkNELabelEOLNADpresentCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30214: {
                ((ActionWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelOffScreenTelephoneOnHide103Condition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelOptionsCCConnected1Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenSkNELabelEOLNADpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                if (PhoneScreenFactory.evaluateTelOptionsCCConnected1ScreenHandsFreeEOLNADpresentCondition()) {
                    ((ActionChoiceLabelWidget)hMIViewArray[2]).setVisible(false);
                    break;
                }
                ((ActionChoiceLabelWidget)hMIViewArray[2]).setVisible(false);
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30047: {
                ((ActionChoiceLabelWidget)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelOptionsCCConnected1ScreenHandsFreeGreyOut44Condition());
                break;
            }
            case 30162: {
                ((ActionChoiceLabelWidget)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelOptionsCCConnected1ScreenMuteDemuteLabelGreyout7777Condition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            case 30305: {
                ((ActionWidget)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelOptionsCCConnected1ScreenHoldConferenceGreyOut1Condition());
                break;
            }
            case 30308: {
                ((ActionWidget)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelOptionsCCConnected1ScreenHoldConferenceGreyOut1Condition());
                break;
            }
            case 30338: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                ((ActionChoiceLabelWidget)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelOptionsCCConnected1ScreenHandsFreeGreyOut44Condition());
                ((ActionWidget)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelOptionsCCConnected1ScreenHoldConferenceGreyOut1Condition());
                ((ActionChoiceLabelWidget)hMIViewArray[3]).setEnabled(!PhoneScreenFactory.evaluateTelOptionsCCConnected1ScreenMuteDemuteLabelGreyout7777Condition());
                break;
            }
            case 30353: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelOptionsCCConnected2Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenSkNELabelEOLNADpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                if (PhoneScreenFactory.evaluateTelOptionsCCConnected2ScreenHandsFreeEOLNADpresentCondition()) {
                    ((ActionChoiceLabelWidget)hMIViewArray[2]).setVisible(false);
                    break;
                }
                ((ActionChoiceLabelWidget)hMIViewArray[2]).setVisible(false);
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30047: {
                ((ActionChoiceLabelWidget)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelOptionsCCConnected2ScreenHandsFreeGreyOut7Condition());
                break;
            }
            case 30191: {
                ((ActionWidget)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelOptionsCCConnected2ScreenDialNumberGreyout56Condition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            case 30305: {
                ((ActionWidget)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelOptionsCCConnected2ScreenResumeConferenceGreyOut23Condition());
                ((ActionWidget)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelOptionsCCConnected2ScreenDialNumberGreyout56Condition());
                break;
            }
            case 30308: {
                ((ActionWidget)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelOptionsCCConnected2ScreenResumeConferenceGreyOut23Condition());
                ((ActionWidget)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelOptionsCCConnected2ScreenDialNumberGreyout56Condition());
                break;
            }
            case 30338: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                ((ActionChoiceLabelWidget)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelOptionsCCConnected2ScreenHandsFreeGreyOut7Condition());
                ((ActionWidget)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelOptionsCCConnected2ScreenResumeConferenceGreyOut23Condition());
                ((ActionWidget)hMIViewArray[3]).setEnabled(!PhoneScreenFactory.evaluateTelOptionsCCConnected2ScreenDialNumberGreyout56Condition());
                break;
            }
            case 30353: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelOptionsCCConnected3Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenSkNELabelEOLNADpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                if (PhoneScreenFactory.evaluateTelOptionsCCConnected3ScreenHandsFreeEOLNADpresentCondition()) {
                    ((ActionChoiceLabelWidget)hMIViewArray[2]).setVisible(false);
                    break;
                }
                ((ActionChoiceLabelWidget)hMIViewArray[2]).setVisible(false);
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30047: {
                ((ActionChoiceLabelWidget)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelOptionsCCConnected3ScreenHandsFreeGreyOut8Condition());
                break;
            }
            case 30162: {
                ((ActionChoiceLabelWidget)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelOptionsCCConnected3ScreenMuteDemuteLabelGreyout67Condition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            case 30305: {
                ((ActionWidget)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelOptionsCCConnected3ScreenSwapCallsGreyOutMakelnCondition());
                break;
            }
            case 30306: {
                ((ActionWidget)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelOptionsCCConnected3ScreenConferenceGreyOutCOnfCondition());
                break;
            }
            case 30308: {
                ((ActionWidget)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelOptionsCCConnected3ScreenSwapCallsGreyOutMakelnCondition());
                break;
            }
            case 30338: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                ((ActionChoiceLabelWidget)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelOptionsCCConnected3ScreenHandsFreeGreyOut8Condition());
                ((ActionWidget)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelOptionsCCConnected3ScreenConferenceGreyOutCOnfCondition());
                ((ActionWidget)hMIViewArray[3]).setEnabled(!PhoneScreenFactory.evaluateTelOptionsCCConnected3ScreenSwapCallsGreyOutMakelnCondition());
                ((ActionChoiceLabelWidget)hMIViewArray[4]).setEnabled(!PhoneScreenFactory.evaluateTelOptionsCCConnected3ScreenMuteDemuteLabelGreyout67Condition());
                break;
            }
            case 30353: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelOptionsCCMembersMainScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenSkNELabelEOLNADpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            case 30338: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 30353: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelOptionsCCMembersOptScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenSkNELabelEOLNADpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            case 30338: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 30353: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelOptionsCCTransferScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenSkNELabelEOLNADpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            case 30338: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 30353: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelOptionsConnectedSingleScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenSkNELabelEOLNADpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                if (PhoneScreenFactory.evaluateTelOptionsConnectedSingleScreenHandsFreeEOLNADpresentCondition()) {
                    ((ActionChoiceLabelWidget)hMIViewArray[2]).setVisible(false);
                    break;
                }
                ((ActionChoiceLabelWidget)hMIViewArray[2]).setVisible(false);
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30013: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelOptionsConnectedSingleScreenNameUnknownHide54Condition());
                ((LabelWidget)hMIViewArray[1]).setVisible(!PhoneScreenFactory.evaluateTelOptionsConnectedSingleScreenSubTitleHide55Condition());
                break;
            }
            case 30047: {
                ((ActionChoiceLabelWidget)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelOptionsConnectedSingleScreenHandsFreeGreyOutCondition());
                break;
            }
            case 30162: {
                ((ActionChoiceLabelWidget)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelOptionsConnectedSingleScreenMuteDemuteMicrophoneGreyout64Condition());
                break;
            }
            case 30191: {
                ((ActionWidget)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelOptionsConnectedSingleScreenDialNumberGreyout54Condition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            case 30305: {
                ((ActionWidget)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelOptionsConnectedSingleScreenHoldCallGreyOut2Condition());
                ((ActionWidget)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelOptionsConnectedSingleScreenDialNumberGreyout54Condition());
                break;
            }
            case 30308: {
                ((ActionWidget)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelOptionsConnectedSingleScreenHoldCallGreyOut2Condition());
                ((ActionWidget)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelOptionsConnectedSingleScreenDialNumberGreyout54Condition());
                break;
            }
            case 30338: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                ((ActionChoiceLabelWidget)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelOptionsConnectedSingleScreenHandsFreeGreyOutCondition());
                ((ActionWidget)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelOptionsConnectedSingleScreenHoldCallGreyOut2Condition());
                ((ActionWidget)hMIViewArray[3]).setEnabled(!PhoneScreenFactory.evaluateTelOptionsConnectedSingleScreenDialNumberGreyout54Condition());
                ((ActionChoiceLabelWidget)hMIViewArray[4]).setEnabled(!PhoneScreenFactory.evaluateTelOptionsConnectedSingleScreenMuteDemuteMicrophoneGreyout64Condition());
                break;
            }
            case 30353: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelOptionsHoldMp2Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenSkNELabelEOLNADpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                if (PhoneScreenFactory.evaluateTelOptionsHoldMp2ScreenHandsFreeEOLNADpresentCondition()) {
                    ((ActionChoiceLabelWidget)hMIViewArray[2]).setVisible(false);
                    break;
                }
                ((ActionChoiceLabelWidget)hMIViewArray[2]).setVisible(false);
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30047: {
                ((ActionChoiceLabelWidget)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelOptionsHoldMp2ScreenHandsFreeGreyOut22Condition());
                break;
            }
            case 30190: {
                ((ActionWidget)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelOptionsHoldMp2ScreenDialDisabledialbuttonCondition());
                break;
            }
            case 30195: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelOptionsHoldMp2ScreenNameUnknownHide74Condition());
                ((LabelWidget)hMIViewArray[1]).setVisible(!PhoneScreenFactory.evaluateTelOptionsHoldMp2ScreenSubTitleHide75Condition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            case 30338: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                ((ActionChoiceLabelWidget)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelOptionsHoldMp2ScreenHandsFreeGreyOut22Condition());
                break;
            }
            case 30353: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelOptionsMP2TransferScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenSkNELabelEOLNADpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            case 30338: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 30353: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelOptionsMp21Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenSkNELabelEOLNADpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                if (PhoneScreenFactory.evaluateTelOptionsMp21ScreenHandsFreeEOLNADpresentCondition()) {
                    ((ActionChoiceLabelWidget)hMIViewArray[2]).setVisible(false);
                    break;
                }
                ((ActionChoiceLabelWidget)hMIViewArray[2]).setVisible(false);
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30047: {
                ((ActionChoiceLabelWidget)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelOptionsMp21ScreenHandsFreeGreyOut4Condition());
                break;
            }
            case 30191: {
                ((ActionWidget)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelOptionsMp21ScreenDialGreyout55Condition());
                break;
            }
            case 30195: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelOptionsMp21ScreenNameUnknownHide73Condition());
                ((LabelWidget)hMIViewArray[1]).setVisible(!PhoneScreenFactory.evaluateTelOptionsMp21ScreenNameHide72Condition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            case 30305: {
                ((ActionWidget)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelOptionsMp21ScreenGetHeldCallGreyOutCr2Condition());
                ((ActionWidget)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelOptionsMp21ScreenDialGreyout55Condition());
                break;
            }
            case 30308: {
                ((ActionWidget)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelOptionsMp21ScreenGetHeldCallGreyOutCr2Condition());
                ((ActionWidget)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelOptionsMp21ScreenDialGreyout55Condition());
                break;
            }
            case 30338: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                ((ActionChoiceLabelWidget)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelOptionsMp21ScreenHandsFreeGreyOut4Condition());
                ((ActionWidget)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelOptionsMp21ScreenDialGreyout55Condition());
                break;
            }
            case 30353: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelOptionsMp22Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenSkNELabelEOLNADpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                if (PhoneScreenFactory.evaluateTelOptionsMp22ScreenHandsFreeEOLNADpresentCondition()) {
                    ((ActionChoiceLabelWidget)hMIViewArray[2]).setVisible(false);
                    break;
                }
                ((ActionChoiceLabelWidget)hMIViewArray[2]).setVisible(false);
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30047: {
                ((ActionChoiceLabelWidget)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelOptionsMp22ScreenHandsFreeGreyOut5Condition());
                break;
            }
            case 30162: {
                ((ActionChoiceLabelWidget)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelOptionsMp22ScreenMuteDemuteLabelGreyout65Condition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            case 30305: {
                ((ActionWidget)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelOptionsMp22ScreenSwapCallsGreyOutCr3Condition());
                break;
            }
            case 30306: {
                ((ActionWidget)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelOptionsMp22ScreenJoinConferenceGreyOutCrCondition());
                break;
            }
            case 30308: {
                ((ActionWidget)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelOptionsMp22ScreenSwapCallsGreyOutCr3Condition());
                break;
            }
            case 30338: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                ((ActionChoiceLabelWidget)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelOptionsMp22ScreenHandsFreeGreyOut5Condition());
                ((ActionWidget)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelOptionsMp22ScreenJoinConferenceGreyOutCrCondition());
                ((ActionWidget)hMIViewArray[3]).setEnabled(!PhoneScreenFactory.evaluateTelOptionsMp22ScreenSwapCallsGreyOutCr3Condition());
                ((ActionChoiceLabelWidget)hMIViewArray[4]).setEnabled(!PhoneScreenFactory.evaluateTelOptionsMp22ScreenMuteDemuteLabelGreyout65Condition());
                break;
            }
            case 30353: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelOptionsSingleTransferScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenSkNELabelEOLNADpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            case 30338: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 30353: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelPhoneReconnectScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((DecoratorWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelPhoneReconnectScreenReceiverRightEnabledEOLNADpresentCondition());
                ((LabelWidget)hMIViewArray[1]).setVisible(!PhoneScreenFactory.evaluateTelPhoneReconnectScreenSkSELabelHideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelPhoneReconnectScreenSkSEHideFOrSmalBasicCondition());
                ((LabelWidget)hMIViewArray[3]).setVisible(PhoneScreenFactory.evaluateTelInitWaitScreenSkNELabelEOLNADpresentCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelPin2Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelPinWrongScreenSkSELabelHide101Condition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelPinWrongScreenSkSEHideFOrSmalBasicCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(PhoneScreenFactory.evaluateTelInitWaitScreenSkNELabelEOLNADpresentCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelPinBlockedScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelPinWrongScreenSkSELabelHide101Condition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelPinWrongScreenSkSEHideFOrSmalBasicCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(PhoneScreenFactory.evaluateTelInitWaitScreenSkNELabelEOLNADpresentCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelPinEditScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelPinWrongScreenSkSELabelHide101Condition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelPinWrongScreenSkSEHideFOrSmalBasicCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(PhoneScreenFactory.evaluateTelInitWaitScreenSkNELabelEOLNADpresentCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30210: {
                ((ChoiceLabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelPinEditScreenPinChoiceLabelHideif63Condition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelPinNew1Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelPinWrongScreenSkSELabelHide101Condition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelPinWrongScreenSkSEHideFOrSmalBasicCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(PhoneScreenFactory.evaluateTelInitWaitScreenSkNELabelEOLNADpresentCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelPinNew2Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelPinWrongScreenSkSELabelHide101Condition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelPinWrongScreenSkSEHideFOrSmalBasicCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(PhoneScreenFactory.evaluateTelInitWaitScreenSkNELabelEOLNADpresentCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelPinSaveScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelNwmScanScreenSkSELabelHideWithoutNADCondition());
                ((LabelWidget)hMIViewArray[1]).setVisible(PhoneScreenFactory.evaluateTelInitWaitScreenSkNELabelEOLNADpresentCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelPinSaveConfirmScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelNwmScanScreenSkSELabelHideWithoutNADCondition());
                ((LabelWidget)hMIViewArray[1]).setVisible(PhoneScreenFactory.evaluateTelInitWaitScreenSkNELabelEOLNADpresentCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelPinWrongScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelInitWaitScreenSkNELabelEOLNADpresentCondition());
                ((LabelWidget)hMIViewArray[1]).setVisible(!PhoneScreenFactory.evaluateTelPinWrongScreenSkSELabelHide101Condition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelPinWrongScreenSkSEHideFOrSmalBasicCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelPuk2Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelPinWrongScreenSkSELabelHide101Condition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelPinWrongScreenSkSEHideFOrSmalBasicCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(PhoneScreenFactory.evaluateTelInitWaitScreenSkNELabelEOLNADpresentCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelPuk2BlockedScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelPinWrongScreenSkSELabelHide101Condition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelPinWrongScreenSkSEHideFOrSmalBasicCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(PhoneScreenFactory.evaluateTelInitWaitScreenSkNELabelEOLNADpresentCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelPukBlockedScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelPinWrongScreenSkSELabelHide101Condition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelPinWrongScreenSkSEHideFOrSmalBasicCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(PhoneScreenFactory.evaluateTelInitWaitScreenSkNELabelEOLNADpresentCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelPukEditScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelPinWrongScreenSkSELabelHide101Condition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelPinWrongScreenSkSEHideFOrSmalBasicCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(PhoneScreenFactory.evaluateTelInitWaitScreenSkNELabelEOLNADpresentCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelPukPinWrongScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelPinWrongScreenSkSELabelHide101Condition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelPinWrongScreenSkSEHideFOrSmalBasicCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(PhoneScreenFactory.evaluateTelInitWaitScreenSkNELabelEOLNADpresentCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelPukWrongScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelPinWrongScreenSkSELabelHide101Condition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelPinWrongScreenSkSEHideFOrSmalBasicCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(PhoneScreenFactory.evaluateTelInitWaitScreenSkNELabelEOLNADpresentCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelScontactErrScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelPinWrongScreenSkSELabelHide101Condition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelPinWrongScreenSkSEHideFOrSmalBasicCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(PhoneScreenFactory.evaluateTelInitWaitScreenSkNELabelEOLNADpresentCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSeccoBlockedScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelPinWrongScreenSkSELabelHide101Condition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelPinWrongScreenSkSEHideFOrSmalBasicCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(PhoneScreenFactory.evaluateTelInitWaitScreenSkNELabelEOLNADpresentCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSeccoRequiredScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelPinWrongScreenSkSELabelHide101Condition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelPinWrongScreenSkSEHideFOrSmalBasicCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(PhoneScreenFactory.evaluateTelInitWaitScreenSkNELabelEOLNADpresentCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelServiceCodeFailedScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenSkNELabelEOLNADpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkSENoNumberToDIalCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelServiceCodeFailedScreenSkSWDisableCondition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            case 30338: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 30353: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelServiceCodeRequestScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenSkNELabelEOLNADpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkSENoNumberToDIalCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelServiceCodeRequestScreenSkSWDisableCondition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            case 30338: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 30353: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelServiceCodeStructured1Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenSkNELabelEOLNADpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkSENoNumberToDIalCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelServiceCodeStructured1ScreenSkSWDisableCondition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            case 30338: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 30353: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelServiceCodeStructured2Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenSkNELabelEOLNADpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkSENoNumberToDIalCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelServiceCodeStructured2ScreenSkSWDisableCondition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            case 30338: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 30353: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelServiceCodeStructured3Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenSkNELabelEOLNADpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkSENoNumberToDIalCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelServiceCodeStructured3ScreenSkSWDisableCondition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            case 30338: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 30353: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelServiceCodeStructured4Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenSkNELabelEOLNADpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkSENoNumberToDIalCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelServiceCodeStructured4ScreenSkSWDisableCondition());
                break;
            }
            case 30094: {
                ((MultilineLabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelServiceCodeStructured4ScreenSnetworkdependentShow3Condition());
                ((MultilineLabelWidget)hMIViewArray[1]).setVisible(PhoneScreenFactory.evaluateTelServiceCodeStructured4ScreenSdeactivatedShow2Condition());
                ((MultilineLabelWidget)hMIViewArray[2]).setVisible(PhoneScreenFactory.evaluateTelServiceCodeStructured4ScreenSactivatedShow1Condition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            case 30338: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 30353: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelServiceCodeSuccessScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenSkNELabelEOLNADpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkSENoNumberToDIalCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelServiceCodeSuccessScreenSkSWDisableCondition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            case 30338: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 30353: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelServiceCodeUnstructuredScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenSkNELabelEOLNADpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkSENoNumberToDIalCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelServiceCodeUnstructuredScreenSkSWDisableCondition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            case 30338: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            case 30353: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelMemMainScreenSkNEGreyoutSKNECondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupBaringInAbroadScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupBarringActivateErrorScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupBarringActivateMainScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupBarringActivateReqScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupBarringActivatedScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupBarringCancelAllErrorScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupBarringCancelAllMainScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupBarringCancelAllReqScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupBarringCancelErrorScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupBarringCancelMainScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupBarringCancelReqScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupBarringCanceledScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupBarringCancelledAllScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupBarringCheckActiveScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupBarringCheckErrorScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupBarringCheckNotActiveScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupBarringCheckReqScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupBarringInScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupBarringInAllScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupBarringMainScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupBarringOutScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupBarringOutAllScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupBarringOutIntScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupBarringOutIntAbroadScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupCallMainScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((ComboBoxWidget)hMIViewArray[2]).setVisible(PhoneScreenFactory.evaluateTelSetupCallMainScreenCallInfoEOLNADpresentCondition());
                ((ComboBoxWidget)hMIViewArray[3]).setVisible(PhoneScreenFactory.evaluateTelSetupCallMainScreenThreeWayChoiceHidefornonnarCondition());
                ((SubmenuWidget)hMIViewArray[4]).setVisible(PhoneScreenFactory.evaluateTelSetupCallMainScreenOwnNumberSendingEOLNADpresentCondition());
                ((SubmenuWidget)hMIViewArray[5]).setVisible(PhoneScreenFactory.evaluateTelSetupCallMainScreenCallWaitingEOLNADpresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30095: {
                ((ComboBoxWidget)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupCallMainScreenCallInfoGreyoutCondition());
                break;
            }
            case 30338: {
                ((ComboBoxWidget)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelSetupCallMainScreenCallOrderingGreyOutCondition());
                ((ComboBoxWidget)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupCallMainScreenCallInfoGreyoutCondition());
                ((SubmenuWidget)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupCallMainScreenOwnNumberSendingGreyout3Condition());
                ((SubmenuWidget)hMIViewArray[3]).setEnabled(!PhoneScreenFactory.evaluateTelSetupCallMainScreenCallWaitingGreyout2Condition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupCallNumberScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupCallWaitingScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupDivertActivateEditScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupDivertActivateReqScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupDivertActivatedScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupDivertAllvoiceScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupDivertCancelAllReqScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupDivertCancelReqScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupDivertCancelledScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupDivertCancelledAllScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupDivertCheckReqScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupDivertChecked1Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupDivertChecked2Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupDivertDataScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupDivertFaxScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupDivertIfbusyScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupDivertMainScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupDivertNoReplScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupDivertNoReplyStatusScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupDivertNotreachScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupDivertVoiceScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupMainScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SubmenuWidget)hMIViewArray[2]).setVisible(PhoneScreenFactory.evaluateTelSetupMainScreenNetworkSelectionEOLNADpresentCondition());
                ((SubmenuWidget)hMIViewArray[3]).setVisible(PhoneScreenFactory.evaluateTelSetupMainScreenCallDivertingEOLNADpresentCondition());
                ((SubmenuWidget)hMIViewArray[4]).setVisible(PhoneScreenFactory.evaluateTelSetupMainScreenSmsSetupEOLNADpresentCondition());
                ((SubmenuWidget)hMIViewArray[5]).setVisible(PhoneScreenFactory.evaluateTelSetupMainScreenSecurityEOLNADpresentCondition());
                ((ActionWidget)hMIViewArray[6]).setVisible(!PhoneScreenFactory.evaluateTelSetupMainScreenSwitchOnHideIfNoNadCondition());
                ((SubmenuWidget)hMIViewArray[7]).setVisible(!PhoneScreenFactory.evaluateTelSetupMainScreenSwitchOffHideifNoNadCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30095: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelSetupMainScreenNetworkSelectionGreyoutCondition());
                ((SubmenuWidget)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupMainScreenCallBarringAusCondition());
                ((SubmenuWidget)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupMainScreenCallDivertingAusCondition());
                ((SubmenuWidget)hMIViewArray[3]).setEnabled(!PhoneScreenFactory.evaluateTelSetupMainScreenSecurityDisabledCondition());
                ((SubmenuWidget)hMIViewArray[4]).setEnabled(!PhoneScreenFactory.evaluateTelSetupMainScreenPhoneSettingsGreyoutCondition());
                break;
            }
            case 30176: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelSetupMainScreenNetworkSelectionGreyoutCondition());
                ((SubmenuWidget)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupMainScreenCallBarringAusCondition());
                ((SubmenuWidget)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupMainScreenCallDivertingAusCondition());
                ((SubmenuWidget)hMIViewArray[3]).setEnabled(!PhoneScreenFactory.evaluateTelSetupMainScreenVoiceMailboxAusCondition());
                ((SubmenuWidget)hMIViewArray[4]).setEnabled(!PhoneScreenFactory.evaluateTelSetupMainScreenSmsSetupGreyoutCondition());
                ((SubmenuWidget)hMIViewArray[5]).setEnabled(!PhoneScreenFactory.evaluateTelSetupMainScreenSecurityDisabledCondition());
                ((SubmenuWidget)hMIViewArray[6]).setEnabled(!PhoneScreenFactory.evaluateTelSetupMainScreenCallRelatedAusgrauenCondition());
                break;
            }
            case 30214: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelSetupMainScreenNetworkSelectionGreyoutCondition());
                ((SubmenuWidget)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupMainScreenCallBarringAusCondition());
                ((SubmenuWidget)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupMainScreenCallDivertingAusCondition());
                ((SubmenuWidget)hMIViewArray[3]).setEnabled(!PhoneScreenFactory.evaluateTelSetupMainScreenVoiceMailboxAusCondition());
                ((SubmenuWidget)hMIViewArray[4]).setEnabled(!PhoneScreenFactory.evaluateTelSetupMainScreenSmsSetupGreyoutCondition());
                ((SubmenuWidget)hMIViewArray[5]).setEnabled(!PhoneScreenFactory.evaluateTelSetupMainScreenSecurityDisabledCondition());
                ((SubmenuWidget)hMIViewArray[6]).setEnabled(!PhoneScreenFactory.evaluateTelSetupMainScreenCallRelatedAusgrauenCondition());
                ((SubmenuWidget)hMIViewArray[7]).setEnabled(!PhoneScreenFactory.evaluateTelSetupMainScreenPhoneSettingsGreyoutCondition());
                ((ActionWidget)hMIViewArray[8]).setVisible(!PhoneScreenFactory.evaluateTelSetupMainScreenSwitchOnHideIfNoNadCondition());
                ((SubmenuWidget)hMIViewArray[9]).setVisible(!PhoneScreenFactory.evaluateTelSetupMainScreenSwitchOffHideifNoNadCondition());
                break;
            }
            case 30338: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelSetupMainScreenNetworkSelectionGreyoutCondition());
                ((SubmenuWidget)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupMainScreenCallBarringAusCondition());
                ((SubmenuWidget)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupMainScreenCallDivertingAusCondition());
                ((SubmenuWidget)hMIViewArray[3]).setEnabled(!PhoneScreenFactory.evaluateTelSetupMainScreenVoiceMailboxAusCondition());
                ((SubmenuWidget)hMIViewArray[4]).setEnabled(!PhoneScreenFactory.evaluateTelSetupMainScreenSmsSetupGreyoutCondition());
                ((SubmenuWidget)hMIViewArray[5]).setEnabled(!PhoneScreenFactory.evaluateTelSetupMainScreenSecurityDisabledCondition());
                break;
            }
            case 30346: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelSetupMainScreenVoiceMailboxAusCondition());
                break;
            }
            case 30353: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelSetupMainScreenSmsSetupGreyoutCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupNetMainScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30095: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelSetupNetMainScreenNetworkSelectionGreyoutautoodercallstateidleCondition());
                break;
            }
            case 30176: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelSetupNetMainScreenNetworkSelectionGreyoutautoodercallstateidleCondition());
                break;
            }
            case 30184: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelSetupNetMainScreenNetworkSelectionGreyoutautoodercallstateidleCondition());
                break;
            }
            case 30208: {
                ((MultilineLabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupNetMainScreenNetworkLabelForbiddenForbiddenCondition());
                ((MultilineLabelWidget)hMIViewArray[1]).setVisible(PhoneScreenFactory.evaluateTelSetupNetMainScreenNetworkLabelRoamingRoaming2Condition());
                ((MultilineLabelWidget)hMIViewArray[2]).setVisible(PhoneScreenFactory.evaluateTelSetupNetMainScreenNetworkLabelNormalCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupNetRequestScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupNetSearchScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupNetSearchManualScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupNetStatus1Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupNetStatus2Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupNetStatus3Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupNumberActivateErrorScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupNumberActivateReqScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupNumberActivatedScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupNumberCancelErrorScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupNumberCancelReqScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupNumberCanceledScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupNumberCheckActiveScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupNumberCheckErrorScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupNumberCheckNetScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupNumberCheckNotActiveScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupNumberCheckReqScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupNumberNetDepScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupNumberNetErrorScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupNumberNetReqScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupPhoneCallVolumeScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 100029: {
                ((RotaryWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneCallVolumeScreenVolumeDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupPhoneFactoryErrScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupPhoneFactoryMainScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupPhoneFactoryOkScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupPhoneFactoryWaitScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupPhoneInfoScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupPhoneMainScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((CheckBoxWidget)hMIViewArray[2]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenShutDownDelayHideIfNoNadAvailableCondition());
                ((SubmenuWidget)hMIViewArray[3]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenIdNummerHideIfNoNadCondition());
                ((SubmenuWidget)hMIViewArray[4]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenRingToneEOLNADpresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30338: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenRingToneGreyoutCondition());
                break;
            }
            case 100026: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenTelVolumeGreyOutCondition());
                break;
            }
            case 100029: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenTelCallVolumeGreyOutCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupPhoneToneScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupPhoneVolumeScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 39: {
                ((LabelWidget)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneVolumeScreenSubTitleDisable23Condition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 100026: {
                ((RotaryWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneVolumeScreenVolumeDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupSecurityMainScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupSecurityPinActiveScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupSecurityPinChangedScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupSecurityPinCurrentScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupSecurityPinEntryErrScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupSecurityPinEntryWaitScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupSecurityPinErrScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupSecurityPinErr1Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupSecurityPinErr2Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupSecurityPinErr3Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupSecurityPinNew1Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupSecurityPinNew2Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupSecurityPinNotActiveScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupSecurityPinSaveScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupSecurityPinSavedScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupSecurityPinStatusScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupSecurityPinWaitScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupSmsMainScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupSmsMemoryScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupSmsServiceEditScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupSmsServiceListScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupSwitchOffMainScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupVoiceMailboxEditScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupVoiceMailboxListScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            case 30316: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelSetupVoiceMailboxListScreenSearchEntryGrayoutCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupVoiceMailboxMainScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupVoiceMailboxNumbersScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupVoiceMailboxSearchScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupWaitingActivateErrorScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupWaitingActivatedScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupWaitingActivatelReqScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupWaitingCancelErrorScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupWaitingCancelReqScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupWaitingCanceledScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupWaitingCheckActiveScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupWaitingCheckErrorScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupWaitingCheckNotActiveScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSetupWaitingCheckReqScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSimNotAttachedScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelPinWrongScreenSkSELabelHide101Condition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelPinWrongScreenSkSEHideFOrSmalBasicCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(PhoneScreenFactory.evaluateTelInitWaitScreenSkNELabelEOLNADpresentCondition());
                ((ActionWidget)hMIViewArray[3]).setEnabled(!PhoneScreenFactory.evaluateTelSimNotAttachedScreenSearchMobileGreyoutifnobtCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSimNotAvailableScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelNwmScanScreenSkSELabelHideWithoutNADCondition());
                ((LabelWidget)hMIViewArray[1]).setVisible(PhoneScreenFactory.evaluateTelInitWaitScreenSkNELabelEOLNADpresentCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSimNotFunctionalScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelPinWrongScreenSkSELabelHide101Condition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelPinWrongScreenSkSEHideFOrSmalBasicCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(PhoneScreenFactory.evaluateTelInitWaitScreenSkNELabelEOLNADpresentCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSimNotReadyScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelPinWrongScreenSkSELabelHide101Condition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelPinWrongScreenSkSEHideFOrSmalBasicCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(PhoneScreenFactory.evaluateTelInitWaitScreenSkNELabelEOLNADpresentCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSmsDeleteAll1Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelSmsDeleteAll1ScreenSkSEDisableifnocallCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSmsDeleteAll1ScreenSkSWDisableCondition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelSmsDeleteAllNOKScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelSmsDeleteAllNOKScreenSkSEDisabelIfNoCallCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSmsDeleteAllNOKScreenSkSWDisableCondition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelSmsDeleteAllOKScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelSmsDeleteAllOKScreenSkSEDisabelIfNoCallCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSmsDeleteAllOKScreenSkSWDisableCondition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelSmsDeleteAllWaitScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelSmsDeleteAllWaitScreenSkSEDisabelIfNoCallCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSmsDeleteAllWaitScreenSkSWDisableCondition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelSmsDeleteInbox1Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelSmsDeleteInbox1ScreenSkSEDisabelNoCallCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSmsDeleteInbox1ScreenSkSWDisableCondition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelSmsDeleteInboxNOKScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelSmsDeleteInboxNOKScreenSkSEDisableNoCallCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSmsDeleteInboxNOKScreenSkSWDisableCondition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelSmsDeleteInboxOKScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelSmsDeleteInboxOKScreenSkSEDisableNoCallCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSmsDeleteInboxOKScreenSkSWDisableCondition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelSmsDeleteInboxWaitScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelSmsDeleteInboxWaitScreenSkSEDisableNoCallCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSmsDeleteInboxWaitScreenSkSWDisableCondition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelSmsDeleteMainScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelSmsDeleteMainScreenSkSEDisableNoCallCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSmsDeleteMainScreenSkSWDisableCondition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            case 30249: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelSmsDeleteMainScreenDeleteMessageGreyOutIfEmptyCondition());
                ((SubmenuWidget)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSmsDeleteMainScreenInboxGreyout1032Condition());
                break;
            }
            case 30259: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelSmsDeleteMainScreenDeleteMessageGreyOutIfEmptyCondition());
                ((SubmenuWidget)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSmsDeleteMainScreenOutboxGreyout1132Condition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelSmsDeleteOutbox1Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelSmsDeleteOutbox1ScreenSkSEDisableNoCallCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSmsDeleteOutbox1ScreenSkSWDisableCondition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelSmsDeleteOutboxNOKScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelSmsDeleteOutboxNOKScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSmsDeleteOutboxNOKScreenSkSWDisableCondition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelSmsDeleteOutboxOKScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelSmsDeleteOutboxOKScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSmsDeleteOutboxOKScreenSkSWDisableCondition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelSmsDeleteOutboxWaitScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelSmsDeleteOutboxWaitScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSmsDeleteOutboxWaitScreenSkSWDisableCondition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelSmsDeleteTemplates1Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelSmsDeleteTemplates1ScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSmsDeleteTemplates1ScreenSkSWDisableCondition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelSmsDeleteTemplates2Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelSmsDeleteTemplates2ScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSmsDeleteTemplates2ScreenSkSWDisableCondition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelSmsListAnswerMainScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelSmsListAnswerMainScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSmsListAnswerMainScreenSkSWDisableCondition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelSmsListAnswerTemplateScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelSmsListAnswerTemplateScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSmsListAnswerTemplateScreenSkSWDisableCondition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelSmsListDelete1Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelSmsListDelete1ScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSmsListDelete1ScreenSkSWDisableCondition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelSmsListDeleteNOKScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelSmsListDeleteNOKScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSmsListDeleteNOKScreenSkSWDisableCondition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelSmsListDeleteOKScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelSmsListDeleteOKScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSmsListDeleteOKScreenSkSWDisableCondition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelSmsListDeleteWaitScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelSmsListDeleteWaitScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSmsListDeleteWaitScreenSkSWDisableCondition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelSmsListDetailScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelSmsListDetailScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSmsListDetailScreenSkSWDisableCondition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelSmsListDetailNaScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelSmsListDetailNaScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSmsListDetailNaScreenSkSWDisableCondition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelSmsListDetailNaNOKScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelSmsListDetailNaNOKScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSmsListDetailNaNOKScreenSkSWDisableCondition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelSmsListDetailNaOKScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelSmsListDetailNaOKScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSmsListDetailNaOKScreenSkSWDisableCondition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelSmsListDetailNaWaitScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelSmsListDetailNaWaitScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSmsListDetailNaWaitScreenSkSWDisableCondition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelSmsListDetailStatusreportScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelSmsListDetailStatusreportScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSmsListDetailStatusreportScreenSkSWDisableCondition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelSmsListMainInboxScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelSmsListMainInboxScreenSkSEGreyOutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSmsListMainInboxScreenSkSWDisableCondition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            case 30229: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelSmsListMainInboxScreenSkSEGreyOutCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelSmsListMainOutboxScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelSmsListMainOutboxScreenSkSEGreyOutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSmsListMainOutboxScreenSkSWDisableCondition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            case 30229: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelSmsListMainOutboxScreenSkSEGreyOutCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelSmsListNumberScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelSmsListNumberScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSmsListNumberScreenSkSWDisableCondition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelSmsListOptionsMainScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelSmsListOptionsMainScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSmsListOptionsMainScreenSkSWDisableCondition());
                break;
            }
            case 30095: {
                ((ActionWidget)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSmsListOptionsMainScreenCallGreyout4Condition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            case 30251: {
                ((ActionWidget)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelSmsListOptionsMainScreenStoreTemplateStatusReportCondition());
                ((SubmenuWidget)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSmsListOptionsMainScreenExtractNumberGreyOutCondition());
                ((ActionWidget)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSmsListOptionsMainScreenReplyGreyOutforReportCondition());
                ((ActionWidget)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSmsListOptionsMainScreenCallGreyout4Condition());
                break;
            }
            case 30254: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelSmsListOptionsMainScreenExtractNumberGreyOutCondition());
                break;
            }
            case 30274: {
                ((ActionWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSmsListOptionsMainScreenReplyHideforSop22Condition());
                ((ActionWidget)hMIViewArray[1]).setVisible(!PhoneScreenFactory.evaluateTelSmsListOptionsMainScreenCallHideSOP1OutboxCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelSmsMainScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelSmsMainScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSmsMainScreenSkSWDisableCondition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            case 30249: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelSmsMainScreenDeleteMessageGreyOutIfAllListsEmptyCondition());
                ((SubmenuWidget)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSmsMainScreenInboxGreyout10Condition());
                break;
            }
            case 30259: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelSmsMainScreenDeleteMessageGreyOutIfAllListsEmptyCondition());
                ((SubmenuWidget)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSmsMainScreenOutboxGreyout11Condition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelSmsSendEditScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelSmsSendEditScreenSkSESelNumberemptyCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSmsSendEditScreenSkSWDisableCondition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            case 30229: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelSmsSendEditScreenSkSESelNumberemptyCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelSmsSendErrorScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelSmsSendErrorScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSmsSendErrorScreenSkSWDisableCondition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelSmsSendListScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelSmsSendListScreenSkSESelectedNumberCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSmsSendListScreenSkSWDisableCondition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            case 30229: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelSmsSendListScreenSkSESelectedNumberCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelSmsSendNumbersScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelSmsSendNumbersScreenSkSESelNumberCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSmsSendNumbersScreenSkSWDisableCondition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            case 30229: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelSmsSendNumbersScreenSkSESelNumberCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelSmsSendOkScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelSmsSendOkScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSmsSendOkScreenSkSWDisableCondition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelSmsSendOkSaveErrorScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelSmsSendOkSaveErrorScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSmsSendOkSaveErrorScreenSkSWDisableCondition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelSmsSendSearchScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelSmsSendSearchScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSmsSendSearchScreenSkSWDisableCondition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelSmsSendSearchCNScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelSmsSendSearchCNScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSmsSendSearchCNScreenSkSWDisableCondition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelSmsSendSearchJPScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelSmsSendSearchJPScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSmsSendSearchJPScreenSkSWDisableCondition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelSmsSendWaitScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelSmsSendWaitScreenSkSEDisableCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSmsSendWaitScreenSkSWDisableCondition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelSmsServiceNumbersScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelSmsServiceSearchScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSELabelEOLBluetoothpresentCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSWAppSettingsInitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkSEEOLBluetoothpresentANDSettingsinitializedCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[3]).setEnabled(PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNEAppSettingsInitializedCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSetupPhoneMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelSmsTemplatesDetailScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelSmsTemplatesDetailScreenSkSEDisablenocallCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSmsTemplatesDetailScreenSkSWDisableCondition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            case 30278: {
                ((ActionWidget)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelSmsTemplatesDetailScreenDeleteGreyout44Condition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelSmsTemplatesMainScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 30048: {
                ((SoftKeyWidgetEvolution)hMIViewArray[0]).setEnabled(!PhoneScreenFactory.evaluateTelSmsTemplatesMainScreenSkSEDisableifnocallCondition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSmsTemplatesMainScreenSkSWDisableCondition());
                break;
            }
            case 30224: {
                ((ImageCellWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelMemMainScreenImageCellRoamingCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiontelSosConnectedScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSosDlgScreenSkSELabelHide102Condition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSosDlgScreenSkSENotBasicCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(PhoneScreenFactory.evaluateTelInitWaitScreenSkNELabelEOLNADpresentCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSosConnectingScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelSosDlgScreenSkSELabelHide102Condition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelSosDlgScreenSkSENotBasicCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(PhoneScreenFactory.evaluateTelInitWaitScreenSkNELabelEOLNADpresentCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSosDlgScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelInitWaitScreenSkNELabelEOLNADpresentCondition());
                ((LabelWidget)hMIViewArray[1]).setVisible(!PhoneScreenFactory.evaluateTelSosDlgScreenSkSELabelHide102Condition());
                ((SoftKeyWidgetEvolution)hMIViewArray[2]).setEnabled(!PhoneScreenFactory.evaluateTelSosDlgScreenSkSENotBasicCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelSosNoConnectionScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelPinWrongScreenSkSELabelHide101Condition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelPinWrongScreenSkSEHideFOrSmalBasicCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(PhoneScreenFactory.evaluateTelInitWaitScreenSkNELabelEOLNADpresentCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiontelTempOffScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!PhoneScreenFactory.evaluateTelPinWrongScreenSkSELabelHide101Condition());
                ((SoftKeyWidgetEvolution)hMIViewArray[1]).setEnabled(!PhoneScreenFactory.evaluateTelPinWrongScreenSkSEHideFOrSmalBasicCondition());
                ((LabelWidget)hMIViewArray[2]).setVisible(PhoneScreenFactory.evaluateTelInitWaitScreenSkNELabelEOLNADpresentCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (PhoneScreenFactory.evaluateTelMemMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    static {
        refWidgets = new AbstractWidget[54];
    }
}

