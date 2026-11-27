/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.phone.app;

import de.audi.atip.hmi.HMIService;
import de.audi.atip.log.LogChannel;
import de.audi.atip.power.PowerManager;
import de.audi.atip.sds.GCFList;
import de.audi.atip.timer.Timer;
import de.audi.atip.timer.TimerListener;
import de.audi.tghu.addressbook.app.common.ADBPhoneUtils;
import de.audi.tghu.phone.app.AudioHandler;
import de.audi.tghu.phone.app.DialingHandler;
import de.audi.tghu.phone.app.ModelAccess;
import de.audi.tghu.phone.app.PhoneApplication;
import de.audi.tghu.phone.app.PhoneHMIApplication;
import de.audi.tghu.phone.app.PhoneModelBank;
import de.audi.tghu.phone.app.TelFeatureHandler;
import de.audi.tghu.phone.app.TelephoneListener;
import de.audi.tghu.phone.app.common.PhoneBTGateway;
import de.audi.tghu.phone.app.common.PhoneUtils;
import de.audi.tghu.phone.app.sds.PhoneSDSHandler;
import de.audi.tghu.phone.app.sds.PhoneSDSProxy;
import java.util.ArrayList;
import org.dsi.ifc.telephone.CallInformation;

public class CallStateHandler
implements TimerListener {
    static final int ACTIVE_CONFERENCE = 262144;
    static final int ACTIVE_SINGLE = 32768;
    static final int DIALING = 4096;
    static final int DISCONNECTING = 512;
    static final int ON_HOLD_CONFERENCE = 64;
    static final int ON_HOLD_SINGLE = 8;
    static final int RINGING = 1;
    static final int IDLE = 0;
    private static final int[] callStateTable = new int[]{0, 0, 32768, 1, 4096, 2, 512, 3, 4104, 4, 32776, 5, 4160, 6, 262144, 7, 33280, 8, 520, 9, 33288, 10, 262656, 11, 262664, 12, 576, 13, 33344, 14, 1, 15, 513, 15, 4097, 15, 32769, 16, 262145, 26, 9, 17, 65, 18, 32777, 19, 262153, 20, 32833, 21, 64, 22, 262152, 23, 32832, 24, 8, 25};
    private static final int[] connectedTransitions = new int[]{3, 1, 1, 1, 9, 5, 7, 5, 10, 5, 8, 7, 15, 7, 16, 24, 7, 24};
    private static final int[] waitingTransitions = new int[]{10, 5, 6, 1, 6, 5, 7, 5, 1, 1};
    private static final int[] spellerTransitions = new int[]{2, 25, 5, 1, 12, 22, 14, 7, 8, 5, 8, 8, 8, 9, 15, 8, 15, 11, 15, 9, 15, 13};
    private static final int[] dialingTransitions = new int[]{3, 3, 9, 9, 16, 13};
    private LogChannel app;
    private LogChannel phone;
    private CallInformation[] calls;
    private int autoRedialCount;
    private Timer autoRedialTimer;
    private Timer autoAnswerTimer;
    private Thread waitForIdleThread;
    private int octalCallStateValue;
    private int mpCallState;
    private PowerManager powerManager;
    private HMIService hmi;
    private boolean dialingForAutoRedial = false;
    private boolean leavePhone = false;

    CallStateHandler(LogChannel logChannel, LogChannel logChannel2, PowerManager powerManager, HMIService hMIService) {
        this.app = logChannel;
        this.phone = logChannel2;
        this.powerManager = powerManager;
        this.hmi = hMIService;
        this.autoRedialCount = 0;
        this.autoRedialTimer = new Timer((String)"AppPhoneAutoRedialTimer", (int)5, (LogChannel)this.app, (TimerListener)this, (long)75000L, (boolean)true);
        this.autoAnswerTimer = new Timer((String)"AppPhoneAutoAnswerTimer", (int)5, (LogChannel)this.app, (TimerListener)this, (long)10000L, (boolean)true);
        this.calls = new CallInformation[8];
        this.initCallStateFlags();
        this.waitForIdleThread = null;
        this.app.log((int)10000000, (int)196855);
    }

    private boolean getCallStateFlag(int n) {
        return (n & this.octalCallStateValue) == n;
    }

    private void setCallStateFlags(int n, boolean bl) {
        if (bl) {
            this.octalCallStateValue = this.octalCallStateValue | n;
        } else {
            this.octalCallStateValue = this.octalCallStateValue & n;
        }
        int n2 = callStateTable.length;
        for (int i = 0; i < n2 - 1; i += 2) {
            if (this.octalCallStateValue == callStateTable[i]) {
                this.mpCallState = callStateTable[i + 1];
                return;
            }
        }
        this.mpCallState = -1;
    }

    void setCallStateFlags(int n) {
        this.setCallStateFlags((int)n, (boolean)true);
    }

    void initCallStateFlags() {
        this.setCallStateFlags((int)0, (boolean)false);
        this.phone.log((int)10000000, (int)196856);
    }

    public String displayCallStateFlags() {
        return "active call:        " + this.getCallStateFlag((int)32768) + "\ndialing call:       " + this.getCallStateFlag((int)4096) + "\ndisconnecting call: " + this.getCallStateFlag((int)512) + "\non-hold call:       " + this.getCallStateFlag((int)8) + "\nringing call:       " + this.getCallStateFlag((int)1) + "\nactive conference:  " + this.getCallStateFlag((int)262144) + "\non-hold conference: " + this.getCallStateFlag((int)64) + "\n   => MPCallState = " + this.mpCallState;
    }

    private CallInformation[] filterCalls(CallInformation[] callInformationArray, int n) {
        Integer[] objectArray = CallStateHandler.getCallStates(callInformationArray, (int)n);
        this.phone.log((int)10000000, (int)196857, (Object)GCFList.arrayToString(objectArray, (boolean)false));
        int n2 = objectArray.length;
        ArrayList arrayList = new ArrayList();
        int n3 = callInformationArray.length;
        for (int i = 0; i < n2; ++i) {
            int n4 = objectArray[i].intValue();
            int n5 = 0;
            int n6 = n;
            for (int j = 0; j < n3; ++j) {
                CallInformation callInformation = callInformationArray[j];
                short s = callInformation.getTelCallID();
                if (s != n) {
                    if (callInformation.getTelCallState() != n4) {
                        continue;
                    }
                    if (s < n6) {
                        n6 = (int)s;
                        n5 = j;
                    }
                }
            }
            if (!(n6 >= n)) {
                this.phone.log((int)10000000, (int)196858, (long)((long)n6), (long)((long)n4));
                arrayList.add((Object)callInformationArray[n5]);
            }
        }
        return (CallInformation[])(Object)arrayList.toArray(new CallInformation[arrayList.size()]);
    }

    private static Integer[] getCallStates(CallInformation[] callInformationArray, int n) {
        ArrayList arrayList = new ArrayList();
        int n2 = callInformationArray.length;
        for (int i = 0; i < n2; ++i) {
            CallInformation callInformation = callInformationArray[i];
            short s = callInformation.getTelCallID();
            if (s == n) {
                continue;
            }
            Integer n3 = new Integer(callInformation.getTelCallState());
            if (!arrayList.contains(n3)) {
                arrayList.add(n3);
            }
        }
        return (Integer[])(Object)arrayList.toArray(new Integer[arrayList.size()]);
    }

    private void setCallModels(CallInformation[] callInformationArray, int n) {
        ModelAccess.initDurationModels();
        CallInformation[] objectArray = this.filterCalls(callInformationArray, n);
        this.phone.log(10000000, 196859, (Object)GCFList.arrayToString(objectArray, true));
        int n2 = objectArray.length;
        for (int i = 0; i < n2; ++i) {
            String string = objectArray[i].getTelRemName();
            String string2 = objectArray[i].getTelRemNumber();
            String string3 = ADBPhoneUtils.getDisplayName(string, string2);
            String string4 = PhoneUtils.getDisplayNumber(string3, string2);
            this.setCallModel(objectArray[i].getTelCallID(), objectArray[i].getTelCallState(), objectArray[i].getTelCallType(), objectArray[i].getTelMpty(), string3, string4);
        }
    }

    private void setCallModel(int n, int n2, int n3, int n4, String string, String string2) {
        this.app.log((int)10000000, (int)196860, (Object)(string + "/" + string2), (long)((long)n2), (long)((long)n));
        if (n3 == 3) {
            ModelAccess.setActiveNumberModel((String)string2);
        }
        String string3 = this.hmi.getText((int)37024);
        boolean bl = CallStateHandler.removeReplacingLabels();
        this.phone.log((int)10000000, (int)196861, (Object)(bl ? "Replace active and enhanced call state info NOT supported," : "NOT"));
        String string4 = bl ? "" : string;
        String string5 = bl ? "" : string2;
        switch (n2) {
            case 4: {
                ModelAccess.setTelIsActiveConferenceModel((int)(n4 == 1 ? 1 : 0));
                ModelAccess.setActiveNameModel((String)(n4 == 1 ? string3 : string4));
                ModelAccess.setActiveNumberModel((String)(n4 == 1 ? "" : string5));
                break;
            }
            case 1: 
            case 2: {
                ModelAccess.setDialingNameModel((String)string);
                ModelAccess.setDialingNumberModel((String)string2);
                break;
            }
            case 5: {
                ModelAccess.setTelIsActiveConferenceModel((int)(n4 == 1 ? 1 : 0));
                ModelAccess.setDisconnectingNameModel((String)(n4 == 1 ? string3 : string4));
                ModelAccess.setDisconnectingNumberModel((String)(n4 == 1 ? "" : string5));
                break;
            }
            case 6: {
                ModelAccess.setOnHoldNameModel((String)(n4 == 1 ? string3 : string));
                ModelAccess.setOnHoldNumberModel((String)(n4 == 1 ? "" : string2));
                break;
            }
            case 3: {
                ModelAccess.setIncomingNameModel((String)string);
                ModelAccess.setIncomingNumberModel((String)string2);
                break;
            }
            case 0: {
                this.phone.log((int)10000000, (int)196862);
                break;
            }
            default: {
                this.phone.log((int)10000, (int)196863, (long)((long)n2));
            }
        }
    }

    static boolean removeReplacingLabels() {
        TelephoneListener telephoneListener = TelephoneListener.getInstance();
        return telephoneListener.isReplacing() && !telephoneListener.getFeatureHandler().supportsEnhancedCallStateInfo();
    }

    void updateCallState(final CallInformation[] calls, final int n) {
        this.setCallModels(calls, n);
        this.calls = calls;
        this.initCallStateFlags();
        this.cancelAutoAnswerTimer();
        boolean b = false;
        if (calls == null || calls.length == 0) {
            this.phone.log(10000000, 196864);
        }
        else {
            for (int length = calls.length, i = 0; i < length; ++i) {
                final CallInformation callInformation = calls[i];
                final int telCallType = callInformation.getTelCallType();
                switch (telCallType) {
                    case 3: {
                        this.phone.log(10000000, 196865, callInformation.getTelCallID());
                        b = true;
                    }
                    case 0: {
                        this.updateCallStateFlags(callInformation);
                        break;
                    }
                    case 1:
                    case 2: {
                        this.phone.log(10000000, 196866, telCallType);
                        this.handleDataCall(callInformation);
                        break;
                    }
                    default: {
                        this.phone.log(10000, 196867, telCallType);
                        break;
                    }
                }
            }
        }
        this.phone.log(10000000, 196868);
        final TelephoneListener instance = TelephoneListener.getInstance();
        AudioHandler.getInstance().updateAudioScenario(instance.getTelMode(), instance.getHandsFreeMode(), instance.getFeatureHandler().supportsInbandRinging(), ModelAccess.getModels().muteMicrophoneChoice.getValue(), this.getPseudoMPCallState(), 1);
        this.handleCallStateModels(b);
    }

    private void handleCallStateModels(boolean bl) {
        int n = this.updateCallStateModel((boolean)bl);
        this.phone.log((int)10000000, (int)196869, (Object)new Boolean((boolean)bl), (long)((long)n), (long)((long)this.mpCallState));
        if (bl && this.mpCallState != 0) {
            this.phone.log((int)10000000, (int)196870);
            ModelAccess.setCallStateModelGroup((int)n, (int)1);
        } else if (n == 0) {
            this.phone.log((int)10000000, (String)"handleCallStateModels: All calls idle, setting call state model group AND leaving SOS context!");
            ModelAccess.setCallStateModelGroup((int)n, (int)0);
        } else if (n == 3 || n == 9 || n == 16) {
            ModelAccess.setCallStateModel((int)n);
            this.phone.log((int)10000000, (int)196871);
            ModelAccess.setAdrWaitForDialingModel((int)1, (int)1);
        } else if (n == -1) {
            this.phone.log((int)10000000, (int)196872);
        } else {
            this.phone.log((int)10000000, (int)196873);
            ModelAccess.setCallStateModel((int)n);
        }
        if (!CallStateHandler.isPopup((int)n)) {
            this.phone.log((int)10000000, (int)196874);
            PhoneHMIApplication.getInstance().removeCurrentPopup();
        } else {
            this.phone.log((int)10000000, (int)196875);
        }
    }

    private void handleDataCall(CallInformation callInformation) {
        if (callInformation.getTelCallState() == 3) {
            this.phone.log((int)10000000, (int)196876, (Object)callInformation);
            PhoneApplication.getInstance().hangup((int)callInformation.getTelCallID());
        }
    }

    private int updateCallStateDialing(boolean bl) {
        this.phone.log((int)10000000, (int)196877, (boolean)bl, (long)((long)this.mpCallState));
        switch (this.mpCallState) {
            case 2: {
                if (bl) {
                    this.phone.log((int)10000000, (int)196878);
                }
                return 3;
            }
            case 4: {
                return 9;
            }
            case 6: {
                return 16;
            }
        }
        this.phone.log((int)10000, (int)196879, (long)((long)this.mpCallState));
        return -1;
    }

    private int updateCallStateDisconnecting(boolean bl, boolean bl2) {
        this.phone.log((int)10000000, (int)196880, (boolean)bl, (boolean)bl2);
        this.phone.log((int)10000000, (int)196881, (long)((long)this.mpCallState));
        if (!this.triggerAutoRedialTimer()) {
            this.phone.log((int)10000000, (int)196882);
            this.cancelAutoRedialTimer();
        }
        PhoneHMIApplication phoneHMIApplication = PhoneHMIApplication.getInstance();
        switch (this.mpCallState) {
            case 3: {
                if (bl) {
                    this.phone.log((int)10000000, (int)196883);
                    return 4;
                }
                phoneHMIApplication.showPopup((int)30003, (boolean)bl2);
                return 4;
            }
            case 8: 
            case 9: 
            case 10: {
                phoneHMIApplication.showPopup((int)30002, (boolean)bl2);
                return 11;
            }
            case 11: 
            case 12: 
            case 13: 
            case 14: {
                phoneHMIApplication.showPopup((int)30001, (boolean)bl2);
                return 13;
            }
        }
        this.phone.log((int)10000, (int)196884, (long)((long)this.mpCallState));
        return -1;
    }

    private int updateCallStateRinging(boolean bl) {
        this.phone.log((int)10000000, (int)196885, (boolean)bl, (long)((long)this.mpCallState));
        this.cancelAutoRedialTimer();
        PhoneSDSHandler phoneSDSHandler = PhoneSDSProxy.getInstance().getSDSHandler();
        if (ModelAccess.getModels().isPhoneActiveChoice.getValue() == 0) {
            phoneSDSHandler.pauseSDS();
        } else {
            phoneSDSHandler.silentAbort();
        }
        PhoneHMIApplication phoneHMIApplication = PhoneHMIApplication.getInstance();
        TelFeatureHandler telFeatureHandler = TelephoneListener.getInstance().getFeatureHandler();
        int n = ModelAccess.getModels().telModeChoice.getValue();
        switch (this.mpCallState) {
            case 15: {
                this.triggerAutoAnswerTimer();
                if (telFeatureHandler.supportsResponseAndHold()) {
                    this.phone.log((int)10000000, (int)196886);
                    phoneHMIApplication.showPopup((int)30004, (boolean)bl);
                } else {
                    this.phone.log((int)10000000, (int)196887);
                    phoneHMIApplication.showPopup((int)30009, (boolean)bl);
                }
                return 1;
            }
            case 17: 
            case 18: {
                this.triggerAutoAnswerTimer();
                this.phone.log((int)10000000, (int)196888);
                phoneHMIApplication.showPopup((int)30007, (boolean)bl);
                return 7;
            }
            case 16: 
            case 26: {
                if (n == 1 || telFeatureHandler.supportsEnhancedCallStateInfo()) {
                    this.phone.log((int)10000000, (int)196889);
                    phoneHMIApplication.showPopup((int)30006, (boolean)bl);
                } else {
                    this.phone.log((int)10000000, (int)196890);
                    phoneHMIApplication.showPopup((int)30005, (boolean)bl);
                }
                return 6;
            }
            case 19: 
            case 20: 
            case 21: {
                this.phone.log((int)10000000, (int)196891);
                phoneHMIApplication.showPopup((int)30008, (boolean)bl);
                return 10;
            }
        }
        this.phone.log((int)10000, (int)196892, (long)((long)this.mpCallState));
        return -1;
    }

    void cancelAutoRedialTimer() {
        if (this.autoRedialTimer.isRunning()) {
            this.app.log((int)10000000, (int)196893);
            this.autoRedialTimer.cancel();
        }
        if (ModelAccess.getModels().callStateChoice.getValue() == 17) {
            this.app.log((int)10000000, (int)196894);
            ModelAccess.setCallStateModel((int)0);
        }
        this.setDialingForAutoRedial((boolean)false);
        this.autoRedialCount = 0;
    }

    boolean triggerAutoRedialTimer() {
        TelephoneListener telephoneListener = TelephoneListener.getInstance();
        if (!telephoneListener.getClamp15State()) {
            this.app.log((int)10000000, (int)196895);
            return false;
        }
        PhoneModelBank phoneModelBank = ModelAccess.getModels();
        int n = phoneModelBank.errorChoice.getValue();
        if (n != 3) {
            this.app.log((int)10000000, (int)196896, (long)((long)n), (long)3L);
            return false;
        }
        if (this.mpCallState != 3) {
            this.app.log((int)10000000, (int)196897);
            return false;
        }
        if (!this.dialingForAutoRedial) {
            this.app.log((int)10000000, (int)196898);
            return false;
        }
        if (phoneModelBank.autoRedialChoice.getValue() == 0) {
            this.app.log((int)10000000, (int)196899);
            return false;
        }
        if (this.autoRedialCount >= 4) {
            this.app.log((int)10000000, (int)196900, (long)((long)this.autoRedialCount));
            return false;
        }
        this.app.log((int)10000000, (int)196901, (long)((long)this.autoRedialCount));
        ++this.autoRedialCount;
        if (!this.autoRedialTimer.isRunning()) {
            this.autoRedialTimer.start();
        }
        return true;
    }

    void cancelAutoAnswerTimer() {
        if (this.autoAnswerTimer.isRunning()) {
            this.app.log((int)10000000, (int)196902);
            this.autoAnswerTimer.cancel();
        }
    }

    private boolean triggerAutoAnswerTimer() {
        TelephoneListener telephoneListener = TelephoneListener.getInstance();
        if (!telephoneListener.getClamp15State()) {
            this.app.log((int)10000000, (int)196903);
            return false;
        }
        if (ModelAccess.getModels().autoAnswerChoice.getValue() == 0) {
            this.app.log((int)10000000, (int)196904);
            return false;
        }
        this.app.log((int)10000000, (int)196905);
        this.cancelAutoAnswerTimer();
        this.autoAnswerTimer.start();
        return true;
    }

    private int updateCallStateIdle() {
        this.phone.log((int)10000000, (int)196906);
        PhoneHMIApplication phoneHMIApplication = PhoneHMIApplication.getInstance();
        if (ModelAccess.getModels().callStateChoice.getValue() == 0 && !phoneHMIApplication.isPhonePopupShown()) {
            this.phone.log((int)10000000, (int)196907);
            return -1;
        }
        this.phone.log((int)10000000, (String)"updateCallStateIdle: Removing (entertainment) mute icon in phone status bar!");
        ModelAccess.setPhoneMuteModel((int)0);
        ModelAccess.initDTMFSpeller();
        int n = -1;
        if (this.autoRedialTimer.isRunning()) {
            this.phone.log((int)10000000, (int)196908);
            n = 17;
        } else {
            PhoneApplication.getInstance().getDialingHandler().setCallInitiated((boolean)false);
            PhoneBTGateway.getInstance().updateCallStateIdle((boolean)true);
            if (this.leavePhone) {
                this.leavePhone = false;
                this.phone.log((int)10000000, (int)196909);
                this.hmi.fireSMEvent((int)0, (int)1059);
            } else {
                this.phone.log((int)10000000, (int)196910);
            }
            n = 0;
        }
        TelephoneListener.getInstance().setReplacing((boolean)false);
        if (this.waitForIdleThread != null) {
            this.waitForIdleThread.interrupt();
        }
        return n;
    }

    private void updateCallStateFlags(CallInformation callInformation) {
        this.phone.log((int)10000000, (int)196911, (Object)callInformation);
        short s = callInformation.getTelCallID();
        int n = callInformation.getTelCallState();
        switch (n) {
            case 4: {
                if (PhoneUtils.isConferenceCall((CallInformation)callInformation)) {
                    this.phone.log((int)10000000, (int)196912, (long)((long)s));
                    this.setCallStateFlags((int)262144);
                    break;
                }
                this.phone.log((int)10000000, (int)196913, (long)((long)s));
                this.setCallStateFlags((int)32768);
                break;
            }
            case 1: 
            case 2: {
                this.phone.log((int)10000000, (int)196914, (long)((long)s));
                this.setCallStateFlags((int)4096);
                break;
            }
            case 5: {
                if (PhoneUtils.isConferenceCall((CallInformation)callInformation)) {
                    this.phone.log((int)10000000, (int)196915, (long)((long)s));
                } else {
                    this.phone.log((int)10000000, (int)196916, (long)((long)s));
                }
                this.setCallStateFlags((int)512);
                break;
            }
            case 6: {
                if (PhoneUtils.isConferenceCall((CallInformation)callInformation)) {
                    this.phone.log((int)10000000, (int)196917, (long)((long)s));
                    this.setCallStateFlags((int)64);
                    break;
                }
                this.phone.log((int)10000000, (int)196918, (long)((long)s));
                this.setCallStateFlags((int)8);
                break;
            }
            case 0: {
                this.phone.log((int)10000000, (int)196919, (long)((long)s));
                break;
            }
            case 3: {
                this.phone.log((int)10000000, (int)196920, (long)((long)s));
                this.setCallStateFlags((int)1);
                break;
            }
            default: {
                this.phone.log((int)10000, (int)196921, (long)((long)n));
            }
        }
    }

    private int updateCallStateModel(boolean bl) {
        this.phone.log((int)10000000, (int)196922, (Object)this.displayCallStateFlags());
        PhoneBTGateway.getInstance().updateCallStateIdle((this.mpCallState == 0));
        this.triggerConnectedScreen();
        this.triggerMicDemuting();
        this.triggerInitSpeller();
        this.triggerAcceptEvents();
        this.triggerAbortSDS();
        int n = -1;
        switch (this.mpCallState) {
            case 0: {
                n = this.updateCallStateIdle();
                break;
            }
            case 1: {
                n = 2;
                break;
            }
            case 5: {
                n = 8;
                break;
            }
            case 7: {
                n = 12;
                break;
            }
            case 22: {
                n = 14;
                break;
            }
            case 23: 
            case 24: {
                n = 15;
                break;
            }
            case 25: {
                n = 5;
                break;
            }
            case 2: 
            case 4: 
            case 6: {
                n = this.updateCallStateDialing((boolean)bl);
                break;
            }
            case 3: 
            case 8: 
            case 9: 
            case 10: 
            case 11: 
            case 12: 
            case 13: 
            case 14: {
                n = this.updateCallStateDisconnecting((boolean)bl, (boolean)false);
                break;
            }
            case 15: 
            case 16: 
            case 17: 
            case 18: 
            case 19: 
            case 20: 
            case 21: 
            case 26: {
                n = this.updateCallStateRinging((boolean)false);
                break;
            }
            default: {
                this.phone.log((int)10000, (int)196923, (long)((long)this.mpCallState));
            }
        }
        this.triggerExtendedPowerState();
        return n;
    }

    private static boolean isPopup(int n) {
        return n == 10 || n == 6 || n == 6 || n == 7 || n == 1 || n == 13 || n == 4 || n == 11;
    }

    private void triggerExtendedPowerState() {
        if (this.mpCallState != 0) {
            this.phone.log((int)10000000, (int)196924);
            this.powerManager.setExtendedPowerState((int)104);
        } else {
            this.phone.log((int)10000000, (int)196925);
            this.powerManager.setExtendedPowerState((int)105);
        }
    }

    private void triggerConnectedScreen() {
        if (this.newCallConnected()) {
            this.phone.log((int)10000000, (int)196926);
            ModelAccess.setNewCallStartedModel((int)1);
        } else {
            this.phone.log((int)10000000, (int)196927);
        }
    }

    private boolean newCallConnected() {
        int n = ModelAccess.getModels().callStateChoice.getValue();
        this.phone.log((int)10000000, (int)196928, (long)((long)n), (long)((long)this.mpCallState));
        int n2 = connectedTransitions.length - 1;
        for (int i = 0; i < n2; i += 2) {
            if (!(n != connectedTransitions[i] || this.mpCallState != connectedTransitions[i + 1])) {
                this.phone.log((int)10000000, (int)196929);
                return true;
            }
        }
        this.phone.log((int)10000000, (int)196930);
        return false;
    }

    private void triggerMicDemuting() {
        if (ModelAccess.getModels().muteMicrophoneChoice.getValue() == 0) {
            this.phone.log((int)10000000, (int)196931);
            return;
        }
        if (this.mpCallState == 15 || this.hasDialingCall() || this.waitingCallBecomesActive()) {
            this.phone.log((int)10000000, (int)196932);
            PhoneApplication.getInstance().switchMuteState((int)1);
        } else {
            this.phone.log((int)10000000, (int)196933);
        }
    }

    private void triggerInitSpeller() {
        if (this.mpCallState == 1 || this.mpCallState == 7 || this.spellerTypeChanges() || this.waitingCallBecomesActive()) {
            this.phone.log((int)10000000, (int)196934);
            ModelAccess.initNumberAndDTMFSpeller();
        } else {
            this.phone.log((int)10000000, (int)196935);
        }
    }

    private void triggerAcceptEvents() {
        if (this.waitingCallBecomesActive()) {
            this.phone.log((int)10000000, (int)196936);
            TelephoneListener.getInstance().fireAcceptEvents();
        } else {
            this.phone.log((int)10000000, (int)196937);
        }
    }

    private void triggerAbortSDS() {
        if (this.waitingCallBecomesActive()) {
            this.phone.log((int)10000000, (String)"triggerAbortSDS: Aborting SDS!");
            PhoneSDSProxy.getInstance().getSDSHandler().silentAbort();
        } else {
            this.phone.log((int)10000000, (String)"triggerAbortSDS: No valid call state (transitions) found, NOT aborting SDS!");
        }
    }

    private boolean spellerTypeChanges() {
        int n = ModelAccess.getModels().callStateChoice.getValue();
        this.phone.log((int)10000000, (int)196938, (long)((long)n), (long)((long)this.mpCallState));
        int n2 = spellerTransitions.length - 1;
        for (int i = 0; i < n2; i += 2) {
            if (!(n != spellerTransitions[i] || this.mpCallState != spellerTransitions[i + 1])) {
                this.phone.log((int)10000000, (int)196939);
                return true;
            }
        }
        this.phone.log((int)10000000, (int)196940);
        return false;
    }

    private boolean waitingCallBecomesActive() {
        int n = ModelAccess.getModels().callStateChoice.getValue();
        this.phone.log((int)10000000, (int)196941, (long)((long)n), (long)((long)this.mpCallState));
        int n2 = waitingTransitions.length - 1;
        for (int i = 0; i < n2; i += 2) {
            if (!(n != waitingTransitions[i] || this.mpCallState != waitingTransitions[i + 1])) {
                this.phone.log((int)10000000, (int)196942);
                return true;
            }
        }
        this.phone.log((int)10000000, (int)196943);
        return false;
    }

    private boolean dialingCallBecomesDisconnecting() {
        int n = ModelAccess.getModels().callStateChoice.getValue();
        this.phone.log((int)10000000, (String)"dialingCallBecomesDisconnecting: csModelValue=%1, mpCallState=%2", (long)((long)n), (long)((long)this.mpCallState));
        int n2 = dialingTransitions.length - 1;
        for (int i = 0; i < n2; i += 2) {
            if (!(n != dialingTransitions[i] || this.mpCallState != dialingTransitions[i + 1])) {
                this.phone.log((int)10000000, (String)"dialingCallBecomesDisconnecting: Transition for waiting call found!");
                return true;
            }
        }
        this.phone.log((int)10000000, (String)"dialingCallBecomesDisconnecting: Transition for waiting call was NOT found!");
        return false;
    }

    private int getPseudoMPCallState() {
        if (this.dialingCallBecomesDisconnecting()) {
            this.phone.log((int)10000000, (String)"getPseudoMPCallState: Dialing callState becomes disconnecting, returning (pseudo) dialing callState!");
            return 2;
        }
        this.phone.log((int)10000000, (String)"getPseudoMPCallState: Returning actual callState!");
        return this.mpCallState;
    }

    CallInformation getFirstConferenceCall() {
        int n;
        try {
            n = this.calls.length;
        }
        catch (NullPointerException nullPointerException) {
            this.phone.log((int)10000, (int)196944);
            return null;
        }
        CallInformation callInformation = null;
        boolean bl = false;
        for (int i = 0; i < n && !bl; ++i) {
            callInformation = this.calls[i];
            if (!(callInformation == null || callInformation.getTelMpty() != 1)) {
                bl = true;
            }
        }
        if (!bl) {
            this.phone.log((int)10000, (int)196945);
        }
        return callInformation;
    }

    public void fireTimer(Timer timer) {
        this.app.log((int)10000000, (int)196946, (Object)timer);
        if (timer == this.autoRedialTimer) {
            this.fireTimerAutoRedial();
            return;
        }
        if (timer == this.autoAnswerTimer) {
            this.fireTimerAutoAnswer();
            return;
        }
        this.app.log((int)10000, (int)196947, (Object)timer);
    }

    public void cancelTimer(Timer timer) {
        this.app.log((int)10000000, (int)196948, (Object)timer);
    }

    void fireTimerAutoRedial() {
        this.app.log((int)10000000, (int)196949);
        if (!TelephoneListener.getInstance().getClamp15State()) {
            this.app.log((int)10000000, (int)196950);
            return;
        }
        PhoneModelBank phoneModelBank = ModelAccess.getModels();
        if (phoneModelBank.autoRedialChoice.getValue() == 0) {
            this.app.log((int)10000000, (int)196951);
            return;
        }
        this.waitForIdle();
        String string = phoneModelBank.disconnectingNumberLabel.getText();
        if (string == null || string.equals((Object)"")) {
            this.app.log((int)10000000, (int)196952);
            string = phoneModelBank.disconnectingNameLabel.getText();
        }
        this.app.log((int)10000000, (int)196953, (Object)string);
        DialingHandler dialingHandler = PhoneApplication.getInstance().getDialingHandler();
        dialingHandler.setupNumberDialing((String)string);
        dialingHandler.handleDialing();
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    private void waitForIdle() {
        this.app.log(10000000, 196954);
        this.waitForIdleThread = Thread.currentThread();
        final long currentTimeMillis = System.currentTimeMillis();
        while (this.mpCallState != 0) {
            this.app.log(10000000, 196955, this.mpCallState, 0L);
            try {
                Thread.sleep(100L);
            }
            catch (final InterruptedException ex) {
                this.app.log(10000000, 196956, System.currentTimeMillis() - currentTimeMillis);
            }
        }
        synchronized (this) {
            Thread.interrupted();
            this.waitForIdleThread = null;
        }
    }

    private void fireTimerAutoAnswer() {
        this.app.log((int)10000000, (int)196957);
        if (!TelephoneListener.getInstance().getClamp15State()) {
            this.app.log((int)10000000, (int)196958);
            return;
        }
        if (ModelAccess.getModels().autoAnswerChoice.getValue() == 0) {
            this.app.log((int)10000000, (int)196959);
            return;
        }
        PhoneApplication phoneApplication = PhoneApplication.getInstance();
        switch (this.mpCallState) {
            case 15: 
            case 17: 
            case 18: {
                phoneApplication.accept((int)0);
                break;
            }
            case 16: 
            case 26: {
                phoneApplication.accept((int)2);
                break;
            }
            case 19: 
            case 20: 
            case 21: {
                phoneApplication.accept((int)1);
                break;
            }
            default: {
                this.app.log((int)10000, (int)196960, (long)((long)this.mpCallState));
            }
        }
    }

    CallInformation getSingleCall(int n, int n2, int n3) {
        this.app.log((int)10000000, (int)196961, (long)((long)n), (long)((long)n2), (long)((long)n3));
        if (this.calls == null || this.calls.length == 0) {
            this.app.log((int)10000, (int)196962);
            return null;
        }
        CallInformation callInformation = null;
        boolean bl = false;
        int n4 = this.calls.length;
        for (int i = 0; i < n4 && !bl; ++i) {
            callInformation = this.calls[i];
            int n5 = callInformation.getTelCallState();
            if (!(n5 != n && n5 != n2 || callInformation.getTelCallType() != n3 || callInformation.getTelMpty() != 0)) {
                bl = true;
            }
        }
        return callInformation;
    }

    CallInformation getSingleCall(int n, int n2) {
        return this.getSingleCall((int)n, (int)n, (int)n2);
    }

    CallInformation getCall(String string) {
        this.app.log((int)10000000, (int)196963, (Object)string);
        if (this.calls == null || this.calls.length == 0) {
            this.app.log((int)10000, (int)196964);
            return null;
        }
        CallInformation callInformation = null;
        boolean bl = false;
        int n = this.calls.length;
        for (int i = 0; i < n && !bl; ++i) {
            callInformation = this.calls[i];
            if (callInformation.getTelRemNumber().equals((Object)string)) {
                bl = true;
            }
        }
        return callInformation;
    }

    public boolean hasActiveCall() {
        return this.getCallStateFlag((int)262144) || this.getCallStateFlag((int)32768);
    }

    boolean hasDialingCall() {
        return this.getCallStateFlag((int)4096);
    }

    boolean hasActiveConferenceCall() {
        return this.getCallStateFlag((int)262144);
    }

    public boolean hasOnHoldCall() {
        return this.getCallStateFlag((int)8) || this.getCallStateFlag((int)64);
    }

    boolean hasOnHoldConferenceCall() {
        return this.getCallStateFlag((int)64);
    }

    boolean hasRingingCall() {
        return this.getCallStateFlag((int)1);
    }

    boolean hasDisconnectingCall() {
        return this.getCallStateFlag((int)512);
    }

    CallInformation findCall(final int n) {
        if (this.calls == null) {
            this.app.log(10000, 196965);
            return null;
        }
        for (int length = this.calls.length, i = 0; i < length; ++i) {
            final CallInformation callInformation = this.calls[i];
            if (callInformation == null) {
                this.phone.log(100000, 196966, i);
            }
            else if (callInformation.getTelCallID() == n) {
                return callInformation;
            }
        }
        return null;
    }

    void updatePopupCallStates() {
        final boolean b = ModelAccess.getModels().sosActiveChoice.getValue() == 1;
        if (this.hasRingingCall()) {
            this.app.log(10000000, 196967);
            this.updateCallStateRinging(true);
        }
        else if (this.hasDisconnectingCall()) {
            this.app.log(10000000, 196968);
            this.updateCallStateDisconnecting(b, true);
        }
        else {
            this.app.log(10000000, 196969);
        }
    }

    int getAutoRedialCount() {
        return this.autoRedialCount;
    }

    public CallInformation[] getCalls() {
        return this.calls;
    }

    int getMPCallState() {
        return this.mpCallState;
    }

    void setDialingForAutoRedial(boolean bl) {
        this.app.log((int)10000000, (int)196970, (boolean)bl);
        this.dialingForAutoRedial = bl;
    }

    void setLeavePhone(boolean bl) {
        if (this.mpCallState == 0) {
            this.app.log((int)10000000, (int)196971);
            return;
        }
        this.app.log((int)10000000, (int)196972, (boolean)bl);
        this.leavePhone = bl;
    }
}

