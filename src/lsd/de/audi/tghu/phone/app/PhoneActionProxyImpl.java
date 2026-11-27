/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.phone.app;

import de.audi.atip.base.Framework;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.atip.hmi.modelaccess.ListModelApp;
import de.audi.atip.log.LogChannel;
import de.audi.atip.sds.GCFList;
import de.audi.atip.statemachine.ap.PhoneActionProxy;
import de.audi.tghu.phone.app.AudioHandler;
import de.audi.tghu.phone.app.CallListListener;
import de.audi.tghu.phone.app.CallRelatedListener;
import de.audi.tghu.phone.app.CallStateHandler;
import de.audi.tghu.phone.app.ModelAccess;
import de.audi.tghu.phone.app.PhoneApplication;
import de.audi.tghu.phone.app.RingtoneHandler;
import de.audi.tghu.phone.app.SetupChoiceListener;
import de.audi.tghu.phone.app.SetupListener;
import de.audi.tghu.phone.app.TelephoneListener;
import de.audi.tghu.phone.app.common.PhoneBTGateway;
import de.audi.tghu.phone.app.common.PhoneUtils;

public class PhoneActionProxyImpl
implements PhoneActionProxy {
    private LogChannel proxy;

    PhoneActionProxyImpl(LogChannel logChannel) {
        this.proxy = logChannel;
    }

    public void clearNumberLabel() {
        this.proxy.log(10000000, 197414);
    }

    public void setPhoneBookAccessRead() {
        this.proxy.log(10000000, 197415);
    }

    public void setPhoneBookAccessDelete() {
        this.proxy.log(10000000, 197416);
    }

    public void updateConferenceMembersList() {
        this.proxy.log(10000000, 197417);
        TelephoneListener telephoneListener = TelephoneListener.getInstance();
        PhoneUtils.updateConferenceMembers(telephoneListener.getCSHandler().getCalls(), telephoneListener.getFeatureHandler().supportsEnhancedCallHandling());
    }

    public void resetMissedCallsIndicator() {
        this.proxy.log(10000000, 197108);
        PhoneApplication.getInstance().resetMissedCallsIndicator();
    }

    public void enterCallListScreen(int n) {
        String string = CallRelatedListener.getInstance().getCallStackNumber();
        this.proxy.log(10000000, 197418, (Object)CallListListener.getDescr(n), (Object)string);
        ModelAccess.setSelectedNumberModel(string);
        CallListListener.getInstance().setCallStackScreenType(n);
    }

    public void exitCallListScreen(int n) {
        this.proxy.log(10000000, 197419, (Object)CallListListener.getDescr(n));
        CallListListener callListListener = CallListListener.getInstance();
        callListListener.setCallStackScreenType(-1);
        callListListener.resetAllCursorPos();
        ModelAccess.setSelectedNumberModel("");
    }

    public void exitSOSContext() {
        this.proxy.log(10000000, 197420);
        ModelAccess.setSOSActiveModel(0);
    }

    public void updateCallTransferList() {
        this.proxy.log(10000000, 197421);
        ListModelApp listModelApp = ModelAccess.getModels().btHeadsetList;
        int n = 0;
        String[] stringArray = PhoneBTGateway.getInstance().getBTHSDevices();
        try {
            n = stringArray.length;
        }
        catch (NullPointerException nullPointerException) {
            this.proxy.log(100000, 197422);
        }
        listModelApp.clear();
        if (n == 0) {
            this.proxy.log(10000000, 197423);
            return;
        }
        this.proxy.log(10000000, 197424, (Object)GCFList.strArrayToGCFListStr(stringArray));
        listModelApp.setMaxColumns(1);
        for (int i = 0; i < n; ++i) {
            this.proxy.log(10000000, 197425, (Object)stringArray[i]);
            listModelApp.addRow(new TextListCell(stringArray[i]));
        }
    }

    public void updateLockState(int n) {
        this.proxy.log(10000000, 197426, (long)n);
        ModelAccess.setLockStateModel(n);
    }

    public void phoneToneSetupEntered() {
        this.proxy.log(100000, 197427);
        RingtoneHandler.getInstance().setRingtoneSelectMenuActive(true);
        TelephoneListener telephoneListener = TelephoneListener.getInstance();
        AudioHandler.getInstance().updateAudioScenario(telephoneListener.getTelMode(), telephoneListener.getHandsFreeMode(), telephoneListener.getFeatureHandler().supportsInbandRinging(), ModelAccess.getModels().muteMicrophoneChoice.getValue(), 15, 0);
    }

    public void cancelRingingTone() {
        TelephoneListener telephoneListener = TelephoneListener.getInstance();
        int n = telephoneListener.getCSHandler().getMPCallState();
        this.proxy.log(10000000, "cancelRingingTone: mpCallState=%1", (long)n);
        if (n != 15) {
            this.proxy.log(10000000, "cancelRingingTone: mpCallState != RINGING, aborting ringtone!");
            RingtoneHandler.getInstance().abortRingtone();
        } else {
            this.proxy.log(100000, "cancelRingingTone: mpCallState is RINGING, NOT aborting ringtone!");
        }
        RingtoneHandler.getInstance().setRingtoneSelectMenuActive(false);
        this.proxy.log(10000000, "cancelRingingTone: Updating audio connection depending on mpCallState!");
        AudioHandler.getInstance().updateAudioScenario(telephoneListener.getTelMode(), telephoneListener.getHandsFreeMode(), telephoneListener.getFeatureHandler().supportsInbandRinging(), ModelAccess.getModels().muteMicrophoneChoice.getValue(), n, 1);
    }

    public void setCallBarringMode(int n) {
        this.proxy.log(10000000, 197429, (long)n);
        SetupListener setupListener = SetupListener.getInstance();
        switch (n) {
            case 4: {
                setupListener.setCallBarringMode(5);
                this.proxy.log(10000000, 197430);
                break;
            }
            case 5: {
                setupListener.setCallBarringMode(4);
                this.proxy.log(10000000, 197431);
                break;
            }
            case 1: {
                setupListener.setCallBarringMode(1);
                this.proxy.log(10000000, 197432);
                break;
            }
            case 2: {
                setupListener.setCallBarringMode(2);
                this.proxy.log(10000000, 197433);
                break;
            }
            case 3: {
                setupListener.setCallBarringMode(3);
                this.proxy.log(10000000, 197434);
                break;
            }
            default: {
                this.proxy.log(10000, 197435, (long)n);
            }
        }
    }

    public void setCallDivertingMode(int n) {
        this.proxy.log(10000000, 197436, (long)n);
        SetupListener setupListener = SetupListener.getInstance();
        switch (n) {
            case 3: {
                setupListener.setCallDivertingMode(3);
                this.proxy.log(10000000, 197437);
                break;
            }
            case 1: {
                setupListener.setCallDivertingMode(1);
                this.proxy.log(10000000, 197438);
                break;
            }
            case 4: {
                setupListener.setCallDivertingMode(4);
                this.proxy.log(10000000, 197439);
                break;
            }
            case 6: {
                setupListener.setCallDivertingMode(6);
                this.proxy.log(10000000, 197440);
                break;
            }
            case 5: {
                setupListener.setCallDivertingMode(5);
                this.proxy.log(10000000, 197441);
                break;
            }
            case 2: {
                setupListener.setCallDivertingMode(2);
                this.proxy.log(10000000, 197442);
                break;
            }
            default: {
                this.proxy.log(10000, 197443, (long)n);
            }
        }
    }

    public void exitTelMem() {
        this.proxy.log(10000000, 197444);
        ModelAccess.setCallStackShortcutModel(0);
    }

    public void connectedScreenEntered() {
        this.proxy.log(10000000, 197445);
        ModelAccess.setNewCallStartedModel(0);
    }

    public void enterTelApp() {
        this.proxy.log(10000000, 197446);
        TelephoneListener telephoneListener = TelephoneListener.getInstance();
        CallStateHandler callStateHandler = telephoneListener.getCSHandler();
        PhoneApplication phoneApplication = PhoneApplication.getInstance();
        if (telephoneListener.isSwitchingPower()) {
            this.proxy.log(10000000, "enterTelApp: Phone is switching power, will NOT leave phone context after call activity!");
            callStateHandler.setLeavePhone(false);
        } else if (!phoneApplication.isAccepting()) {
            this.proxy.log(10000000, 197447);
            callStateHandler.setLeavePhone(true);
        } else {
            this.proxy.log(10000000, 197448);
            callStateHandler.setLeavePhone(true);
            if (phoneApplication.getAcceptID() == -1) {
                phoneApplication.setAccepting(false);
            }
        }
        ModelAccess.setPhoneActiveModel(1);
        callStateHandler.updatePopupCallStates();
    }

    public void exitTelApp() {
        this.proxy.log(10000000, 197449);
        ModelAccess.setPhoneActiveModel(0);
    }

    public void exitNetRequest() {
        this.proxy.log(10000000, 197450);
        PhoneApplication.getInstance().requestAbortNetworkRegistration();
    }

    public void exitNetSearch() {
        this.proxy.log(10000000, 197451);
        PhoneApplication.getInstance().requestAbortNetworkSearch();
    }

    public void skNWNESEPressed() {
        this.proxy.log(10000000, 197452);
        TelephoneListener.getInstance().getCSHandler().setLeavePhone(false);
    }

    public void flushStorage() {
        this.proxy.log(10000000, 197453);
        SetupChoiceListener setupChoiceListener = SetupListener.getInstance().getSetupChoiceListener();
        if (setupChoiceListener.isDirtyFlagSet()) {
            this.proxy.log(10000000, 197454);
            setupChoiceListener.setDirtyFlag(false);
            Framework.getStorageManager().flush();
        } else {
            this.proxy.log(10000000, 197455);
        }
    }
}

