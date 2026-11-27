/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.tone.sm;

import de.audi.atip.hmi.model.ChoiceModel;
import de.audi.atip.statemachine.ActionProxy;
import de.audi.atip.statemachine.EventMediator;
import de.audi.atip.statemachine.SMServices;
import de.audi.atip.statemachine.ap.ToneActionProxy;
import de.audi.atip.statemachine.ap.TunerActionProxy;
import de.audi.tghu.statemachine.AbstractAppSMM;
import de.audi.tghu.statemachine.AbstractSMM;
import java.util.NoSuchElementException;

public class ToneSMM
extends AbstractAppSMM {
    public static final int TERMINAL_ID = 0;
    public static final String TERMINAL_NAME = "Main";
    public static final int MODULE_ID = 10;
    public static final String SMM_NAME = "ToneSMM";
    private ToneActionProxy ap0;
    private TunerActionProxy ap1;

    public ToneSMM() {
        super(0, TERMINAL_NAME, 10, SMM_NAME);
    }

    public ToneSMM(int n, String string) {
        super(0, TERMINAL_NAME, 10, SMM_NAME);
    }

    protected void init() {
        this.topLevelStateID = 100001;
        this.popupIDList = AbstractSMM.EMPTY_INT_LIST;
        this.popupPriorityList = AbstractSMM.EMPTY_INT_LIST;
        this.popupTopLevelStateIDList = AbstractSMM.EMPTY_INT_LIST;
        this.extStateIDList = new int[]{100001};
        this.extStateLabelList = new String[]{"AmplifierTLS"};
        this.incSlotList = AbstractSMM.EMPTY_INT_LIST;
        this.incSlotStateIDList = AbstractSMM.EMPTY_INT_LIST;
        this.initStates();
        this.initMediators();
        this.initTransitions();
    }

    private void initStates() {
        this.stateSuperstateList = new int[]{-1, -10, 100001, 100001, 100001, 100001, 100001, 100001, 100001, 100001, 100001, 100001, 100001, 100001, 100001, 100014, 100014, 100014, 100014, 100014, 100014, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1};
        this.stateDHSList = new int[]{-1, -1, 100002, 100005, 100012, 100013, 100013, 100003, 100008, 100001, 100006, 100009, 100007, 100004, -1, 100015, 100010, 100018, 100016, 100017, 100014, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1};
        this.stateFlagList = new int[]{0, 263, 4, 4, 0, 0, 0, 4, 0, 0, 0, 4, 0, 4, 1, 6, 2, 6, 6, 6, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
        this.stateTriggerEventList = new int[43][];
        this.stateOutTransList = new int[43][];
        this.stateTriggerEventList[1] = new int[]{2, 1, 121};
        this.stateOutTransList[1] = new int[]{100001, 100002, 100003};
        this.stateTriggerEventList[2] = new int[]{100003};
        this.stateOutTransList[2] = new int[]{100004};
        this.stateTriggerEventList[3] = new int[]{100005};
        this.stateOutTransList[3] = new int[]{100005};
        this.stateTriggerEventList[4] = new int[]{121, 100012};
        this.stateOutTransList[4] = new int[]{100006, 100007};
        this.stateTriggerEventList[5] = new int[]{121, 100011};
        this.stateOutTransList[5] = new int[]{100008, 100009};
        this.stateTriggerEventList[6] = new int[]{100011, 121};
        this.stateOutTransList[6] = new int[]{100010, 100011};
        this.stateTriggerEventList[7] = new int[]{100004};
        this.stateOutTransList[7] = new int[]{100012};
        this.stateTriggerEventList[9] = new int[]{100004, 100006, 100005, 100009, 100010, 100002, 100001, 121, 100003, 100007};
        this.stateOutTransList[9] = new int[]{100013, 100014, 100015, 100016, 100017, 100018, 100019, 100020, 100021, 100022};
        this.stateTriggerEventList[10] = new int[]{100011};
        this.stateOutTransList[10] = new int[]{100023};
        this.stateTriggerEventList[11] = new int[]{100007};
        this.stateOutTransList[11] = new int[]{100024};
        this.stateTriggerEventList[12] = new int[]{100012, 100011};
        this.stateOutTransList[12] = new int[]{100025, 100026};
        this.stateTriggerEventList[13] = new int[]{100006};
        this.stateOutTransList[13] = new int[]{100027};
        this.stateTriggerEventList[14] = new int[]{1, 100018};
        this.stateOutTransList[14] = new int[]{100028, 100044};
        this.stateTriggerEventList[15] = new int[]{121, 100015};
        this.stateOutTransList[15] = new int[]{100029, 100030};
        this.stateTriggerEventList[16] = new int[]{100013, 100016, 100015, 100014, 100017};
        this.stateOutTransList[16] = new int[]{100031, 100032, 100033, 100034, 100035};
        this.stateTriggerEventList[17] = new int[]{121, 100014};
        this.stateOutTransList[17] = new int[]{100036, 100037};
        this.stateTriggerEventList[18] = new int[]{121, 100016};
        this.stateOutTransList[18] = new int[]{100038, 100039};
        this.stateTriggerEventList[19] = new int[]{121, 100017};
        this.stateOutTransList[19] = new int[]{100040, 100041};
        this.stateTriggerEventList[20] = new int[]{121, 100013};
        this.stateOutTransList[20] = new int[]{100042, 100043};
        this.stateMediatorList = new int[43][];
    }

    private void initMediators() {
        this.mediatorList = new EventMediator[2];
    }

    private void initTransitions() {
        this.transFlagList = new int[]{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
        this.transTrgtStateList = new int[97][];
        this.transTrgtStateList[1] = new int[]{-10};
        this.transTrgtStateList[2] = new int[]{100009};
        this.transTrgtStateList[3] = this.transTrgtStateList[2];
        this.transTrgtStateList[4] = this.transTrgtStateList[2];
        this.transTrgtStateList[5] = this.transTrgtStateList[2];
        this.transTrgtStateList[6] = new int[]{100012};
        this.transTrgtStateList[7] = this.transTrgtStateList[6];
        this.transTrgtStateList[8] = this.transTrgtStateList[6];
        this.transTrgtStateList[9] = this.transTrgtStateList[6];
        this.transTrgtStateList[10] = new int[]{100010};
        this.transTrgtStateList[11] = this.transTrgtStateList[10];
        this.transTrgtStateList[12] = this.transTrgtStateList[2];
        this.transTrgtStateList[13] = new int[]{100007};
        this.transTrgtStateList[14] = new int[]{100013};
        this.transTrgtStateList[15] = new int[]{100003};
        this.transTrgtStateList[16] = new int[]{100008};
        this.transTrgtStateList[17] = this.transTrgtStateList[6];
        this.transTrgtStateList[18] = new int[]{100014};
        this.transTrgtStateList[19] = this.transTrgtStateList[10];
        this.transTrgtStateList[20] = new int[]{100001};
        this.transTrgtStateList[21] = new int[]{100002};
        this.transTrgtStateList[22] = new int[]{100011};
        this.transTrgtStateList[23] = new int[]{100006};
        this.transTrgtStateList[24] = this.transTrgtStateList[2];
        this.transTrgtStateList[25] = new int[]{100004};
        this.transTrgtStateList[26] = new int[]{100005};
        this.transTrgtStateList[27] = this.transTrgtStateList[2];
        this.transTrgtStateList[28] = new int[]{100016};
        this.transTrgtStateList[29] = this.transTrgtStateList[28];
        this.transTrgtStateList[30] = this.transTrgtStateList[28];
        this.transTrgtStateList[31] = new int[]{100020};
        this.transTrgtStateList[32] = new int[]{100018};
        this.transTrgtStateList[33] = new int[]{100015};
        this.transTrgtStateList[34] = new int[]{100017};
        this.transTrgtStateList[35] = new int[]{100019};
        this.transTrgtStateList[36] = this.transTrgtStateList[28];
        this.transTrgtStateList[37] = this.transTrgtStateList[28];
        this.transTrgtStateList[38] = this.transTrgtStateList[28];
        this.transTrgtStateList[39] = this.transTrgtStateList[28];
        this.transTrgtStateList[40] = this.transTrgtStateList[28];
        this.transTrgtStateList[41] = this.transTrgtStateList[28];
        this.transTrgtStateList[42] = this.transTrgtStateList[28];
        this.transTrgtStateList[43] = this.transTrgtStateList[28];
        this.transTrgtStateList[44] = this.transTrgtStateList[28];
        this.transTrgtFlagList = new int[97][];
        this.transTrgtFlagList[1] = new int[]{32};
        this.transTrgtFlagList[2] = new int[]{64};
        this.transTrgtFlagList[3] = new int[]{0};
        this.transTrgtFlagList[4] = this.transTrgtFlagList[3];
        this.transTrgtFlagList[5] = this.transTrgtFlagList[3];
        this.transTrgtFlagList[6] = this.transTrgtFlagList[3];
        this.transTrgtFlagList[7] = this.transTrgtFlagList[3];
        this.transTrgtFlagList[8] = this.transTrgtFlagList[3];
        this.transTrgtFlagList[9] = this.transTrgtFlagList[3];
        this.transTrgtFlagList[10] = this.transTrgtFlagList[3];
        this.transTrgtFlagList[11] = this.transTrgtFlagList[3];
        this.transTrgtFlagList[12] = this.transTrgtFlagList[3];
        this.transTrgtFlagList[13] = this.transTrgtFlagList[2];
        this.transTrgtFlagList[14] = this.transTrgtFlagList[2];
        this.transTrgtFlagList[15] = this.transTrgtFlagList[2];
        this.transTrgtFlagList[16] = this.transTrgtFlagList[2];
        this.transTrgtFlagList[17] = this.transTrgtFlagList[2];
        this.transTrgtFlagList[18] = this.transTrgtFlagList[3];
        this.transTrgtFlagList[19] = this.transTrgtFlagList[2];
        this.transTrgtFlagList[20] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[21] = this.transTrgtFlagList[2];
        this.transTrgtFlagList[22] = this.transTrgtFlagList[2];
        this.transTrgtFlagList[23] = this.transTrgtFlagList[2];
        this.transTrgtFlagList[24] = this.transTrgtFlagList[3];
        this.transTrgtFlagList[25] = this.transTrgtFlagList[2];
        this.transTrgtFlagList[26] = this.transTrgtFlagList[2];
        this.transTrgtFlagList[27] = this.transTrgtFlagList[3];
        this.transTrgtFlagList[28] = this.transTrgtFlagList[2];
        this.transTrgtFlagList[29] = this.transTrgtFlagList[3];
        this.transTrgtFlagList[30] = this.transTrgtFlagList[3];
        this.transTrgtFlagList[31] = this.transTrgtFlagList[2];
        this.transTrgtFlagList[32] = this.transTrgtFlagList[2];
        this.transTrgtFlagList[33] = this.transTrgtFlagList[2];
        this.transTrgtFlagList[34] = this.transTrgtFlagList[2];
        this.transTrgtFlagList[35] = this.transTrgtFlagList[2];
        this.transTrgtFlagList[36] = this.transTrgtFlagList[3];
        this.transTrgtFlagList[37] = this.transTrgtFlagList[3];
        this.transTrgtFlagList[38] = this.transTrgtFlagList[3];
        this.transTrgtFlagList[39] = this.transTrgtFlagList[3];
        this.transTrgtFlagList[40] = this.transTrgtFlagList[3];
        this.transTrgtFlagList[41] = this.transTrgtFlagList[3];
        this.transTrgtFlagList[42] = this.transTrgtFlagList[3];
        this.transTrgtFlagList[43] = this.transTrgtFlagList[3];
        this.transTrgtFlagList[44] = this.transTrgtFlagList[2];
    }

    public boolean checkGuard(int n, int n2) {
        try {
            switch (n) {
                case 100044: {
                    return ((ChoiceModel)this.getModel(299)).getStatus() == 1;
                }
            }
            return false;
        }
        catch (NullPointerException nullPointerException) {
            if (this.hmiService == null) {
                this.logChannel.log(10000, "Model Broker not registered");
                return false;
            }
            throw nullPointerException;
        }
        catch (NoSuchElementException noSuchElementException) {
            this.logChannel.log(10000, "unable to retrieve all required models to check guard of transition %1.%2", (long)n, (long)n2, (Throwable)noSuchElementException);
            return false;
        }
    }

    public void execTransitionAction(SMServices sMServices, int n, int n2) {
        switch (n) {
            default: 
        }
    }

    public void execEnterAction(SMServices sMServices, int n) {
        switch (n) {
            case 100001: {
                sMServices.getKeyboardService().setSKIllumination(12, true);
                try {
                    this.ap0.hmiActivated();
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap0 == null) {
                        this.logChannel.log(100000, "Action Proxy 'ToneActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                return;
            }
            case 100015: {
                try {
                    this.ap0.volumeLoweredEntertainmentEntered();
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap0 == null) {
                        this.logChannel.log(100000, "Action Proxy 'ToneActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                return;
            }
            case 100016: {
                try {
                    this.ap0.enteredVolumeSetup();
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap0 == null) {
                        this.logChannel.log(100000, "Action Proxy 'ToneActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                return;
            }
            case 100017: {
                try {
                    this.ap0.volumeNavEntered();
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap0 == null) {
                        this.logChannel.log(100000, "Action Proxy 'ToneActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                return;
            }
            case 100018: {
                try {
                    this.ap0.volumeSDSEntered();
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap0 == null) {
                        this.logChannel.log(100000, "Action Proxy 'ToneActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                return;
            }
            case 100019: {
                try {
                    this.ap0.volumeTelEntered();
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap0 == null) {
                        this.logChannel.log(100000, "Action Proxy 'ToneActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                return;
            }
            case 100020: {
                try {
                    this.ap0.volumeTPEntered();
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap0 == null) {
                        this.logChannel.log(100000, "Action Proxy 'ToneActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                try {
                    this.ap1.taVolumeAdjustmentActivated();
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap1 == null) {
                        this.logChannel.log(100000, "Action Proxy 'TunerActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                return;
            }
        }
    }

    public void execExitAction(SMServices sMServices, int n) {
        switch (n) {
            case 100001: {
                sMServices.getKeyboardService().setSKIllumination(12, false);
                return;
            }
            case 100002: {
                try {
                    this.ap0.storeValues();
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap0 == null) {
                        this.logChannel.log(100000, "Action Proxy 'ToneActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                return;
            }
            case 100003: {
                try {
                    this.ap0.storeValues();
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap0 == null) {
                        this.logChannel.log(100000, "Action Proxy 'ToneActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                return;
            }
            case 100007: {
                try {
                    this.ap0.storeValues();
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap0 == null) {
                        this.logChannel.log(100000, "Action Proxy 'ToneActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                return;
            }
            case 100011: {
                try {
                    this.ap0.storeValues();
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap0 == null) {
                        this.logChannel.log(100000, "Action Proxy 'ToneActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                return;
            }
            case 100013: {
                try {
                    this.ap0.storeValues();
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap0 == null) {
                        this.logChannel.log(100000, "Action Proxy 'ToneActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                return;
            }
            case 100015: {
                try {
                    this.ap0.volumeLoweredEntertainmentExited();
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap0 == null) {
                        this.logChannel.log(100000, "Action Proxy 'ToneActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                return;
            }
            case 100017: {
                try {
                    this.ap0.volumeNavExited();
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap0 == null) {
                        this.logChannel.log(100000, "Action Proxy 'ToneActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                return;
            }
            case 100018: {
                try {
                    this.ap0.volumeSDSExited();
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap0 == null) {
                        this.logChannel.log(100000, "Action Proxy 'ToneActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                return;
            }
            case 100019: {
                try {
                    this.ap0.volumeTelExited();
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap0 == null) {
                        this.logChannel.log(100000, "Action Proxy 'ToneActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                return;
            }
            case 100020: {
                try {
                    this.ap0.volumeTPExited();
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap0 == null) {
                        this.logChannel.log(100000, "Action Proxy 'ToneActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                try {
                    this.ap1.taVolumeAdjustmentDeactivated();
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap1 == null) {
                        this.logChannel.log(100000, "Action Proxy 'TunerActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                return;
            }
        }
    }

    public ActionProxy addActionProxy(int n, ActionProxy actionProxy) {
        if (actionProxy instanceof TunerActionProxy) {
            this.ap1 = (TunerActionProxy)actionProxy;
            this.logChannel.log(10000000, "TunerActionProxy Action Proxy added");
            return this.ap1;
        }
        if (actionProxy instanceof ToneActionProxy) {
            this.ap0 = (ToneActionProxy)actionProxy;
            this.logChannel.log(10000000, "ToneActionProxy Action Proxy added");
            return this.ap0;
        }
        return null;
    }

    public void removeActionProxy(int n, ActionProxy actionProxy) {
        if (actionProxy instanceof TunerActionProxy) {
            this.ap1 = null;
            this.logChannel.log(10000000, "TunerActionProxy Action Proxy removed");
            return;
        }
        if (actionProxy instanceof ToneActionProxy) {
            this.ap0 = null;
            this.logChannel.log(10000000, "ToneActionProxy Action Proxy removed");
            return;
        }
    }
}

