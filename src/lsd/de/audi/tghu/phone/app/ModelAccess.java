/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.phone.app;

import de.audi.atip.hmi.model.HMIModel;
import de.audi.atip.hmi.model.ModelGroup;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.atip.hmi.modelaccess.ChoiceModelApp;
import de.audi.atip.hmi.modelaccess.ListModelApp;
import de.audi.atip.log.LogChannel;
import de.audi.atip.sysapp.SysApp;
import de.audi.atip.sysapp.SysConst;
import de.audi.atip.sysapp.SystemModelBank;
import de.audi.tghu.addressbook.app.common.ADBPhoneUtils;
import de.audi.tghu.phone.app.CallRelatedListener;
import de.audi.tghu.phone.app.PhoneModelBank;
import de.audi.tghu.phone.app.TelephoneListener;
import de.audi.tghu.phone.app.common.PhoneUtils;
import de.audi.tghu.phone.app.sds.PhoneSDSHandler;
import de.audi.tghu.phone.app.sds.PhoneSDSProxy;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.modelaccess.HMIModelApp;

public class ModelAccess {
    private static PhoneModelBank models;
    private static LogChannel mod;
    private static LogChannel freq;
    private static int smsReceivedValue;
    private static boolean mflPresent;
    private static ModelGroup callStateModelGroup;

    ModelAccess(LogChannel logChannel, LogChannel logChannel2) {
        models = new PhoneModelBank();
        mod = logChannel;
        freq = logChannel2;
    }

    public static PhoneModelBank getModels() {
        return models;
    }

    static HMIModel getModel(int n) {
        return models.getModel(n);
    }

    public static void setNumberOrDTMFSpeller(String string) {
        mod.log(10000000, 197783, (Object)string);
        if (TelephoneListener.getInstance().getCSHandler().hasActiveCall()) {
            mod.log(10000000, 197784);
            ModelAccess.setDTMFSpellerModel(string);
        } else {
            mod.log(10000000, 197785);
            ModelAccess.setNumberSpellerModel(string, true, true);
        }
    }

    private static void clearModel(int n) {
        mod.log(10000000, 197786, (long)n);
        switch (n) {
            case 30046: {
                ModelAccess.models.barringPasswordSpeller.clear();
                break;
            }
            case 30073: {
                ModelAccess.models.callDivertingNumberSpeller.clear();
                break;
            }
            case 30121: {
                ModelAccess.models.changeNewPin2Speller.clear();
                break;
            }
            case 30120: {
                ModelAccess.models.changeNewPinSpeller.clear();
                break;
            }
            case 30122: {
                ModelAccess.models.changePinSpeller.clear();
                break;
            }
            case 30127: {
                ModelAccess.models.codeSpeller.clear();
                break;
            }
            case 30149: {
                ModelAccess.models.disablePinSpeller.clear();
                break;
            }
            case 30156: {
                ModelAccess.models.dtmfSpeller.clear();
                break;
            }
            case 30190: {
                ModelAccess.models.numberSpeller.clear();
                break;
            }
            case 30179: {
                ModelAccess.models.mailboxNumberSpeller.clear();
                break;
            }
            case 30267: {
                ModelAccess.models.smsServiceCenterSpeller.clear();
                break;
            }
            case 30229: {
                ModelAccess.models.selectedNumberLabel.setText("");
                break;
            }
            default: {
                mod.log(10000, 197787, (long)n);
            }
        }
    }

    public static void initSpellerModel(int n, int n2, int n3) {
        ModelAccess.clearModel(n);
        ModelAccess.setLength(n, n2, n3);
        ModelAccess.getModel(n).setStatus(1);
        mod.log(10000000, 197788, (long)n, (long)n2, (long)n3);
    }

    public static void initCodeSpeller() {
        mod.log(10000000, 197789);
        ModelAccess.initSpellerModel(30127, 4, 8);
        ModelAccess.setNumberSpellerContentModel("");
        PhoneSDSProxy.getInstance().getSDSHandler().clearPINSequence();
    }

    public static void initNumberSpeller() {
        mod.log(10000000, 197790);
        ModelAccess.initSpellerModel(30190, 0, 40);
        ModelAccess.setNumberSpellerContentModel("");
        PhoneSDSProxy.getInstance().getSDSHandler().clearNumberSequence();
    }

    static void initDTMFSpeller() {
        mod.log(10000000, 197791);
        ModelAccess.initSpellerModel(30156, 0, 40);
        ModelAccess.setNumberSpellerContentModel("");
        CallRelatedListener.getInstance().setDTMFSequence("");
    }

    static void initNumberAndDTMFSpeller() {
        mod.log(10000000, 197792);
        ModelAccess.initNumberSpeller();
        ModelAccess.initDTMFSpeller();
    }

    static void enableNumberAndDTMFSpeller() {
        mod.log(10000000, 197793);
        ModelAccess.models.numberSpeller.setStatus(1);
        ModelAccess.models.codeSpeller.setStatus(1);
    }

    private static void setLength(int n, int n2, int n3) {
        switch (n) {
            case 30046: {
                ModelAccess.models.barringPasswordSpeller.setMinLength(n2);
                ModelAccess.models.barringPasswordSpeller.setMaxLength(n3);
                break;
            }
            case 30073: {
                ModelAccess.models.callDivertingNumberSpeller.setMinLength(n2);
                ModelAccess.models.callDivertingNumberSpeller.setMaxLength(n3);
                break;
            }
            case 30121: {
                ModelAccess.models.changeNewPin2Speller.setMinLength(n2);
                ModelAccess.models.changeNewPin2Speller.setMaxLength(n3);
                break;
            }
            case 30120: {
                ModelAccess.models.changeNewPinSpeller.setMinLength(n2);
                ModelAccess.models.changeNewPinSpeller.setMaxLength(n3);
                break;
            }
            case 30122: {
                ModelAccess.models.changePinSpeller.setMinLength(n2);
                ModelAccess.models.changePinSpeller.setMaxLength(n3);
                break;
            }
            case 30127: {
                ModelAccess.models.codeSpeller.setMinLength(n2);
                ModelAccess.models.codeSpeller.setMaxLength(n3);
                break;
            }
            case 30149: {
                ModelAccess.models.disablePinSpeller.setMinLength(n2);
                ModelAccess.models.disablePinSpeller.setMaxLength(n3);
                break;
            }
            case 30156: {
                ModelAccess.models.dtmfSpeller.setMinLength(n2);
                ModelAccess.models.dtmfSpeller.setMaxLength(n3);
                break;
            }
            case 30190: {
                ModelAccess.models.numberSpeller.setMinLength(n2);
                ModelAccess.models.numberSpeller.setMaxLength(n3);
                break;
            }
            case 30179: {
                ModelAccess.models.mailboxNumberSpeller.setMinLength(n2);
                ModelAccess.models.mailboxNumberSpeller.setMaxLength(n3);
                break;
            }
            case 30267: {
                ModelAccess.models.smsServiceCenterSpeller.setMinLength(n2);
                ModelAccess.models.smsServiceCenterSpeller.setMaxLength(n3);
                break;
            }
            default: {
                mod.log(10000, 197794, (long)n);
            }
        }
    }

    static void handleInvalidNumber(String string) {
        ModelAccess.models.supplementaryServiceRequestStateChoice.setStatus(0);
        ModelAccess.models.supplementaryServiceRequestStateChoice.setValue(0);
        ChoiceModelApp choiceModelApp = ModelAccess.models.supplementaryServiceStateChoice;
        int n = choiceModelApp.getValue();
        choiceModelApp.setValue(n == 0 ? 1 : 0);
        ModelAccess.models.supplementaryServiceResultLabel.setText(PhoneUtils.convertNumber(string));
        ModelAccess.models.supplementaryServiceResultChoice.setValue(1);
        ModelAccess.models.supplementaryServiceRequestStateChoice.setStatus(1);
        ModelAccess.models.supplementaryServiceRequestStateChoice.setValue(1);
        ModelAccess.initNumberAndDTMFSpeller();
    }

    public static void setCodeSpellerModel(String string, boolean bl) {
        mod.log(10000000, 197795, bl, (Object)string);
        ModelAccess.models.codeSpeller.setText(string);
        mod.log(10000000, 197796, (Object)string);
        PhoneSDSHandler phoneSDSHandler = PhoneSDSProxy.getInstance().getSDSHandler();
        if (bl) {
            phoneSDSHandler.clearNumberSequence();
        }
        phoneSDSHandler.matchTextWithPINSequence(string);
    }

    public static void setNumberSpellerModel(String string, boolean bl, boolean bl2) {
        mod.log(10000000, 197797, (Object)string);
        ModelAccess.setNumberSpellerContentModel(string);
        if (bl && bl2 || !bl && !bl2) {
            mod.log(10000000, 197798, bl, bl2);
            ModelAccess.models.numberSpeller.setText(string);
            mod.log(10000000, 197799, (Object)string);
        } else {
            mod.log(10000000, 197800, bl, bl2);
        }
        if (bl) {
            PhoneSDSHandler phoneSDSHandler = PhoneSDSProxy.getInstance().getSDSHandler();
            if (bl2) {
                phoneSDSHandler.clearNumberSequence();
            }
            phoneSDSHandler.matchTextWithNumberSequence(string);
        }
    }

    public static void setDTMFSpellerModel(String string) {
        ModelAccess.models.dtmfSpeller.setText(string);
        mod.log(10000000, 197801, (Object)string);
        ModelAccess.setNumberSpellerContentModel(string);
        CallRelatedListener.getInstance().setDTMFSequence(string);
    }

    static void setMuteMicrophoneModel(int n) {
        ModelAccess.models.muteMicrophoneChoice.setValue(n);
        mod.log(10000000, 197802, (long)n);
    }

    static void setSelectedNameModel(String string) {
        String string2 = ADBPhoneUtils.encode(string);
        ModelAccess.models.selectedEntryNameLabel.setText(string2);
        mod.log(10000000, 197803, (Object)string2);
    }

    public static void setSelectedNumberModel(String string) {
        String string2 = ADBPhoneUtils.encode(string);
        ModelAccess.models.selectedNumberLabel.setText(string2);
        mod.log(10000000, 197804, (Object)string2);
    }

    public static void setNumberTypeModel(int n) {
        ModelAccess.models.numberTypeChoice.setValue(n);
        mod.log(10000000, 197805, (long)n);
    }

    static void setActiveNameModel(String string) {
        String string2 = ADBPhoneUtils.encode(string);
        if (ModelAccess.models.privateModeChoice.getValue() == 0) {
            string2 = PhoneUtils.privatize(string2);
        }
        ModelAccess.models.activeNameLabel.setText(string2);
        mod.log(10000000, 197806, (Object)string2);
    }

    static void setDialingNameModel(String string) {
        String string2 = ADBPhoneUtils.encode(string);
        if (ModelAccess.models.privateModeChoice.getValue() == 0) {
            string2 = PhoneUtils.privatize(string2);
        }
        ModelAccess.models.dialingNameLabel.setText(string2);
        mod.log(10000000, 197807, (Object)string2);
    }

    static void setDisconnectingNameModel(String string) {
        String string2 = ADBPhoneUtils.encode(string);
        if (ModelAccess.models.privateModeChoice.getValue() == 0) {
            string2 = PhoneUtils.privatize(string2);
        }
        ModelAccess.models.disconnectingNameLabel.setText(string2);
        mod.log(10000000, 197808, (Object)string2);
    }

    static void setIncomingNameModel(String string) {
        String string2 = ADBPhoneUtils.encode(string);
        if (ModelAccess.models.privateModeChoice.getValue() == 0) {
            string2 = PhoneUtils.privatize(string2);
        }
        ModelAccess.models.incomingNameLabel.setText(string2);
        mod.log(10000000, 197809, (Object)string2);
    }

    static void setOnHoldNameModel(String string) {
        String string2 = ADBPhoneUtils.encode(string);
        if (ModelAccess.models.privateModeChoice.getValue() == 0) {
            string2 = PhoneUtils.privatize(string2);
        }
        ModelAccess.models.onHoldNameLabel.setText(string2);
        mod.log(10000000, 197810, (Object)string2);
    }

    static void setActiveNumberModel(String string) {
        String string2 = ADBPhoneUtils.encode(string);
        if (ModelAccess.models.privateModeChoice.getValue() == 0) {
            string2 = PhoneUtils.privatize(string2);
        }
        ModelAccess.models.activeNumberLabel.setText(string2);
        mod.log(10000000, 197811, (Object)string2);
    }

    static void setDialingNumberModel(String string) {
        String string2 = ADBPhoneUtils.encode(string);
        if (ModelAccess.models.privateModeChoice.getValue() == 0) {
            string2 = PhoneUtils.privatize(string2);
        }
        ModelAccess.models.dialingNumberLabel.setText(string2);
        mod.log(10000000, 197812, (Object)string2);
    }

    static void setDisconnectingNumberModel(String string) {
        String string2 = ADBPhoneUtils.encode(string);
        if (ModelAccess.models.privateModeChoice.getValue() == 0) {
            string2 = PhoneUtils.privatize(string2);
        }
        ModelAccess.models.disconnectingNumberLabel.setText(string2);
        mod.log(10000000, 197813, (Object)string2);
    }

    static void setIncomingNumberModel(String string) {
        String string2 = ADBPhoneUtils.encode(string);
        if (ModelAccess.models.privateModeChoice.getValue() == 0) {
            string2 = PhoneUtils.privatize(string2);
        }
        ModelAccess.models.incomingNumberLabel.setText(string2);
        mod.log(10000000, 197814, (Object)string2);
    }

    static void setOnHoldNumberModel(String string) {
        String string2 = ADBPhoneUtils.encode(string);
        if (ModelAccess.models.privateModeChoice.getValue() == 0) {
            string2 = PhoneUtils.privatize(string2);
        }
        ModelAccess.models.onHoldNumberLabel.setText(string2);
        mod.log(10000000, 197815, (Object)string2);
    }

    public static void setDivertMessageNumberModel(String string) {
        String string2 = ADBPhoneUtils.encode(string);
        if (ModelAccess.models.privateModeChoice.getValue() == 0) {
            string2 = PhoneUtils.privatize(string2);
        }
        ModelAccess.models.telSetupDivertMessageNumberLabel.setText(string2);
        mod.log(10000000, 197816, (Object)string2);
    }

    static void setActiveDurationModel(String string) {
        ModelAccess.models.activeDurationLabel.setText(string);
        freq.log(10000000, 197817, (Object)string);
    }

    static void setOnHoldDurationModel(String string) {
        ModelAccess.models.onHoldDurationLabel.setText(string);
        freq.log(10000000, 197818, (Object)string);
    }

    static void initDurationModels() {
        mod.log(10000000, 197819);
        ModelAccess.setActiveDurationModel("");
        ModelAccess.setOnHoldDurationModel("");
    }

    static void setDisconnectReasonModel(int n) {
        ModelAccess.models.errorChoice.setValue(n);
        mod.log(10000000, 197820, (long)n);
    }

    public static void setErrorStateModel(int n) {
        ModelAccess.models.errorStateChoice.setValue(n);
        mod.log(10000000, 197821, (long)n);
    }

    static void setLockStateModel(int n) {
        ModelAccess.models.lockStateChoice.setValue(n);
        ChoiceModelApp choiceModelApp = SysApp.getInstance().getModelBank().phoneReady2PhoneChoice;
        mod.log(10000000, 197822, (long)n);
        if (n == 0) {
            choiceModelApp.setValue(1);
        } else {
            choiceModelApp.setValue(0);
        }
    }

    static void setPhoneStatusModel(int n) {
        ModelAccess.models.phoneStatusChoice.setValue(n);
        mod.log(10000000, 197823, (long)n);
    }

    static void setRoamingModel(int n) {
        ModelAccess.models.roamingChoice.setValue(n);
        mod.log(10000000, 197824, (long)n);
    }

    public static void setPINSaveDialogModel(int n) {
        ModelAccess.models.pinSaveDialogChoice.setValue(n);
        mod.log(10000000, 197825, (Object)PhoneUtils.toOnOffLogOutput(n, 0), (long)n);
    }

    static void setPowerStateModel(int n) {
        ModelAccess.models.powerStateChoice.setValue(n);
        mod.log(10000000, 197826, (long)n);
    }

    static int getPowerStateModel() {
        int n = ModelAccess.models.powerStateChoice.getValue();
        mod.log(10000000, 197827, (long)n);
        return n;
    }

    static void setAutoRedialModel(int n) {
        ModelAccess.models.autoRedialChoice.setValue(n);
        mod.log(10000000, 197828, (Object)PhoneUtils.toOnOffLogOutput(n, 0), (long)n);
    }

    static void setAutoAnswerModel(int n) {
        ModelAccess.models.autoAnswerChoice.setValue(n);
        mod.log(10000000, 197829, (Object)PhoneUtils.toOnOffLogOutput(n, 0), (long)n);
    }

    static void setShutdownDelayModel(int n) {
        ModelAccess.models.shutDownDelayChoice.setValue(n);
        mod.log(10000000, 197830, (long)n);
    }

    static void setPrivacyModeModel(int n) {
        ModelAccess.models.privateModeChoice.setValue(n);
        mod.log(10000000, 197831, (Object)PhoneUtils.toOnOffLogOutput(n, 0), (long)n);
    }

    static void setCallStackSortModel(int n) {
        ModelAccess.models.callStackSortChoice.setValue(n);
        mod.log(10000000, 197832, (Object)PhoneUtils.toOnOffLogOutput(n, 0), (long)n);
    }

    static void setCallStateModel(int n) {
        ModelAccess.models.callStateChoice.setValue(n);
        mod.log(10000000, 197833, (long)n);
        ModelAccess.setCallActiveStateModel(n);
        if (mflPresent) {
            ModelAccess.setCombiCallstateModel(n);
        } else {
            mod.log(10000000, 197834);
        }
        ModelAccess.setPhoneCallActiveModel(n);
    }

    static void setCallStateModelGroup(int n, int n2) {
        mod.log(10000000, 197835, (long)n, (long)n2);
        SystemModelBank systemModelBank = SysApp.getInstance().getModelBank();
        callStateModelGroup.add(ModelAccess.models.callStateChoice);
        callStateModelGroup.add(systemModelBank.kombiCallstateChoice);
        callStateModelGroup.add(systemModelBank.phoneCallActiveChoice);
        callStateModelGroup.add(ModelAccess.models.sosActiveChoice);
        ModelAccess.setCallStateModel(n);
        ModelAccess.setSOSActiveModel(n2);
        mod.log(10000000, "setCallStateModelGroup: Updating all call state models simultaneously!");
        callStateModelGroup.flush();
        callStateModelGroup.remove(ModelAccess.models.callStateChoice);
        callStateModelGroup.remove(systemModelBank.kombiCallstateChoice);
        callStateModelGroup.remove(systemModelBank.phoneCallActiveChoice);
        callStateModelGroup.remove(ModelAccess.models.sosActiveChoice);
    }

    static void setCombiCallstateModel(int n) {
        SysApp.getInstance().getModelBank().kombiCallstateChoice.setValue(n);
        mod.log(10000000, 197836, (long)n);
    }

    private static void setPhoneCallActiveModel(final int n) {
        int value;
        if (n == 0) {
            value = 0;
        }
        else if (n == 16 || n == 3 || n == 9) {
            value = 2;
        }
        else {
            value = 1;
        }
        SysApp.getInstance().getModelBank().phoneCallActiveChoice.setValue(value);
        ModelAccess.mod.log(10000000, 197837, value);
    }

    static void setCallActiveStateModel(int n) {
        int n2 = 1;
        String string = "'options'";
        if (n == 0) {
            n2 = 0;
            string = "'dial'";
        }
        ModelAccess.models.callActiveChoice.setValue(n2);
        mod.log(10000000, 197838, (Object)string, (long)n2);
    }

    static void setProviderNameModel(String string) {
        ModelAccess.models.providerNameLabel.setText(string);
        mod.log(10000000, 197839, (Object)string);
    }

    static void setNetworkSelectedModel(String string) {
        ModelAccess.models.networkSelectedLabel.setText(string);
        mod.log(10000000, 197840, (Object)string);
    }

    static void setRegisterStateModel(int n) {
        ModelAccess.models.registerStateChoice.setValue(n);
        mod.log(10000000, 197841, (long)n);
    }

    public static void setMailboxNumberModels(String string) {
        ModelAccess.setMailboxNumberListModel(string);
        ModelAccess.setMailboxNumberSpellerModel(string);
        ModelAccess.setMailboxNumberTextModel(string);
    }

    private static void setMailboxNumberListModel(String string) {
        ListModelApp listModelApp = ModelAccess.models.mailboxNumberList;
        listModelApp.clear();
        listModelApp.setMaxColumns(1);
        listModelApp.addRow(new TextListCell(string));
        mod.log(10000000, 197842, (Object)string);
    }

    private static void setMailboxNumberSpellerModel(String string) {
        ModelAccess.models.mailboxNumberSpeller.setText(string);
        mod.log(10000000, 197843, (Object)string);
    }

    private static void setMailboxNumberTextModel(String string) {
        ModelAccess.models.mailboxNumberTextfield.setText1(string);
        mod.log(10000000, 197844, (Object)string);
    }

    static void setMailboxNumberAvailableModel(int n) {
        ModelAccess.models.mailboxNumberAvailableChoice.setValue(n);
        mod.log(10000000, 197845, (long)n);
    }

    static void setEntryUniqueModel(int n) {
        ModelAccess.models.entryUniqueChoice.setValue(n);
        mod.log(10000000, 197846, (long)n);
    }

    static void setSOSNumberModel(String string) {
        ModelAccess.models.sosNumberLabel.setText(string);
        mod.log(10000000, 197847, (Object)string);
    }

    static void setSOSActiveModel(int n) {
        ModelAccess.models.sosActiveChoice.setValue(n);
        mod.log(10000000, 197848, (long)n);
    }

    static void setAutoPINModel(int n) {
        ModelAccess.models.autoPinChoice.setValue(n);
        mod.log(10000000, 197849, (long)n);
    }

    static void setCallBarringActivateModel(int n, int n2) {
        ModelAccess.models.barringActivateChoice.setValue(n2);
        ModelAccess.models.barringActivateChoice.setStatus(n);
        mod.log(10000000, 197850, (long)n, (long)n2);
    }

    static void setCallBarringCancelModel(int n, int n2) {
        ModelAccess.models.barringCancelChoice.setValue(n2);
        ModelAccess.models.barringCancelChoice.setStatus(n);
        mod.log(10000000, 197851, (long)n, (long)n2);
    }

    static void setCallBarringCheckModel(int n, int n2) {
        ModelAccess.models.barringCheckChoice.setValue(n2);
        ModelAccess.models.barringCheckChoice.setStatus(n);
        mod.log(10000000, 197852, (long)n, (long)n2);
    }

    static void setCallDivertingStateModel(int n, int n2) {
        ModelAccess.models.callDivertingStateChoice.setValue(n2);
        ModelAccess.models.callDivertingStateChoice.setStatus(n);
        mod.log(10000000, 197853, (long)n, (long)n2);
    }

    static void setCallWaitingActivateModel(int n, int n2) {
        ModelAccess.models.activateCallWaitingStateChoice.setValue(n2);
        ModelAccess.models.activateCallWaitingStateChoice.setStatus(n);
        mod.log(10000000, 197854, (long)n, (long)n2);
    }

    static void setCallWaitingDeactivateModel(int n, int n2) {
        ModelAccess.models.cancelCallWaitingStateChoice.setValue(n2);
        ModelAccess.models.cancelCallWaitingStateChoice.setStatus(n);
        mod.log(10000000, 197855, (long)n, (long)n2);
    }

    static void setCallWaitingCheckModel(int n, int n2) {
        ModelAccess.models.checkCallWaitingStateChoice.setValue(n2);
        ModelAccess.models.checkCallWaitingStateChoice.setStatus(n);
        mod.log(10000000, 197856, (long)n, (long)n2);
    }

    static void setSignalQualityModel(int n) {
        if (ModelAccess.models.signalQualityChoice.getValue() == n) {
            freq.log(10000000, 197857);
            return;
        }
        ModelAccess.models.signalQualityChoice.setValue(n);
        freq.log(10000000, 197858, (long)n);
    }

    static void setTelModeModel(int n) {
        ModelAccess.models.telModeChoice.setValue(n);
        mod.log(10000000, 197859, (long)n);
    }

    static void setTransferCallModel(int n) {
        ModelAccess.models.transferCallChoice.setValue(n);
        mod.log(10000000, 197860, (long)n);
    }

    static void setHandsFreeModel(int n) {
        ModelAccess.models.handsfreeChoice.setValue(n);
        mod.log(10000000, 197861, (long)n);
    }

    static void setDisablePINModel(int n) {
        ModelAccess.models.disablePinChoice.setValue(n);
        mod.log(10000000, 197862, (long)n);
    }

    public static void setPINActiveModel(int n) {
        ModelAccess.models.pinActiveChoice.setValue(n);
        mod.log(10000000, 197863, (long)n);
    }

    static void setChangePINModel(int n) {
        ModelAccess.models.changePinChoice.setValue(n);
        mod.log(10000000, 197864, (long)n);
    }

    static void setChangePINStateModel(int n, int n2) {
        ModelAccess.models.changePinStateChoice.setValue(n2);
        ModelAccess.models.changePinStateChoice.setStatus(n);
        mod.log(10000000, 197865, (long)n, (long)n2);
    }

    static void setDisablePINStateModel(int n, int n2) {
        ModelAccess.models.disablePinStateChoice.setValue(n2);
        ModelAccess.models.disablePinStateChoice.setStatus(n);
        mod.log(10000000, 197866, (long)n, (long)n2);
    }

    static void setSupplServiceStateModel() {
        ChoiceModelApp choiceModelApp;
        int n = (choiceModelApp = ModelAccess.models.supplementaryServiceStateChoice).getValue();
        choiceModelApp.setValue(n == 0 ? 1 : 0);
        mod.log(10000000, 197867, (long)n, (long)choiceModelApp.getValue());
    }

    static void setSupplServiceRequestStateModel(int n, int n2) {
        ModelAccess.models.supplementaryServiceRequestStateChoice.setValue(n2);
        ModelAccess.models.supplementaryServiceRequestStateChoice.setStatus(n);
        mod.log(10000000, 197868, (long)n, (long)n2);
    }

    static void setSupplServiceResultModel(int n) {
        ModelAccess.models.supplementaryServiceResultChoice.setValue(n);
        mod.log(10000000, 197869, (long)n);
    }

    static void setSupplServiceResultLabelModel(String string) {
        ModelAccess.models.supplementaryServiceResultLabel.setText(string);
        mod.log(10000000, 197870, (Object)string);
    }

    static void setCallBarringModelsAll(int n) {
        ModelAccess.models.callBarringDataInAbroadChoice.setValue(n);
        ModelAccess.models.callBarringDataInAllChoice.setValue(n);
        ModelAccess.models.callBarringDataOutAbroadChoice.setValue(n);
        ModelAccess.models.callBarringDataOutAllChoice.setValue(n);
        ModelAccess.models.callBarringDataOutIntlChoice.setValue(n);
        ModelAccess.models.callBarringFaxInAbroadChoice.setValue(n);
        ModelAccess.models.callBarringFaxInAllChoice.setValue(n);
        ModelAccess.models.callBarringFaxOutAbroadChoice.setValue(n);
        ModelAccess.models.callBarringFaxOutAllChoice.setValue(n);
        ModelAccess.models.callBarringFaxOutIntlChoice.setValue(n);
        ModelAccess.models.callBarringSMSInAbroadChoice.setValue(n);
        ModelAccess.models.callBarringSMSInAllChoice.setValue(n);
        ModelAccess.models.callBarringSMSOutAbroadChoice.setValue(n);
        ModelAccess.models.callBarringSMSOutAllChoice.setValue(n);
        ModelAccess.models.callBarringSMSOutIntlChoice.setValue(n);
        ModelAccess.models.callBarringSpeechInAbroadChoice.setValue(n);
        ModelAccess.models.callBarringSpeechInAllChoice.setValue(n);
        ModelAccess.models.callBarringSpeechOutAbroadChoice.setValue(n);
        ModelAccess.models.callBarringSpeechOutAllChoice.setValue(n);
        ModelAccess.models.callBarringSpeechOutIntlChoice.setValue(n);
        mod.log(10000000, 197871, (long)n);
    }

    static void setCallBarringModelsAllIncoming(int n) {
        ModelAccess.models.callBarringDataInAbroadChoice.setValue(n);
        ModelAccess.models.callBarringDataInAllChoice.setValue(n);
        ModelAccess.models.callBarringFaxInAbroadChoice.setValue(n);
        ModelAccess.models.callBarringFaxInAllChoice.setValue(n);
        ModelAccess.models.callBarringSMSInAbroadChoice.setValue(n);
        ModelAccess.models.callBarringSMSInAllChoice.setValue(n);
        ModelAccess.models.callBarringSpeechInAbroadChoice.setValue(n);
        ModelAccess.models.callBarringSpeechInAllChoice.setValue(n);
        mod.log(10000000, 197872, (long)n);
    }

    static void setCallBarringModelsAllOutgoing(int n) {
        ModelAccess.models.callBarringDataOutAbroadChoice.setValue(n);
        ModelAccess.models.callBarringDataOutAllChoice.setValue(n);
        ModelAccess.models.callBarringDataOutIntlChoice.setValue(n);
        ModelAccess.models.callBarringFaxOutAbroadChoice.setValue(n);
        ModelAccess.models.callBarringFaxOutAllChoice.setValue(n);
        ModelAccess.models.callBarringFaxOutIntlChoice.setValue(n);
        ModelAccess.models.callBarringSMSOutAbroadChoice.setValue(n);
        ModelAccess.models.callBarringSMSOutAllChoice.setValue(n);
        ModelAccess.models.callBarringSMSOutIntlChoice.setValue(n);
        ModelAccess.models.callBarringSpeechOutAbroadChoice.setValue(n);
        ModelAccess.models.callBarringSpeechOutAllChoice.setValue(n);
        ModelAccess.models.callBarringSpeechOutIntlChoice.setValue(n);
        mod.log(10000000, 197873, (long)n);
    }

    static void setCallBarringModelsSpeechAllOutgoing(int n) {
        ModelAccess.models.callBarringSpeechOutAbroadChoice.setValue(n);
        ModelAccess.models.callBarringSpeechOutAllChoice.setValue(n);
        ModelAccess.models.callBarringSpeechOutIntlChoice.setValue(n);
        mod.log(10000000, 197874, (long)n);
    }

    static void setCallBarringModelsSpeechAllIncoming(int n) {
        ModelAccess.models.callBarringSpeechInAbroadChoice.setValue(n);
        ModelAccess.models.callBarringSpeechInAllChoice.setValue(n);
        mod.log(10000000, 197875, (long)n);
    }

    static void setCallBarringModelsSpeechIncomingAbroad(int n) {
        ModelAccess.models.callBarringSpeechInAbroadChoice.setValue(n);
        mod.log(10000000, 197876, (long)n);
    }

    static void setCallBarringModelsSpeechOutgoingInternational(int n) {
        ModelAccess.models.callBarringSpeechOutIntlChoice.setValue(n);
        mod.log(10000000, 197877, (long)n);
    }

    static void setCallBarringModelsSpeechOutgoingInternationalAbroad(int n) {
        ModelAccess.models.callBarringSpeechOutAbroadChoice.setValue(n);
        mod.log(10000000, 197878, (long)n);
    }

    static void setCallWaitingModels() {
        int n = 0;
        ModelAccess.models.callWaitingDataChoice.setValue(n);
        ModelAccess.models.callWaitingFaxChoice.setValue(n);
        ModelAccess.models.callWaitingSMSChoice.setValue(n);
        ModelAccess.models.callWaitingSpeechChoice.setValue(n);
        mod.log(10000000, 197879);
    }

    static void initCallForwardingModels() {
        int n = 0;
        ModelAccess.models.callForwardDataAllChoice.setValue(n);
        ModelAccess.models.callForwardDataBusyChoice.setValue(n);
        ModelAccess.models.callForwardDataNoAnswerChoice.setValue(n);
        ModelAccess.models.callForwardDataUnreachableChoice.setValue(n);
        ModelAccess.models.callForwardFaxAllChoice.setValue(n);
        ModelAccess.models.callForwardFaxBusyChoice.setValue(n);
        ModelAccess.models.callForwardFaxNoAnswerChoice.setValue(n);
        ModelAccess.models.callForwardFaxUnreachableChoice.setValue(n);
        ModelAccess.models.callForwardSMSAllChoice.setValue(n);
        ModelAccess.models.callForwardSMSBusyChoice.setValue(n);
        ModelAccess.models.callForwardSMSNoAnswerChoice.setValue(n);
        ModelAccess.models.callForwardSMSUnreachableChoice.setValue(n);
        ModelAccess.models.callForwardSpeechAllChoice.setValue(n);
        ModelAccess.models.callForwardSpeechBusyChoice.setValue(n);
        ModelAccess.models.callForwardSpeechNoAnswerChoice.setValue(n);
        ModelAccess.models.callForwardSpeechUnreachableChoice.setValue(n);
        mod.log(10000000, 197880, (long)n);
    }

    static void setCallForwardingModelsConditionalAll(int n) {
        ModelAccess.models.callForwardDataBusyChoice.setValue(n);
        ModelAccess.models.callForwardDataNoAnswerChoice.setValue(n);
        ModelAccess.models.callForwardDataUnreachableChoice.setValue(n);
        ModelAccess.models.callForwardFaxBusyChoice.setValue(n);
        ModelAccess.models.callForwardFaxNoAnswerChoice.setValue(n);
        ModelAccess.models.callForwardFaxUnreachableChoice.setValue(n);
        ModelAccess.models.callForwardSMSBusyChoice.setValue(n);
        ModelAccess.models.callForwardSMSNoAnswerChoice.setValue(n);
        ModelAccess.models.callForwardSMSUnreachableChoice.setValue(n);
        ModelAccess.models.callForwardSpeechBusyChoice.setValue(n);
        ModelAccess.models.callForwardSpeechNoAnswerChoice.setValue(n);
        ModelAccess.models.callForwardSpeechUnreachableChoice.setValue(n);
        mod.log(10000000, 197881, (long)n);
    }

    static void setCallForwardingModelsConditionalData(int n) {
        ModelAccess.models.callForwardDataBusyChoice.setValue(n);
        ModelAccess.models.callForwardDataNoAnswerChoice.setValue(n);
        ModelAccess.models.callForwardDataUnreachableChoice.setValue(n);
        mod.log(10000000, 197882, (long)n);
    }

    static void setCallForwardingModelsConditionalFax(int n) {
        ModelAccess.models.callForwardFaxBusyChoice.setValue(n);
        ModelAccess.models.callForwardFaxNoAnswerChoice.setValue(n);
        ModelAccess.models.callForwardFaxUnreachableChoice.setValue(n);
        mod.log(10000000, 197883, (long)n);
    }

    static void setCallForwardingModelsConditionalSMS(int n) {
        ModelAccess.models.callForwardSMSBusyChoice.setValue(n);
        ModelAccess.models.callForwardSMSNoAnswerChoice.setValue(n);
        ModelAccess.models.callForwardSMSUnreachableChoice.setValue(n);
        mod.log(10000000, 197884, (long)n);
    }

    static void setCallForwardingModelsConditionalSpeech(int n) {
        ModelAccess.models.callForwardSpeechBusyChoice.setValue(n);
        ModelAccess.models.callForwardSpeechNoAnswerChoice.setValue(n);
        ModelAccess.models.callForwardSpeechUnreachableChoice.setValue(n);
        mod.log(10000000, 197885, (long)n);
    }

    static void setCallForwardDataAllModel(int n) {
        ModelAccess.models.callForwardDataAllChoice.setValue(n);
        mod.log(10000000, 197886, (long)n);
    }

    static void setCallForwardFaxAllModel(int n) {
        ModelAccess.models.callForwardFaxAllChoice.setValue(n);
        mod.log(10000000, 197887, (long)n);
    }

    static void setCallForwardSMSAllModel(int n) {
        ModelAccess.models.callForwardSMSAllChoice.setValue(n);
        mod.log(10000000, 197888, (long)n);
    }

    static void setCallForwardSpeechAllModel(int n) {
        ModelAccess.models.callForwardSpeechAllChoice.setValue(n);
        mod.log(10000000, 197889, (long)n);
    }

    static void setCallForwardingModelsAll(int n) {
        ModelAccess.models.callForwardDataAllChoice.setValue(n);
        ModelAccess.models.callForwardFaxAllChoice.setValue(n);
        ModelAccess.models.callForwardSMSAllChoice.setValue(n);
        ModelAccess.models.callForwardSpeechAllChoice.setValue(n);
        mod.log(10000000, 197880, (long)n);
    }

    static void setCallForwardingModelsAllBusy(int n) {
        ModelAccess.models.callForwardDataBusyChoice.setValue(n);
        ModelAccess.models.callForwardFaxBusyChoice.setValue(n);
        ModelAccess.models.callForwardSMSBusyChoice.setValue(n);
        ModelAccess.models.callForwardSpeechBusyChoice.setValue(n);
        mod.log(10000000, 197890, (long)n);
    }

    static void setCallForwardingModelsAllNoAnswer(int n) {
        ModelAccess.models.callForwardDataNoAnswerChoice.setValue(n);
        ModelAccess.models.callForwardFaxNoAnswerChoice.setValue(n);
        ModelAccess.models.callForwardSMSNoAnswerChoice.setValue(n);
        ModelAccess.models.callForwardSpeechNoAnswerChoice.setValue(n);
        mod.log(10000000, 197891, (long)n);
    }

    static void setCallForwardingModelsAllUnreachable(int n) {
        ModelAccess.models.callForwardDataUnreachableChoice.setValue(n);
        ModelAccess.models.callForwardFaxUnreachableChoice.setValue(n);
        ModelAccess.models.callForwardSMSUnreachableChoice.setValue(n);
        ModelAccess.models.callForwardSpeechUnreachableChoice.setValue(n);
        mod.log(10000000, 197892, (long)n);
    }

    static void setCallForwardDataBusyModel(int n) {
        ModelAccess.models.callForwardDataBusyChoice.setValue(n);
        mod.log(10000000, 197893, (long)n);
    }

    static void setCallForwardDataNoAnswerModel(int n) {
        ModelAccess.models.callForwardDataNoAnswerChoice.setValue(n);
        mod.log(10000000, 197894, (long)n);
    }

    static void setCallForwardDataUnreachableModel(int n) {
        ModelAccess.models.callForwardDataUnreachableChoice.setValue(n);
        mod.log(10000000, 197895, (long)n);
    }

    static void setCallForwardFaxBusyModel(int n) {
        ModelAccess.models.callForwardFaxBusyChoice.setValue(n);
        mod.log(10000000, 197896, (long)n);
    }

    static void setCallForwardFaxNoAnswerModel(int n) {
        ModelAccess.models.callForwardFaxNoAnswerChoice.setValue(n);
        mod.log(10000000, 197897, (long)n);
    }

    static void setCallForwardFaxUnreachableModel(int n) {
        ModelAccess.models.callForwardFaxUnreachableChoice.setValue(n);
        mod.log(10000000, 197898, (long)n);
    }

    static void setCallForwardSMSBusyModel(int n) {
        ModelAccess.models.callForwardSMSBusyChoice.setValue(n);
        mod.log(10000000, 197899, (long)n);
    }

    static void setCallForwardSMSNoAnswerModel(int n) {
        ModelAccess.models.callForwardSMSNoAnswerChoice.setValue(n);
        mod.log(10000000, 197900, (long)n);
    }

    static void setCallForwardSMSUnreachableModel(int n) {
        ModelAccess.models.callForwardSMSUnreachableChoice.setValue(n);
        mod.log(10000000, 197901, (long)n);
    }

    static void setCallForwardSpeechBusyModel(int n) {
        ModelAccess.models.callForwardSpeechBusyChoice.setValue(n);
        mod.log(10000000, 197902, (long)n);
    }

    static void setCallForwardSpeechNoAnswerModel(int n) {
        ModelAccess.models.callForwardSpeechNoAnswerChoice.setValue(n);
        mod.log(10000000, 197903, (long)n);
    }

    static void setCallForwardSpeechUnreachableModel(int n) {
        ModelAccess.models.callForwardSpeechUnreachableChoice.setValue(n);
        mod.log(10000000, 197904, (long)n);
    }

    static void setCallForwardingModelsUnconditionalData(int n) {
        ModelAccess.models.callForwardDataAllChoice.setValue(n);
        ModelAccess.models.callForwardDataBusyChoice.setValue(n);
        ModelAccess.models.callForwardDataNoAnswerChoice.setValue(n);
        ModelAccess.models.callForwardDataUnreachableChoice.setValue(n);
        mod.log(10000000, 197905, (long)n);
    }

    static void setCallForwardingModelsUnconditionalFax(int n) {
        ModelAccess.models.callForwardFaxAllChoice.setValue(n);
        ModelAccess.models.callForwardFaxBusyChoice.setValue(n);
        ModelAccess.models.callForwardFaxNoAnswerChoice.setValue(n);
        ModelAccess.models.callForwardFaxUnreachableChoice.setValue(n);
        mod.log(10000000, 197906, (long)n);
    }

    static void setCallForwardingModelsUnconditionalSMS(int n) {
        ModelAccess.models.callForwardSMSAllChoice.setValue(n);
        ModelAccess.models.callForwardSMSBusyChoice.setValue(n);
        ModelAccess.models.callForwardSMSNoAnswerChoice.setValue(n);
        ModelAccess.models.callForwardSMSUnreachableChoice.setValue(n);
        mod.log(10000000, 197907, (long)n);
    }

    static void setCallForwardingModelsUnconditionalSpeech(int n) {
        ModelAccess.models.callForwardSpeechAllChoice.setValue(n);
        ModelAccess.models.callForwardSpeechBusyChoice.setValue(n);
        ModelAccess.models.callForwardSpeechNoAnswerChoice.setValue(n);
        ModelAccess.models.callForwardSpeechUnreachableChoice.setValue(n);
        mod.log(10000000, 197908, (long)n);
    }

    static void setCallWaitingDataModel(int n) {
        ModelAccess.models.callWaitingDataChoice.setValue(n);
        mod.log(10000000, 197909, (long)n);
    }

    static void setCallWaitingFaxModel(int n) {
        ModelAccess.models.callWaitingFaxChoice.setValue(n);
        mod.log(10000000, 197910, (long)n);
    }

    static void setCallWaitingSMSModel(int n) {
        ModelAccess.models.callWaitingSMSChoice.setValue(n);
        mod.log(10000000, 197911, (long)n);
    }

    static void setCallWaitingSpeechModel(int n) {
        ModelAccess.models.callWaitingSpeechChoice.setValue(n);
        mod.log(10000000, 197912, (long)n);
    }

    static void setOwnNumberSendingModel(int n) {
        ModelAccess.models.callOwnNumberSendingChoice.setValue(n);
        mod.log(10000000, 197913, (long)n);
    }

    static void setCLIRActivateModel(int n, int n2) {
        ModelAccess.models.ownNumberActivateStateChoice.setValue(n2);
        ModelAccess.models.ownNumberActivateStateChoice.setStatus(n);
        mod.log(10000000, 197914, (long)n, (long)n2);
    }

    static void setCLIRDeactivateModel(int n, int n2) {
        ModelAccess.models.ownNumberDeactivateStateChoice.setValue(n2);
        ModelAccess.models.ownNumberDeactivateStateChoice.setStatus(n);
        mod.log(10000000, 197915, (long)n, (long)n2);
    }

    static void setCLIRCheckModel(int n, int n2) {
        ModelAccess.models.ownNumberCheckStateChoice.setValue(n2);
        ModelAccess.models.ownNumberCheckStateChoice.setStatus(n);
        mod.log(10000000, 197916, (long)n, (long)n2);
    }

    static void setOwnNumberSendingActivateModel(int n, int n2) {
        ModelAccess.models.ownNumberActivateStateChoice.setValue(n2);
        ModelAccess.models.ownNumberActivateStateChoice.setStatus(n);
        mod.log(10000000, 197917, (long)n, (long)n2);
    }

    public static void setNumberCheckResultModel(int n) {
        ModelAccess.models.telSetupNumberCheckResultChoice.setValue(n);
        mod.log(10000000, 197918, (long)n);
    }

    static void setOwnNumberSendingCheckModel(int n, int n2) {
        ModelAccess.models.ownNumberCheckStateChoice.setValue(n2);
        ModelAccess.models.ownNumberCheckStateChoice.setStatus(n);
        mod.log(10000000, 197919, (long)n, (long)n2);
    }

    static void setOwnNumberSendingDeactivateModel(int n, int n2) {
        ModelAccess.models.ownNumberDeactivateStateChoice.setValue(n2);
        ModelAccess.models.ownNumberDeactivateStateChoice.setStatus(n);
        mod.log(10000000, 197920, (long)n, (long)n2);
    }

    static void setOwnNumberSendingNetworkModel(int n, int n2) {
        ModelAccess.models.ownNumberNetworkStateChoice.setValue(n2);
        ModelAccess.models.ownNumberNetworkStateChoice.setStatus(n);
        mod.log(10000000, 197921, (long)n, (long)n2);
    }

    static void setConferenceMemberModel(String string) {
        String string2 = ADBPhoneUtils.encode(string);
        if (ModelAccess.models.privateModeChoice.getValue() == 0) {
            string2 = PhoneUtils.privatize(string2);
        }
        ModelAccess.models.conferenceMemberLabel.setText(string2);
        mod.log(10000000, 197922, (Object)string2);
    }

    static void setTelPINPUKUnlockModel(int n) {
        ModelAccess.models.telPinPukUnlockChoice.setStatus(n);
        mod.log(10000000, 197923, (long)n);
    }

    static void setPINRetryCounterModel(String string) {
        ModelAccess.models.pinRetryCounterLabel.setText(string);
        mod.log(10000000, 197924, (Object)string);
    }

    static void setPUKRetryCounterModel(String string) {
        ModelAccess.models.pukRetryCounterLabel.setText(string);
        mod.log(10000000, 197925, (Object)string);
    }

    static void setTelPUKConditionModel(int n) {
        ModelAccess.models.telPukConditionChoice.setValue(n);
        mod.log(10000000, 197926, (long)n);
    }

    static void setNetworkRegistrationTypeModel(int n) {
        ModelAccess.models.networkRegistrationTypeChoice.setValue(n);
        mod.log(10000000, 197927, (long)n);
    }

    static void setRequestedNetworkRegistrationTypeModel(int n) {
        ModelAccess.models.requestedNetworkRegistrationTypeChoice.setValue(n);
        mod.log(10000000, 197928, (long)n);
    }

    static void setNetworkSearchStatusModel(int n, int n2) {
        ModelAccess.models.networkSearchStatusChoice.setValue(n2);
        ModelAccess.models.networkSearchStatusChoice.setStatus(n);
        mod.log(10000000, 197929, (long)n, (long)n2);
    }

    static void setNetworkRegisterStatusModel(int n, int n2) {
        ModelAccess.models.networkRegisterStatusChoice.setValue(n2);
        ModelAccess.models.networkRegisterStatusChoice.setStatus(n);
        mod.log(10000000, 197930, (long)n, (long)n2);
    }

    static void setTelMemoryTypeModel(int n) {
        ModelAccess.models.telMemoryTypeChoice.setValue(n);
        mod.log(10000000, 197931, (long)n);
    }

    static void setNumberSpellerContentModel(String string) {
        String string2 = ADBPhoneUtils.encode(string);
        if (ModelAccess.models.privateModeChoice.getValue() == 0) {
            string2 = PhoneUtils.privatize(string2);
        }
        ModelAccess.models.numberSpellerContentLabel.setText(string2);
        mod.log(10000000, 197932, (Object)string2);
    }

    static void setMissedCallModel(int n) {
        ModelAccess.models.missedCallChoice.setValue(n);
        mod.log(10000000, 197933, (long)n);
    }

    static void setPhoneMuteModel(int n) {
        ModelAccess.models.statusBarPhoneMuteChoice.setValue(n);
        mod.log(10000000, 197934, (long)n);
    }

    public static void setAdrWaitForDialingModel(int n, int n2) {
        ModelAccess.models.adrWaitForDialingChoice.setValue(n2);
        ModelAccess.models.adrWaitForDialingChoice.setStatus(n);
        mod.log(10000000, 197935, (long)n, (long)n2);
    }

    static void setTelIsActiveConferenceModel(int n) {
        ModelAccess.models.telIsConferenceActiveChoice.setValue(n);
        mod.log(10000000, 197936, (long)n);
    }

    static void setCradleModel(int n) {
        ModelAccess.models.cradleChoice.setValue(n);
        mod.log(10000000, 197937, (long)n);
    }

    static void setIMEINumberModel(String string) {
        ModelAccess.models.phoneImeiNumberLabel.setText(string);
        mod.log(10000000, 197938, (Object)string);
    }

    static void setMailboxPressedModel(int n) {
        ModelAccess.models.telMailboxSymbolPressedChoice.setValue(n);
        mod.log(10000000, 197939, (long)n);
    }

    public static void setCallStackShortcutModel(int n) {
        ModelAccess.models.telMemCallStackShortcutChoice.setValue(n);
        mod.log(10000000, 197940, (long)n);
    }

    static void setNewCallStartedModel(int n) {
        ModelAccess.models.isNewCallStartedChoice.setValue(n);
        mod.log(10000000, 197941, (long)n);
    }

    static void setOptionsSyncModel(int n) {
        ModelAccess.models.telOptionsSyncChoice.setStatus(n);
        mod.log(10000000, 197942, (long)n);
    }

    static void setPhoneActiveModel(int n) {
        ModelAccess.models.isPhoneActiveChoice.setValue(n);
        mod.log(10000000, 197943, (long)n);
    }

    static void setTelFeat3WayModel(int n) {
        ModelAccess.models.telFeat3WayChoice.setValue(n);
        mod.log(10000000, 197944, (long)n);
    }

    static void setTelFeatAddCCModel(int n) {
        ModelAccess.models.telFeatAddCCChoice.setValue(n);
        mod.log(10000000, 197945, (long)n);
    }

    static void setTelFeatEnhCallModel(int n) {
        ModelAccess.models.telFeatEnhCallChoice.setValue(n);
        mod.log(10000000, 197946, (long)n);
    }

    static void setTelFeatEnhStatModel(int n) {
        ModelAccess.models.telFeatEnhStatChoice.setValue(n);
        mod.log(10000000, 197947, (long)n);
    }

    static void setTelFeatRespHoldModel(int n) {
        ModelAccess.models.telFeatRespHoldChoice.setValue(n);
        mod.log(10000000, 197948, (long)n);
    }

    static void setTelUser3WayModel(int n) {
        ModelAccess.models.telUser3WayChoice.setValue(n);
        mod.log(10000000, "setTelUser3WayModel: telUser3WayChoice.value=%1", (long)n);
    }

    static void setLastDialedDeletableModel(int n) {
        ModelAccess.models.callsLastDialedDeletableChoice.setValue(n);
        mod.log(10000000, 197949, (long)n);
    }

    static void setMissedDeletableModel(int n) {
        ModelAccess.models.callsMissedDeletableChoice.setValue(n);
        mod.log(10000000, 197950, (long)n);
    }

    static void setReceivedDeletableModel(int n) {
        ModelAccess.models.callsReceivedDeletableChoice.setValue(n);
        mod.log(10000000, 197951, (long)n);
    }

    public static void setSMSReceivedModel(int n) {
        ModelAccess.models.smsReceivedChoice.setValue(n);
        mod.log(10000000, 197952, (long)n);
    }

    public static void setSMSReceivedValue(int n) {
        mod.log(10000000, 197953, (long)n);
        smsReceivedValue = n;
        if (ModelAccess.models.smsReadyChoice.getValue() == 1) {
            mod.log(10000000, 197954);
            ModelAccess.setSMSReceivedModel(smsReceivedValue);
        } else {
            mod.log(10000000, 197955);
        }
    }

    public static int getSMSReceivedValue() {
        mod.log(10000000, 197956, (long)smsReceivedValue);
        return smsReceivedValue;
    }

    public static void setSMSDetailModel(String string) {
        ModelAccess.models.smsDetailLabel.setText(string);
        mod.log(10000000, 197957, (Object)string);
    }

    public static void setSMSTitleModel(String string) {
        ModelAccess.models.smsTitleLabel.setText(string);
        mod.log(10000000, 197958, (Object)string);
    }

    public static void setSMSSubtitleModel(int n) {
        ModelAccess.models.smsSubtitleChoice.setValue(n);
        mod.log(10000000, 197959, (long)n);
    }

    public static void setSMSNameNumberModel(String string) {
        ModelAccess.models.smsNameNumberLabel.setText(string);
        mod.log(10000000, 197960, (Object)string);
    }

    public static void setSMSSIMQuantityModel(String string) {
        ModelAccess.models.smsSimQuantityLabel.setText(string);
        mod.log(10000000, 197961, (Object)string);
    }

    public static void setSMSTemplateQuantityModel(String string) {
        ModelAccess.models.smsTemplatesQuantityLabel.setText(string);
        mod.log(10000000, 197962, (Object)string);
    }

    public static void setSMSRemainingQuantityModel(String string) {
        ModelAccess.models.smsRemainingQuantityLabel.setText(string);
        mod.log(10000000, 197963, (Object)string);
    }

    public static void setSMSReadableModel(int n) {
        ModelAccess.models.smsReadableChoice.setValue(n);
        mod.log(10000000, 197964, (long)n);
    }

    public static void setSMSInboxEmptyModel(int n) {
        ModelAccess.models.smsInboxEmptyChoice.setValue(n);
        mod.log(10000000, 197965, (long)n);
    }

    public static void setSMSReady(int n) {
        ModelAccess.models.smsReadyChoice.setValue(n);
        mod.log(10000000, 197966, (long)n);
        if (n == 1) {
            mod.log(10000000, 197967);
            ModelAccess.setSMSReceivedModel(smsReceivedValue);
        }
    }

    public static void setSMSOutboxEmptyModel(int n) {
        ModelAccess.models.smsOutboxEmptyChoice.setValue(n);
        mod.log(10000000, 197968, (long)n);
    }

    public static void setSMSValidityPeriodModel(int n) {
        ModelAccess.models.smsValidityPeriodChoice.setValue(n);
        mod.log(10000000, 197969, (long)n);
    }

    public static void setSMSStatusReportModel(int n) {
        ModelAccess.models.smsStatusReportChoice.setValue(n);
        mod.log(10000000, 197970, (long)n);
    }

    public static void setSMSStoreSentModel(int n) {
        ModelAccess.models.smsStoreSentChoice.setValue(n);
        mod.log(10000000, 197971, (long)n);
    }

    public static void setSMSServiceCenterTextModel(String string) {
        String string2 = ADBPhoneUtils.encode(string);
        ModelAccess.models.smsServiceCenterTextfield.setText1(string2);
        mod.log(10000000, 197972, (Object)string2);
    }

    public static void setSMSServiceCenterSpellerModel(String string) {
        String string2 = ADBPhoneUtils.encode(string);
        ModelAccess.models.smsServiceCenterSpeller.setText(string2);
        mod.log(10000000, 197973, (Object)string2);
    }

    public static void setSMSDeleteAllChoiceModelWaiting() {
        mod.log(10000000, 197974);
        ModelAccess.models.telSMSDeleteAllStateChoice.setValue(0);
        ModelAccess.models.telSMSDeleteAllStateChoice.setStatus(0);
    }

    public static void setSMSDeleteAllChoiceModelAvailable() {
        mod.log(10000000, 197975);
        ModelAccess.models.telSMSDeleteAllStateChoice.setValue(0);
        ModelAccess.models.telSMSDeleteAllStateChoice.setStatus(1);
    }

    public static void setSMSDeleteAllChoiceModelUnavailable() {
        mod.log(10000000, 197976);
        ModelAccess.models.telSMSDeleteAllStateChoice.setValue(-1);
        ModelAccess.models.telSMSDeleteAllStateChoice.setStatus(1);
    }

    public static void setSMSDeleteInboxChoiceModelWaiting() {
        mod.log(10000000, 197977);
        ModelAccess.models.smsDeleteInboxStateChoice.setValue(0);
        ModelAccess.models.smsDeleteInboxStateChoice.setStatus(0);
    }

    public static void setSMSDeleteInboxChoiceModelAvailable() {
        mod.log(10000000, 197978);
        ModelAccess.models.smsDeleteInboxStateChoice.setValue(0);
        ModelAccess.models.smsDeleteInboxStateChoice.setStatus(1);
    }

    public static void setSMSDeleteInboxChoiceModelUnavailable() {
        mod.log(10000000, 197979);
        ModelAccess.models.smsDeleteInboxStateChoice.setValue(-1);
        ModelAccess.models.smsDeleteInboxStateChoice.setStatus(1);
    }

    public static void setSMSDeleteOutboxChoiceModelWaiting() {
        mod.log(10000000, 197980);
        ModelAccess.models.smsDeleteOutboxStateChoice.setValue(0);
        ModelAccess.models.smsDeleteOutboxStateChoice.setStatus(0);
    }

    public static void setSMSDeleteOutboxChoiceModelAvailable() {
        mod.log(10000000, 197981);
        ModelAccess.models.smsDeleteOutboxStateChoice.setValue(0);
        ModelAccess.models.smsDeleteOutboxStateChoice.setStatus(1);
    }

    public static void setSMSDeleteOutboxChoiceModelUnavailable() {
        mod.log(10000000, 197982);
        ModelAccess.models.smsDeleteOutboxStateChoice.setValue(-1);
        ModelAccess.models.smsDeleteOutboxStateChoice.setStatus(1);
    }

    public static void setSMSDeleteNaChoiceModelWaiting() {
        mod.log(10000000, 197983);
        ModelAccess.models.smsDeleteNaSmsChoice.setValue(0);
        ModelAccess.models.smsDeleteNaSmsChoice.setStatus(0);
    }

    public static void setSMSDeleteNaChoiceModelAvailable() {
        mod.log(10000000, 197984);
        ModelAccess.models.smsDeleteNaSmsChoice.setValue(0);
        ModelAccess.models.smsDeleteNaSmsChoice.setStatus(1);
    }

    public static void setSMSDeleteNaChoiceModelUnavailable() {
        mod.log(10000000, 197985);
        ModelAccess.models.smsDeleteNaSmsChoice.setValue(-1);
        ModelAccess.models.smsDeleteNaSmsChoice.setStatus(1);
    }

    public static void setSMSReportModel(int n) {
        ModelAccess.models.smsIsReportChoice.setValue(n);
        mod.log(10000000, 197986, (long)n);
    }

    public static void setSMSMemoryFullModel(int n) {
        ModelAccess.models.smsMemoryFullChoice.setValue(n);
        mod.log(10000000, 197987, (long)n);
    }

    public static void setMFLPresent(boolean bl) {
        mflPresent = bl;
        mod.log(10000000, 197988, bl);
    }

    static {
        smsReceivedValue = 0;
        mflPresent = SysConst.getSysConst(47) == 1;
        callStateModelGroup = new ModelGroup();
    }
}

