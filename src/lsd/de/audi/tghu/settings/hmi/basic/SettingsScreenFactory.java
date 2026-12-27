package de.audi.tghu.settings.hmi.basic;

import de.audi.atip.base.Framework;
import de.audi.atip.hmi.HMIService;
import de.audi.atip.hmi.model.BufferedListModel;
import de.audi.atip.hmi.model.ChoiceModel;
import de.audi.atip.hmi.model.HMIModel;
import de.audi.atip.hmi.model.LabelModel;
import de.audi.atip.hmi.model.RangeModel;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.atip.hmi.view.HMIView;
import de.audi.atip.hmi.view.Screen;
import de.audi.atip.sysapp.SysConst;
import de.audi.tghu.fwhmi.HMITerminalRegistry;
import de.audi.tghu.hmi.view.ATIPFont;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.ActionWidget;
import de.audi.tghu.hmi.view.CheckBoxWidget;
import de.audi.tghu.hmi.view.ChoiceImageCellWidget;
import de.audi.tghu.hmi.view.ChoiceLabelCellWidget;
import de.audi.tghu.hmi.view.ClockCellWidget;
import de.audi.tghu.hmi.view.ComboBoxWidget;
import de.audi.tghu.hmi.view.FontLoader;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.ImageCellWidget;
import de.audi.tghu.hmi.view.LabelCellWidget;
import de.audi.tghu.hmi.view.LabelWidget;
import de.audi.tghu.hmi.view.ListWidget;
import de.audi.tghu.hmi.view.MultilineLabelWidget;
import de.audi.tghu.hmi.view.ScreenWidget;
import de.audi.tghu.hmi.view.SubmenuWidget;
import de.audi.tghu.hmi.view.TemperatureCellWidget;
import de.audi.tghu.hmi.view.basic.SoftKeyWidgetBasic;
import de.audi.tghu.hmi.view.basic.StatusBarWidgetBasic;
import de.audi.tghu.hmi.view.basic.TimerWidgetBasic;
import de.audi.tghu.settings.app.ClockTexts;
import de.audi.tghu.settings.hmi.basic.FontFactory;
import de.audi.tghu.settings.hmi.basic.SettingsScreenBag1;
import de.audi.tghu.settings.hmi.basic.SettingsScreenBag2;
import de.audi.tghu.settings.hmi.basic.SettingsScreenBag3;
import de.audi.tghu.settings.hmi.basic.SettingsScreenBag4;
import de.audi.tghu.tone.app.volume.popup.VolumePopup;
import de.audi.tghu.tone.app.volume.popup.VolumePopupScreen;
import de.audi.tghu.tone.app.volume.popup.VolumePopupTexts;
import fi.hybrid.a2dg.SolidPaint;
import java.util.NoSuchElementException;

public class SettingsScreenFactory
extends AbstractScreenFactory {
    static SolidPaint[] paints = new SolidPaint[9];
    static SolidPaint[][] paintArrays = new SolidPaint[6][];
    private static HMIService hmiService;
    private static final int SIZE = 110;
    public static AbstractWidget[] refWidgets;
    private static final int MODULE_ID = 11;
    private static SettingsScreenFactory screenFactory;

    private static SolidPaint getPaint(int n) {
        if (paints[n] != null) {
            return paints[n];
        }
        switch (n) {
            case 0: {
                SettingsScreenFactory.paints[0] = new SolidPaint(-16777216);
                break;
            }
            case 1: {
                SettingsScreenFactory.paints[1] = new SolidPaint(-65536);
                break;
            }
            case 2: {
                SettingsScreenFactory.paints[2] = new SolidPaint(-8355712);
                break;
            }
            case 3: {
                SettingsScreenFactory.paints[3] = new SolidPaint(-1);
                break;
            }
            case 4: {
                SettingsScreenFactory.paints[4] = new SolidPaint(-15532544);
                break;
            }
            case 5: {
                SettingsScreenFactory.paints[5] = new SolidPaint(-6068120);
                break;
            }
            case 6: {
                SettingsScreenFactory.paints[6] = new SolidPaint(-11513776);
                break;
            }
            case 7: {
                SettingsScreenFactory.paints[7] = new SolidPaint(-9006489);
                break;
            }
            case 8: {
                SettingsScreenFactory.paints[8] = new SolidPaint(-16711936);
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
                SettingsScreenFactory.paintArrays[0] = new SolidPaint[]{SettingsScreenFactory.getPaint(0), SettingsScreenFactory.getPaint(1), SettingsScreenFactory.getPaint(2), SettingsScreenFactory.getPaint(3), SettingsScreenFactory.getPaint(0), SettingsScreenFactory.getPaint(4), SettingsScreenFactory.getPaint(2), SettingsScreenFactory.getPaint(3)};
                break;
            }
            case 1: {
                SettingsScreenFactory.paintArrays[1] = new SolidPaint[]{SettingsScreenFactory.getPaint(0), SettingsScreenFactory.getPaint(1), SettingsScreenFactory.getPaint(2), SettingsScreenFactory.getPaint(3)};
                break;
            }
            case 2: {
                SettingsScreenFactory.paintArrays[2] = new SolidPaint[]{SettingsScreenFactory.getPaint(0), SettingsScreenFactory.getPaint(5), SettingsScreenFactory.getPaint(6), SettingsScreenFactory.getPaint(1), SettingsScreenFactory.getPaint(0), SettingsScreenFactory.getPaint(7), SettingsScreenFactory.getPaint(6), SettingsScreenFactory.getPaint(8)};
                break;
            }
            case 3: {
                SettingsScreenFactory.paintArrays[3] = new SolidPaint[]{SettingsScreenFactory.getPaint(0), SettingsScreenFactory.getPaint(5), SettingsScreenFactory.getPaint(2), SettingsScreenFactory.getPaint(3), SettingsScreenFactory.getPaint(0), SettingsScreenFactory.getPaint(7), SettingsScreenFactory.getPaint(6), SettingsScreenFactory.getPaint(3)};
                break;
            }
            case 4: {
                SettingsScreenFactory.paintArrays[4] = new SolidPaint[]{SettingsScreenFactory.getPaint(0), SettingsScreenFactory.getPaint(0), SettingsScreenFactory.getPaint(2), SettingsScreenFactory.getPaint(3)};
                break;
            }
            case 5: {
                SettingsScreenFactory.paintArrays[5] = new SolidPaint[]{SettingsScreenFactory.getPaint(0), SettingsScreenFactory.getPaint(3), SettingsScreenFactory.getPaint(2), SettingsScreenFactory.getPaint(3)};
                break;
            }
            default: {
                Framework.getLogChannel("ScreenFactory").log(10000, "Invalid paint array id " + n + ".");
            }
        }
        return paintArrays[n];
    }

    private SettingsScreenFactory() {
        super(11, 110);
    }

    public static SettingsScreenFactory getInstance() {
        if (screenFactory == null) {
            screenFactory = new SettingsScreenFactory();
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
        return "HMISettingsBasic";
    }

    public String getText(int n) {
        if (VolumePopupTexts.contains(n)) {
            return VolumePopupTexts.get(n, this.getLanguage());
        }
        String string = ClockTexts.get(n);
        return string != null ? string : super.getText(n);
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
            case 110001: {
                return SettingsScreenBag1.settingsMain(this);
            }
            case 110002: {
                return SettingsScreenBag1.settingsSkinMain(this);
            }
            case 110003: {
                return SettingsScreenBag1.settingsSkinWait(this);
            }
            case 110005: {
                return SettingsScreenBag1.settingsLangConfirm(this);
            }
            case 110006: {
                return SettingsScreenBag1.settingsResetConfirmation(this);
            }
            case 110007: {
                return SettingsScreenBag1.settingsSDS(this);
            }
            case 110008: {
                return SettingsScreenBag1.settingsSDSNametagsReset(this);
            }
            case 110009: {
                return SettingsScreenBag1.settingsTime(this);
            }
            case 110010: {
                return SettingsScreenBag1.settingsUnits(this);
            }
            case 110011: {
                return SettingsScreenBag1.displaySetup(this);
            }
            case 110012: {
                return SettingsScreenBag1.testPalette(this);
            }
            case 110013: {
                return SettingsScreenBag1.testTrueColor(this);
            }
            case 110014: {
                return SettingsScreenBag1.bluetoothBondExtMain(this);
            }
            case 110015: {
                return SettingsScreenBag1.bluetoothBondingCodeDisp2(this);
            }
            case 110017: {
                return SettingsScreenBag1.bluetoothBondingMain(this);
            }
            case 110018: {
                return SettingsScreenBag1.bluetoothBondingError4(this);
            }
            case 110019: {
                return SettingsScreenBag1.bluetoothBondingProfiles(this);
            }
            case 110020: {
                return SettingsScreenBag1.bluetoothDeleteAllError(this);
            }
            case 110021: {
                return SettingsScreenBag1.bluetoothBondingProfilesErr3(this);
            }
            case 110022: {
                return SettingsScreenBag1.bluetoothBondingProfilesErr2(this);
            }
            case 110023: {
                return SettingsScreenBag1.bluetoothDeleteAllMain(this);
            }
            case 110024: {
                return SettingsScreenBag1.bluetoothBondingError3(this);
            }
            case 110025: {
                return SettingsScreenBag1.bluetoothBondingError2(this);
            }
            case 110026: {
                return SettingsScreenBag1.bluetoothDeviceDisconnectOk(this);
            }
            case 110027: {
                return SettingsScreenBag1.bluetoothDeviceDisconnectError(this);
            }
            case 110028: {
                return SettingsScreenBag2.bluetoothDeleteAllOk(this);
            }
            case 110029: {
                return SettingsScreenBag2.bluetoothDeleteAllWait(this);
            }
            case 110030: {
                return SettingsScreenBag2.bluetoothDeviceProfiles(this);
            }
            case 110031: {
                return SettingsScreenBag2.bluetoothDevicesConnectOk(this);
            }
            case 110032: {
                return SettingsScreenBag2.bluetoothDevicesDeleteError(this);
            }
            case 110033: {
                return SettingsScreenBag2.bluetoothBondingDevicesNa(this);
            }
            case 110034: {
                return SettingsScreenBag2.bluetoothDeviceDisconnectWait(this);
            }
            case 110035: {
                return SettingsScreenBag2.bluetoothDevicesConnectWait(this);
            }
            case 110036: {
                return SettingsScreenBag2.bluetoothDevicesDeleteWait(this);
            }
            case 110037: {
                return SettingsScreenBag2.bluetoothDevicesDeleteOk(this);
            }
            case 110038: {
                return SettingsScreenBag2.bluetoothDevicesDetail(this);
            }
            case 110039: {
                return SettingsScreenBag2.bluetoothDevicesMain(this);
            }
            case 110040: {
                return SettingsScreenBag2.bluetoothDevicesConnectError(this);
            }
            case 110041: {
                return SettingsScreenBag2.bluetoothExtUpgradeWait(this);
            }
            case 110042: {
                return SettingsScreenBag2.bluetoothExternalError2(this);
            }
            case 110043: {
                return SettingsScreenBag2.bluetoothBondingSearch(this);
            }
            case 110044: {
                return SettingsScreenBag2.bluetoothBondingProfilesWait(this);
            }
            case 110045: {
                return SettingsScreenBag2.bluetoothExtUpgradeConnected(this);
            }
            case 110046: {
                return SettingsScreenBag2.bluetoothBondingProfilesErr1(this);
            }
            case 110047: {
                return SettingsScreenBag2.bluetoothExternalError1(this);
            }
            case 110048: {
                return SettingsScreenBag2.bluetoothBondingConnected2(this);
            }
            case 110049: {
                return SettingsScreenBag2.bluetoothBondingCodeEdit(this);
            }
            case 110050: {
                return SettingsScreenBag2.bluetoothBondingDevices(this);
            }
            case 110051: {
                return SettingsScreenBag2.bluetoothBondingCodeDisp(this);
            }
            case 110052: {
                return SettingsScreenBag2.bluetoothBondingCodeError(this);
            }
            case 110053: {
                return SettingsScreenBag3.bluetoothDeviceDisconnectMain(this);
            }
            case 110054: {
                return SettingsScreenBag3.bluetoothExternalError3(this);
            }
            case 110055: {
                return SettingsScreenBag3.bluetoothDevicesDeleteMain(this);
            }
            case 110056: {
                return SettingsScreenBag3.bluetoothNameEdit(this);
            }
            case 110057: {
                return SettingsScreenBag3.bluetoothNameMain(this);
            }
            case 110058: {
                return SettingsScreenBag3.bluetoothMain(this);
            }
            case 110062: {
                return SettingsScreenBag3.bluetoothBondingWait(this);
            }
            case 110065: {
                return SettingsScreenBag3.bluetoothScontactError(this);
            }
            case 110066: {
                return SettingsScreenBag3.settingsSDSTrainingRunActive(this);
            }
            case 110067: {
                return SettingsScreenBag3.settingsSDSTrainingMain(this);
            }
            case 110068: {
                return SettingsScreenBag3.settingsSDSTrainingRunErrorV(this);
            }
            case 110069: {
                return SettingsScreenBag3.settingsSDSTrainingRunActiveFault(this);
            }
            case 110070: {
                return SettingsScreenBag3.settingsSDSTrainingRunEnd(this);
            }
            case 110071: {
                return SettingsScreenBag3.settingsSDSTrainingRunReset(this);
            }
            case 110072: {
                return SettingsScreenBag3.settingsSDSTrainingRunResetDelete(this);
            }
            case 110073: {
                return SettingsScreenBag3.settingsResetMain(this);
            }
            case 110074: {
                return SettingsScreenBag3.settingsSDSNametagsResetConfirm(this);
            }
            case 110075: {
                return SettingsScreenBag3.settingsResetConfirmationOK(this);
            }
            case 110076: {
                return SettingsScreenBag3.settingsLangIncomplete(this);
            }
            case 110077: {
                return SettingsScreenBag3.settingsLangFailure(this);
            }
            case 110078: {
                return SettingsScreenBag3.settingsLangLoad(this);
            }
            case 110079: {
                return SettingsScreenBag3.settingsLangInfo(this);
            }
            case 110080: {
                return SettingsScreenBag3.settingsLangBasicCd(this);
            }
            case 110081: {
                return SettingsScreenBag3.bluetoothObexMain(this);
            }
            case 110082: {
                return SettingsScreenBag3.bluetoothObexError(this);
            }
            case 110083: {
                return SettingsScreenBag4.bluetoothObexConnexted(this);
            }
            case 110084: {
                return SettingsScreenBag4.displaySetupMain(this);
            }
            case 110085: {
                return SettingsScreenBag4.bluetoothObexCodeId(this);
            }
            case 110086: {
                return SettingsScreenBag4.bluetoothObexCodePassword2(this);
            }
            case 110087: {
                return SettingsScreenBag4.bluetoothObexCodePassword1(this);
            }
            case 110088: {
                return SettingsScreenBag4.settingsVersion(this);
            }
            case 110089: {
                return SettingsScreenBag4.dlCustSelectSource(this);
            }
            case 110090: {
                return SettingsScreenBag4.dlCustSelectDest(this);
            }
            case 110091: {
                return SettingsScreenBag4.dlCustErrRelease(this);
            }
            case 110092: {
                return SettingsScreenBag4.dlCustSelect(this);
            }
            case 110093: {
                return SettingsScreenBag4.dlCustSelectMedium(this);
            }
            case 110094: {
                return SettingsScreenBag4.settingsEncryptMain(this);
            }
            case 110095: {
                return SettingsScreenBag4.settingsEncryptSpeller(this);
            }
            case 110096: {
                return SettingsScreenBag4.settingsEncryptConfirm(this);
            }
            case 110097: {
                return SettingsScreenBag4.dlCustIgnWarning(this);
            }
            case 110098: {
                return SettingsScreenBag4.dlCustProgress(this);
            }
            case 110099: {
                return SettingsScreenBag4.dlCustProgressError(this);
            }
            case 110100: {
                return SettingsScreenBag4.dlCustSummary(this);
            }
            case 110101: {
                return SettingsScreenBag4.dlCustInterrupt(this);
            }
            case 110102: {
                return SettingsScreenBag4.dlCustInterrupted(this);
            }
            case 110105: {
                return SettingsScreenBag4.bluetoothBondingErrorPopup(this);
            }
            case 110106: {
                return SettingsScreenBag4.dlCustSelectDestUpdate(this);
            }
            case 110107: {
                return SettingsScreenEndgame.endgameMain(this);
            }
            case 110108: {
                return SettingsScreenEndgame.endgameProject(this);
            }
            case VolumePopup.BASIC_SCREEN_ID: {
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
                LabelWidget labelWidget = new LabelWidget(5, 2, 97, 25);
                labelWidget.setAlignment(1, 5);
                labelWidget.setTextId(117017);
                labelWidget.setPaints(SettingsScreenFactory.getPaintArray(2));
                labelWidget.setChainedAction(9, 1025);
                SettingsScreenFactory.refWidgets[1] = labelWidget;
                SoftKeyWidgetBasic softKeyWidgetBasic = new SoftKeyWidgetBasic(0, 22, 57, 98);
                softKeyWidgetBasic.setMulticolorBitmaps(new int[][]{{8504, 8146, 8147, -1, 8148, 8505, 8149, 8017, -1, 8150}, {8504, 8013, 8014, -1, 8015, 8505, 8016, 8017, -1, 8018}});
                softKeyWidgetBasic.setListenEvent(9);
                softKeyWidgetBasic.setEvent(131);
                softKeyWidgetBasic.add(labelWidget);
                abstractWidget = softKeyWidgetBasic;
                break;
            }
            case 2: {
                LabelWidget labelWidget = new LabelWidget(5, 210, 97, 25);
                labelWidget.setAlignment(1, 5);
                labelWidget.setTextId(117018);
                labelWidget.setPaints(SettingsScreenFactory.getPaintArray(2));
                labelWidget.setChainedAction(9, 1025);
                labelWidget.setEnabled(false);
                SoftKeyWidgetBasic softKeyWidgetBasic = new SoftKeyWidgetBasic(0, 120, 57, 97);
                softKeyWidgetBasic.setMulticolorBitmaps(new int[][]{{8506, 8156, 8157, -1, 8158, 8507, 8159, 8023, -1, 8160}, {8506, 8019, 8020, -1, 8021, 8507, 8022, 8023, -1, 8024}});
                softKeyWidgetBasic.setListenEvent(10);
                softKeyWidgetBasic.setEvent(133);
                softKeyWidgetBasic.add(labelWidget);
                abstractWidget = softKeyWidgetBasic;
                break;
            }
            case 3: {
                LabelWidget labelWidget = new LabelWidget(297, 210, 97, 25);
                labelWidget.setAlignment(3, 5);
                labelWidget.setTextId(117019);
                labelWidget.setPaints(SettingsScreenFactory.getPaintArray(2));
                labelWidget.setChainedAction(9, 1025);
                labelWidget.setEnabled(false);
                SettingsScreenFactory.refWidgets[4] = labelWidget;
                SoftKeyWidgetBasic softKeyWidgetBasic = new SoftKeyWidgetBasic(343, 120, 57, 97);
                softKeyWidgetBasic.setMulticolorBitmaps(new int[][]{{8508, 8166, 8167, -1, 8168, 8509, 8169, 8029, -1, 8170}, {8508, 8025, 8026, -1, 8027, 8509, 8028, 8029, -1, 8030}});
                softKeyWidgetBasic.setListenEvent(12);
                softKeyWidgetBasic.setEvent(134);
                softKeyWidgetBasic.add(labelWidget);
                abstractWidget = softKeyWidgetBasic;
                break;
            }
            case 5: {
                LabelWidget labelWidget = new LabelWidget(297, 2, 97, 25);
                labelWidget.setAlignment(3, 5);
                labelWidget.setHighlighted(true);
                labelWidget.setTextId(117020);
                labelWidget.setPaints(SettingsScreenFactory.getPaintArray(2));
                labelWidget.setChainedAction(9, 1025);
                SoftKeyWidgetBasic softKeyWidgetBasic = new SoftKeyWidgetBasic(343, 22, 57, 98);
                softKeyWidgetBasic.setMulticolorBitmaps(new int[][]{{8510, 8176, 8177, 8178, 8179, 8511, 8180, 8035, -1, 8181}, {8510, 8031, 8032, -1, 8033, 8511, 8034, 8035, -1, 8036}});
                softKeyWidgetBasic.setListenEvent(11);
                softKeyWidgetBasic.setEvent(132);
                softKeyWidgetBasic.add(labelWidget);
                abstractWidget = softKeyWidgetBasic;
                break;
            }
            case 6: {
                ClockCellWidget clockCellWidget = new ClockCellWidget();
                clockCellWidget.setBitmaps(new int[]{8243, 8244});
                clockCellWidget.setAlignment(2, 0, 0, -1);
                clockCellWidget.setModelID(10);
                SettingsScreenFactory.refWidgets[7] = clockCellWidget;
                ChoiceImageCellWidget choiceImageCellWidget = new ChoiceImageCellWidget();
                choiceImageCellWidget.setMulticolorBitmaps(new int[][]{{8041, 8245, 8246, 8247, 8248, 8249, 8250}, {8041, 8042, 8043, 8044, 8045, 8046, 8047}});
                choiceImageCellWidget.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget.setModelID(30235);
                SettingsScreenFactory.refWidgets[8] = choiceImageCellWidget;
                ChoiceImageCellWidget choiceImageCellWidget2 = new ChoiceImageCellWidget();
                choiceImageCellWidget2.setMulticolorBitmaps(new int[][]{{8041, 8251, 8252, 8253, 8254, 8255, 8256}, {8041, 8048, 8049, 8050, 8051, 8052, 8053}});
                choiceImageCellWidget2.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget2.setModelID(110072);
                SettingsScreenFactory.refWidgets[9] = choiceImageCellWidget2;
                ChoiceImageCellWidget choiceImageCellWidget3 = new ChoiceImageCellWidget();
                choiceImageCellWidget3.setMulticolorBitmaps(new int[][]{{8041, 8257, 8258}, {8041, 8054, 8055}});
                choiceImageCellWidget3.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget3.setModelID(30262);
                SettingsScreenFactory.refWidgets[10] = choiceImageCellWidget3;
                ChoiceImageCellWidget choiceImageCellWidget4 = new ChoiceImageCellWidget();
                choiceImageCellWidget4.setMulticolorBitmaps(new int[][]{{8041, 8259}, {8041, 8056}});
                choiceImageCellWidget4.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget4.setModelID(30181);
                SettingsScreenFactory.refWidgets[11] = choiceImageCellWidget4;
                ChoiceImageCellWidget choiceImageCellWidget5 = new ChoiceImageCellWidget();
                choiceImageCellWidget5.setMulticolorBitmaps(new int[][]{{8041, 8260, 8261, 8262, 8263}, {8041, 8057, 8058, 8059, 8060}});
                choiceImageCellWidget5.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget5.setModelID(30208);
                SettingsScreenFactory.refWidgets[12] = choiceImageCellWidget5;
                ChoiceImageCellWidget choiceImageCellWidget6 = new ChoiceImageCellWidget();
                choiceImageCellWidget6.setMulticolorBitmaps(new int[][]{{8041, 8264}, {8041, 8061}});
                choiceImageCellWidget6.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget6.setModelID(100017);
                SettingsScreenFactory.refWidgets[13] = choiceImageCellWidget6;
                ChoiceImageCellWidget choiceImageCellWidget7 = new ChoiceImageCellWidget();
                choiceImageCellWidget7.setMulticolorBitmaps(new int[][]{{8041, 8265, 8266}, {8041, 8062, 8063}});
                choiceImageCellWidget7.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget7.setModelID(30291);
                SettingsScreenFactory.refWidgets[14] = choiceImageCellWidget7;
                LabelCellWidget labelCellWidget = new LabelCellWidget();
                labelCellWidget.setFonts(FontFactory.getFonts(2));
                labelCellWidget.setModelID(73);
                SettingsScreenFactory.refWidgets[15] = labelCellWidget;
                ChoiceLabelCellWidget choiceLabelCellWidget = new ChoiceLabelCellWidget();
                choiceLabelCellWidget.setContent(new int[]{117023, 117024, 117025});
                choiceLabelCellWidget.setPaints(SettingsScreenFactory.getPaintArray(4));
                choiceLabelCellWidget.setFonts(FontFactory.getFonts(2));
                choiceLabelCellWidget.setModelID(69);
                choiceLabelCellWidget.setReplacementIDs(new int[]{68});
                SettingsScreenFactory.refWidgets[16] = choiceLabelCellWidget;
                ImageCellWidget imageCellWidget = new ImageCellWidget();
                imageCellWidget.setAlignment(2, 0, 0, -1);
                imageCellWidget.setBitmaps(new int[]{8066, 8567});
                LabelCellWidget labelCellWidget2 = new LabelCellWidget();
                labelCellWidget2.setTextId(117026);
                labelCellWidget2.setAlignment(2, 0, 0, -1);
                labelCellWidget2.setPaints(SettingsScreenFactory.getPaintArray(4));
                labelCellWidget2.setFonts(FontFactory.getFonts(2));
                ChoiceImageCellWidget choiceImageCellWidget8 = new ChoiceImageCellWidget();
                choiceImageCellWidget8.setBitmaps(new int[]{8064, 8064, 8064, 8064, 8065, 8065, 8065, 8065});
                choiceImageCellWidget8.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget8.setModelID(48);
                SettingsScreenFactory.refWidgets[17] = choiceImageCellWidget8;
                ChoiceLabelCellWidget choiceLabelCellWidget2 = new ChoiceLabelCellWidget();
                choiceLabelCellWidget2.setContent(new int[]{117023, 117027, 117023, 117028, 117023, 117023, 117023});
                choiceLabelCellWidget2.setAlignment(2, 0, 0, -1);
                choiceLabelCellWidget2.setPaints(SettingsScreenFactory.getPaintArray(4));
                choiceLabelCellWidget2.setModelID(48);
                SettingsScreenFactory.refWidgets[18] = choiceLabelCellWidget2;
                TemperatureCellWidget temperatureCellWidget = new TemperatureCellWidget();
                temperatureCellWidget.setAlignment(2, 0, 0, -1);
                temperatureCellWidget.setModelID(85);
                SettingsScreenFactory.refWidgets[19] = temperatureCellWidget;
                ChoiceImageCellWidget choiceImageCellWidget9 = new ChoiceImageCellWidget();
                choiceImageCellWidget9.setBitmaps(new int[]{8041, -1, -1});
                choiceImageCellWidget9.setAlignment(2, 0, 0, -1);
                choiceImageCellWidget9.setModelID(80794);
                SettingsScreenFactory.refWidgets[20] = choiceImageCellWidget9;
                StatusBarWidgetBasic statusBarWidgetBasic = new StatusBarWidgetBasic(104, 208, 192, 20);
                statusBarWidgetBasic.setBitmaps(new int[]{8037, 8242});
                statusBarWidgetBasic.setSDSHelpTextIDs(new int[]{117021, 117022});
                statusBarWidgetBasic.setPaints(SettingsScreenFactory.getPaintArray(3));
                statusBarWidgetBasic.add(clockCellWidget, 1);
                statusBarWidgetBasic.add(choiceImageCellWidget, 2);
                statusBarWidgetBasic.add(choiceImageCellWidget2, 3);
                statusBarWidgetBasic.add(choiceImageCellWidget3, 4);
                statusBarWidgetBasic.add(choiceImageCellWidget4, 9);
                statusBarWidgetBasic.add(choiceImageCellWidget5, 10);
                statusBarWidgetBasic.add(choiceImageCellWidget6, 5);
                statusBarWidgetBasic.add(choiceImageCellWidget7, 6);
                statusBarWidgetBasic.add(labelCellWidget, 30);
                statusBarWidgetBasic.add(choiceLabelCellWidget, 16);
                statusBarWidgetBasic.add(imageCellWidget, 15);
                statusBarWidgetBasic.add(labelCellWidget2, 17);
                statusBarWidgetBasic.add(choiceImageCellWidget8, 11);
                statusBarWidgetBasic.add(choiceLabelCellWidget2, 12);
                statusBarWidgetBasic.add(temperatureCellWidget, 14);
                statusBarWidgetBasic.add(choiceImageCellWidget9, 19);
                abstractWidget = statusBarWidgetBasic;
                break;
            }
            case 21: {
                LabelWidget labelWidget = new LabelWidget(100, 2, 200, 25);
                labelWidget.setAlignment(2, 5);
                labelWidget.setTextId(117004);
                labelWidget.setFonts(FontFactory.getFonts(1));
                abstractWidget = labelWidget;
                break;
            }
            case 22: {
                LabelWidget labelWidget = new LabelWidget(5, 2, 97, 25);
                labelWidget.setAlignment(1, 5);
                labelWidget.setTextId(117017);
                labelWidget.setPaints(SettingsScreenFactory.getPaintArray(2));
                labelWidget.setChainedAction(9, 1025);
                SettingsScreenFactory.refWidgets[23] = labelWidget;
                SoftKeyWidgetBasic softKeyWidgetBasic = new SoftKeyWidgetBasic(0, 22, 57, 98);
                softKeyWidgetBasic.setMulticolorBitmaps(new int[][]{{8504, 8146, 8147, -1, 8148, 8505, 8149, 8017, -1, 8150}, {8504, 8013, 8014, -1, 8015, 8505, 8016, 8017, -1, 8018}});
                softKeyWidgetBasic.setListenEvent(9);
                softKeyWidgetBasic.setEvent(131);
                softKeyWidgetBasic.add(labelWidget);
                abstractWidget = softKeyWidgetBasic;
                break;
            }
            case 24: {
                LabelWidget labelWidget = new LabelWidget(5, 210, 97, 25);
                labelWidget.setAlignment(1, 5);
                labelWidget.setTextId(117018);
                labelWidget.setPaints(SettingsScreenFactory.getPaintArray(2));
                labelWidget.setChainedAction(9, 1025);
                SoftKeyWidgetBasic softKeyWidgetBasic = new SoftKeyWidgetBasic(0, 120, 57, 97);
                softKeyWidgetBasic.setMulticolorBitmaps(new int[][]{{8506, 8156, 8157, -1, 8158, 8507, 8159, 8023, -1, 8160}, {8506, 8019, 8020, -1, 8021, 8507, 8022, 8023, -1, 8024}});
                softKeyWidgetBasic.setListenEvent(10);
                softKeyWidgetBasic.setImmediateResponse(true);
                softKeyWidgetBasic.setEvent(133);
                softKeyWidgetBasic.add(labelWidget);
                abstractWidget = softKeyWidgetBasic;
                break;
            }
            case 25: {
                LabelWidget labelWidget = new LabelWidget(297, 210, 97, 25);
                labelWidget.setAlignment(3, 5);
                labelWidget.setTextId(117019);
                labelWidget.setPaints(SettingsScreenFactory.getPaintArray(2));
                labelWidget.setChainedAction(9, 1025);
                SoftKeyWidgetBasic softKeyWidgetBasic = new SoftKeyWidgetBasic(343, 120, 57, 97);
                softKeyWidgetBasic.setMulticolorBitmaps(new int[][]{{8508, 8166, 8167, -1, 8168, 8509, 8169, 8029, -1, 8170}, {8508, 8025, 8026, -1, 8027, 8509, 8028, 8029, -1, 8030}});
                softKeyWidgetBasic.setListenEvent(12);
                softKeyWidgetBasic.setImmediateResponse(true);
                softKeyWidgetBasic.setEvent(134);
                softKeyWidgetBasic.add(labelWidget);
                abstractWidget = softKeyWidgetBasic;
                break;
            }
            case 26: {
                LabelWidget labelWidget = new LabelWidget(297, 2, 97, 25);
                labelWidget.setAlignment(3, 5);
                labelWidget.setTextId(117020);
                labelWidget.setPaints(SettingsScreenFactory.getPaintArray(2));
                labelWidget.setChainedAction(9, 1025);
                SoftKeyWidgetBasic softKeyWidgetBasic = new SoftKeyWidgetBasic(343, 22, 57, 98);
                softKeyWidgetBasic.setMulticolorBitmaps(new int[][]{{8510, 8176, 8177, 8178, 8179, 8511, 8180, 8035, -1, 8181}, {8510, 8031, 8032, -1, 8033, 8511, 8034, 8035, -1, 8036}});
                softKeyWidgetBasic.setListenEvent(11);
                softKeyWidgetBasic.setEvent(132);
                softKeyWidgetBasic.add(labelWidget);
                abstractWidget = softKeyWidgetBasic;
                break;
            }
            case 27: {
                SoftKeyWidgetBasic softKeyWidgetBasic = new SoftKeyWidgetBasic(0, 22, 57, 98);
                softKeyWidgetBasic.setMulticolorBitmaps(new int[][]{{8504, 8146, 8147, -1, 8148, 8505, 8149, 8017, -1, 8150}, {8504, 8013, 8014, -1, 8015, 8505, 8016, 8017, -1, 8018}});
                softKeyWidgetBasic.setListenEvent(9);
                softKeyWidgetBasic.setEvent(131);
                softKeyWidgetBasic.setEnabled(false);
                abstractWidget = softKeyWidgetBasic;
                break;
            }
            case 28: {
                SoftKeyWidgetBasic softKeyWidgetBasic = new SoftKeyWidgetBasic(0, 120, 57, 97);
                softKeyWidgetBasic.setMulticolorBitmaps(new int[][]{{8506, 8156, 8157, -1, 8158, 8507, 8159, 8023, -1, 8160}, {8506, 8019, 8020, -1, 8021, 8507, 8022, 8023, -1, 8024}});
                softKeyWidgetBasic.setListenEvent(10);
                softKeyWidgetBasic.setEvent(133);
                softKeyWidgetBasic.setEnabled(false);
                abstractWidget = softKeyWidgetBasic;
                break;
            }
            case 29: {
                SoftKeyWidgetBasic softKeyWidgetBasic = new SoftKeyWidgetBasic(343, 120, 57, 97);
                softKeyWidgetBasic.setMulticolorBitmaps(new int[][]{{8508, 8166, 8167, -1, 8168, 8509, 8169, 8029, -1, 8170}, {8508, 8025, 8026, -1, 8027, 8509, 8028, 8029, -1, 8030}});
                softKeyWidgetBasic.setListenEvent(12);
                softKeyWidgetBasic.setEvent(134);
                softKeyWidgetBasic.setEnabled(false);
                abstractWidget = softKeyWidgetBasic;
                break;
            }
            case 30: {
                SoftKeyWidgetBasic softKeyWidgetBasic = new SoftKeyWidgetBasic(343, 22, 57, 98);
                softKeyWidgetBasic.setMulticolorBitmaps(new int[][]{{8510, 8176, 8177, 8178, 8179, 8511, 8180, 8035, -1, 8181}, {8510, 8031, 8032, -1, 8033, 8511, 8034, 8035, -1, 8036}});
                softKeyWidgetBasic.setListenEvent(11);
                softKeyWidgetBasic.setEvent(132);
                softKeyWidgetBasic.setEnabled(false);
                abstractWidget = softKeyWidgetBasic;
                break;
            }
            case 31: {
                LabelWidget labelWidget = new LabelWidget(5, 2, 97, 25);
                labelWidget.setAlignment(1, 5);
                labelWidget.setTextId(117017);
                labelWidget.setPaints(SettingsScreenFactory.getPaintArray(2));
                labelWidget.setChainedAction(9, 1025);
                SettingsScreenFactory.refWidgets[32] = labelWidget;
                SoftKeyWidgetBasic softKeyWidgetBasic = new SoftKeyWidgetBasic(0, 22, 57, 98);
                softKeyWidgetBasic.setMulticolorBitmaps(new int[][]{{8504, 8146, 8147, -1, 8148, 8505, 8149, 8017, -1, 8150}, {8504, 8013, 8014, -1, 8015, 8505, 8016, 8017, -1, 8018}});
                softKeyWidgetBasic.setListenEvent(9);
                softKeyWidgetBasic.setEvent(131);
                softKeyWidgetBasic.add(labelWidget);
                abstractWidget = softKeyWidgetBasic;
                break;
            }
            case 33: {
                LabelWidget labelWidget = new LabelWidget(5, 210, 97, 25);
                labelWidget.setAlignment(1, 5);
                labelWidget.setTextId(117018);
                labelWidget.setPaints(SettingsScreenFactory.getPaintArray(2));
                labelWidget.setChainedAction(9, 1025);
                labelWidget.setEnabled(false);
                SoftKeyWidgetBasic softKeyWidgetBasic = new SoftKeyWidgetBasic(0, 120, 57, 97);
                softKeyWidgetBasic.setMulticolorBitmaps(new int[][]{{8506, 8156, 8157, -1, 8158, 8507, 8159, 8023, -1, 8160}, {8506, 8019, 8020, -1, 8021, 8507, 8022, 8023, -1, 8024}});
                softKeyWidgetBasic.setListenEvent(10);
                softKeyWidgetBasic.setEvent(133);
                softKeyWidgetBasic.add(labelWidget);
                abstractWidget = softKeyWidgetBasic;
                break;
            }
            case 34: {
                LabelWidget labelWidget = new LabelWidget(297, 2, 97, 25);
                labelWidget.setAlignment(3, 5);
                labelWidget.setHighlighted(true);
                labelWidget.setTextId(117020);
                labelWidget.setPaints(SettingsScreenFactory.getPaintArray(2));
                labelWidget.setChainedAction(9, 1025);
                SoftKeyWidgetBasic softKeyWidgetBasic = new SoftKeyWidgetBasic(343, 22, 57, 98);
                softKeyWidgetBasic.setMulticolorBitmaps(new int[][]{{8510, 8176, 8177, 8178, 8179, 8511, 8180, 8035, -1, 8181}, {8510, 8031, 8032, -1, 8033, 8511, 8034, 8035, -1, 8036}});
                softKeyWidgetBasic.setListenEvent(11);
                softKeyWidgetBasic.setEvent(132);
                softKeyWidgetBasic.add(labelWidget);
                abstractWidget = softKeyWidgetBasic;
                break;
            }
            case 35: {
                LabelWidget labelWidget = new LabelWidget(297, 210, 97, 25);
                labelWidget.setAlignment(3, 5);
                labelWidget.setTextId(117019);
                labelWidget.setPaints(SettingsScreenFactory.getPaintArray(2));
                labelWidget.setChainedAction(9, 1025);
                labelWidget.setEnabled(false);
                SettingsScreenFactory.refWidgets[36] = labelWidget;
                SoftKeyWidgetBasic softKeyWidgetBasic = new SoftKeyWidgetBasic(343, 120, 57, 97);
                softKeyWidgetBasic.setMulticolorBitmaps(new int[][]{{8508, 8166, 8167, -1, 8168, 8509, 8169, 8029, -1, 8170}, {8508, 8025, 8026, -1, 8027, 8509, 8028, 8029, -1, 8030}});
                softKeyWidgetBasic.setListenEvent(12);
                softKeyWidgetBasic.setEvent(134);
                softKeyWidgetBasic.add(labelWidget);
                abstractWidget = softKeyWidgetBasic;
                break;
            }
            default: {
                Framework.getLogChannel("ScreenFactory").log(10000, "Invalid reference widget id " + n + ".");
            }
        }
        SettingsScreenFactory.refWidgets[n] = abstractWidget;
        return abstractWidget;
    }

    private static boolean evaluateBluetoothBondExtMainScreenSkNWTimeSettingsSoftkeygreyoutCondition() {
        try {
            return ((ChoiceModel)SettingsScreenFactory.getModel(79)).getStatus() == 0 || ((ChoiceModel)SettingsScreenFactory.getModel(61)).getValue() != 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateBluetoothBondExtMainScreenSkNWLabelTimeSettingsSoftleyhideCondition() {
        try {
            return ((ChoiceModel)SettingsScreenFactory.getModel(79)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateBluetoothBondingMainScreenSearchAllDisablesearchallCondition() {
        try {
            return ((ChoiceModel)SettingsScreenFactory.getModel(110035)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateBluetoothBondingMainScreenSearchAudioGreyoutaudioCondition() {
        try {
            return ((ChoiceModel)SettingsScreenFactory.getModel(110036)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateBluetoothBondingMainScreenSearchAudioHideCondition() {
        try {
            return ((ChoiceModel)SettingsScreenFactory.getModel(110159)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateBluetoothBondingMainScreenSearchAudioAccessoryDesablesearchAUdioCondition() {
        try {
            return ((ChoiceModel)SettingsScreenFactory.getModel(110037)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateBluetoothBondingMainScreenSearchMobileHideSearchMobileCondition() {
        try {
            return ((ChoiceModel)SettingsScreenFactory.getModel(110052)).getValue() == 1 || ((ChoiceModel)SettingsScreenFactory.getModel(110052)).getValue() == 3;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateBluetoothBondingMainScreenSearchMobileDisable17Condition() {
        try {
            return ((ChoiceModel)SettingsScreenFactory.getModel(110038)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateBluetoothBondingMainScreenSearchMobileAccessoryHide2Condition() {
        try {
            return ((ChoiceModel)SettingsScreenFactory.getModel(110052)).getValue() == 2 || ((ChoiceModel)SettingsScreenFactory.getModel(110052)).getValue() == 3;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateBluetoothBondingMainScreenSearchMobileAccessoryDisable18Condition() {
        try {
            return ((ChoiceModel)SettingsScreenFactory.getModel(110039)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateBluetoothBondingSearchScreenCancelConnectDisableCondition() {
        try {
            return ((ChoiceModel)SettingsScreenFactory.getModel(110193)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateBluetoothDeviceProfilesScreenListHide5Condition() {
        try {
            return ((ChoiceModel)SettingsScreenFactory.getModel(110033)).getValue() == 3;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateBluetoothDevicesConnectOkScreenInfoTextProfileHideForEmptyProfileCondition() {
        try {
            return ((LabelModel)SettingsScreenFactory.getModel(110062)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateBluetoothDevicesConnectOkScreenInfoText2Profile3linesCondition() {
        try {
            return ((LabelModel)SettingsScreenFactory.getModel(110062)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateBluetoothDevicesConnectOkScreenInfoTextNoProfile5linesCondition() {
        try {
            return ((LabelModel)SettingsScreenFactory.getModel(110062)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateBluetoothDevicesDetailScreenConnectDeviceDisable15Condition() {
        try {
            return ((ChoiceModel)SettingsScreenFactory.getModel(110027)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateBluetoothDevicesDetailScreenConnectDeviceHide3Condition() {
        try {
            return ((ChoiceModel)SettingsScreenFactory.getModel(110033)).getValue() == 3;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateBluetoothDevicesDetailScreenDisconnectDeviceDisable16Condition() {
        try {
            return ((ChoiceModel)SettingsScreenFactory.getModel(110028)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateBluetoothDevicesDetailScreenDisconnectDeviceHide4Condition() {
        try {
            return ((ChoiceModel)SettingsScreenFactory.getModel(110033)).getValue() == 3;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateBluetoothExtUpgradeConnectedScreenInfoTextNoProfileNoprofileCondition() {
        try {
            return ((LabelModel)SettingsScreenFactory.getModel(110062)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateBluetoothExtUpgradeConnectedScreenInfoTextProfilefoundCondition() {
        try {
            return ((LabelModel)SettingsScreenFactory.getModel(110062)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateBluetoothMainScreenBtDevicesGreyoutsettingsCondition() {
        try {
            return ((ChoiceModel)SettingsScreenFactory.getModel(110047)).getValue() == 1 || ((ChoiceModel)SettingsScreenFactory.getModel(110176)).getValue() == 1 || SysConst.getSysConst(43) == 0 || ((ChoiceModel)SettingsScreenFactory.getModel(110038)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateBluetoothMainScreenDeviceListGreyoutsettingsCondition() {
        try {
            return ((ChoiceModel)SettingsScreenFactory.getModel(110047)).getValue() == 1 || ((BufferedListModel)SettingsScreenFactory.getModel(110025)).getLength() == 0 || ((ChoiceModel)SettingsScreenFactory.getModel(110176)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateBluetoothMainScreenDeleteAllGreyout101Condition() {
        try {
            return ((ChoiceModel)SettingsScreenFactory.getModel(110176)).getValue() == 1 || ((ChoiceModel)SettingsScreenFactory.getModel(110047)).getValue() == 1 || ((ChoiceModel)SettingsScreenFactory.getModel(110175)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateBluetoothMainScreenBtNameGreyout100Condition() {
        try {
            return ((ChoiceModel)SettingsScreenFactory.getModel(110047)).getValue() == 1 || ((ChoiceModel)SettingsScreenFactory.getModel(110176)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateBluetoothMainScreenDiscoverabilityGreyoutbtsettingsCondition() {
        try {
            return ((ChoiceModel)SettingsScreenFactory.getModel(110047)).getValue() == 1 || ((ChoiceModel)SettingsScreenFactory.getModel(110176)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateBluetoothMainScreenBluetoothDisableCondition() {
        try {
            return ((ChoiceModel)SettingsScreenFactory.getModel(110176)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateBluetoothObexConnextedScreenUsernameHideIfUsernameEmptyCondition() {
        try {
            return ((LabelModel)SettingsScreenFactory.getModel(110088)).getLength() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateDlCustProgressScreenSkSELabelInvisible36Condition() {
        try {
            return SysConst.getSysConst(43) == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateDlCustProgressScreenSkSEEOLBluetoothpresentCondition() {
        try {
            return SysConst.getSysConst(43) != 1 || ((ChoiceModel)SettingsScreenFactory.getModel(110192)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateDlCustProgressScreenSkNWGreyoutCondition() {
        try {
            return ((ChoiceModel)SettingsScreenFactory.getModel(79)).getStatus() == 0 || ((ChoiceModel)SettingsScreenFactory.getModel(61)).getValue() != 1 || ((ChoiceModel)SettingsScreenFactory.getModel(110192)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateDlCustProgressScreenSkNWLabelTimeSettingsSoftleyhideCondition() {
        try {
            return ((ChoiceModel)SettingsScreenFactory.getModel(79)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateDlCustProgressScreenSkNEGreyOutCondition() {
        try {
            return ((ChoiceModel)SettingsScreenFactory.getModel(110192)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateDlCustProgressScreenSkSWGreyOutCondition() {
        try {
            return ((ChoiceModel)SettingsScreenFactory.getModel(110192)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateSettingsEncryptConfirmScreenSkSELabelInvisible36Condition() {
        try {
            return SysConst.getSysConst(43) == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateSettingsEncryptConfirmScreenSkSEEOLBluetoothpresentCondition() {
        try {
            return SysConst.getSysConst(43) == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateSettingsEncryptConfirmScreenTemperatureCellTemperatureVisibleCondition() {
        try {
            return ((ChoiceModel)SettingsScreenFactory.getModel(65)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateSettingsEncryptConfirmScreenTemperatureCellTemperatureShowValueCondition() {
        try {
            return ((ChoiceModel)SettingsScreenFactory.getModel(86)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateSettingsEncryptConfirmScreenTemperatureCellTemperatureShowLowCondition() {
        try {
            return ((ChoiceModel)SettingsScreenFactory.getModel(86)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateSettingsEncryptConfirmScreenTemperatureCellTemperatureShowHighCondition() {
        try {
            return ((ChoiceModel)SettingsScreenFactory.getModel(86)).getValue() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateSettingsEncryptMainScreenSkSELabelInvisible36Condition() {
        try {
            return SysConst.getSysConst(43) == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateSettingsEncryptMainScreenSkSEEOLBluetoothpresentCondition() {
        try {
            return SysConst.getSysConst(43) == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateSettingsEncryptMainScreenTemperatureCellTemperatureVisibleCondition() {
        try {
            return ((ChoiceModel)SettingsScreenFactory.getModel(65)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateSettingsEncryptMainScreenTemperatureCellTemperatureShowValueCondition() {
        try {
            return ((ChoiceModel)SettingsScreenFactory.getModel(86)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateSettingsEncryptMainScreenTemperatureCellTemperatureShowLowCondition() {
        try {
            return ((ChoiceModel)SettingsScreenFactory.getModel(86)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateSettingsEncryptMainScreenTemperatureCellTemperatureShowHighCondition() {
        try {
            return ((ChoiceModel)SettingsScreenFactory.getModel(86)).getValue() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateSettingsEncryptSpellerScreenSkSELabelInvisible36Condition() {
        try {
            return SysConst.getSysConst(43) == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateSettingsEncryptSpellerScreenSkSEEOLBluetoothpresentCondition() {
        try {
            return SysConst.getSysConst(43) == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateSettingsEncryptSpellerScreenTemperatureCellTemperatureVisibleCondition() {
        try {
            return ((ChoiceModel)SettingsScreenFactory.getModel(65)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateSettingsEncryptSpellerScreenTemperatureCellTemperatureShowValueCondition() {
        try {
            return ((ChoiceModel)SettingsScreenFactory.getModel(86)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateSettingsEncryptSpellerScreenTemperatureCellTemperatureShowLowCondition() {
        try {
            return ((ChoiceModel)SettingsScreenFactory.getModel(86)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateSettingsEncryptSpellerScreenTemperatureCellTemperatureShowHighCondition() {
        try {
            return ((ChoiceModel)SettingsScreenFactory.getModel(86)).getValue() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateSettingsMainScreenSkSELabelInvisible36Condition() {
        try {
            return SysConst.getSysConst(43) == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateSettingsMainScreenSkSEEOLBluetoothpresentCondition() {
        try {
            return SysConst.getSysConst(43) == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateSettingsMainScreenCustomerUpdateGreyOutCondition() {
        try {
            return ((ChoiceModel)SettingsScreenFactory.getModel(292)).getValue() == 1 && ((ChoiceModel)SettingsScreenFactory.getModel(67)).getValue() != 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateSettingsMainScreenCustomerUpdateCustomerUpdateAvailableCondition() {
        try {
            return SysConst.getSysConst(62) == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateSettingsMainScreenDataencryptionOnlyHighCondition() {
        try {
            return SysConst.getSysConst(28) == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateSettingsMainScreenSdsEOLSDSPresentCondition() {
        try {
            return SysConst.getSysConst(33) == 1 && ((ChoiceModel)SettingsScreenFactory.getModel(304)).getValue() != 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateSettingsMainScreenSkNWTimeSettingsSoftkeygreyoutCondition() {
        try {
            return ((ChoiceModel)SettingsScreenFactory.getModel(79)).getStatus() == 0 || ((ChoiceModel)SettingsScreenFactory.getModel(61)).getValue() != 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateSettingsMainScreenTemperatureCellTemperatureVisibleCondition() {
        try {
            return ((ChoiceModel)SettingsScreenFactory.getModel(65)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateSettingsMainScreenTemperatureCellTemperatureShowValueCondition() {
        try {
            return ((ChoiceModel)SettingsScreenFactory.getModel(86)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateSettingsMainScreenTemperatureCellTemperatureShowLowCondition() {
        try {
            return ((ChoiceModel)SettingsScreenFactory.getModel(86)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateSettingsMainScreenTemperatureCellTemperatureShowHighCondition() {
        try {
            return ((ChoiceModel)SettingsScreenFactory.getModel(86)).getValue() == 2;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateSettingsMainScreenLanguageWait4swdlCondition() {
        try {
            return ((ChoiceModel)SettingsScreenFactory.getModel(67)).getValue() == 1 || ((ChoiceModel)SettingsScreenFactory.getModel(292)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateSettingsMainScreenSkNWLabelTimeSettingsSoftleyhideCondition() {
        try {
            return ((ChoiceModel)SettingsScreenFactory.getModel(79)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateSettingsMainScreenChangeSkinHideskinentryCondition() {
        try {
            return ((RangeModel)SettingsScreenFactory.getModel(60021)).getValue() == 6 && ((RangeModel)SettingsScreenFactory.getModel(60017)).getValue() == 6;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateSettingsMainScreenMetricsHidesetCondition() {
        try {
            return ((ChoiceModel)SettingsScreenFactory.getModel(110143)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateSettingsMainScreenMetricsDisablesetCondition() {
        try {
            return ((ChoiceModel)SettingsScreenFactory.getModel(110143)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateSettingsResetMainScreenCheckSDSHideEol7Condition() {
        try {
            return SysConst.getSysConst(33) == 0 || ((ChoiceModel)SettingsScreenFactory.getModel(304)).getValue() == 1 || ((ChoiceModel)SettingsScreenFactory.getModel(304)).getValue() == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateSettingsResetMainScreenCheckNavMemoryHideEol6Condition() {
        try {
            return SysConst.getSysConst(23) == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateSettingsResetMainScreenCheckNavSettingsHideEol5Condition() {
        try {
            return SysConst.getSysConst(23) == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateSettingsResetMainScreenCheckBluetoothHideEol4Condition() {
        try {
            return SysConst.getSysConst(43) == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateSettingsResetMainScreenCheckBluetoothNotWhileactiveCallCondition() {
        try {
            return ((ChoiceModel)SettingsScreenFactory.getModel(30095)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateSettingsResetMainScreenCheckTelephoneHideEol3Condition() {
        try {
            return SysConst.getSysConst(24) == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateSettingsResetMainScreenCheckTelephoneNotWhileCallCondition() {
        try {
            return ((ChoiceModel)SettingsScreenFactory.getModel(30095)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateSettingsResetMainScreenCheckAdrHideEol1Condition() {
        try {
            return SysConst.getSysConst(34) == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateSettingsResetMainScreenCheckTVAVHideEol2Condition() {
        try {
            return SysConst.getSysConst(45) == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateSettingsResetMainScreenCheckMediathekNoHDDCondition() {
        try {
            return SysConst.getSysConst(35) == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateSettingsResetMainScreenResetSelectionDisabled14Condition() {
        try {
            return ((ChoiceModel)SettingsScreenFactory.getModel(110118)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateSettingsSDSScreenStartPosttrainingDisableEntryCondition() {
        try {
            return ((ChoiceModel)SettingsScreenFactory.getModel(110190)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateSettingsTimeScreenTimeSourceGreyout74Condition() {
        try {
            return ((ChoiceModel)SettingsScreenFactory.getModel(110142)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateSettingsTimeScreenTimeSourceHide25Condition() {
        try {
            return ((ChoiceModel)SettingsScreenFactory.getModel(110142)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateSettingsTimeScreenTimeDisable1Condition() {
        try {
            return ((ChoiceModel)SettingsScreenFactory.getModel(110181)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateSettingsTimeScreenTimeHide1Condition() {
        try {
            return ((ChoiceModel)SettingsScreenFactory.getModel(110181)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateSettingsTimeScreenDateDisable2Condition() {
        try {
            return ((ChoiceModel)SettingsScreenFactory.getModel(110182)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateSettingsTimeScreenDateHide2Condition() {
        try {
            return ((ChoiceModel)SettingsScreenFactory.getModel(110182)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateSettingsTimeScreenTimeFormatDisable3Condition() {
        try {
            return ((ChoiceModel)SettingsScreenFactory.getModel(110184)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateSettingsTimeScreenTimeFormatHide3Condition() {
        try {
            return ((ChoiceModel)SettingsScreenFactory.getModel(110184)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateSettingsTimeScreenDateFormatDisable4Condition() {
        try {
            return ((ChoiceModel)SettingsScreenFactory.getModel(110185)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateSettingsTimeScreenDateFormatHide4Condition() {
        try {
            return ((ChoiceModel)SettingsScreenFactory.getModel(110185)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateSettingsUnitsScreenConsumptionHide109Condition() {
        try {
            return ((ChoiceModel)SettingsScreenFactory.getModel(110130)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateSettingsUnitsScreenConsumptionGreyOut17Condition() {
        try {
            return ((ChoiceModel)SettingsScreenFactory.getModel(110130)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateSettingsUnitsScreenDistanceHide105Condition() {
        try {
            return ((ChoiceModel)SettingsScreenFactory.getModel(110132)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateSettingsUnitsScreenDistanceGreyOut13Condition() {
        try {
            return ((ChoiceModel)SettingsScreenFactory.getModel(110132)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateSettingsUnitsScreenPressureHide108Condition() {
        try {
            return ((ChoiceModel)SettingsScreenFactory.getModel(110134)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateSettingsUnitsScreenPressureGreyOut16Condition() {
        try {
            return ((ChoiceModel)SettingsScreenFactory.getModel(110134)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateSettingsUnitsScreenSpeedHide106Condition() {
        try {
            return ((ChoiceModel)SettingsScreenFactory.getModel(110136)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateSettingsUnitsScreenSpeedGreyOut14Condition() {
        try {
            return ((ChoiceModel)SettingsScreenFactory.getModel(110136)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateSettingsUnitsScreenTemperatureHide107Condition() {
        try {
            return ((ChoiceModel)SettingsScreenFactory.getModel(110138)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateSettingsUnitsScreenTemperatureGreyOut15Condition() {
        try {
            return ((ChoiceModel)SettingsScreenFactory.getModel(110138)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateSettingsUnitsScreenVolumeHide40Condition() {
        try {
            return ((ChoiceModel)SettingsScreenFactory.getModel(110140)).getValue() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateSettingsUnitsScreenVolumeGreyOut2Condition() {
        try {
            return ((ChoiceModel)SettingsScreenFactory.getModel(110140)).getStatus() == 0;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    private static boolean evaluateSettingsVersionScreenInfoTextDBVersionHUNavigationInstalledCondition() {
        try {
            return SysConst.getSysConst(23) == 1;
        }
        catch (NoSuchElementException noSuchElementException) {
            return false;
        }
    }

    public void executeCondition(int n, int n2, HMIView[] hMIViewArray) {
        switch (n2) {
            case VolumePopup.BASIC_SCREEN_ID: {
                VolumePopupScreen.executeCondition(n, hMIViewArray);
                break;
            }
            case 110014: {
                this.executeConditionbluetoothBondExtMainScreen(n, hMIViewArray);
                break;
            }
            case 110051: {
                this.executeConditionbluetoothBondingCodeDispScreen(n, hMIViewArray);
                break;
            }
            case 110015: {
                this.executeConditionbluetoothBondingCodeDisp2Screen(n, hMIViewArray);
                break;
            }
            case 110049: {
                this.executeConditionbluetoothBondingCodeEditScreen(n, hMIViewArray);
                break;
            }
            case 110052: {
                this.executeConditionbluetoothBondingCodeErrorScreen(n, hMIViewArray);
                break;
            }
            case 110048: {
                this.executeConditionbluetoothBondingConnected2Screen(n, hMIViewArray);
                break;
            }
            case 110050: {
                this.executeConditionbluetoothBondingDevicesScreen(n, hMIViewArray);
                break;
            }
            case 110033: {
                this.executeConditionbluetoothBondingDevicesNaScreen(n, hMIViewArray);
                break;
            }
            case 110025: {
                this.executeConditionbluetoothBondingError2Screen(n, hMIViewArray);
                break;
            }
            case 110024: {
                this.executeConditionbluetoothBondingError3Screen(n, hMIViewArray);
                break;
            }
            case 110018: {
                this.executeConditionbluetoothBondingError4Screen(n, hMIViewArray);
                break;
            }
            case 110105: {
                this.executeConditionbluetoothBondingErrorPopupScreen(n, hMIViewArray);
                break;
            }
            case 110017: {
                this.executeConditionbluetoothBondingMainScreen(n, hMIViewArray);
                break;
            }
            case 110019: {
                this.executeConditionbluetoothBondingProfilesScreen(n, hMIViewArray);
                break;
            }
            case 110046: {
                this.executeConditionbluetoothBondingProfilesErr1Screen(n, hMIViewArray);
                break;
            }
            case 110022: {
                this.executeConditionbluetoothBondingProfilesErr2Screen(n, hMIViewArray);
                break;
            }
            case 110021: {
                this.executeConditionbluetoothBondingProfilesErr3Screen(n, hMIViewArray);
                break;
            }
            case 110044: {
                this.executeConditionbluetoothBondingProfilesWaitScreen(n, hMIViewArray);
                break;
            }
            case 110043: {
                this.executeConditionbluetoothBondingSearchScreen(n, hMIViewArray);
                break;
            }
            case 110062: {
                this.executeConditionbluetoothBondingWaitScreen(n, hMIViewArray);
                break;
            }
            case 110020: {
                this.executeConditionbluetoothDeleteAllErrorScreen(n, hMIViewArray);
                break;
            }
            case 110023: {
                this.executeConditionbluetoothDeleteAllMainScreen(n, hMIViewArray);
                break;
            }
            case 110028: {
                this.executeConditionbluetoothDeleteAllOkScreen(n, hMIViewArray);
                break;
            }
            case 110029: {
                this.executeConditionbluetoothDeleteAllWaitScreen(n, hMIViewArray);
                break;
            }
            case 110027: {
                this.executeConditionbluetoothDeviceDisconnectErrorScreen(n, hMIViewArray);
                break;
            }
            case 110053: {
                this.executeConditionbluetoothDeviceDisconnectMainScreen(n, hMIViewArray);
                break;
            }
            case 110026: {
                this.executeConditionbluetoothDeviceDisconnectOkScreen(n, hMIViewArray);
                break;
            }
            case 110034: {
                this.executeConditionbluetoothDeviceDisconnectWaitScreen(n, hMIViewArray);
                break;
            }
            case 110030: {
                this.executeConditionbluetoothDeviceProfilesScreen(n, hMIViewArray);
                break;
            }
            case 110040: {
                this.executeConditionbluetoothDevicesConnectErrorScreen(n, hMIViewArray);
                break;
            }
            case 110031: {
                this.executeConditionbluetoothDevicesConnectOkScreen(n, hMIViewArray);
                break;
            }
            case 110035: {
                this.executeConditionbluetoothDevicesConnectWaitScreen(n, hMIViewArray);
                break;
            }
            case 110032: {
                this.executeConditionbluetoothDevicesDeleteErrorScreen(n, hMIViewArray);
                break;
            }
            case 110055: {
                this.executeConditionbluetoothDevicesDeleteMainScreen(n, hMIViewArray);
                break;
            }
            case 110037: {
                this.executeConditionbluetoothDevicesDeleteOkScreen(n, hMIViewArray);
                break;
            }
            case 110036: {
                this.executeConditionbluetoothDevicesDeleteWaitScreen(n, hMIViewArray);
                break;
            }
            case 110038: {
                this.executeConditionbluetoothDevicesDetailScreen(n, hMIViewArray);
                break;
            }
            case 110039: {
                this.executeConditionbluetoothDevicesMainScreen(n, hMIViewArray);
                break;
            }
            case 110045: {
                this.executeConditionbluetoothExtUpgradeConnectedScreen(n, hMIViewArray);
                break;
            }
            case 110041: {
                this.executeConditionbluetoothExtUpgradeWaitScreen(n, hMIViewArray);
                break;
            }
            case 110047: {
                this.executeConditionbluetoothExternalError1Screen(n, hMIViewArray);
                break;
            }
            case 110042: {
                this.executeConditionbluetoothExternalError2Screen(n, hMIViewArray);
                break;
            }
            case 110054: {
                this.executeConditionbluetoothExternalError3Screen(n, hMIViewArray);
                break;
            }
            case 110058: {
                this.executeConditionbluetoothMainScreen(n, hMIViewArray);
                break;
            }
            case 110056: {
                this.executeConditionbluetoothNameEditScreen(n, hMIViewArray);
                break;
            }
            case 110057: {
                this.executeConditionbluetoothNameMainScreen(n, hMIViewArray);
                break;
            }
            case 110085: {
                this.executeConditionbluetoothObexCodeIdScreen(n, hMIViewArray);
                break;
            }
            case 110087: {
                this.executeConditionbluetoothObexCodePassword1Screen(n, hMIViewArray);
                break;
            }
            case 110086: {
                this.executeConditionbluetoothObexCodePassword2Screen(n, hMIViewArray);
                break;
            }
            case 110083: {
                this.executeConditionbluetoothObexConnextedScreen(n, hMIViewArray);
                break;
            }
            case 110082: {
                this.executeConditionbluetoothObexErrorScreen(n, hMIViewArray);
                break;
            }
            case 110081: {
                this.executeConditionbluetoothObexMainScreen(n, hMIViewArray);
                break;
            }
            case 110065: {
                this.executeConditionbluetoothScontactErrorScreen(n, hMIViewArray);
                break;
            }
            case 110011: {
                this.executeConditiondisplaySetupScreen(n, hMIViewArray);
                break;
            }
            case 110084: {
                this.executeConditiondisplaySetupMainScreen(n, hMIViewArray);
                break;
            }
            case 110091: {
                this.executeConditiondlCustErrReleaseScreen(n, hMIViewArray);
                break;
            }
            case 110097: {
                this.executeConditiondlCustIgnWarningScreen(n, hMIViewArray);
                break;
            }
            case 110101: {
                this.executeConditiondlCustInterruptScreen(n, hMIViewArray);
                break;
            }
            case 110102: {
                this.executeConditiondlCustInterruptedScreen(n, hMIViewArray);
                break;
            }
            case 110098: {
                this.executeConditiondlCustProgressScreen(n, hMIViewArray);
                break;
            }
            case 110099: {
                this.executeConditiondlCustProgressErrorScreen(n, hMIViewArray);
                break;
            }
            case 110092: {
                this.executeConditiondlCustSelectScreen(n, hMIViewArray);
                break;
            }
            case 110090: {
                this.executeConditiondlCustSelectDestScreen(n, hMIViewArray);
                break;
            }
            case 110106: {
                this.executeConditiondlCustSelectDestUpdateScreen(n, hMIViewArray);
                break;
            }
            case 110093: {
                this.executeConditiondlCustSelectMediumScreen(n, hMIViewArray);
                break;
            }
            case 110089: {
                this.executeConditiondlCustSelectSourceScreen(n, hMIViewArray);
                break;
            }
            case 110100: {
                this.executeConditiondlCustSummaryScreen(n, hMIViewArray);
                break;
            }
            case 110096: {
                this.executeConditionsettingsEncryptConfirmScreen(n, hMIViewArray);
                break;
            }
            case 110094: {
                this.executeConditionsettingsEncryptMainScreen(n, hMIViewArray);
                break;
            }
            case 110095: {
                this.executeConditionsettingsEncryptSpellerScreen(n, hMIViewArray);
                break;
            }
            case 110080: {
                this.executeConditionsettingsLangBasicCdScreen(n, hMIViewArray);
                break;
            }
            case 110005: {
                this.executeConditionsettingsLangConfirmScreen(n, hMIViewArray);
                break;
            }
            case 110077: {
                this.executeConditionsettingsLangFailureScreen(n, hMIViewArray);
                break;
            }
            case 110076: {
                this.executeConditionsettingsLangIncompleteScreen(n, hMIViewArray);
                break;
            }
            case 110079: {
                this.executeConditionsettingsLangInfoScreen(n, hMIViewArray);
                break;
            }
            case 110078: {
                this.executeConditionsettingsLangLoadScreen(n, hMIViewArray);
                break;
            }
            case 110001: {
                this.executeConditionsettingsMainScreen(n, hMIViewArray);
                break;
            }
            case 110006: {
                this.executeConditionsettingsResetConfirmationScreen(n, hMIViewArray);
                break;
            }
            case 110075: {
                this.executeConditionsettingsResetConfirmationOKScreen(n, hMIViewArray);
                break;
            }
            case 110073: {
                this.executeConditionsettingsResetMainScreen(n, hMIViewArray);
                break;
            }
            case 110007: {
                this.executeConditionsettingsSDSScreen(n, hMIViewArray);
                break;
            }
            case 110008: {
                this.executeConditionsettingsSDSNametagsResetScreen(n, hMIViewArray);
                break;
            }
            case 110074: {
                this.executeConditionsettingsSDSNametagsResetConfirmScreen(n, hMIViewArray);
                break;
            }
            case 110067: {
                this.executeConditionsettingsSDSTrainingMainScreen(n, hMIViewArray);
                break;
            }
            case 110066: {
                this.executeConditionsettingsSDSTrainingRunActiveScreen(n, hMIViewArray);
                break;
            }
            case 110069: {
                this.executeConditionsettingsSDSTrainingRunActiveFaultScreen(n, hMIViewArray);
                break;
            }
            case 110070: {
                this.executeConditionsettingsSDSTrainingRunEndScreen(n, hMIViewArray);
                break;
            }
            case 110068: {
                this.executeConditionsettingsSDSTrainingRunErrorVScreen(n, hMIViewArray);
                break;
            }
            case 110071: {
                this.executeConditionsettingsSDSTrainingRunResetScreen(n, hMIViewArray);
                break;
            }
            case 110072: {
                this.executeConditionsettingsSDSTrainingRunResetDeleteScreen(n, hMIViewArray);
                break;
            }
            case 110002: {
                this.executeConditionsettingsSkinMainScreen(n, hMIViewArray);
                break;
            }
            case 110003:
            case 110107:
            case 110108: {
                this.executeConditionsettingsSkinWaitScreen(n, hMIViewArray);
                break;
            }
            case 110009: {
                this.executeConditionsettingsTimeScreen(n, hMIViewArray);
                break;
            }
            case 110010: {
                this.executeConditionsettingsUnitsScreen(n, hMIViewArray);
                break;
            }
            case 110088: {
                this.executeConditionsettingsVersionScreen(n, hMIViewArray);
                break;
            }
            default:
        }
    }

    public void executeConditionbluetoothBondExtMainScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 61: {
                ((SoftKeyWidgetBasic)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionbluetoothBondingCodeDispScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 61: {
                ((SoftKeyWidgetBasic)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionbluetoothBondingCodeDisp2Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 61: {
                ((SoftKeyWidgetBasic)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionbluetoothBondingCodeEditScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 61: {
                ((SoftKeyWidgetBasic)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionbluetoothBondingCodeErrorScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 61: {
                ((SoftKeyWidgetBasic)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionbluetoothBondingConnected2Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 61: {
                ((SoftKeyWidgetBasic)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionbluetoothBondingDevicesScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 61: {
                ((SoftKeyWidgetBasic)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionbluetoothBondingDevicesNaScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 61: {
                ((SoftKeyWidgetBasic)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionbluetoothBondingError2Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 61: {
                ((SoftKeyWidgetBasic)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionbluetoothBondingError3Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 61: {
                ((SoftKeyWidgetBasic)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionbluetoothBondingError4Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 61: {
                ((SoftKeyWidgetBasic)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionbluetoothBondingErrorPopupScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionbluetoothBondingMainScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 61: {
                ((SoftKeyWidgetBasic)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 110035: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(SettingsScreenFactory.evaluateBluetoothBondingMainScreenSearchAllDisablesearchallCondition());
                break;
            }
            case 110036: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(SettingsScreenFactory.evaluateBluetoothBondingMainScreenSearchAudioGreyoutaudioCondition());
                break;
            }
            case 110037: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(SettingsScreenFactory.evaluateBluetoothBondingMainScreenSearchAudioAccessoryDesablesearchAUdioCondition());
                break;
            }
            case 110038: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateBluetoothBondingMainScreenSearchMobileDisable17Condition());
                break;
            }
            case 110039: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateBluetoothBondingMainScreenSearchMobileAccessoryDisable18Condition());
                break;
            }
            case 110052: {
                ((SubmenuWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateBluetoothBondingMainScreenSearchMobileAccessoryHide2Condition());
                ((SubmenuWidget)hMIViewArray[1]).setVisible(!SettingsScreenFactory.evaluateBluetoothBondingMainScreenSearchMobileHideSearchMobileCondition());
                break;
            }
            case 110159: {
                ((SubmenuWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateBluetoothBondingMainScreenSearchAudioHideCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionbluetoothBondingProfilesScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 61: {
                ((SoftKeyWidgetBasic)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionbluetoothBondingProfilesErr1Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 61: {
                ((SoftKeyWidgetBasic)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionbluetoothBondingProfilesErr2Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 61: {
                ((SoftKeyWidgetBasic)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionbluetoothBondingProfilesErr3Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 61: {
                ((SoftKeyWidgetBasic)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionbluetoothBondingProfilesWaitScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 61: {
                ((SoftKeyWidgetBasic)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionbluetoothBondingSearchScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 61: {
                ((SoftKeyWidgetBasic)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 110193: {
                ((ActionWidget)hMIViewArray[0]).setEnabled(SettingsScreenFactory.evaluateBluetoothBondingSearchScreenCancelConnectDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionbluetoothBondingWaitScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 61: {
                ((SoftKeyWidgetBasic)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionbluetoothDeleteAllErrorScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 61: {
                ((SoftKeyWidgetBasic)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionbluetoothDeleteAllMainScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 61: {
                ((SoftKeyWidgetBasic)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionbluetoothDeleteAllOkScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 61: {
                ((SoftKeyWidgetBasic)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionbluetoothDeleteAllWaitScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 61: {
                ((SoftKeyWidgetBasic)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionbluetoothDeviceDisconnectErrorScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 61: {
                ((SoftKeyWidgetBasic)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionbluetoothDeviceDisconnectMainScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 61: {
                ((SoftKeyWidgetBasic)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionbluetoothDeviceDisconnectOkScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 61: {
                ((SoftKeyWidgetBasic)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionbluetoothDeviceDisconnectWaitScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 61: {
                ((SoftKeyWidgetBasic)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionbluetoothDeviceProfilesScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 61: {
                ((SoftKeyWidgetBasic)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 110033: {
                ((ListWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateBluetoothDeviceProfilesScreenListHide5Condition());
                break;
            }
            default:
        }
    }

    public void executeConditionbluetoothDevicesConnectErrorScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 61: {
                ((SoftKeyWidgetBasic)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionbluetoothDevicesConnectOkScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 61: {
                ((SoftKeyWidgetBasic)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 110062: {
                ((MultilineLabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateBluetoothDevicesConnectOkScreenInfoTextProfileHideForEmptyProfileCondition());
                ((MultilineLabelWidget)hMIViewArray[1]).setVisible(!SettingsScreenFactory.evaluateBluetoothDevicesConnectOkScreenInfoText2Profile3linesCondition());
                ((MultilineLabelWidget)hMIViewArray[2]).setVisible(SettingsScreenFactory.evaluateBluetoothDevicesConnectOkScreenInfoTextNoProfile5linesCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionbluetoothDevicesConnectWaitScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 61: {
                ((SoftKeyWidgetBasic)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionbluetoothDevicesDeleteErrorScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 61: {
                ((SoftKeyWidgetBasic)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionbluetoothDevicesDeleteMainScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 61: {
                ((SoftKeyWidgetBasic)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionbluetoothDevicesDeleteOkScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 61: {
                ((SoftKeyWidgetBasic)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionbluetoothDevicesDeleteWaitScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 61: {
                ((SoftKeyWidgetBasic)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionbluetoothDevicesDetailScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 61: {
                ((SoftKeyWidgetBasic)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 110027: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateBluetoothDevicesDetailScreenConnectDeviceDisable15Condition());
                break;
            }
            case 110028: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateBluetoothDevicesDetailScreenDisconnectDeviceDisable16Condition());
                break;
            }
            case 110033: {
                ((SubmenuWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateBluetoothDevicesDetailScreenDisconnectDeviceHide4Condition());
                ((SubmenuWidget)hMIViewArray[1]).setVisible(!SettingsScreenFactory.evaluateBluetoothDevicesDetailScreenConnectDeviceHide3Condition());
                break;
            }
            default:
        }
    }

    public void executeConditionbluetoothDevicesMainScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 61: {
                ((SoftKeyWidgetBasic)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionbluetoothExtUpgradeConnectedScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 61: {
                ((SoftKeyWidgetBasic)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 110062: {
                ((MultilineLabelWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateBluetoothExtUpgradeConnectedScreenInfoTextNoProfileNoprofileCondition());
                ((MultilineLabelWidget)hMIViewArray[1]).setVisible(!SettingsScreenFactory.evaluateBluetoothExtUpgradeConnectedScreenInfoTextProfilefoundCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionbluetoothExtUpgradeWaitScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 61: {
                ((SoftKeyWidgetBasic)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionbluetoothExternalError1Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 61: {
                ((SoftKeyWidgetBasic)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionbluetoothExternalError2Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 61: {
                ((SoftKeyWidgetBasic)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionbluetoothExternalError3Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 61: {
                ((SoftKeyWidgetBasic)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionbluetoothMainScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateBluetoothMainScreenBtDevicesGreyoutsettingsCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetBasic)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 110025: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateBluetoothMainScreenDeviceListGreyoutsettingsCondition());
                break;
            }
            case 110038: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateBluetoothMainScreenBtDevicesGreyoutsettingsCondition());
                break;
            }
            case 110047: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateBluetoothMainScreenDeleteAllGreyout101Condition());
                ((SubmenuWidget)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateBluetoothMainScreenBtNameGreyout100Condition());
                ((SubmenuWidget)hMIViewArray[2]).setEnabled(!SettingsScreenFactory.evaluateBluetoothMainScreenDeviceListGreyoutsettingsCondition());
                ((SubmenuWidget)hMIViewArray[3]).setEnabled(!SettingsScreenFactory.evaluateBluetoothMainScreenBtDevicesGreyoutsettingsCondition());
                ((ComboBoxWidget)hMIViewArray[4]).setEnabled(!SettingsScreenFactory.evaluateBluetoothMainScreenDiscoverabilityGreyoutbtsettingsCondition());
                break;
            }
            case 110175: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateBluetoothMainScreenDeleteAllGreyout101Condition());
                break;
            }
            case 110176: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateBluetoothMainScreenDeleteAllGreyout101Condition());
                ((SubmenuWidget)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateBluetoothMainScreenBtNameGreyout100Condition());
                ((SubmenuWidget)hMIViewArray[2]).setEnabled(!SettingsScreenFactory.evaluateBluetoothMainScreenDeviceListGreyoutsettingsCondition());
                ((SubmenuWidget)hMIViewArray[3]).setEnabled(!SettingsScreenFactory.evaluateBluetoothMainScreenBtDevicesGreyoutsettingsCondition());
                ((ComboBoxWidget)hMIViewArray[4]).setEnabled(!SettingsScreenFactory.evaluateBluetoothMainScreenDiscoverabilityGreyoutbtsettingsCondition());
                ((ComboBoxWidget)hMIViewArray[5]).setEnabled(!SettingsScreenFactory.evaluateBluetoothMainScreenBluetoothDisableCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionbluetoothNameEditScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 61: {
                ((SoftKeyWidgetBasic)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionbluetoothNameMainScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 61: {
                ((SoftKeyWidgetBasic)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionbluetoothObexCodeIdScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionbluetoothObexCodePassword1Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionbluetoothObexCodePassword2Screen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionbluetoothObexConnextedScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 110088: {
                ((MultilineLabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateBluetoothObexConnextedScreenUsernameHideIfUsernameEmptyCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionbluetoothObexErrorScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionbluetoothObexMainScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 86: {
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionbluetoothScontactErrorScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case 61: {
                ((SoftKeyWidgetBasic)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateBluetoothBondExtMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiondisplaySetupScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateSettingsMainScreenSkSELabelInvisible36Condition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(SettingsScreenFactory.evaluateSettingsMainScreenSkSEEOLBluetoothpresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetBasic)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiondisplaySetupMainScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateSettingsMainScreenSkSELabelInvisible36Condition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(SettingsScreenFactory.evaluateSettingsMainScreenSkSEEOLBluetoothpresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetBasic)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiondlCustErrReleaseScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateSettingsMainScreenSkSELabelInvisible36Condition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(SettingsScreenFactory.evaluateSettingsMainScreenSkSEEOLBluetoothpresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetBasic)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiondlCustIgnWarningScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateSettingsMainScreenSkSELabelInvisible36Condition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(SettingsScreenFactory.evaluateSettingsMainScreenSkSEEOLBluetoothpresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetBasic)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiondlCustInterruptScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateDlCustProgressScreenSkSELabelInvisible36Condition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateDlCustProgressScreenSkSEEOLBluetoothpresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetBasic)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateDlCustProgressScreenSkNWGreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateDlCustProgressScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateDlCustProgressScreenSkNWGreyoutCondition());
                break;
            }
            case 86: {
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 110192: {
                ((SoftKeyWidgetBasic)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateDlCustProgressScreenSkNEGreyOutCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateDlCustProgressScreenSkSEEOLBluetoothpresentCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[2]).setEnabled(!SettingsScreenFactory.evaluateDlCustProgressScreenSkSWGreyOutCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[3]).setEnabled(!SettingsScreenFactory.evaluateDlCustProgressScreenSkNWGreyoutCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiondlCustInterruptedScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateDlCustProgressScreenSkSELabelInvisible36Condition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateDlCustProgressScreenSkSEEOLBluetoothpresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetBasic)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateDlCustProgressScreenSkNWGreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateDlCustProgressScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateDlCustProgressScreenSkNWGreyoutCondition());
                break;
            }
            case 86: {
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 110192: {
                ((SoftKeyWidgetBasic)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateDlCustProgressScreenSkNEGreyOutCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateDlCustProgressScreenSkSEEOLBluetoothpresentCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[2]).setEnabled(!SettingsScreenFactory.evaluateDlCustProgressScreenSkSWGreyOutCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[3]).setEnabled(!SettingsScreenFactory.evaluateDlCustProgressScreenSkNWGreyoutCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiondlCustProgressScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateDlCustProgressScreenSkSELabelInvisible36Condition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateDlCustProgressScreenSkSEEOLBluetoothpresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetBasic)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateDlCustProgressScreenSkNWGreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateDlCustProgressScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateDlCustProgressScreenSkNWGreyoutCondition());
                break;
            }
            case 86: {
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 110192: {
                ((SoftKeyWidgetBasic)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateDlCustProgressScreenSkSEEOLBluetoothpresentCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateDlCustProgressScreenSkNEGreyOutCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[2]).setEnabled(!SettingsScreenFactory.evaluateDlCustProgressScreenSkSWGreyOutCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[3]).setEnabled(!SettingsScreenFactory.evaluateDlCustProgressScreenSkNWGreyoutCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiondlCustProgressErrorScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateDlCustProgressScreenSkSELabelInvisible36Condition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateDlCustProgressScreenSkSEEOLBluetoothpresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetBasic)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateDlCustProgressScreenSkNWGreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateDlCustProgressScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateDlCustProgressScreenSkNWGreyoutCondition());
                break;
            }
            case 86: {
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 110192: {
                ((SoftKeyWidgetBasic)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateDlCustProgressScreenSkNEGreyOutCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateDlCustProgressScreenSkSEEOLBluetoothpresentCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[2]).setEnabled(!SettingsScreenFactory.evaluateDlCustProgressScreenSkSWGreyOutCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[3]).setEnabled(!SettingsScreenFactory.evaluateDlCustProgressScreenSkNWGreyoutCondition());
                break;
            }
            default:
        }
    }

    public void executeConditiondlCustSelectScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateSettingsMainScreenSkSELabelInvisible36Condition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(SettingsScreenFactory.evaluateSettingsMainScreenSkSEEOLBluetoothpresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetBasic)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiondlCustSelectDestScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateSettingsMainScreenSkSELabelInvisible36Condition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(SettingsScreenFactory.evaluateSettingsMainScreenSkSEEOLBluetoothpresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetBasic)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiondlCustSelectDestUpdateScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateSettingsMainScreenSkSELabelInvisible36Condition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(SettingsScreenFactory.evaluateSettingsMainScreenSkSEEOLBluetoothpresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetBasic)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiondlCustSelectMediumScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateSettingsMainScreenSkSELabelInvisible36Condition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(SettingsScreenFactory.evaluateSettingsMainScreenSkSEEOLBluetoothpresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetBasic)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiondlCustSelectSourceScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateSettingsMainScreenSkSELabelInvisible36Condition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(SettingsScreenFactory.evaluateSettingsMainScreenSkSEEOLBluetoothpresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetBasic)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditiondlCustSummaryScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateDlCustProgressScreenSkSELabelInvisible36Condition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateDlCustProgressScreenSkSEEOLBluetoothpresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetBasic)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateDlCustProgressScreenSkNWGreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateDlCustProgressScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateDlCustProgressScreenSkNWGreyoutCondition());
                break;
            }
            case 86: {
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 110192: {
                ((SoftKeyWidgetBasic)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateDlCustProgressScreenSkNEGreyOutCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateDlCustProgressScreenSkSEEOLBluetoothpresentCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[2]).setEnabled(!SettingsScreenFactory.evaluateDlCustProgressScreenSkSWGreyOutCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[3]).setEnabled(!SettingsScreenFactory.evaluateDlCustProgressScreenSkNWGreyoutCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionsettingsEncryptConfirmScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateSettingsEncryptConfirmScreenSkSELabelInvisible36Condition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(SettingsScreenFactory.evaluateSettingsEncryptConfirmScreenSkSEEOLBluetoothpresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetBasic)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsEncryptConfirmScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (SettingsScreenFactory.evaluateSettingsEncryptConfirmScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SettingsScreenFactory.evaluateSettingsEncryptConfirmScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SettingsScreenFactory.evaluateSettingsEncryptConfirmScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionsettingsEncryptMainScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateSettingsEncryptMainScreenSkSELabelInvisible36Condition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(SettingsScreenFactory.evaluateSettingsEncryptMainScreenSkSEEOLBluetoothpresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetBasic)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsEncryptMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (SettingsScreenFactory.evaluateSettingsEncryptMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SettingsScreenFactory.evaluateSettingsEncryptMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SettingsScreenFactory.evaluateSettingsEncryptMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionsettingsEncryptSpellerScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateSettingsEncryptSpellerScreenSkSELabelInvisible36Condition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(SettingsScreenFactory.evaluateSettingsEncryptSpellerScreenSkSEEOLBluetoothpresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetBasic)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsEncryptSpellerScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (SettingsScreenFactory.evaluateSettingsEncryptSpellerScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SettingsScreenFactory.evaluateSettingsEncryptSpellerScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SettingsScreenFactory.evaluateSettingsEncryptSpellerScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionsettingsLangBasicCdScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateSettingsMainScreenSkSELabelInvisible36Condition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(SettingsScreenFactory.evaluateSettingsMainScreenSkSEEOLBluetoothpresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetBasic)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionsettingsLangConfirmScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateSettingsMainScreenSkSELabelInvisible36Condition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(SettingsScreenFactory.evaluateSettingsMainScreenSkSEEOLBluetoothpresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetBasic)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionsettingsLangFailureScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateSettingsMainScreenSkSELabelInvisible36Condition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(SettingsScreenFactory.evaluateSettingsMainScreenSkSEEOLBluetoothpresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetBasic)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionsettingsLangIncompleteScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateSettingsMainScreenSkSELabelInvisible36Condition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(SettingsScreenFactory.evaluateSettingsMainScreenSkSEEOLBluetoothpresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetBasic)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionsettingsLangInfoScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateSettingsMainScreenSkSELabelInvisible36Condition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(SettingsScreenFactory.evaluateSettingsMainScreenSkSEEOLBluetoothpresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetBasic)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionsettingsLangLoadScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateSettingsMainScreenSkSELabelInvisible36Condition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(SettingsScreenFactory.evaluateSettingsMainScreenSkSEEOLBluetoothpresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetBasic)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionsettingsMainScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateSettingsMainScreenSkSELabelInvisible36Condition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(SettingsScreenFactory.evaluateSettingsMainScreenSkSEEOLBluetoothpresentCondition());
                ((SubmenuWidget)hMIViewArray[2]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenCustomerUpdateCustomerUpdateAvailableCondition());
                ((SubmenuWidget)hMIViewArray[3]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenDataencryptionOnlyHighCondition());
                ((SubmenuWidget)hMIViewArray[4]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenSdsEOLSDSPresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetBasic)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 67: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(SettingsScreenFactory.evaluateSettingsMainScreenCustomerUpdateGreyOutCondition());
                ((SubmenuWidget)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateSettingsMainScreenLanguageWait4swdlCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 292: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(SettingsScreenFactory.evaluateSettingsMainScreenCustomerUpdateGreyOutCondition());
                ((SubmenuWidget)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateSettingsMainScreenLanguageWait4swdlCondition());
                break;
            }
            case 304: {
                ((SubmenuWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenSdsEOLSDSPresentCondition());
                break;
            }
            case 60017: {
                ((SubmenuWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenChangeSkinHideskinentryCondition());
                break;
            }
            case 60021: {
                ((SubmenuWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenChangeSkinHideskinentryCondition());
                break;
            }
            case 110143: {
                ((SubmenuWidget)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateSettingsMainScreenMetricsDisablesetCondition());
                ((SubmenuWidget)hMIViewArray[1]).setVisible(!SettingsScreenFactory.evaluateSettingsMainScreenMetricsHidesetCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionsettingsResetConfirmationScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateSettingsMainScreenSkSELabelInvisible36Condition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(SettingsScreenFactory.evaluateSettingsMainScreenSkSEEOLBluetoothpresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetBasic)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionsettingsResetConfirmationOKScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateSettingsMainScreenSkSELabelInvisible36Condition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(SettingsScreenFactory.evaluateSettingsMainScreenSkSEEOLBluetoothpresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetBasic)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionsettingsResetMainScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateSettingsMainScreenSkSELabelInvisible36Condition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(SettingsScreenFactory.evaluateSettingsMainScreenSkSEEOLBluetoothpresentCondition());
                ((CheckBoxWidget)hMIViewArray[2]).setVisible(!SettingsScreenFactory.evaluateSettingsResetMainScreenCheckSDSHideEol7Condition());
                ((CheckBoxWidget)hMIViewArray[3]).setVisible(!SettingsScreenFactory.evaluateSettingsResetMainScreenCheckNavMemoryHideEol6Condition());
                ((CheckBoxWidget)hMIViewArray[4]).setVisible(!SettingsScreenFactory.evaluateSettingsResetMainScreenCheckNavSettingsHideEol5Condition());
                ((CheckBoxWidget)hMIViewArray[5]).setVisible(!SettingsScreenFactory.evaluateSettingsResetMainScreenCheckBluetoothHideEol4Condition());
                ((CheckBoxWidget)hMIViewArray[6]).setVisible(!SettingsScreenFactory.evaluateSettingsResetMainScreenCheckTelephoneHideEol3Condition());
                ((CheckBoxWidget)hMIViewArray[7]).setVisible(!SettingsScreenFactory.evaluateSettingsResetMainScreenCheckAdrHideEol1Condition());
                ((CheckBoxWidget)hMIViewArray[8]).setVisible(!SettingsScreenFactory.evaluateSettingsResetMainScreenCheckTVAVHideEol2Condition());
                ((CheckBoxWidget)hMIViewArray[9]).setVisible(!SettingsScreenFactory.evaluateSettingsResetMainScreenCheckMediathekNoHDDCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetBasic)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 304: {
                ((CheckBoxWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateSettingsResetMainScreenCheckSDSHideEol7Condition());
                break;
            }
            case 30095: {
                ((CheckBoxWidget)hMIViewArray[0]).setEnabled(SettingsScreenFactory.evaluateSettingsResetMainScreenCheckBluetoothNotWhileactiveCallCondition());
                ((CheckBoxWidget)hMIViewArray[1]).setEnabled(SettingsScreenFactory.evaluateSettingsResetMainScreenCheckTelephoneNotWhileCallCondition());
                break;
            }
            case 110118: {
                ((ActionWidget)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateSettingsResetMainScreenResetSelectionDisabled14Condition());
                break;
            }
            default:
        }
    }

    public void executeConditionsettingsSDSScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateSettingsMainScreenSkSELabelInvisible36Condition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(SettingsScreenFactory.evaluateSettingsMainScreenSkSEEOLBluetoothpresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetBasic)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 110190: {
                ((ActionWidget)hMIViewArray[0]).setEnabled(SettingsScreenFactory.evaluateSettingsSDSScreenStartPosttrainingDisableEntryCondition());
                break;
            }
            default:
        }
    }

    public void executeConditionsettingsSDSNametagsResetScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateSettingsMainScreenSkSELabelInvisible36Condition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(SettingsScreenFactory.evaluateSettingsMainScreenSkSEEOLBluetoothpresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetBasic)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionsettingsSDSNametagsResetConfirmScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateSettingsMainScreenSkSELabelInvisible36Condition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(SettingsScreenFactory.evaluateSettingsMainScreenSkSEEOLBluetoothpresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetBasic)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionsettingsSDSTrainingMainScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateSettingsMainScreenSkSELabelInvisible36Condition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(SettingsScreenFactory.evaluateSettingsMainScreenSkSEEOLBluetoothpresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetBasic)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionsettingsSDSTrainingRunActiveScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateSettingsMainScreenSkSELabelInvisible36Condition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(SettingsScreenFactory.evaluateSettingsMainScreenSkSEEOLBluetoothpresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetBasic)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionsettingsSDSTrainingRunActiveFaultScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateSettingsMainScreenSkSELabelInvisible36Condition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(SettingsScreenFactory.evaluateSettingsMainScreenSkSEEOLBluetoothpresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetBasic)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionsettingsSDSTrainingRunEndScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateSettingsMainScreenSkSELabelInvisible36Condition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(SettingsScreenFactory.evaluateSettingsMainScreenSkSEEOLBluetoothpresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetBasic)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionsettingsSDSTrainingRunErrorVScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateSettingsMainScreenSkSELabelInvisible36Condition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(SettingsScreenFactory.evaluateSettingsMainScreenSkSEEOLBluetoothpresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetBasic)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionsettingsSDSTrainingRunResetScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateSettingsMainScreenSkSELabelInvisible36Condition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(SettingsScreenFactory.evaluateSettingsMainScreenSkSEEOLBluetoothpresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetBasic)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionsettingsSDSTrainingRunResetDeleteScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateSettingsMainScreenSkSELabelInvisible36Condition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(SettingsScreenFactory.evaluateSettingsMainScreenSkSEEOLBluetoothpresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetBasic)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionsettingsSkinMainScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateSettingsMainScreenSkSELabelInvisible36Condition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(SettingsScreenFactory.evaluateSettingsMainScreenSkSEEOLBluetoothpresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetBasic)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionsettingsSkinWaitScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateSettingsMainScreenSkSELabelInvisible36Condition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(SettingsScreenFactory.evaluateSettingsMainScreenSkSEEOLBluetoothpresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetBasic)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    public void executeConditionsettingsTimeScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateSettingsMainScreenSkSELabelInvisible36Condition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(SettingsScreenFactory.evaluateSettingsMainScreenSkSEEOLBluetoothpresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetBasic)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 110128: {
                boolean bl = ((ChoiceModel)SettingsScreenFactory.getModel(110128)).getValue() == 0;
                ((ComboBoxWidget)hMIViewArray[0]).setVisible(bl);
                ((ComboBoxWidget)hMIViewArray[1]).setVisible(bl);
                break;
            }
            case 110203: {
                ((ComboBoxWidget)hMIViewArray[0]).setEnabled(((ChoiceModel)SettingsScreenFactory.getModel(110204)).getStatus() == 1);
                break;
            }
            case 110205: {
                if (((ChoiceModel)SettingsScreenFactory.getModel(110205)).getValue() == 0) {
                    ((ComboBoxWidget)hMIViewArray[0]).setContent(new int[]{0, 2}, new int[]{ClockTexts.GPS, 117054});
                } else {
                    ((ComboBoxWidget)hMIViewArray[0]).setContent(new int[]{0, 1, 2}, new int[]{ClockTexts.GPS, 117053, 117054});
                }
                break;
            }
            case 110142: {
                ((ComboBoxWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateSettingsTimeScreenTimeSourceHide25Condition());
                ((ComboBoxWidget)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateSettingsTimeScreenTimeSourceGreyout74Condition());
                break;
            }
            case 110181: {
                ((TimerWidgetBasic)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateSettingsTimeScreenTimeHide1Condition());
                ((TimerWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateSettingsTimeScreenTimeDisable1Condition());
                break;
            }
            case 110182: {
                ((TimerWidgetBasic)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateSettingsTimeScreenDateHide2Condition());
                ((TimerWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateSettingsTimeScreenDateDisable2Condition());
                break;
            }
            case 110184: {
                ((ComboBoxWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateSettingsTimeScreenTimeFormatHide3Condition());
                ((ComboBoxWidget)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateSettingsTimeScreenTimeFormatDisable3Condition());
                break;
            }
            case 110185: {
                ((ComboBoxWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateSettingsTimeScreenDateFormatHide4Condition());
                ((ComboBoxWidget)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateSettingsTimeScreenDateFormatDisable4Condition());
                break;
            }
            default:
        }
    }

    public void executeConditionsettingsUnitsScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateSettingsMainScreenSkSELabelInvisible36Condition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(SettingsScreenFactory.evaluateSettingsMainScreenSkSEEOLBluetoothpresentCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetBasic)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            case 110130: {
                ((ComboBoxWidget)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateSettingsUnitsScreenConsumptionGreyOut17Condition());
                ((ComboBoxWidget)hMIViewArray[1]).setVisible(!SettingsScreenFactory.evaluateSettingsUnitsScreenConsumptionHide109Condition());
                break;
            }
            case 110132: {
                ((ComboBoxWidget)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateSettingsUnitsScreenDistanceGreyOut13Condition());
                ((ComboBoxWidget)hMIViewArray[1]).setVisible(!SettingsScreenFactory.evaluateSettingsUnitsScreenDistanceHide105Condition());
                break;
            }
            case 110134: {
                ((ComboBoxWidget)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateSettingsUnitsScreenPressureGreyOut16Condition());
                ((ComboBoxWidget)hMIViewArray[1]).setVisible(!SettingsScreenFactory.evaluateSettingsUnitsScreenPressureHide108Condition());
                break;
            }
            case 110136: {
                ((ComboBoxWidget)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateSettingsUnitsScreenSpeedGreyOut14Condition());
                ((ComboBoxWidget)hMIViewArray[1]).setVisible(!SettingsScreenFactory.evaluateSettingsUnitsScreenSpeedHide106Condition());
                break;
            }
            case 110138: {
                ((ComboBoxWidget)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateSettingsUnitsScreenTemperatureGreyOut15Condition());
                ((ComboBoxWidget)hMIViewArray[1]).setVisible(!SettingsScreenFactory.evaluateSettingsUnitsScreenTemperatureHide107Condition());
                break;
            }
            case 110140: {
                ((ComboBoxWidget)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateSettingsUnitsScreenVolumeGreyOut2Condition());
                ((ComboBoxWidget)hMIViewArray[1]).setVisible(!SettingsScreenFactory.evaluateSettingsUnitsScreenVolumeHide40Condition());
                break;
            }
            default:
        }
    }

    public void executeConditionsettingsVersionScreen(int n, HMIView[] hMIViewArray) {
        switch (n) {
            case -1: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateSettingsMainScreenSkSELabelInvisible36Condition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(SettingsScreenFactory.evaluateSettingsMainScreenSkSEEOLBluetoothpresentCondition());
                ((MultilineLabelWidget)hMIViewArray[2]).setVisible(SettingsScreenFactory.evaluateSettingsVersionScreenInfoTextDBVersionHUNavigationInstalledCondition());
                break;
            }
            case 61: {
                ((SoftKeyWidgetBasic)hMIViewArray[0]).setEnabled(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 65: {
                ((TemperatureCellWidget)hMIViewArray[0]).setVisible(SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureVisibleCondition());
                break;
            }
            case 79: {
                ((LabelWidget)hMIViewArray[0]).setVisible(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWLabelTimeSettingsSoftleyhideCondition());
                ((SoftKeyWidgetBasic)hMIViewArray[1]).setEnabled(!SettingsScreenFactory.evaluateSettingsMainScreenSkNWTimeSettingsSoftkeygreyoutCondition());
                break;
            }
            case 86: {
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowHighCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[0]).setFormat(2);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowLowCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[1]).setFormat(1);
                }
                if (SettingsScreenFactory.evaluateSettingsMainScreenTemperatureCellTemperatureShowValueCondition()) {
                    ((TemperatureCellWidget)hMIViewArray[2]).setFormat(0);
                }
                break;
            }
            default:
        }
    }

    static {
        refWidgets = new AbstractWidget[37];
    }
}

