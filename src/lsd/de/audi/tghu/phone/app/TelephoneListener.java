/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.phone.app;

import de.audi.atip.hmi.HMIService;
import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.atip.hmi.modelaccess.ListModelApp;
import de.audi.atip.hmi.modelaccess.SpellerModelApp;
import de.audi.atip.irc.InfotainmentRecorder;
import de.audi.atip.log.LogChannel;
import de.audi.atip.msg.MessageDistributor;
import de.audi.atip.power.PowerEventListener;
import de.audi.atip.power.PowerManager;
import de.audi.atip.sds.GCFList;
import de.audi.atip.sysapp.ClampStateListener;
import de.audi.atip.sysapp.SysApp;
import de.audi.atip.sysapp.SysConst;
import de.audi.atip.timer.Timer;
import de.audi.atip.timer.TimerListener;
import de.audi.tghu.phone.app.AudioHandler;
import de.audi.tghu.phone.app.CallStateHandler;
import de.audi.tghu.phone.app.ModelAccess;
import de.audi.tghu.phone.app.PhoneApplication;
import de.audi.tghu.phone.app.PhoneModelBank;
import de.audi.tghu.phone.app.RingtoneHandler;
import de.audi.tghu.phone.app.SetupListener;
import de.audi.tghu.phone.app.TelFeatureHandler;
import de.audi.tghu.phone.app.USSDHandler;
import de.audi.tghu.phone.app.common.PhoneBTGateway;
import de.audi.tghu.phone.app.common.PhoneUtils;
import de.audi.tghu.phone.app.sds.PhoneSDSHandler;
import de.audi.tghu.phone.app.sds.PhoneSDSProxy;
import org.dsi.ifc.telephone.ActivationStateStruct;
import org.dsi.ifc.telephone.CFData2;
import org.dsi.ifc.telephone.CWResult;
import org.dsi.ifc.telephone.CallDuration;
import org.dsi.ifc.telephone.CallInformation;
import org.dsi.ifc.telephone.DSITelephoneListener;
import org.dsi.ifc.telephone.FACData2;
import org.dsi.ifc.telephone.LockStateStruct;
import org.dsi.ifc.telephone.NADTemperatureStruct;
import org.dsi.ifc.telephone.NetworkIdentifiers;
import org.dsi.ifc.telephone.NetworkProvider;
import org.dsi.ifc.telephone.NetworkProviderName;
import org.dsi.ifc.telephone.RegisterStateStruct;
import org.dsi.ifc.telephone.ServiceCodeTypeStruct;
import org.dsi.ifc.telephone.SuppServiceResponseStruct;
import de.audi.tghu.media.app.content.AbstractMultiMediaContent;
import de.audi.tghu.phone.app.common.Const;

public class TelephoneListener
implements DSITelephoneListener,
PowerEventListener,
ClampStateListener,
TimerListener {
    private static final int REGISTER_STATE_TIMEOUT = 4000;
    private static TelephoneListener instance = null;
    private LogChannel app;
    private LogChannel phone;
    private LogChannel freq;
    private LogChannel bench;
    private CallStateHandler csHandler;
    private TelFeatureHandler featureHandler;
    private USSDHandler ussdHandler;
    private HMIService hmi;
    private InfotainmentRecorder infoRec;
    private int handsFreeMode;
    private int nadState;
    private int networkType;
    private int regState;
    private int telMode;
    private int retryCounter;
    private String hfpVersion;
    private int nadTemperatureLevel;
    private short nadTemperature;
    private int numberType;
    private int actState;
    private int signalQuality;
    private int lockState;
    private int ccID = 8;
    private String serviceCode;
    private boolean requestingSOSNumbers = false;
    private boolean reconnecting = false;
    private boolean isSystemInPowerstateStandby = false;
    private boolean enteringAutoPIN = false;
    private boolean enteringManualPIN = false;
    private boolean restoringFactorySettings = false;
    private boolean switchingPower = false;
    private boolean replacing = false;
    private boolean clampSState = false;
    private boolean clamp15State;
    private boolean clampXState;
    private Timer registerStateTimer;

    static TelephoneListener getInstance(LogChannel logChannel, LogChannel logChannel2, LogChannel logChannel3, LogChannel logChannel4, LogChannel logChannel5, HMIService hMIService, PowerManager powerManager, InfotainmentRecorder infotainmentRecorder) {
        if (instance == null) {
            instance = new TelephoneListener(logChannel, logChannel2, logChannel3, logChannel4, logChannel5, hMIService, powerManager, infotainmentRecorder);
        }
        return instance;
    }

    public static TelephoneListener getInstance() {
        return instance;
    }

    private TelephoneListener(LogChannel logChannel, LogChannel logChannel2, LogChannel logChannel3, LogChannel logChannel4, LogChannel logChannel5, HMIService hMIService, PowerManager powerManager, InfotainmentRecorder infotainmentRecorder) {
        this.app = logChannel;
        this.phone = logChannel2;
        this.freq = logChannel4;
        this.bench = logChannel5;
        this.csHandler = new CallStateHandler(logChannel, logChannel2, powerManager, hMIService);
        this.csHandler.initCallStateFlags();
        this.featureHandler = new TelFeatureHandler(logChannel, logChannel2);
        this.ussdHandler = new USSDHandler(logChannel3, logChannel2);
        this.hmi = hMIService;
        this.infoRec = infotainmentRecorder;
        this.initStates();
        this.registerListeners();
        this.registerStateTimer = new Timer("TelephoneListenerRegisterStateTimer", 5, this.app, this, 4000L, true);
        this.phone.log(10000000, 196609);
    }

    private void initStates() {
        ModelAccess.setActiveDurationModel("");
        ModelAccess.setOnHoldDurationModel("");
        ModelAccess.setPowerStateModel(2);
        ModelAccess.setSOSActiveModel(0);
        ModelAccess.setCallStateModel(0);
        ModelAccess.setMuteMicrophoneModel(0);
        ModelAccess.setPhoneMuteModel(0);
        ModelAccess.setPINRetryCounterModel(String.valueOf(63));
        ModelAccess.setPUKRetryCounterModel(String.valueOf(63));
        ModelAccess.setDisconnectReasonModel(0);
        ModelAccess.setTelModeModel(0);
        ModelAccess.setLockStateModel(-1);
        this.nadState = 0;
        ModelAccess.setSignalQualityModel(0);
        this.setRegState(0);
        this.telMode = 4;
        ModelAccess.setPhoneStatusModel(this.retrievePhoneStatus());
        ModelAccess.setRoamingModel(0);
        this.numberType = 0;
        this.signalQuality = 0;
        this.setRegisterModels(this.signalQuality, 3, "", "");
    }

    private void registerListeners() {
        this.phone.log(10000000, 196610);
        SysApp.getInstance().registerClampStateListener(this);
    }

    void stop() {
        instance = null;
    }

    public void updateMICMuteState(int n, int n2) {
        if (n2 != 1) {
            this.phone.log(10000000, 196611, (long)n2);
            return;
        }
        this.phone.log(10000000, 196612, (long)n);
        int n3 = ModelAccess.getModels().statusBarPhoneMuteChoice.getValue();
        this.phone.log(10000000, 196613, (long)n3);
        switch (n) {
            case 1: {
                ModelAccess.setMuteMicrophoneModel(0);
                n3 = n3 == 2 ? 1 : n3;
                break;
            }
            case 0: {
                ModelAccess.setMuteMicrophoneModel(1);
                n3 = n3 == 1 ? 2 : n3;
                break;
            }
            default: {
                this.phone.log(10000, 196614, (long)n);
                return;
            }
        }
        ModelAccess.setPhoneMuteModel(n3);
        AudioHandler.getInstance().updateAudioScenario(this.telMode, this.handsFreeMode, this.featureHandler.supportsInbandRinging(), ModelAccess.getModels().muteMicrophoneChoice.getValue(), this.csHandler.getMPCallState(), 1);
    }

    private void updateActivationStatePhoneOn() {
        this.phone.log(10000000, 196615);
        PhoneApplication phoneApplication = PhoneApplication.getInstance();
        if (!this.requestingSOSNumbers) {
            this.requestingSOSNumbers = true;
            phoneApplication.requestEmergencyNumbers();
        } else {
            this.phone.log(10000000, 196616);
        }
        phoneApplication.initCallRelatedSpellers();
        ModelAccess.setPowerStateModel(9);
    }

    void updateActivationStateNotAttached() {
        this.bench.log(100000, 196617);
        if (this.reconnecting && this.clampSState) {
            this.phone.log(10000000, 196618);
            ModelAccess.setPowerStateModel(10);
            return;
        }
        if (ModelAccess.getPowerStateModel() == 10 && this.reconnecting && !this.clampSState && !this.isSystemInPowerstateStandby) {
            this.phone.log(10000000, 196619);
            ModelAccess.setPowerStateModel(10);
            return;
        }
        int n = SysConst.getSysConst(56);
        switch (n) {
            case 0: {
                this.phone.log(10000000, 196620, this.reconnecting, this.clampSState);
                ModelAccess.setPowerStateModel(4);
                break;
            }
            case 1: {
                this.phone.log(10000000, 196621, this.reconnecting, this.clampSState);
                ModelAccess.setPowerStateModel(5);
                break;
            }
            default: {
                this.phone.log(10000, 196622, (long)n);
            }
        }
    }

    public void updateActivationState(ActivationStateStruct activationStateStruct, int n) {
        if (n != 1) {
            this.phone.log(10000000, 196623, (long)n);
            return;
        }
        this.phone.log(10000000, 196624, (Object)activationStateStruct);
        if (activationStateStruct == null) {
            this.phone.log(10000, 196625);
            return;
        }
        short s = activationStateStruct.getTelFeat();
        this.featureHandler.updateTelFeat(s, n);
        this.updateTelMode(activationStateStruct.getTelMode(), n);
        this.hfpVersion = activationStateStruct.getTelHFPVersion();
        this.actState = activationStateStruct.getTelActivationState();
        this.updateActivationState();
        if (s > 0) {
            this.updateNumberSpellerSymbols();
        }
    }

    public void updateActivationState() {
        this.phone.log(10000000, 196626, (long)this.actState);
        switch (this.actState) {
            case 9: {
                ModelAccess.setPowerStateModel(6);
                this.phone.log(10000000, 196627);
                this.infoRec.logSystemState(13);
                break;
            }
            case 10: {
                ModelAccess.setPowerStateModel(13);
                this.phone.log(10000000, 196628);
                this.infoRec.logSystemState(13);
                break;
            }
            case 0: 
            case 7: {
                ModelAccess.setPowerStateModel(2);
                break;
            }
            case 2: 
            case 3: {
                ModelAccess.setPowerStateModel(14);
                break;
            }
            case 11: {
                ModelAccess.setPowerStateModel(12);
                break;
            }
            case 1: {
                this.updateActivationStateNotAttached();
                break;
            }
            case 8: {
                ModelAccess.setPowerStateModel(7);
                this.phone.log(10000000, 196629);
                this.infoRec.logSystemState(13);
                break;
            }
            case 5: {
                this.updateActivationStatePhoneOn();
                break;
            }
            case 4: {
                ModelAccess.setPowerStateModel(3);
                this.phone.log(10000000, 196630);
                this.infoRec.logSystemState(13);
                break;
            }
            case 6: {
                ModelAccess.setPowerStateModel(8);
                this.phone.log(10000000, 196631);
                this.infoRec.logSystemState(14);
                break;
            }
            default: {
                this.phone.log(10000, 196632, (long)this.actState);
            }
        }
        if (this.actState != 5) {
            this.csHandler.cancelAutoRedialTimer();
            PhoneApplication.getInstance().resetMissedCallsIndicator();
        }
        ModelAccess.setPhoneStatusModel(this.retrievePhoneStatus());
        PhoneBTGateway.getInstance().updateActivationState(this.actState);
    }

    private void updateLockStateRequirePIN(int n) {
        this.bench.log(100000, 196633);
        this.phone.log(10000000, 196634, (long)n);
        this.retryCounter = n;
        ModelAccess.setPINRetryCounterModel(String.valueOf(n));
        if (this.triggerAutoPINEntry()) {
            this.phone.log(10000000, 196635);
            return;
        }
        ModelAccess.setLockStateModel(1);
        int n2 = SetupListener.getInstance().getCodeType();
        if (n2 == 0) {
            SetupListener.getInstance().setCodeType(-1);
            this.phone.log(10000000, 196636);
            ModelAccess.getModels().codeSpeller.fireEvent(0);
            ModelAccess.setTelPINPUKUnlockModel(1);
        }
        ModelAccess.initCodeSpeller();
    }

    private boolean triggerAutoPINEntry() {
        this.app.log(10000000, 196637);
        if (this.enteringAutoPIN) {
            this.app.log(10000000, 196638);
            return false;
        }
        if (this.lockState != 3) {
            this.app.log(10000000, 196639, (long)this.lockState, 3L);
            return false;
        }
        if (!this.clampSState) {
            this.app.log(10000000, 196640, this.clampSState);
            return false;
        }
        if (this.telMode == 3) {
            this.app.log(10000000, 196641, (long)this.telMode);
            return false;
        }
        if (this.retryCounter != 3) {
            this.app.log(10000000, 196642, (long)this.retryCounter);
            return false;
        }
        SetupListener setupListener = SetupListener.getInstance();
        String string = setupListener.retrieveAutoPIN();
        if (string == null) {
            this.app.log(10000000, 196643);
            return false;
        }
        if (setupListener.retrieveAutoPINFlag() == 0) {
            this.app.log(100000, 196644);
            ModelAccess.setAutoPINModel(0);
            return false;
        }
        this.app.log(10000000, 196645, (Object)string, (long)this.retryCounter);
        SetupListener.getInstance().setCurrentPIN(string);
        this.setEnteringManualPIN(false);
        PhoneApplication.getInstance().enable(0, string, "");
        this.enteringAutoPIN = true;
        return true;
    }

    private void updateLockStateRequirePUK(int n) {
        this.phone.log(10000000, 196646);
        ModelAccess.setPUKRetryCounterModel(String.valueOf(n));
        int n2 = SetupListener.getInstance().getCodeType();
        switch (n2) {
            case -1: {
                ModelAccess.setTelPUKConditionModel(2);
                this.phone.log(10000000, 196647);
                break;
            }
            case 0: {
                ModelAccess.setTelPUKConditionModel(0);
                this.phone.log(10000000, 196648);
                break;
            }
            case 2: {
                if (this.isCodeEntryByPhoneRequired()) {
                    ModelAccess.setLockStateModel(5);
                    this.phone.log(10000000, 196649);
                    return;
                }
                ModelAccess.setTelPUKConditionModel(1);
                this.phone.log(10000000, 196650);
                break;
            }
            default: {
                this.phone.log(10000, 196651, (long)n2);
            }
        }
        ModelAccess.initSpellerModel(30127, 8, 8);
        ModelAccess.setLockStateModel(4);
    }

    private boolean isCodeEntryByPhoneRequired() {
        return this.telMode == 3 || this.networkType == 2 || this.networkType == 3;
    }

    private void updateLockStateNoLock() {
        this.bench.log(100000, 196652);
        PhoneModelBank phoneModelBank = ModelAccess.getModels();
        int n = phoneModelBank.lockStateChoice.getValue();
        int n2 = phoneModelBank.autoPinChoice.getValue();
        this.app.log(10000000, 196653, (Object)new Integer(this.telMode), (Object)new Integer(n), (Object)new Boolean(this.enteringManualPIN), (Object)new Integer(n2));
        if (TelephoneListener.checkPINSaveScreenConditions(this.telMode, n, this.enteringManualPIN, n2)) {
            ModelAccess.setPINSaveDialogModel(1);
            this.app.log(10000000, 196654);
        }
        this.setEnteringManualPIN(false);
        ModelAccess.setLockStateModel(0);
        SetupListener setupListener = SetupListener.getInstance();
        setupListener.setCodeType(-1);
        if (setupListener.getSIMCardID() != null) {
            this.app.log(10000000, 196655);
            ModelAccess.setMailboxNumberAvailableModel(1);
        }
    }

    private static boolean checkPINSaveScreenConditions(int n, int n2, boolean bl, int n3) {
        return n != 3 && n != 4 && n3 == 1 && (n2 == 8 || bl && n2 == 1);
    }

    public void updateLockState(LockStateStruct lockStateStruct, int n) {
        if (n != 1) {
            this.phone.log(10000000, 196656, (long)n);
            return;
        }
        this.phone.log(10000000, 196657, (Object)lockStateStruct);
        if (lockStateStruct == null) {
            this.phone.log(10000, 196658);
            return;
        }
        if (!this.requestingSOSNumbers) {
            this.requestingSOSNumbers = true;
            PhoneApplication.getInstance().requestEmergencyNumbers();
        } else {
            this.phone.log(10000000, 196659);
        }
        this.lockState = lockStateStruct.getTelLockState();
        int n2 = lockStateStruct.getTelRetryCounter();
        switch (this.lockState) {
            case 2: {
                this.updateLockStateNoLock();
                break;
            }
            case 4: {
                ModelAccess.setLockStateModel(2);
                this.phone.log(10000000, 196660);
                break;
            }
            case 3: {
                this.updateLockStateRequirePIN(n2);
                break;
            }
            case 6: {
                ModelAccess.setLockStateModel(11);
                this.phone.log(10000000, 196661);
                break;
            }
            case 5: {
                this.updateLockStateRequirePUK(n2);
                break;
            }
            case 8: {
                ModelAccess.setLockStateModel(3);
                this.phone.log(10000000, 196662);
                break;
            }
            case 7: {
                ModelAccess.setLockStateModel(6);
                this.phone.log(10000000, 196663);
                break;
            }
            case 10: {
                ModelAccess.setLockStateModel(10);
                this.phone.log(10000000, 196664);
                break;
            }
            case 9: {
                ModelAccess.setLockStateModel(9);
                break;
            }
            case 11: {
                ModelAccess.setLockStateModel(53);
                break;
            }
            case 1: {
                ModelAccess.setTelPINPUKUnlockModel(0);
                ModelAccess.getModels().codeSpeller.setStatus(0);
                this.phone.log(10000000, 196665);
                break;
            }
            case 0: {
                ModelAccess.setLockStateModel(-1);
                this.phone.log(10000000, 196666);
                break;
            }
            default: {
                ModelAccess.setLockStateModel(-1);
                this.phone.log(10000, 196667, (long)this.lockState);
            }
        }
        if (this.lockState != 2) {
            this.app.log(10000000, 196668);
            ModelAccess.setMailboxNumberAvailableModel(0);
        }
        ModelAccess.setPhoneStatusModel(this.retrievePhoneStatus());
        MessageDistributor messageDistributor = SetupListener.getInstance().getMsgDistributor();
        if (messageDistributor == null) {
            this.phone.log(10000, 196669);
            return;
        }
        this.phone.log(10000000, 196670);
        messageDistributor.sendMessage(35);
    }

    public void updateCallList(CallInformation[] callInformationArray, int n) {
        PhoneApplication phoneApplication;
        int n2;
        if (n != 1) {
            this.phone.log(10000000, 196671, (long)n);
            return;
        }
        this.phone.log(10000000, 196672, (Object)GCFList.arrayToString(callInformationArray, true));
        if (callInformationArray == null || callInformationArray.length == 0) {
            this.phone.log(10000000, 196673);
        }
        phoneApplication = PhoneApplication.getInstance();
        n2 = phoneApplication.getHangupID();
        if (this.csHandler.findCall(n2) == null) {
            this.phone.log(10000000, 196674, (long)n2);
            phoneApplication.resetHangupID();
        }
        phoneApplication.setCallRelatedActionInProgress(false);
        this.csHandler.updateCallState(callInformationArray, this.ccID);
        this.phone.log(10000000, 196675);
        PhoneUtils.updateConferenceMembers(this.csHandler.getCalls(), this.featureHandler.supportsEnhancedCallHandling());
        this.updateNumberSpellerSymbols();
    }

    public void updateDisconnectReason(int n, int n2) {
        if (n2 != 1) {
            this.phone.log(10000000, 196676, (long)n2);
            return;
        }
        this.phone.log(10000000, 196677, (long)n);
        switch (n) {
            case 0: {
                ModelAccess.setDisconnectReasonModel(0);
                break;
            }
            case 7: {
                ModelAccess.setDisconnectReasonModel(7);
                break;
            }
            case 9: {
                ModelAccess.setDisconnectReasonModel(9);
                break;
            }
            case 3: {
                ModelAccess.setDisconnectReasonModel(3);
                break;
            }
            case 6: {
                ModelAccess.setDisconnectReasonModel(6);
                break;
            }
            case 13: {
                ModelAccess.setDisconnectReasonModel(14);
                break;
            }
            case 1: {
                ModelAccess.setDisconnectReasonModel(1);
                break;
            }
            case 10: {
                ModelAccess.setDisconnectReasonModel(10);
                break;
            }
            case 11: {
                ModelAccess.setDisconnectReasonModel(11);
                break;
            }
            case 14: {
                ModelAccess.setDisconnectReasonModel(12);
                break;
            }
            case 4: {
                ModelAccess.setDisconnectReasonModel(4);
                break;
            }
            case 5: {
                ModelAccess.setDisconnectReasonModel(5);
                break;
            }
            case 12: {
                ModelAccess.setDisconnectReasonModel(13);
                break;
            }
            case 2: {
                ModelAccess.setDisconnectReasonModel(2);
                break;
            }
            case 8: {
                ModelAccess.setDisconnectReasonModel(8);
                break;
            }
            default: {
                this.phone.log(10000, 196678, (long)n);
            }
        }
    }

    public void updateSignalQuality(int n, int n2) {
        this.freq.log(10000000, 196679, (long)n);
        if (n2 != 1) {
            this.freq.log(10000000, 196680, (long)n2);
            return;
        }
        if (n == 0) {
            this.signalQuality = 1;
            this.freq.log(10000000, 196681);
        } else if (n == 255) {
            this.signalQuality = 0;
            this.freq.log(10000000, 196682);
        } else {
            int n3 = n;
            if (n3 > 99) {
                n3 = 99;
            }
            this.signalQuality = n3 / 20 + 2;
        }
        if (this.hasNetwork()) {
            ModelAccess.setSignalQualityModel(this.signalQuality);
        }
    }

    public void updateHandsFreeMode(int n, int n2) {
        if (n2 != 1) {
            this.phone.log(10000000, 196683, (long)n2);
            return;
        }
        this.phone.log(10000000, 196684, (long)n);
        switch (n) {
            case 0: {
                ModelAccess.setTransferCallModel(0);
                ModelAccess.setHandsFreeModel(0);
                break;
            }
            case 1: 
            case 2: 
            case 3: 
            case 4: {
                ModelAccess.setTransferCallModel(1);
                ModelAccess.setHandsFreeModel(1);
                break;
            }
            default: {
                this.phone.log(10000, 196685, (long)n);
            }
        }
        this.handsFreeMode = n;
        if (PhoneApplication.getInstance().isCallRelatedActionInProgress()) {
            this.phone.log(10000000, "updateHandsFreeMode: Call-related action in progress, NOT updating audio scenario!");
            return;
        }
        AudioHandler.getInstance().updateAudioScenario(this.telMode, n, this.featureHandler.supportsInbandRinging(), ModelAccess.getModels().muteMicrophoneChoice.getValue(), this.csHandler.getMPCallState(), 1);
    }

    public void updateRegisterState(RegisterStateStruct registerStateStruct, int n) {
        if (n != 1) {
            this.phone.log(10000000, 196687, (long)n);
            return;
        }
        this.phone.log(10000000, 196688, (Object)registerStateStruct);
        if (registerStateStruct == null) {
            this.phone.log(10000, 196689);
            return;
        }
        this.handleRegMode(registerStateStruct.getTelRegMode());
        String string = PhoneUtils.getProviderName(registerStateStruct.getTelLongProviderName(), registerStateStruct.getTelNumProviderName());
        this.setRegState(registerStateStruct.getTelRegisterState());
        boolean bl = false;
        switch (this.regState) {
            case 5: {
                this.updateRegisterStateDenied(string);
                break;
            }
            case 3: {
                this.updateRegisterStateSearching(true);
                break;
            }
            case 4: {
                this.updateRegisterStateSearching(false);
                break;
            }
            case 1: {
                this.updateRegisterStateRegisteredRoaming(string, bl);
                break;
            }
            case 2: {
                bl = true;
                this.updateRegisterStateRegisteredRoaming(string, bl);
                break;
            }
            case 0: 
            default: {
                this.updateRegisterStateUnknown();
            }
        }
        ModelAccess.setRoamingModel(bl ? 1 : 0);
        ModelAccess.setPhoneStatusModel(this.retrievePhoneStatus());
    }

    private void updateRegisterStateDenied(String string) {
        this.phone.log(10000000, 196690);
        if (this.registerStateTimer.isRunning()) {
            this.registerStateTimer.cancel();
        }
        this.setRegisterModels(7, 2, "", string);
    }

    private void updateRegisterStateSearching(boolean bl) {
        String string = bl ? "" : "NOT ";
        this.phone.log(10000000, 196691, (Object)string);
        if (this.registerStateTimer.isRunning()) {
            this.registerStateTimer.cancel();
        }
        this.phone.log(10000000, "updateRegisterStateSearching: signalQuality=%1!", (long)this.signalQuality);
        this.setRegisterModels(this.signalQuality, 1, "", "");
    }

    private void updateRegisterStateRegisteredRoaming(String string, boolean bl) {
        this.bench.log(100000, 196694);
        String string2 = bl ? "ROAMING" : "REGISTERED";
        this.phone.log(10000000, 196695, (Object)string2);
        if (string.equals("")) {
            this.phone.log(10000000, 196696);
            if (!this.registerStateTimer.isRunning()) {
                this.registerStateTimer.start();
            }
            this.setRegisterModels(this.signalQuality, 0, string, string);
        } else {
            this.phone.log(10000000, 196697);
            if (this.registerStateTimer.isRunning()) {
                this.registerStateTimer.cancel();
            }
            this.setRegisterModels(this.signalQuality, 0, string, string);
        }
    }

    private void updateRegisterStateUnknown() {
        this.phone.log(10000000, 196698, (long)this.regState);
        if (this.registerStateTimer.isRunning()) {
            this.registerStateTimer.cancel();
        }
        this.setRegisterModels(this.signalQuality, 3, "", "");
    }

    private void setRegisterModels(int n, int n2, String string, String string2) {
        ModelAccess.setSignalQualityModel(n);
        ModelAccess.setRegisterStateModel(n2);
        ModelAccess.setProviderNameModel(string);
        ModelAccess.setNetworkSelectedModel(string2);
    }

    public void cancelTimer(Timer timer) {
        this.phone.log(10000000, 196699, (Object)timer);
    }

    public void fireTimer(Timer timer) {
        if (timer != this.registerStateTimer) {
            return;
        }
        this.phone.log(10000000, 196700);
        this.setRegisterModels(this.signalQuality, 3, "", "");
    }

    public void updateNADState(int n, int n2) {
        if (n2 != 1) {
            this.phone.log(10000000, 196701, (long)n2);
            return;
        }
        this.phone.log(10000000, 196702, (long)n);
        this.nadState = n;
        PhoneBTGateway.getInstance().updateNADState(this.nadState);
    }

    public void updateNetworkProvider(NetworkProviderName networkProviderName, int n) {
        if (n != 1) {
            this.phone.log(10000000, 196703, (long)n);
            return;
        }
        this.phone.log(100000, 196704, (Object)networkProviderName);
    }

    private void handleRegMode(int n) {
        String string;
        this.phone.log(10000000, 196705, (long)n);
        switch (n) {
            case 1: {
                ModelAccess.setNetworkRegistrationTypeModel(0);
                string = "automatic";
                break;
            }
            case 0: {
                ModelAccess.setNetworkRegistrationTypeModel(1);
                string = "manual";
                break;
            }
            default: {
                string = "unknown";
                this.phone.log(10000, 196706, (long)n);
            }
        }
        this.phone.log(10000000, 196707, (Object)string);
    }

    public void updateNetworkType(int n, int n2) {
        if (n2 != 1) {
            this.phone.log(10000000, 196708, (long)n2);
            return;
        }
        this.phone.log(10000000, 196709, (long)n);
        this.networkType = n;
        switch (n) {
            case 1: 
            case 2: 
            case 3: 
            case 4: {
                this.phone.log(10000000, 196710, (long)this.networkType);
                break;
            }
            case 0: 
            default: {
                this.phone.log(10000000, 196711, (long)n);
            }
        }
    }

    public void updateNetworkIdentifiers(NetworkIdentifiers networkIdentifiers, int n) {
        this.phone.log(10000000, 196712, (Object)networkIdentifiers);
        if (n != 1) {
            this.phone.log(10000000, 196713, (long)n);
            return;
        }
        if (networkIdentifiers == null) {
            this.phone.log(10000, 196714);
            return;
        }
        String string = this.getIMEI(networkIdentifiers.getNAD_IMEI(), networkIdentifiers.getTelNetIdAvail_NAD_IMEI());
        if (string != null) {
            ModelAccess.setIMEINumberModel(string);
        }
        String string2 = this.getNetworkID(networkIdentifiers.getSIMID(), networkIdentifiers.getIMSI(), networkIdentifiers.getME_BDADDR(), networkIdentifiers.getTelNetIdAvail_SIMID(), networkIdentifiers.getTelNetIdAvail_IMSI(), networkIdentifiers.getTelNetIdAvail_ME_BDADDR());
        boolean bl = SetupListener.getInstance().setSIMCardID(string2);
        if (bl) {
            this.triggerAutoPINEntry();
        } else {
            this.phone.log(10000000, 196715);
        }
    }

    private String getIMEI(String str, int i) {
        this.phone.log(10000000, 196716, (Object) str, i);
        switch (i) {
            case 0:
                this.phone.log(10000000, 196717);
                return null;
            case 2:
                this.phone.log(10000000, 196718);
                return str;
            case 1:
            default:
                this.phone.log(10000000, 196719);
                return null;
        }
    }

    private String getNetworkID(String str, String str2, String str3, int i, int i2, int i3) {
        this.phone.log(10000000, 196720, str, str2, str3);
        this.phone.log(10000000, 196721, i, i2, i3);
        switch (i) {
            case 0:
                this.phone.log(10000000, 196722);
                return null;
            case 2:
                this.phone.log(10000000, 196723);
                return str;
            case 1:
            default:
                this.phone.log(10000000, 196724);
                switch (i2) {
                    case 0:
                        this.phone.log(10000000, 196725);
                        return null;
                    case 2:
                        this.phone.log(10000000, 196726);
                        return str2;
                    case 1:
                    default:
                        this.phone.log(10000000, 196727);
                        switch (i3) {
                            case 0:
                                this.phone.log(10000000, 196728);
                                return null;
                            case 2:
                                this.phone.log(10000000, 196729);
                                return str3;
                            case 1:
                            default:
                                this.phone.log(10000000, 196730);
                                return null;
                        }
                }
        }
    }

    private void updateTelMode(int n, int n2) {
        this.phone.log(10000000, 196731, (long)n);
        if (n2 != 1) {
            this.phone.log(10000000, 196732, (long)n2);
            return;
        }
        this.telMode = n;
        this.phone.log(10000000, 196733, (long)this.telMode);
        RingtoneHandler ringtoneHandler = RingtoneHandler.getInstance();
        switch (n) {
            case 4: {
                ModelAccess.setTelModeModel(2);
                ringtoneHandler.setDefaultRingtone(false);
                break;
            }
            case 0: 
            case 1: 
            case 2: {
                this.phone.log(10000000, 196734);
                ModelAccess.setPrivacyModeModel(SetupListener.getInstance().retrievePrivacyModeFlag());
                ModelAccess.setTelModeModel(1);
                ringtoneHandler.setDefaultRingtone(false);
                break;
            }
            case 3: {
                this.phone.log(10000000, 196735);
                ModelAccess.setPrivacyModeModel(1);
                ModelAccess.setTelModeModel(0);
                if (!this.featureHandler.supportsInbandRinging()) {
                    this.phone.log(10000000, 196736);
                    ringtoneHandler.setDefaultRingtone(true);
                }
                break;
            }
            default: {
                this.phone.log(10000, 196737, (long)n);
            }
        }
        this.phone.log(10000000, 196738, (long)n);
        PhoneBTGateway.getInstance().updateTelMode(n);
    }

    private void updateCallDuration(int n, int n2) {
        if (n == this.ccID) {
            CallInformation callInformation = this.csHandler.getFirstConferenceCall();
            try {
                this.freq.log(10000000, 196739);
                this.setDurationModels(callInformation.getTelCallState(), n2);
            }
            catch (NullPointerException nullPointerException) {
                this.freq.log(10000, 196740);
            }
            return;
        }
        CallInformation callInformation = this.csHandler.findCall(n);
        if (callInformation == null) {
            this.freq.log(10000, 196741, (long)n);
            return;
        }
        int n3 = callInformation.getTelCallState();
        if (n3 == 4 && !this.csHandler.hasActiveConferenceCall() || n3 == 6 && !this.csHandler.hasOnHoldConferenceCall()) {
            this.setDurationModels(n3, n2);
        }
    }

    public void updateCallDurationList(final CallDuration[] array, final int n) {
        if (n != 1) {
            this.freq.log(10000000, 196742, n);
            return;
        }
        this.freq.log(10000000, 196743, GCFList.arrayToString(array, false));
        if (array == null) {
            this.freq.log(10000, 196744);
            return;
        }
        for (int length = array.length, i = 0; i < length; ++i) {
            this.updateCallDuration(array[i].getTelCallID(), array[i].getTelElapsedTime());
        }
    }

    private void setDurationModels(int n, long l) {
        String string = PhoneUtils.formatTime(l);
        this.freq.log(10000000, 196745, (Object)string, (long)n);
        boolean bl = CallStateHandler.removeReplacingLabels();
        this.freq.log(10000000, 196746, (Object)(bl ? "Replace active and enhanced call state info NOT supported," : "NOT"));
        String string2 = bl ? "" : string;
        switch (n) {
            case 4: {
                ModelAccess.setActiveDurationModel(string2);
                break;
            }
            case 6: {
                ModelAccess.setOnHoldDurationModel(string);
                break;
            }
            default: {
                this.freq.log(10000, 196747, (long)n);
            }
        }
    }

    public void updatePowerDownDelay(int n, int n2) {
        if (n2 != 1) {
            this.phone.log(10000000, 196748, (long)n2);
            return;
        }
        this.phone.log(10000000, 196749, (long)n);
        switch (n) {
            case 0: {
                ModelAccess.setShutdownDelayModel(0);
                break;
            }
            case 1: {
                ModelAccess.setShutdownDelayModel(1);
                break;
            }
            default: {
                this.phone.log(10000, 196750, (long)n);
                return;
            }
        }
    }

    void updateNumberSpellerSymbols() {
        int n = this.csHandler.getMPCallState();
        this.app.log(10000000, 196751, (long)this.telMode, (long)n);
        SpellerModelApp spellerModelApp = ModelAccess.getModels().numberSpeller;
        SpellerModelApp spellerModelApp2 = ModelAccess.getModels().dtmfSpeller;
        String string = spellerModelApp.getText();
        if (this.csHandler.hasActiveCall()) {
            string = spellerModelApp2.getText();
        }
        if (this.featureHandler.supportsCallRejecting()) {
            this.app.log(10000000, 196752);
            spellerModelApp.setCommandAvailable(1, true);
            spellerModelApp2.setCommandAvailable(1, true);
        } else if (string == null || string.equals("")) {
            this.app.log(10000000, "updateNumberSpellerSymbols: No text entered, disabling '+' symbol in number/DTMF speller!");
            spellerModelApp.setCommandAvailable(1, false);
            spellerModelApp2.setCommandAvailable(1, false);
        } else {
            this.app.log(10000000, 196754);
            spellerModelApp.setCommandAvailable(1, true);
            spellerModelApp2.setCommandAvailable(1, true);
        }
        if (TelephoneListener.checkDisablingConditions(n, this.telMode, this.featureHandler)) {
            this.app.log(10000000, 196755);
            spellerModelApp.setCommandAvailable(0, false);
            spellerModelApp.setControlButtonStates(-1, 0);
            spellerModelApp2.setCommandAvailable(0, false);
            spellerModelApp2.setControlButtonStates(-1, 0);
        } else {
            this.app.log(10000000, 196756);
            spellerModelApp.setControlButtonStates(-1, 1);
            spellerModelApp2.setControlButtonStates(-1, 1);
            if (SetupListener.getInstance().getSIMCardID() == null) {
                this.app.log(10000000, 196757);
                spellerModelApp.setCommandAvailable(0, false);
                spellerModelApp2.setCommandAvailable(0, false);
            } else {
                this.app.log(10000000, 196758);
                spellerModelApp.setCommandAvailable(0, true);
                spellerModelApp2.setCommandAvailable(0, true);
            }
        }
    }

    private static boolean checkDisablingConditions(int n, int n2, TelFeatureHandler telFeatureHandler) {
        return n == 5 || n == 23 || n == 24 || (n == 1 || n == 7 || n == 22 || n == 25) && n2 == 3 && (!telFeatureHandler.supports3Way() || !telFeatureHandler.supportsEnhancedCallStateInfo());
    }

    public void responsePhoneEnable(int n) {
        this.phone.log(10000000, 196759, (long)n);
        this.enteringAutoPIN = false;
        if (n == 5 || n == 10) {
            this.phone.log(10000000, 196760, (long)n);
            return;
        }
        this.handleResult(n);
    }

    public void responseDialNumber(final int n, final SuppServiceResponseStruct suppServiceResponseStruct) {
        this.phone.log(10000000, 196761, n);
        final boolean b = n == 0;
        if (!b) {
            this.phone.log(10000000, "responseDialNumber: result=%1, resetting data update mediator!", n);
            ModelAccess.setAdrWaitForDialingModel(1, 1);
        }
        if (b || (this.telMode == 3 && this.isServiceCodeRequested())) {
            ModelAccess.initNumberAndDTMFSpeller();
        }
        else {
            ModelAccess.enableNumberAndDTMFSpeller();
        }
        PhoneApplication.getInstance().getDialingHandler().setCallInitiated(false);
        final PhoneSDSHandler sdsHandler = PhoneSDSProxy.getInstance().getSDSHandler();
        if (!this.isServiceCodeRequested()) {
            this.phone.log(10000000, 196762);
            if (!this.csHandler.hasDisconnectingCall()) {
                this.phone.log(10000000, 196763);
                this.handleResult(n);
            }
            sdsHandler.handleNumberDialResult(n, b);
            return;
        }
        sdsHandler.handleNumberDialResult(n, false);
        if (this.isUSSDRequested()) {
            this.phone.log(10000000, 196764);
            this.ussdHandler.responseUSSD(suppServiceResponseStruct, n);
            return;
        }
        this.phone.log(10000000, 196765, this.serviceCode);
        if (this.serviceCode == null || this.serviceCode.equals("")) {
            this.phone.log(10000, 196766);
            return;
        }
        if (this.serviceCode.equals("SS_CALLWAITING")) {
            this.ussdHandler.responseCallWaitingSSD(suppServiceResponseStruct.getTelCWResult(), n);
        }
        else if (this.serviceCode.equals("SS_FACILITYLOCK")) {
            this.ussdHandler.responseFacilityLockSSD(suppServiceResponseStruct.getTelFACData2(), n);
        }
        else if (this.serviceCode.equals("SS_CALLFORWARD")) {
            this.ussdHandler.responseCallForwardSSD(suppServiceResponseStruct.getTelCFData2(), n);
        }
        else if (this.serviceCode.equals("SS_CLIR")) {
            this.ussdHandler.responseCLIRSSD(suppServiceResponseStruct.getTelCLIRState(), suppServiceResponseStruct.getTelCLIRNWState(), n);
        }
        else {
            this.phone.log(100000, 196767, this.serviceCode);
        }
    }

    public void responseEmergencyNumbers(String[] stringArray, int n) {
        this.phone.log(10000000, 196768, (Object)stringArray);
        this.requestingSOSNumbers = false;
        PhoneApplication.getInstance().getDialingHandler().setEmergencyNumbers(stringArray);
        this.handleResult(n);
    }

    public void responseAcceptCall(int n) {
        this.phone.log(10000000, 196769, (long)n);
        this.fireAcceptEvents();
        PhoneApplication phoneApplication = PhoneApplication.getInstance();
        phoneApplication.resetAcceptID();
        phoneApplication.setAccepting(true);
        if (!this.csHandler.hasDisconnectingCall()) {
            this.phone.log(10000000, 196770);
            this.handleResult(n);
        }
    }

    void fireAcceptEvents() {
        this.phone.log(10000000, 196771);
        PhoneModelBank phoneModelBank = ModelAccess.getModels();
        phoneModelBank.acceptButton.fireEvent(0);
        phoneModelBank.answerButton.fireEvent(0);
        phoneModelBank.replaceActiveCallButton.fireEvent(0);
    }

    public void responseSwapCalls(int n) {
        this.phone.log(10000000, 196772, (long)n);
        PhoneApplication.getInstance().setCallRelatedActionInProgress(false);
        ModelAccess.setOptionsSyncModel(1);
        this.phone.log(10000000, 196773);
        if (!this.csHandler.hasDisconnectingCall()) {
            this.phone.log(10000000, 196774);
            this.handleResult(n);
        }
    }

    public void responseJoinCalls(int n) {
        this.phone.log(10000000, 196775, (long)n);
        PhoneApplication.getInstance().setCallRelatedActionInProgress(false);
        if (!this.csHandler.hasDisconnectingCall()) {
            this.phone.log(10000000, 196776);
            this.handleResult(n);
        }
    }

    public void responseSplitCall(int n) {
        this.phone.log(10000000, 196777, (long)n);
        PhoneApplication.getInstance().setCallRelatedActionInProgress(false);
        if (!this.csHandler.hasDisconnectingCall()) {
            this.phone.log(10000000, 196778);
            this.handleResult(n);
        }
    }

    public void responseNetworkRegistration(int n) {
        int n2 = PhoneApplication.getInstance().getNetworkRegMode();
        this.phone.log(10000000, 196779, (long)n, (long)n2);
        if (n2 == 1) {
            this.phone.log(10000000, 196780);
            ModelAccess.setNetworkRegisterStatusModel(1, 1);
            return;
        }
        switch (n) {
            case 0: {
                this.phone.log(10000000, 196781);
                ModelAccess.setNetworkRegisterStatusModel(1, 1);
                break;
            }
            case 13: {
                this.phone.log(10000000, 196782);
                ModelAccess.setNetworkRegisterStatusModel(2, -1);
                break;
            }
            case 12: {
                this.phone.log(10000000, 196783);
                ModelAccess.setNetworkSearchStatusModel(2, -1);
                break;
            }
            default: {
                this.phone.log(10000000, 196784);
                ModelAccess.setNetworkSearchStatusModel(2, -1);
            }
        }
    }

    public void responseNetworkSearch(NetworkProvider[] networkProviderArray, int n) {
        this.phone.log(10000000, 196785, (Object)GCFList.arrayToGCFListStr(networkProviderArray), (long)n);
        this.updateNetworkProviders(networkProviderArray, n);
    }

    private void updateNetworkProviders(NetworkProvider[] networkProviderArray, int n) {
        this.phone.log(10000000, 196786);
        ListModelApp listModelApp = ModelAccess.getModels().networkSelectionList;
        listModelApp.clear();
        if (networkProviderArray == null || networkProviderArray.length == 0 || n != 0) {
            this.phone.log(100000, 196787);
            ModelAccess.setNetworkSearchStatusModel(2, -1);
            return;
        }
        NetworkProvider[] networkProviderArray2 = this.sortProviders(networkProviderArray);
        int n2 = 3;
        listModelApp.setMaxColumns(n2);
        ListCell[] listCellArray = new ListCell[n2];
        int n3 = networkProviderArray2.length;
        for (int i = 0; i < n3; ++i) {
            NetworkProvider networkProvider = networkProviderArray2[i];
            listCellArray[0] = new TextListCell(networkProvider.getTelLongProviderName());
            listCellArray[1] = new IntegerListCell(this.getProviderState(networkProvider.getTelProviderState()));
            listCellArray[2] = new TextListCell(networkProvider.getTelNumProviderName());
            listModelApp.addRow(listCellArray);
        }
        ModelAccess.setNetworkSearchStatusModel(1, 1);
    }

    private NetworkProvider[] sortProviders(NetworkProvider[] networkProviderArray) {
        int n = networkProviderArray.length;
        NetworkProvider[] networkProviderArray2 = new NetworkProvider[n];
        boolean bl = false;
        for (int i = 0; i < n; ++i) {
            if (networkProviderArray[i].getTelProviderState() == 1) {
                bl = true;
                networkProviderArray2[0] = networkProviderArray[i];
                this.app.log(10000000, "sortProviders: Moving selected provider " + networkProviderArray2[0] + " to first position!");
                continue;
            }
            if (!bl && i < n - 1) {
                networkProviderArray2[i + 1] = networkProviderArray[i];
                continue;
            }
            networkProviderArray2[i] = networkProviderArray[i];
        }
        if (!bl) {
            this.app.log(10000000, 196788);
            return networkProviderArray;
        }
        return networkProviderArray2;
    }

    private int getProviderState(int n) {
        switch (n) {
            case 3: {
                return 1;
            }
            case 2: {
                return 2;
            }
            case 1: {
                return 0;
            }
            case 0: 
        }
        return 3;
    }

    public void responseAbortNetworkRegistration(int n) {
        this.phone.log(10000000, 196789, (long)n);
        ModelAccess.getModels().cancelNetworkConnectionButton.fireEvent(0);
        this.handleResult(n);
    }

    public void responseAbortNetworkSearch(int n) {
        this.phone.log(10000000, 196790, (long)n);
    }

    public void responseHangupCall(int n) {
        this.phone.log(10000000, 196791, (long)n);
        PhoneApplication.getInstance().resetHangupID();
        if (!this.csHandler.hasDisconnectingCall()) {
            this.phone.log(10000000, 196792);
            this.handleResult(n);
        }
    }

    public void responseRestoreFactorySettings(int n) {
        this.phone.log(10000000, 196793, (long)n);
        this.restoringFactorySettings = false;
        this.handleResult(n);
    }

    public void responseTelPower(int n) {
        this.phone.log(10000000, 196794, (long)n);
        this.switchingPower = false;
        this.handleResult(n);
    }

    public void updateNADTemperature(NADTemperatureStruct nADTemperatureStruct, int n) {
        this.freq.log(10000000, 196795, (Object)nADTemperatureStruct);
        if (n != 1) {
            this.freq.log(10000000, 196796, (long)n);
            return;
        }
        this.nadTemperature = nADTemperatureStruct.getTelNADTemperature();
        this.nadTemperatureLevel = nADTemperatureStruct.getTelNADTemperatureLevel();
        this.freq.log(10000000, 196797, (Object)TelephoneListener.getNADTemperatureLevelStr(this.nadTemperatureLevel), (long)this.nadTemperature);
    }

    private static String getNADTemperatureLevelStr(int n) {
        switch (n) {
            case 3: {
                return "high";
            }
            case 0: {
                return "normal";
            }
            case 1: {
                return "undercooled";
            }
            case 2: {
                return "critical";
            }
            case 4: 
        }
        return "unknown";
    }

    public void asyncException(int n, String string, int n2) {
        this.phone.log(10000, 196798, (Object)string, (long)n, (long)n2);
    }

    public void updateServiceCodeType(ServiceCodeTypeStruct serviceCodeTypeStruct, int n) {
        if (n != 1) {
            this.phone.log(10000000, 196799, (long)n);
            return;
        }
        this.phone.log(10000000, 196800, (Object)serviceCodeTypeStruct);
        if (serviceCodeTypeStruct == null) {
            this.phone.log(10000, 196801);
            return;
        }
        if (!PhoneApplication.getInstance().getDialingHandler().isCallInitiated()) {
            this.phone.log(10000000, 196802);
            return;
        }
        this.serviceCode = serviceCodeTypeStruct.getTelServiceCode();
        int n2 = serviceCodeTypeStruct.getTelServiceCodeRequestType();
        this.phone.log(10000000, 196803, (Object)this.serviceCode, (Object)this.displayRequestType(n2), (long)n2);
        this.numberType = serviceCodeTypeStruct.getTelDialNumberType();
        if (this.isServiceCodeRequested()) {
            ModelAccess.setAdrWaitForDialingModel(1, 1);
            ModelAccess.setSupplServiceRequestStateModel(0, 0);
            ModelAccess.setSupplServiceStateModel();
            return;
        }
    }

    private String displayRequestType(int n) {
        switch (n) {
            case 1: {
                return "activation";
            }
            case 2: {
                return "deactivation";
            }
            case 5: {
                return "erasure";
            }
            case 3: {
                return "interrogation";
            }
            case 4: {
                return "registration";
            }
            case 0: 
        }
        return "unknown";
    }

    boolean isServiceCodeRequested() {
        return this.numberType != 0;
    }

    boolean isUSSDRequested() {
        return this.numberType == 1;
    }

    public void updateSuppServiceResponse(SuppServiceResponseStruct suppServiceResponseStruct, int n) {
        if (n != 1) {
            this.phone.log(10000000, 196804, (long)n);
            return;
        }
        this.phone.log(100000, 196805, (Object)suppServiceResponseStruct);
    }

    public void responseChangeCode(int n, int n2) {
        this.phone.log(10000000, 196806, (long)n, (long)n2);
        SetupListener.getInstance().responseChangeCode(n, n2);
    }

    public void responseCallWaiting(CWResult[] cWResultArray, int n) {
        this.phone.log(10000000, 196808, (Object)GCFList.arrayToString(cWResultArray, false), (long)n);
        if (n != 0) {
            this.phone.log(100000, 196809, (long)n);
            this.ussdHandler.handleErrorCallWaiting(SetupListener.getInstance().getCallWaitingMode());
            return;
        }
        this.ussdHandler.responseCallWaiting(cWResultArray);
    }

    public void responseCallForward(CFData2[] cFData2Array, int n) {
        this.phone.log(10000000, 196810, (Object)GCFList.arrayToString(cFData2Array, false), (long)n);
        if (n != 0) {
            this.phone.log(100000, 196811, (long)n);
            ModelAccess.setCallDivertingStateModel(2, -1);
            return;
        }
        this.ussdHandler.responseCallForward(cFData2Array);
    }

    public void responseFacilityLock(FACData2[] fACData2Array, int n) {
        this.phone.log(10000000, 196812, (Object)GCFList.arrayToString(fACData2Array, false), (long)n);
        this.ussdHandler.responseFacilityLock(fACData2Array, n);
    }

    public void responseCLIR(int n, int n2, int n3) {
        this.phone.log(10000000, 196813, (long)n, (long)n2, (long)n3);
        this.ussdHandler.responseCLIR(n, n2, n3);
    }

    public void responseServiceCodeAbort(int n) {
        this.phone.log(10000000, 196814, (long)n);
        this.handleResult(n);
    }

    public void updateCradlePlugInState(int n, int n2) {
        if (n2 != 1) {
            this.phone.log(10000000, 196623, (long)n2);
            return;
        }
        this.phone.log(10000000, 196815);
        switch (n) {
            case 0: {
                ModelAccess.setCradleModel(0);
                break;
            }
            case 1: {
                ModelAccess.setCradleModel(0);
                break;
            }
            case 2: 
            default: {
                this.phone.log(10000000, 196816, (long)n);
                ModelAccess.setCradleModel(0);
            }
        }
    }

    public void updateConferenceCallID(int n, int n2) {
        if (n2 != 1) {
            this.freq.log(10000000, 196817, (long)n2);
            return;
        }
        this.freq.log(10000000, 196818, (long)n);
        this.ccID = n;
    }

    public void updateTelEmerNumsAttr(String[] stringArray, int n) {
        if (n != 1) {
            this.phone.log(10000000, 196819, (long)n);
            return;
        }
        this.phone.log(10000000, 196820, (Object)GCFList.arrayToString(stringArray, false));
        PhoneApplication.getInstance().getDialingHandler().setEmergencyNumbers(stringArray);
    }

    public void updateCDMAThreeWayCallingSetting(boolean bl, int n) {
        this.phone.log(10000000, "updateCDMAThreeWayCallingSetting: value=%1", bl);
        if (n != 1) {
            this.phone.log(10000000, "updateCDMAThreeWayCallingSetting: validFlag=%1 => NOP!", (long)n);
            return;
        }
        ModelAccess.setTelUser3WayModel(bl ? 0 : 1);
    }

    public void updateClampSState(boolean bl) {
        this.clampSState = bl;
        this.phone.log(10000000, 196821, this.clampSState);
        this.triggerAutoPINEntry();
    }

    public void updateClamp15State(boolean bl) {
        this.clamp15State = bl;
        this.phone.log(10000000, 196822, this.clamp15State);
        if (!bl) {
            this.phone.log(10000000, 196823);
            this.csHandler.cancelAutoAnswerTimer();
            this.csHandler.cancelAutoRedialTimer();
        }
    }

    public void updateClampXState(boolean bl) {
        this.clampXState = bl;
        this.phone.log(10000000, 196824, this.clampXState);
    }

    void handleResult(int n) {
        switch (n) {
            case 0: {
                this.phone.log(10000000, 196825);
                return;
            }
            case 5: {
                this.phone.log(100000, 196826);
                break;
            }
            case 3: {
                this.phone.log(100000, 196827);
                this.displayErrorScreen("Function not supported by network", 2);
                return;
            }
            case 2: {
                this.phone.log(100000, 196828);
                this.displayErrorScreen("Function not supported by phone", 1);
                return;
            }
            case 1: {
                this.phone.log(100000, 196829);
                break;
            }
            case 9: {
                this.phone.log(100000, 196830);
                break;
            }
            case 13: {
                this.phone.log(100000, 196831);
                break;
            }
            case 12: {
                this.phone.log(100000, 196832);
                break;
            }
            case 7: {
                this.phone.log(100000, 196833);
                break;
            }
            case 10: {
                this.phone.log(100000, 196834);
                break;
            }
            case 6: {
                this.phone.log(100000, 196835);
                this.displayErrorScreen("Service busy", 3);
                return;
            }
            case 8: {
                this.phone.log(100000, 196836);
                break;
            }
            case 11: {
                this.phone.log(100000, 196837);
                break;
            }
            case 4: {
                this.phone.log(100000, 196838);
                break;
            }
            default: {
                this.phone.log(10000, 196839, (long)n);
            }
        }
        this.displayErrorScreen("Generic error", 4);
    }

    private void displayErrorScreen(String string, int n) {
        this.phone.log(10000000, 196840, (Object)string);
        ModelAccess.setErrorStateModel(n);
        this.phone.log(10000000, "displayErrorScreen: Showing phone error popup!");
        this.hmi.showPopup(30013);
        this.hmi.fireSMEvent(1, 30014);
    }

    private int retrievePhoneStatus() {
        PhoneModelBank phoneModelBank = ModelAccess.getModels();
        int n = phoneModelBank.powerStateChoice.getValue();
        int n2 = phoneModelBank.lockStateChoice.getValue();
        this.phone.log(10000000, 196841, (long)n, (long)n2, (long)this.regState);
        switch (n) {
            case 1: 
            case 2: 
            case 3: 
            case 4: 
            case 6: 
            case 7: 
            case 8: 
            case 14: {
                return 0;
            }
            case 10: {
                return this.retrieveReconnectingPhoneStatus();
            }
            case 5: {
                return 1;
            }
        }
        this.phone.log(10000000, 196842, (long)n);
        switch (n2) {
            case 1: 
            case 2: 
            case 9: {
                return 2;
            }
            case 4: 
            case 5: {
                return 3;
            }
            case 3: 
            case 6: 
            case 10: 
            case 51: 
            case 53: {
                return 1;
            }
        }
        this.phone.log(10000000, 196843, (long)n2);
        switch (this.regState) {
            case 5: {
                return 4;
            }
            case 0: 
            case 1: 
            case 2: 
            case 3: 
            case 4: {
                return 5;
            }
        }
        this.phone.log(10000000, "retrievePhoneStatus: Unhandled regState %1, returning PHONE_STATUS_ACTIVE!", (long)this.regState);
        return 5;
    }

    private int retrieveReconnectingPhoneStatus() {
        int n = SysConst.getSysConst(56);
        this.phone.log(10000000, 196845, (long)n);
        switch (n) {
            case 0: {
                return 0;
            }
            case 1: {
                return 1;
            }
        }
        this.phone.log(10000, 196846, (long)n);
        return 0;
    }

    public boolean hasNetwork() {
        return this.regState == 1 || this.regState == 2;
    }

    public CallStateHandler getCSHandler() {
        return this.csHandler;
    }

    public TelFeatureHandler getFeatureHandler() {
        return this.featureHandler;
    }

    USSDHandler getUSSDHandler() {
        return this.ussdHandler;
    }

    int getHandsFreeMode() {
        return this.handsFreeMode;
    }

    public int getTelMode() {
        return this.telMode;
    }

    void setTelMode(int n) {
        this.telMode = n;
    }

    void setHandsFreeMode(int n) {
        this.handsFreeMode = n;
    }

    public int getNADState() {
        return this.nadState;
    }

    public int getActivationState() {
        return this.actState;
    }

    int getNetworkType() {
        return this.networkType;
    }

    int getRegState() {
        return this.regState;
    }

    void setRegState(int n) {
        this.regState = n;
        this.phone.log(10000000, 196847, (long)this.regState);
    }

    boolean getClamp15State() {
        return this.clamp15State;
    }

    boolean getClampSState() {
        return this.clampSState;
    }

    String getHfpVersion() {
        return this.hfpVersion;
    }

    public void setReconnecting(boolean bl) {
        this.reconnecting = bl;
        if (bl) {
            this.bench.log(100000, 196848);
        }
    }

    int getRetryCounter() {
        return this.retryCounter;
    }

    int getSignalQuality() {
        return this.signalQuality;
    }

    int getNumberType() {
        return this.numberType;
    }

    public int getLockState() {
        return this.lockState;
    }

    int getCcID() {
        return this.ccID;
    }

    public void setEnteringManualPIN(boolean bl) {
        this.phone.log(10000000, 196849, bl);
        this.enteringManualPIN = bl;
    }

    boolean isRestoringFactorySettings() {
        return this.restoringFactorySettings;
    }

    void setRestoringFactorySettings(boolean bl) {
        this.phone.log(10000000, 196850, bl);
        this.restoringFactorySettings = bl;
    }

    boolean isSwitchingPower() {
        return this.switchingPower;
    }

    void setSwitchingPower(boolean bl) {
        this.phone.log(10000000, 196851, bl);
        this.switchingPower = bl;
    }

    boolean isReplacing() {
        return this.replacing;
    }

    void setReplacing(boolean bl) {
        this.phone.log(10000000, 196852, bl);
        this.replacing = bl;
    }

    public void processPowerEvent(int n) {
        if (n == 3) {
            this.phone.log(10000000, 196853);
            this.isSystemInPowerstateStandby = true;
            this.updateActivationState();
        } else {
            this.phone.log(10000000, 196854);
            this.isSystemInPowerstateStandby = false;
        }
    }
}

