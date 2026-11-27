/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.info.sm;

import de.audi.atip.hmi.model.ChoiceModel;
import de.audi.atip.statemachine.ActionProxy;
import de.audi.atip.statemachine.EventMediator;
import de.audi.atip.statemachine.MediatorManager;
import de.audi.atip.statemachine.SMServices;
import de.audi.atip.statemachine.ap.FrameworkActionProxy;
import de.audi.atip.statemachine.ap.InfoActionProxy;
import de.audi.atip.statemachine.ap.SDSManagerActionProxy;
import de.audi.atip.statemachine.ap.ToneActionProxy;
import de.audi.atip.statemachine.ap.TunerActionProxy;
import de.audi.atip.sysapp.SysConst;
import de.audi.tghu.statemachine.AbstractAppSMM;
import de.audi.tghu.statemachine.mediator.ChangeMediator;
import java.util.NoSuchElementException;

public class InfoSMM
extends AbstractAppSMM {
    public static final int TERMINAL_ID = 0;
    public static final String TERMINAL_NAME = "Main";
    public static final int MODULE_ID = 5;
    public static final String SMM_NAME = "InfoSMM";
    private FrameworkActionProxy ap0;
    private InfoActionProxy ap1;
    private SDSManagerActionProxy ap2;
    private ToneActionProxy ap3;
    private TunerActionProxy ap4;

    public InfoSMM() {
        super(0, TERMINAL_NAME, 5, SMM_NAME);
    }

    public InfoSMM(int n, String string) {
        super(0, TERMINAL_NAME, 5, SMM_NAME);
    }

    protected void init() {
        this.topLevelStateID = 50001;
        this.popupIDList = new int[]{50001};
        this.popupPriorityList = new int[]{60};
        this.popupTopLevelStateIDList = new int[]{50056};
        this.extStateIDList = new int[]{50046, 50008, 50004, 50076, 50001};
        this.extStateLabelList = new String[]{"INFO_TP_MEMO_LIST", "INFO_MAIN_MENU", "INFO_DESKTOP_NAR_EU", "INFO_SETUP_SETTINGS_PROXY", "InfoTLS"};
        this.incSlotList = new int[]{50031, 50032, 50036, 50038, 50058, 50059, 50063, 50065};
        this.incSlotStateIDList = new int[]{-3, -4, -5, -6, -3, -4, -5, -6};
        this.initStates();
        this.initMediators();
        this.initTransitions();
        this.reqExtStateLabelList = new String[]{null, null, null, "SETTINGS_BLUETOOTH", "INCLUDE_DISPLAY", "SETTINGS", "TIME"};
    }

    private void initStates() {
        this.stateSuperstateList = new int[]{-1, -10, 50001, 50004, 50002, 50003, 50005, 50077, 50006, 50042, 50009, 50009, 50004, 50015, 50012, 50014, 50015, 50015, 50015, 50012, 50022, 50022, 50019, 50019, 50003, 50027, 50027, 50024, 50024, 50024, 50002, 50030, 50030, 50030, 50033, 50037, 50076, 50033, 50030, 50070, 50070, 50070, 50006, 50077, 50071, 50042, 50069, 50045, 50045, 50014, 50012, 50003, 50051, 50051, 50051, 50056, -1, 50069, 50057, 50057, 50057, 50060, 50064, 50057, 50060, 50057, 50072, 50072, 50072, 50045, 50037, 50008, 50064, 50003, 50033, 50060, 50030, 50071, 50077, 50071};
        this.stateDHSList = new int[]{-1, -1, -1, -1, -1, 50006, -1, 50001, 50008, -1, 50004, 50016, -1, 50004, -1, -1, 50003, 50001, 50002, -1, 50010, 50009, -1, 50015, -1, 50010, 50009, -1, 50015, 50017, -1, -1, -1, 50033, 50007, 50008, -1, -1, -1, 50013, 50012, 50014, -1, 50003, 50002, -1, 50006, 50005, 50011, 50018, 50019, -1, 50006, 50005, 50011, 50020, -1, -1, -1, -1, -1, 50007, 50008, -1, -1, -1, 50013, 50012, 50014, -1, -1, -1, -1, 50019, 50021, 50021, -1, -1, 50022, 50023};
        this.stateFlagList = new int[]{0, 3, 1, 9, 81, 81, 89, 6, 87, 15, 6, 6, 9, 6, 81, 63, 6, 6, 0, 7, 6, 6, 1, 6, 7, 6, 6, 1, 6, 6, 7, 593, 593, 81, 0, 4, 593, 1, 593, 6, 6, 6, 1, 6, 0, 15, 6, 6, 6, 6, 0, 15, 6, 0, 0, 0, 1, 15, 593, 593, 81, 0, 4, 593, 1, 593, 6, 6, 6, 7, 9, 9, 9, 0, 0, 0, 1, 9, 0, 0};
        this.stateTriggerEventList = new int[80][];
        this.stateOutTransList = new int[80][];
        this.stateTriggerEventList[1] = new int[]{1, 223, 1070};
        this.stateOutTransList[1] = new int[]{50001, 50002, 50127};
        this.stateTriggerEventList[2] = new int[]{1, 205, 105};
        this.stateOutTransList[2] = new int[]{50003, 50004, 50005};
        this.stateTriggerEventList[3] = new int[]{1, 131, 134, 50017};
        this.stateOutTransList[3] = new int[]{50006, 50007, 50008, 50124};
        this.stateTriggerEventList[4] = new int[]{1, 111};
        this.stateOutTransList[4] = new int[]{50009, 50010};
        this.stateTriggerEventList[5] = new int[]{1};
        this.stateOutTransList[5] = new int[]{50011};
        this.stateTriggerEventList[6] = new int[]{1, 50020};
        this.stateOutTransList[6] = new int[]{50012, 50126};
        this.stateTriggerEventList[7] = new int[]{50003, 133};
        this.stateOutTransList[7] = new int[]{50013, 50014};
        this.stateTriggerEventList[8] = new int[]{1, 50016, 50012};
        this.stateOutTransList[8] = new int[]{50122, 50125, 50016};
        this.stateTriggerEventList[9] = new int[]{1, 2, 134, 50022};
        this.stateOutTransList[9] = new int[]{50018, 50129, 50019, 50130};
        this.stateTriggerEventList[10] = new int[]{133};
        this.stateOutTransList[10] = new int[]{50020};
        this.stateTriggerEventList[11] = new int[]{133};
        this.stateOutTransList[11] = new int[]{50021};
        this.stateTriggerEventList[12] = new int[]{1, 134, 50017};
        this.stateOutTransList[12] = new int[]{50022, 50023, 50084};
        this.stateTriggerEventList[13] = new int[]{121, 133};
        this.stateOutTransList[13] = new int[]{50024, 50025};
        this.stateTriggerEventList[14] = new int[]{1};
        this.stateOutTransList[14] = new int[]{50026};
        this.stateTriggerEventList[15] = new int[]{1, 134, 121, 50006};
        this.stateOutTransList[15] = new int[]{50027, 50028, 50029, 50030};
        this.stateTriggerEventList[16] = new int[]{121, 133, 50016, 50007, 50005};
        this.stateOutTransList[16] = new int[]{50031, 50032, 50033, 50034, 50035};
        this.stateTriggerEventList[17] = new int[]{133, 50003};
        this.stateOutTransList[17] = new int[]{50036, 50037};
        this.stateTriggerEventList[19] = new int[]{50015, 133, 121};
        this.stateOutTransList[19] = new int[]{50038, 50039, 50040};
        this.stateTriggerEventList[24] = new int[]{121, 133, 50015};
        this.stateOutTransList[24] = new int[]{50041, 50042, 50043};
        this.stateTriggerEventList[25] = new int[]{50005};
        this.stateOutTransList[25] = new int[]{50044};
        this.stateTriggerEventList[26] = new int[]{50014};
        this.stateOutTransList[26] = new int[]{50045};
        this.stateTriggerEventList[30] = new int[]{1, 131, 121, 134, 133, 111, 132};
        this.stateOutTransList[30] = new int[]{50046, 50047, 50048, 50049, 50050, 50051, 50052};
        this.stateTriggerEventList[31] = new int[]{1, 2, 134};
        this.stateOutTransList[31] = new int[]{50053, 50054, 50055};
        this.stateTriggerEventList[32] = new int[]{1, 2, 133};
        this.stateOutTransList[32] = new int[]{50056, 50057, 50058};
        this.stateTriggerEventList[33] = new int[]{1};
        this.stateOutTransList[33] = new int[]{50059};
        this.stateTriggerEventList[34] = new int[]{100014, 50001, 100015, 100013};
        this.stateOutTransList[34] = new int[]{50060, 50061, 50062, 50063};
        this.stateTriggerEventList[36] = new int[]{1, 2, 132};
        this.stateOutTransList[36] = new int[]{50064, 50065, 50066};
        this.stateTriggerEventList[37] = new int[]{2, 121};
        this.stateOutTransList[37] = new int[]{50067, 50068};
        this.stateTriggerEventList[38] = new int[]{1, 2, 131};
        this.stateOutTransList[38] = new int[]{50069, 50070, 50071};
        this.stateTriggerEventList[39] = new int[]{100015};
        this.stateOutTransList[39] = new int[]{50072};
        this.stateTriggerEventList[40] = new int[]{100014};
        this.stateOutTransList[40] = new int[]{50073};
        this.stateTriggerEventList[41] = new int[]{100013};
        this.stateOutTransList[41] = new int[]{50074};
        this.stateTriggerEventList[42] = new int[]{1, 121};
        this.stateOutTransList[42] = new int[]{50075, 50076};
        this.stateTriggerEventList[43] = new int[]{121, 133, 50007, 50005};
        this.stateOutTransList[43] = new int[]{50077, 50078, 50079, 50080};
        this.stateTriggerEventList[45] = new int[]{1, 131, 50008};
        this.stateOutTransList[45] = new int[]{50081, 50082, 50083};
        this.stateTriggerEventList[46] = new int[]{111};
        this.stateOutTransList[46] = new int[]{50089};
        this.stateTriggerEventList[51] = new int[]{1, 50008};
        this.stateOutTransList[51] = new int[]{50085, 50086};
        this.stateTriggerEventList[55] = new int[]{121};
        this.stateOutTransList[55] = new int[]{50087};
        this.stateTriggerEventList[56] = new int[]{1};
        this.stateOutTransList[56] = new int[]{50088};
        this.stateTriggerEventList[57] = new int[]{1, 2, 134, 132, 133, 121, 111, 131, 50018};
        this.stateOutTransList[57] = new int[]{50090, 50119, 50094, 50091, 50093, 50096, 50095, 50092, 50120};
        this.stateTriggerEventList[58] = new int[]{1, 2, 134};
        this.stateOutTransList[58] = new int[]{50097, 50098, 50099};
        this.stateTriggerEventList[59] = new int[]{1, 2, 133};
        this.stateOutTransList[59] = new int[]{50100, 50101, 50102};
        this.stateTriggerEventList[60] = new int[]{1};
        this.stateOutTransList[60] = new int[]{50103};
        this.stateTriggerEventList[61] = new int[]{100015, 100014, 100013, 50001};
        this.stateOutTransList[61] = new int[]{50106, 50107, 50104, 50105};
        this.stateTriggerEventList[63] = new int[]{1, 2, 132};
        this.stateOutTransList[63] = new int[]{50108, 50109, 50110};
        this.stateTriggerEventList[64] = new int[]{2, 121};
        this.stateOutTransList[64] = new int[]{50111, 50112};
        this.stateTriggerEventList[65] = new int[]{1, 2, 131};
        this.stateOutTransList[65] = new int[]{50113, 50114, 50115};
        this.stateTriggerEventList[66] = new int[]{100015};
        this.stateOutTransList[66] = new int[]{50116};
        this.stateTriggerEventList[67] = new int[]{100014};
        this.stateOutTransList[67] = new int[]{50117};
        this.stateTriggerEventList[68] = new int[]{100013};
        this.stateOutTransList[68] = new int[]{50118};
        this.stateTriggerEventList[70] = new int[]{50019};
        this.stateOutTransList[70] = new int[]{50121};
        this.stateTriggerEventList[71] = new int[]{1, 50006};
        this.stateOutTransList[71] = new int[]{50015, 50017};
        this.stateTriggerEventList[72] = new int[]{50019};
        this.stateOutTransList[72] = new int[]{50123};
        this.stateTriggerEventList[76] = new int[]{1};
        this.stateOutTransList[76] = new int[]{50128};
        this.stateTriggerEventList[77] = new int[]{1, 50021};
        this.stateOutTransList[77] = new int[]{50131, 50132};
        this.stateMediatorList = new int[80][];
        this.stateMediatorList[3] = new int[]{50009};
        this.stateMediatorList[6] = new int[]{50010};
        this.stateMediatorList[9] = new int[]{50012};
        this.stateMediatorList[12] = new int[]{50004};
        this.stateMediatorList[15] = new int[]{50001};
        this.stateMediatorList[45] = new int[]{50003};
        this.stateMediatorList[51] = new int[]{50005};
        this.stateMediatorList[57] = new int[]{50006};
        this.stateMediatorList[70] = new int[]{50007};
        this.stateMediatorList[71] = new int[]{50002};
        this.stateMediatorList[72] = new int[]{50008};
        this.stateMediatorList[77] = new int[]{50011};
    }

    private void initMediators() {
        this.mediatorList = new EventMediator[13];
        this.mediatorList[1] = new ChangeMediator((MediatorManager)this, 50006, new int[]{50015});
        this.mediatorList[2] = new ChangeMediator((MediatorManager)this, 50006, new int[]{50015});
        this.mediatorList[3] = new ChangeMediator((MediatorManager)this, 50008, new int[]{50033});
        this.mediatorList[4] = new ChangeMediator((MediatorManager)this, 50017, new int[]{96});
        this.mediatorList[5] = new ChangeMediator((MediatorManager)this, 50008, new int[]{50033});
        this.mediatorList[6] = new ChangeMediator((MediatorManager)this, 50018, new int[]{50036});
        this.mediatorList[7] = new ChangeMediator((MediatorManager)this, 50019, new int[]{299});
        this.mediatorList[8] = new ChangeMediator((MediatorManager)this, 50019, new int[]{299});
        this.mediatorList[9] = new ChangeMediator((MediatorManager)this, 50017, new int[]{96});
        this.mediatorList[10] = new ChangeMediator((MediatorManager)this, 50020, new int[]{50039});
        this.mediatorList[11] = new ChangeMediator((MediatorManager)this, 50021, new int[]{33});
        this.mediatorList[12] = new ChangeMediator((MediatorManager)this, 50022, new int[]{33});
    }

    private void initTransitions() {
        this.transFlagList = new int[]{0, 0, 0, 0, 4, 4, 4, 0, 0, 4, 0, 0, 0, 0, 0, 4, 0, 4, 4, 0, 0, 0, 4, 0, 0, 0, 0, 4, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 1, 0, 0, 4, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 4, 0, 4, 4, 4, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 1, 0, 0, 4, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 4, 0, 4, 4, 0, 0, 4, 0, 0, 4, 4, 4};
        this.transTrgtStateList = new int[133][];
        this.transTrgtStateList[1] = new int[]{50002};
        this.transTrgtStateList[2] = new int[]{50008};
        this.transTrgtStateList[3] = new int[]{50003};
        this.transTrgtStateList[4] = new int[]{50008, 50008, 50003};
        this.transTrgtStateList[5] = this.transTrgtStateList[4];
        this.transTrgtStateList[6] = new int[]{50073, 50005, 50051};
        this.transTrgtStateList[7] = new int[]{50045};
        this.transTrgtStateList[8] = new int[]{50009};
        this.transTrgtStateList[9] = this.transTrgtStateList[4];
        this.transTrgtStateList[10] = new int[]{50030};
        this.transTrgtStateList[11] = new int[]{50005};
        this.transTrgtStateList[12] = this.transTrgtStateList[2];
        this.transTrgtStateList[13] = new int[]{50043};
        this.transTrgtStateList[14] = new int[]{50026};
        this.transTrgtStateList[15] = new int[]{50044, 50079, 50077};
        this.transTrgtStateList[16] = this.transTrgtStateList[14];
        this.transTrgtStateList[17] = this.transTrgtStateList[15];
        this.transTrgtStateList[18] = new int[]{50011, 50010};
        this.transTrgtStateList[19] = this.transTrgtStateList[2];
        this.transTrgtStateList[20] = new int[]{50028};
        this.transTrgtStateList[21] = new int[]{50029};
        this.transTrgtStateList[22] = new int[]{50050, 50014};
        this.transTrgtStateList[23] = new int[]{50015};
        this.transTrgtStateList[24] = new int[]{50016};
        this.transTrgtStateList[25] = new int[]{50023};
        this.transTrgtStateList[26] = new int[]{50049};
        this.transTrgtStateList[27] = new int[]{50018, 50017};
        this.transTrgtStateList[28] = this.transTrgtStateList[26];
        this.transTrgtStateList[29] = this.transTrgtStateList[26];
        this.transTrgtStateList[30] = this.transTrgtStateList[27];
        this.transTrgtStateList[31] = new int[]{50017};
        this.transTrgtStateList[32] = new int[]{50020};
        this.transTrgtStateList[33] = new int[]{50013};
        this.transTrgtStateList[34] = this.transTrgtStateList[24];
        this.transTrgtStateList[35] = this.transTrgtStateList[31];
        this.transTrgtStateList[36] = new int[]{50021};
        this.transTrgtStateList[37] = this.transTrgtStateList[24];
        this.transTrgtStateList[38] = new int[]{50014};
        this.transTrgtStateList[39] = this.transTrgtStateList[38];
        this.transTrgtStateList[40] = this.transTrgtStateList[38];
        this.transTrgtStateList[41] = new int[]{50006};
        this.transTrgtStateList[42] = this.transTrgtStateList[41];
        this.transTrgtStateList[43] = this.transTrgtStateList[41];
        this.transTrgtStateList[44] = this.transTrgtStateList[13];
        this.transTrgtStateList[45] = new int[]{50007};
        this.transTrgtStateList[46] = new int[]{50033};
        this.transTrgtStateList[47] = new int[]{50038};
        this.transTrgtStateList[48] = new int[]{50004};
        this.transTrgtStateList[49] = new int[]{50031};
        this.transTrgtStateList[50] = new int[]{50032};
        this.transTrgtStateList[51] = this.transTrgtStateList[48];
        this.transTrgtStateList[52] = new int[]{50036};
        this.transTrgtStateList[53] = new int[]{-3};
        this.transTrgtStateList[54] = this.transTrgtStateList[46];
        this.transTrgtStateList[55] = this.transTrgtStateList[46];
        this.transTrgtStateList[56] = new int[]{-4};
        this.transTrgtStateList[57] = this.transTrgtStateList[46];
        this.transTrgtStateList[58] = this.transTrgtStateList[46];
        this.transTrgtStateList[59] = new int[]{50074, 50034};
        this.transTrgtStateList[60] = new int[]{50040};
        this.transTrgtStateList[61] = new int[]{50035};
        this.transTrgtStateList[62] = new int[]{50039};
        this.transTrgtStateList[63] = new int[]{50041};
        this.transTrgtStateList[64] = new int[]{-5};
        this.transTrgtStateList[65] = this.transTrgtStateList[46];
        this.transTrgtStateList[66] = this.transTrgtStateList[46];
        this.transTrgtStateList[67] = new int[]{50034};
        this.transTrgtStateList[68] = new int[]{50037};
        this.transTrgtStateList[69] = new int[]{-6};
        this.transTrgtStateList[70] = this.transTrgtStateList[46];
        this.transTrgtStateList[71] = this.transTrgtStateList[46];
        this.transTrgtStateList[72] = this.transTrgtStateList[68];
        this.transTrgtStateList[73] = this.transTrgtStateList[68];
        this.transTrgtStateList[74] = this.transTrgtStateList[68];
        this.transTrgtStateList[75] = this.transTrgtStateList[7];
        this.transTrgtStateList[76] = this.transTrgtStateList[2];
        this.transTrgtStateList[77] = this.transTrgtStateList[45];
        this.transTrgtStateList[78] = new int[]{50025};
        this.transTrgtStateList[79] = this.transTrgtStateList[13];
        this.transTrgtStateList[80] = this.transTrgtStateList[45];
        this.transTrgtStateList[81] = new int[]{50047, 50048, 50046};
        this.transTrgtStateList[82] = this.transTrgtStateList[2];
        this.transTrgtStateList[83] = this.transTrgtStateList[81];
        this.transTrgtStateList[84] = this.transTrgtStateList[22];
        this.transTrgtStateList[85] = new int[]{50053, 50054, 50052};
        this.transTrgtStateList[86] = this.transTrgtStateList[85];
        this.transTrgtStateList[87] = new int[]{50056};
        this.transTrgtStateList[88] = new int[]{50055};
        this.transTrgtStateList[89] = new int[]{50057};
        this.transTrgtStateList[90] = new int[]{50060};
        this.transTrgtStateList[91] = new int[]{50063};
        this.transTrgtStateList[92] = new int[]{50065};
        this.transTrgtStateList[93] = new int[]{50059};
        this.transTrgtStateList[94] = new int[]{50058};
        this.transTrgtStateList[95] = new int[]{50046};
        this.transTrgtStateList[96] = this.transTrgtStateList[95];
        this.transTrgtStateList[97] = this.transTrgtStateList[53];
        this.transTrgtStateList[98] = this.transTrgtStateList[90];
        this.transTrgtStateList[99] = this.transTrgtStateList[90];
        this.transTrgtStateList[100] = this.transTrgtStateList[56];
        this.transTrgtStateList[101] = this.transTrgtStateList[90];
        this.transTrgtStateList[102] = this.transTrgtStateList[90];
        this.transTrgtStateList[103] = new int[]{50075, 50061};
        this.transTrgtStateList[104] = new int[]{50068};
        this.transTrgtStateList[105] = new int[]{50062};
        this.transTrgtStateList[106] = new int[]{50066};
        this.transTrgtStateList[107] = new int[]{50067};
        this.transTrgtStateList[108] = this.transTrgtStateList[64];
        this.transTrgtStateList[109] = this.transTrgtStateList[90];
        this.transTrgtStateList[110] = this.transTrgtStateList[90];
        this.transTrgtStateList[111] = new int[]{50061};
        this.transTrgtStateList[112] = new int[]{50064};
        this.transTrgtStateList[113] = this.transTrgtStateList[69];
        this.transTrgtStateList[114] = this.transTrgtStateList[90];
        this.transTrgtStateList[115] = this.transTrgtStateList[90];
        this.transTrgtStateList[116] = this.transTrgtStateList[112];
        this.transTrgtStateList[117] = this.transTrgtStateList[112];
        this.transTrgtStateList[118] = this.transTrgtStateList[112];
        this.transTrgtStateList[119] = this.transTrgtStateList[95];
        this.transTrgtStateList[120] = this.transTrgtStateList[89];
        this.transTrgtStateList[121] = this.transTrgtStateList[67];
        this.transTrgtStateList[122] = new int[]{50071};
        this.transTrgtStateList[123] = this.transTrgtStateList[111];
        this.transTrgtStateList[124] = this.transTrgtStateList[6];
        this.transTrgtStateList[125] = this.transTrgtStateList[8];
        this.transTrgtStateList[126] = this.transTrgtStateList[45];
        this.transTrgtStateList[127] = new int[]{50076};
        this.transTrgtStateList[128] = this.transTrgtStateList[52];
        this.transTrgtStateList[129] = this.transTrgtStateList[2];
        this.transTrgtStateList[130] = this.transTrgtStateList[8];
        this.transTrgtStateList[131] = new int[]{50078, 50007};
        this.transTrgtStateList[132] = this.transTrgtStateList[131];
        this.transTrgtFlagList = new int[133][];
        this.transTrgtFlagList[1] = new int[]{0};
        this.transTrgtFlagList[2] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[3] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[4] = new int[]{0, 0, 0};
        this.transTrgtFlagList[5] = this.transTrgtFlagList[4];
        this.transTrgtFlagList[6] = this.transTrgtFlagList[4];
        this.transTrgtFlagList[7] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[8] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[9] = this.transTrgtFlagList[4];
        this.transTrgtFlagList[10] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[11] = new int[]{16};
        this.transTrgtFlagList[12] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[13] = new int[]{64};
        this.transTrgtFlagList[14] = this.transTrgtFlagList[13];
        this.transTrgtFlagList[15] = new int[]{64, 0, 0};
        this.transTrgtFlagList[16] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[17] = this.transTrgtFlagList[15];
        this.transTrgtFlagList[18] = new int[]{64, 64};
        this.transTrgtFlagList[19] = this.transTrgtFlagList[11];
        this.transTrgtFlagList[20] = this.transTrgtFlagList[13];
        this.transTrgtFlagList[21] = this.transTrgtFlagList[13];
        this.transTrgtFlagList[22] = new int[]{64, 0};
        this.transTrgtFlagList[23] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[24] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[25] = this.transTrgtFlagList[13];
        this.transTrgtFlagList[26] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[27] = this.transTrgtFlagList[18];
        this.transTrgtFlagList[28] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[29] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[30] = this.transTrgtFlagList[18];
        this.transTrgtFlagList[31] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[32] = this.transTrgtFlagList[13];
        this.transTrgtFlagList[33] = this.transTrgtFlagList[13];
        this.transTrgtFlagList[34] = this.transTrgtFlagList[13];
        this.transTrgtFlagList[35] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[36] = this.transTrgtFlagList[13];
        this.transTrgtFlagList[37] = this.transTrgtFlagList[13];
        this.transTrgtFlagList[38] = this.transTrgtFlagList[11];
        this.transTrgtFlagList[39] = this.transTrgtFlagList[11];
        this.transTrgtFlagList[40] = this.transTrgtFlagList[11];
        this.transTrgtFlagList[41] = this.transTrgtFlagList[11];
        this.transTrgtFlagList[42] = this.transTrgtFlagList[11];
        this.transTrgtFlagList[43] = this.transTrgtFlagList[11];
        this.transTrgtFlagList[44] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[45] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[46] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[47] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[48] = this.transTrgtFlagList[11];
        this.transTrgtFlagList[49] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[50] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[51] = this.transTrgtFlagList[11];
        this.transTrgtFlagList[52] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[53] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[54] = this.transTrgtFlagList[11];
        this.transTrgtFlagList[55] = this.transTrgtFlagList[11];
        this.transTrgtFlagList[56] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[57] = this.transTrgtFlagList[11];
        this.transTrgtFlagList[58] = this.transTrgtFlagList[11];
        this.transTrgtFlagList[59] = this.transTrgtFlagList[18];
        this.transTrgtFlagList[60] = this.transTrgtFlagList[13];
        this.transTrgtFlagList[61] = this.transTrgtFlagList[13];
        this.transTrgtFlagList[62] = this.transTrgtFlagList[13];
        this.transTrgtFlagList[63] = this.transTrgtFlagList[13];
        this.transTrgtFlagList[64] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[65] = this.transTrgtFlagList[11];
        this.transTrgtFlagList[66] = this.transTrgtFlagList[11];
        this.transTrgtFlagList[67] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[68] = new int[]{32};
        this.transTrgtFlagList[69] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[70] = this.transTrgtFlagList[11];
        this.transTrgtFlagList[71] = this.transTrgtFlagList[11];
        this.transTrgtFlagList[72] = this.transTrgtFlagList[68];
        this.transTrgtFlagList[73] = this.transTrgtFlagList[68];
        this.transTrgtFlagList[74] = this.transTrgtFlagList[68];
        this.transTrgtFlagList[75] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[76] = this.transTrgtFlagList[11];
        this.transTrgtFlagList[77] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[78] = this.transTrgtFlagList[13];
        this.transTrgtFlagList[79] = this.transTrgtFlagList[13];
        this.transTrgtFlagList[80] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[81] = new int[]{64, 64, 64};
        this.transTrgtFlagList[82] = this.transTrgtFlagList[11];
        this.transTrgtFlagList[83] = this.transTrgtFlagList[81];
        this.transTrgtFlagList[84] = this.transTrgtFlagList[22];
        this.transTrgtFlagList[85] = this.transTrgtFlagList[81];
        this.transTrgtFlagList[86] = this.transTrgtFlagList[81];
        this.transTrgtFlagList[87] = this.transTrgtFlagList[68];
        this.transTrgtFlagList[88] = this.transTrgtFlagList[13];
        this.transTrgtFlagList[89] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[90] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[91] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[92] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[93] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[94] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[95] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[96] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[97] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[98] = this.transTrgtFlagList[11];
        this.transTrgtFlagList[99] = this.transTrgtFlagList[11];
        this.transTrgtFlagList[100] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[101] = this.transTrgtFlagList[11];
        this.transTrgtFlagList[102] = this.transTrgtFlagList[11];
        this.transTrgtFlagList[103] = this.transTrgtFlagList[18];
        this.transTrgtFlagList[104] = this.transTrgtFlagList[13];
        this.transTrgtFlagList[105] = this.transTrgtFlagList[13];
        this.transTrgtFlagList[106] = this.transTrgtFlagList[13];
        this.transTrgtFlagList[107] = this.transTrgtFlagList[13];
        this.transTrgtFlagList[108] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[109] = this.transTrgtFlagList[11];
        this.transTrgtFlagList[110] = this.transTrgtFlagList[11];
        this.transTrgtFlagList[111] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[112] = this.transTrgtFlagList[68];
        this.transTrgtFlagList[113] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[114] = this.transTrgtFlagList[11];
        this.transTrgtFlagList[115] = this.transTrgtFlagList[11];
        this.transTrgtFlagList[116] = this.transTrgtFlagList[68];
        this.transTrgtFlagList[117] = this.transTrgtFlagList[68];
        this.transTrgtFlagList[118] = this.transTrgtFlagList[68];
        this.transTrgtFlagList[119] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[120] = this.transTrgtFlagList[68];
        this.transTrgtFlagList[121] = this.transTrgtFlagList[13];
        this.transTrgtFlagList[122] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[123] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[124] = this.transTrgtFlagList[4];
        this.transTrgtFlagList[125] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[126] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[127] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[128] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[129] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[130] = this.transTrgtFlagList[68];
        this.transTrgtFlagList[131] = this.transTrgtFlagList[18];
        this.transTrgtFlagList[132] = this.transTrgtFlagList[18];
    }

    public boolean checkGuard(int n, int n2) {
        try {
            switch (n) {
                case 50004: {
                    switch (n2) {
                        case 0: {
                            return SysConst.getSysConst(23) == 1 && SysConst.getSysConst(29) != 1;
                        }
                        case 1: {
                            return SysConst.getSysConst(23) == 1 && SysConst.getSysConst(29) == 1 && ((ChoiceModel)this.getModel(96)).getValue() != 1;
                        }
                        case 2: {
                            return true;
                        }
                    }
                    return false;
                }
                case 50005: {
                    switch (n2) {
                        case 0: {
                            return SysConst.getSysConst(23) == 1 && SysConst.getSysConst(29) != 1;
                        }
                        case 1: {
                            return SysConst.getSysConst(23) == 1 && SysConst.getSysConst(29) == 1 && ((ChoiceModel)this.getModel(96)).getValue() != 1;
                        }
                        case 2: {
                            return true;
                        }
                    }
                    return false;
                }
                case 50006: {
                    switch (n2) {
                        case 0: {
                            return ((ChoiceModel)this.getModel(96)).getValue() == 1;
                        }
                        case 1: {
                            return SysConst.getSysConst(23) == 1;
                        }
                        case 2: {
                            return true;
                        }
                    }
                    return false;
                }
                case 50009: {
                    switch (n2) {
                        case 0: {
                            return SysConst.getSysConst(23) == 1 && SysConst.getSysConst(29) != 1;
                        }
                        case 1: {
                            return SysConst.getSysConst(23) == 1 && SysConst.getSysConst(29) == 1 && ((ChoiceModel)this.getModel(96)).getValue() != 1;
                        }
                        case 2: {
                            return true;
                        }
                    }
                    return false;
                }
                case 50015: {
                    switch (n2) {
                        case 0: {
                            return ((ChoiceModel)this.getModel(50015)).getValue() == 0;
                        }
                        case 1: {
                            return ((ChoiceModel)this.getModel(50015)).getValue() == -1;
                        }
                        case 2: {
                            return true;
                        }
                    }
                    return false;
                }
                case 50017: {
                    switch (n2) {
                        case 0: {
                            return ((ChoiceModel)this.getModel(50015)).getValue() == 0;
                        }
                        case 1: {
                            return ((ChoiceModel)this.getModel(50015)).getValue() == -1;
                        }
                        case 2: {
                            return true;
                        }
                    }
                    return false;
                }
                case 50018: {
                    switch (n2) {
                        case 0: {
                            return SysConst.getSysConst(28) == 2;
                        }
                        case 1: {
                            return true;
                        }
                    }
                    return false;
                }
                case 50022: {
                    switch (n2) {
                        case 0: {
                            return ((ChoiceModel)this.getModel(96)).getValue() == 1;
                        }
                        case 1: {
                            return true;
                        }
                    }
                    return false;
                }
                case 50027: {
                    switch (n2) {
                        case 0: {
                            return ((ChoiceModel)this.getModel(50015)).getValue() == 0;
                        }
                        case 1: {
                            return true;
                        }
                    }
                    return false;
                }
                case 50030: {
                    switch (n2) {
                        case 0: {
                            return ((ChoiceModel)this.getModel(50015)).getValue() == 0;
                        }
                        case 1: {
                            return true;
                        }
                    }
                    return false;
                }
                case 50059: {
                    switch (n2) {
                        case 0: {
                            return SysConst.getSysConst(29) == 1;
                        }
                        case 1: {
                            return true;
                        }
                    }
                    return false;
                }
                case 50076: {
                    return SysConst.getSysConst(23) == 1;
                }
                case 50081: {
                    switch (n2) {
                        case 0: {
                            return ((ChoiceModel)this.getModel(50033)).getValue() == 0;
                        }
                        case 1: {
                            return ((ChoiceModel)this.getModel(50033)).getValue() == 2;
                        }
                        case 2: {
                            return true;
                        }
                    }
                    return false;
                }
                case 50083: {
                    switch (n2) {
                        case 0: {
                            return ((ChoiceModel)this.getModel(50033)).getValue() == 0;
                        }
                        case 1: {
                            return ((ChoiceModel)this.getModel(50033)).getValue() == 2;
                        }
                        case 2: {
                            return true;
                        }
                    }
                    return false;
                }
                case 50084: {
                    switch (n2) {
                        case 0: {
                            return ((ChoiceModel)this.getModel(96)).getValue() == 1;
                        }
                        case 1: {
                            return true;
                        }
                    }
                    return false;
                }
                case 50085: {
                    switch (n2) {
                        case 0: {
                            return ((ChoiceModel)this.getModel(50033)).getValue() == 0;
                        }
                        case 1: {
                            return ((ChoiceModel)this.getModel(50033)).getValue() == 2;
                        }
                        case 2: {
                            return true;
                        }
                    }
                    return false;
                }
                case 50086: {
                    switch (n2) {
                        case 0: {
                            return ((ChoiceModel)this.getModel(50033)).getValue() == 0;
                        }
                        case 1: {
                            return ((ChoiceModel)this.getModel(50033)).getValue() == 2;
                        }
                        case 2: {
                            return true;
                        }
                    }
                    return false;
                }
                case 50103: {
                    switch (n2) {
                        case 0: {
                            return SysConst.getSysConst(29) == 1;
                        }
                        case 1: {
                            return true;
                        }
                    }
                    return false;
                }
                case 50121: {
                    return ((ChoiceModel)this.getModel(299)).getStatus() == 1;
                }
                case 50123: {
                    return ((ChoiceModel)this.getModel(299)).getStatus() == 1;
                }
                case 50124: {
                    switch (n2) {
                        case 0: {
                            return ((ChoiceModel)this.getModel(96)).getValue() == 1;
                        }
                        case 1: {
                            return SysConst.getSysConst(23) == 1;
                        }
                        case 2: {
                            return true;
                        }
                    }
                    return false;
                }
                case 50127: {
                    return ((ChoiceModel)this.getModel(298)).getValue() == 1 || ((ChoiceModel)this.getModel(298)).getValue() == 2;
                }
                case 50130: {
                    return SysConst.getSysConst(28) == 2;
                }
                case 50131: {
                    switch (n2) {
                        case 0: {
                            return ((ChoiceModel)this.getModel(33)).getValue() == 0 && SysConst.getSysConst(28) == 2;
                        }
                        case 1: {
                            return true;
                        }
                    }
                    return false;
                }
                case 50132: {
                    if (SysConst.getSysConst(28) != 2) {
                        return false;
                    }
                    switch (n2) {
                        case 0: {
                            return ((ChoiceModel)this.getModel(33)).getValue() == 0 && SysConst.getSysConst(28) == 2;
                        }
                        case 1: {
                            return true;
                        }
                    }
                    return false;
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
            case 50001: {
                sMServices.getKeyboardService().setHKIlluminationExclusive(6, true);
                try {
                    this.ap0.activeApplication(6);
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap0 == null) {
                        this.logChannel.log(100000, "Action Proxy 'FrameworkActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                return;
            }
            case 50007: {
                try {
                    this.ap1.tmcOverviewListEntered();
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap1 == null) {
                        this.logChannel.log(100000, "Action Proxy 'InfoActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                return;
            }
            case 50008: {
                try {
                    this.ap2.enterVideoContext(19);
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap2 == null) {
                        this.logChannel.log(100000, "Action Proxy 'SDSManagerActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                try {
                    this.ap1.tpMemoListReset();
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap1 == null) {
                        this.logChannel.log(100000, "Action Proxy 'InfoActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                return;
            }
            case 50009: {
                sMServices.getKeyboardService().setSKIllumination(12, true);
                try {
                    this.ap1.tpMemoListReset();
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap1 == null) {
                        this.logChannel.log(100000, "Action Proxy 'InfoActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                return;
            }
            case 50010: {
                try {
                    this.ap1.tmcMapEntered();
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap1 == null) {
                        this.logChannel.log(100000, "Action Proxy 'InfoActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                return;
            }
            case 50011: {
                try {
                    this.ap1.tmcMapEntered();
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap1 == null) {
                        this.logChannel.log(100000, "Action Proxy 'InfoActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                return;
            }
            case 50013: {
                try {
                    this.ap1.tmcMapEntered();
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap1 == null) {
                        this.logChannel.log(100000, "Action Proxy 'InfoActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                return;
            }
            case 50015: {
                try {
                    this.ap2.enterVideoContext(19);
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap2 == null) {
                        this.logChannel.log(100000, "Action Proxy 'SDSManagerActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                try {
                    this.ap1.tpMemoListReset();
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap1 == null) {
                        this.logChannel.log(100000, "Action Proxy 'InfoActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                return;
            }
            case 50016: {
                try {
                    this.ap1.tmcDetailViewEntered();
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap1 == null) {
                        this.logChannel.log(100000, "Action Proxy 'InfoActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                return;
            }
            case 50017: {
                try {
                    this.ap1.tmcOverviewListEntered();
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap1 == null) {
                        this.logChannel.log(100000, "Action Proxy 'InfoActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                return;
            }
            case 50019: {
                sMServices.getKeyboardService().setSKIllumination(10, true);
                try {
                    this.ap1.tpMemoListReset();
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap1 == null) {
                        this.logChannel.log(100000, "Action Proxy 'InfoActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                return;
            }
            case 50020: {
                try {
                    this.ap1.tmcReadoutDetailViewEntered();
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap1 == null) {
                        this.logChannel.log(100000, "Action Proxy 'InfoActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                return;
            }
            case 50021: {
                try {
                    this.ap1.tmcReadoutOverviewListEntered();
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap1 == null) {
                        this.logChannel.log(100000, "Action Proxy 'InfoActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                return;
            }
            case 50023: {
                try {
                    this.ap1.tmcReadoutMapEntered();
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap1 == null) {
                        this.logChannel.log(100000, "Action Proxy 'InfoActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                return;
            }
            case 50024: {
                sMServices.getKeyboardService().setSKIllumination(10, true);
                try {
                    this.ap1.tpMemoListReset();
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap1 == null) {
                        this.logChannel.log(100000, "Action Proxy 'InfoActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                return;
            }
            case 50025: {
                try {
                    this.ap1.tmcReadoutDetailViewEntered();
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap1 == null) {
                        this.logChannel.log(100000, "Action Proxy 'InfoActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                return;
            }
            case 50026: {
                try {
                    this.ap1.tmcReadoutOverviewListEntered();
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap1 == null) {
                        this.logChannel.log(100000, "Action Proxy 'InfoActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                return;
            }
            case 50028: {
                try {
                    this.ap1.tmcReadoutMapEntered();
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap1 == null) {
                        this.logChannel.log(100000, "Action Proxy 'InfoActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                return;
            }
            case 50029: {
                try {
                    this.ap1.tmcReadoutMapEntered();
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap1 == null) {
                        this.logChannel.log(100000, "Action Proxy 'InfoActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                return;
            }
            case 50030: {
                sMServices.getKeyboardService().setHKIllumination(8, true);
                return;
            }
            case 50039: {
                try {
                    this.ap3.infoLoweredEntertainmentVolumeEntered();
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap3 == null) {
                        this.logChannel.log(100000, "Action Proxy 'ToneActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                return;
            }
            case 50040: {
                try {
                    this.ap3.infoNaviAnnVolumeEntered();
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap3 == null) {
                        this.logChannel.log(100000, "Action Proxy 'ToneActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                return;
            }
            case 50041: {
                try {
                    this.ap3.infoTrafficAnnVolumeEntered();
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap3 == null) {
                        this.logChannel.log(100000, "Action Proxy 'ToneActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                try {
                    this.ap4.taVolumeAdjustmentActivated();
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap4 == null) {
                        this.logChannel.log(100000, "Action Proxy 'TunerActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                return;
            }
            case 50043: {
                try {
                    this.ap1.tmcDetailViewEntered();
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap1 == null) {
                        this.logChannel.log(100000, "Action Proxy 'InfoActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                return;
            }
            case 50045: {
                try {
                    this.ap1.tpMemoAppEntered();
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap1 == null) {
                        this.logChannel.log(100000, "Action Proxy 'InfoActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                return;
            }
            case 50046: {
                sMServices.getKeyboardService().setSKIllumination(9, true);
                return;
            }
            case 50047: {
                sMServices.getKeyboardService().setSKIllumination(9, true);
                return;
            }
            case 50048: {
                sMServices.getKeyboardService().setSKIllumination(9, true);
                return;
            }
            case 50049: {
                try {
                    this.ap1.tmcBreakfastMapEntered();
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap1 == null) {
                        this.logChannel.log(100000, "Action Proxy 'InfoActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                return;
            }
            case 50051: {
                try {
                    this.ap1.tpMemoAppEntered();
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap1 == null) {
                        this.logChannel.log(100000, "Action Proxy 'InfoActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                return;
            }
            case 50052: {
                try {
                    this.ap3.applicationEntered(2);
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap3 == null) {
                        this.logChannel.log(100000, "Action Proxy 'ToneActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                try {
                    this.ap1.tpMemoListEntered();
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap1 == null) {
                        this.logChannel.log(100000, "Action Proxy 'InfoActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                try {
                    this.ap4.tpMemoListEntered();
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap4 == null) {
                        this.logChannel.log(100000, "Action Proxy 'TunerActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                return;
            }
            case 50057: {
                sMServices.getKeyboardService().setHKIllumination(8, true);
                return;
            }
            case 50066: {
                try {
                    this.ap3.infoLoweredEntertainmentVolumeEntered();
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap3 == null) {
                        this.logChannel.log(100000, "Action Proxy 'ToneActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                return;
            }
            case 50067: {
                try {
                    this.ap3.infoNaviAnnVolumeEntered();
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap3 == null) {
                        this.logChannel.log(100000, "Action Proxy 'ToneActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                return;
            }
            case 50068: {
                try {
                    this.ap3.infoTrafficAnnVolumeEntered();
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap3 == null) {
                        this.logChannel.log(100000, "Action Proxy 'ToneActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                return;
            }
            case 50069: {
                try {
                    this.ap1.tpMemoListEntered();
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap1 == null) {
                        this.logChannel.log(100000, "Action Proxy 'InfoActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                try {
                    this.ap4.tpMemoListEntered();
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap4 == null) {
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
            case 50007: {
                try {
                    this.ap1.tmcOverviewListLeft();
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap1 == null) {
                        this.logChannel.log(100000, "Action Proxy 'InfoActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                return;
            }
            case 50008: {
                try {
                    this.ap2.exitVideoContext(19);
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap2 == null) {
                        this.logChannel.log(100000, "Action Proxy 'SDSManagerActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                return;
            }
            case 50009: {
                sMServices.getKeyboardService().setSKIllumination(12, false);
                return;
            }
            case 50010: {
                try {
                    this.ap1.tmcMapLeft();
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap1 == null) {
                        this.logChannel.log(100000, "Action Proxy 'InfoActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                return;
            }
            case 50011: {
                try {
                    this.ap1.tmcMapLeft();
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap1 == null) {
                        this.logChannel.log(100000, "Action Proxy 'InfoActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                return;
            }
            case 50013: {
                try {
                    this.ap1.tmcMapLeft();
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap1 == null) {
                        this.logChannel.log(100000, "Action Proxy 'InfoActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                return;
            }
            case 50015: {
                try {
                    this.ap2.exitVideoContext(19);
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap2 == null) {
                        this.logChannel.log(100000, "Action Proxy 'SDSManagerActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                return;
            }
            case 50016: {
                try {
                    this.ap1.tmcDetailViewLeft();
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap1 == null) {
                        this.logChannel.log(100000, "Action Proxy 'InfoActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                return;
            }
            case 50017: {
                try {
                    this.ap1.tmcOverviewListLeft();
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap1 == null) {
                        this.logChannel.log(100000, "Action Proxy 'InfoActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                return;
            }
            case 50019: {
                sMServices.getKeyboardService().setSKIllumination(10, false);
                return;
            }
            case 50020: {
                try {
                    this.ap1.tmcReadoutDetailViewLeft();
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap1 == null) {
                        this.logChannel.log(100000, "Action Proxy 'InfoActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                return;
            }
            case 50021: {
                try {
                    this.ap1.tmcReadoutOverviewListLeft();
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap1 == null) {
                        this.logChannel.log(100000, "Action Proxy 'InfoActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                return;
            }
            case 50023: {
                try {
                    this.ap1.tmcReadoutMapLeft();
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap1 == null) {
                        this.logChannel.log(100000, "Action Proxy 'InfoActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                return;
            }
            case 50024: {
                sMServices.getKeyboardService().setSKIllumination(10, false);
                return;
            }
            case 50025: {
                try {
                    this.ap1.tmcReadoutDetailViewLeft();
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap1 == null) {
                        this.logChannel.log(100000, "Action Proxy 'InfoActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                return;
            }
            case 50026: {
                try {
                    this.ap1.tmcReadoutOverviewListLeft();
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap1 == null) {
                        this.logChannel.log(100000, "Action Proxy 'InfoActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                return;
            }
            case 50028: {
                try {
                    this.ap1.tmcReadoutMapLeft();
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap1 == null) {
                        this.logChannel.log(100000, "Action Proxy 'InfoActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                return;
            }
            case 50029: {
                try {
                    this.ap1.tmcReadoutMapLeft();
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap1 == null) {
                        this.logChannel.log(100000, "Action Proxy 'InfoActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                return;
            }
            case 50030: {
                sMServices.getKeyboardService().setHKIllumination(8, false);
                return;
            }
            case 50035: {
                try {
                    this.ap1.tpMemoTimerLeft();
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap1 == null) {
                        this.logChannel.log(100000, "Action Proxy 'InfoActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                return;
            }
            case 50039: {
                try {
                    this.ap3.infoLoweredEntertainmentVolumeLeft();
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap3 == null) {
                        this.logChannel.log(100000, "Action Proxy 'ToneActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                return;
            }
            case 50040: {
                try {
                    this.ap3.infoNaviAnnVolumeLeft();
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap3 == null) {
                        this.logChannel.log(100000, "Action Proxy 'ToneActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                return;
            }
            case 50041: {
                try {
                    this.ap3.infoTrafficAnnVolumeLeft();
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap3 == null) {
                        this.logChannel.log(100000, "Action Proxy 'ToneActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                try {
                    this.ap4.taVolumeAdjustmentDeactivated();
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap4 == null) {
                        this.logChannel.log(100000, "Action Proxy 'TunerActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                return;
            }
            case 50043: {
                try {
                    this.ap1.tmcDetailViewLeft();
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap1 == null) {
                        this.logChannel.log(100000, "Action Proxy 'InfoActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                return;
            }
            case 50045: {
                try {
                    this.ap1.tpMemoAppLeft();
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap1 == null) {
                        this.logChannel.log(100000, "Action Proxy 'InfoActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                return;
            }
            case 50046: {
                sMServices.getKeyboardService().setSKIllumination(9, false);
                return;
            }
            case 50047: {
                sMServices.getKeyboardService().setSKIllumination(9, false);
                return;
            }
            case 50048: {
                sMServices.getKeyboardService().setSKIllumination(9, false);
                return;
            }
            case 50049: {
                try {
                    this.ap1.tmcBreakfastMapLeft();
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap1 == null) {
                        this.logChannel.log(100000, "Action Proxy 'InfoActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                return;
            }
            case 50051: {
                try {
                    this.ap1.tpMemoAppLeft();
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap1 == null) {
                        this.logChannel.log(100000, "Action Proxy 'InfoActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                return;
            }
            case 50052: {
                try {
                    this.ap3.applicationLeft();
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap3 == null) {
                        this.logChannel.log(100000, "Action Proxy 'ToneActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                try {
                    this.ap1.tpMemoListLeft();
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap1 == null) {
                        this.logChannel.log(100000, "Action Proxy 'InfoActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                try {
                    this.ap4.tpMemoListLeft();
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap4 == null) {
                        this.logChannel.log(100000, "Action Proxy 'TunerActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                return;
            }
            case 50057: {
                sMServices.getKeyboardService().setHKIllumination(8, false);
                return;
            }
            case 50062: {
                try {
                    this.ap1.tpMemoTimerLeft();
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap1 == null) {
                        this.logChannel.log(100000, "Action Proxy 'InfoActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                return;
            }
            case 50066: {
                try {
                    this.ap3.infoLoweredEntertainmentVolumeLeft();
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap3 == null) {
                        this.logChannel.log(100000, "Action Proxy 'ToneActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                return;
            }
            case 50067: {
                try {
                    this.ap3.infoNaviAnnVolumeLeft();
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap3 == null) {
                        this.logChannel.log(100000, "Action Proxy 'ToneActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                return;
            }
            case 50068: {
                try {
                    this.ap3.infoTrafficAnnVolumeLeft();
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap3 == null) {
                        this.logChannel.log(100000, "Action Proxy 'ToneActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                return;
            }
            case 50069: {
                try {
                    this.ap1.tpMemoListLeft();
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap1 == null) {
                        this.logChannel.log(100000, "Action Proxy 'InfoActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                try {
                    this.ap4.tpMemoListLeft();
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap4 == null) {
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
        if (actionProxy instanceof InfoActionProxy) {
            this.ap1 = (InfoActionProxy)actionProxy;
            this.logChannel.log(10000000, "InfoActionProxy Action Proxy added");
            return this.ap1;
        }
        if (actionProxy instanceof FrameworkActionProxy) {
            this.ap0 = (FrameworkActionProxy)actionProxy;
            this.logChannel.log(10000000, "FrameworkActionProxy Action Proxy added");
            return this.ap0;
        }
        if (actionProxy instanceof TunerActionProxy) {
            this.ap4 = (TunerActionProxy)actionProxy;
            this.logChannel.log(10000000, "TunerActionProxy Action Proxy added");
            return this.ap4;
        }
        if (actionProxy instanceof SDSManagerActionProxy) {
            this.ap2 = (SDSManagerActionProxy)actionProxy;
            this.logChannel.log(10000000, "SDSManagerActionProxy Action Proxy added");
            return this.ap2;
        }
        if (actionProxy instanceof ToneActionProxy) {
            this.ap3 = (ToneActionProxy)actionProxy;
            this.logChannel.log(10000000, "ToneActionProxy Action Proxy added");
            return this.ap3;
        }
        return null;
    }

    public void removeActionProxy(int n, ActionProxy actionProxy) {
        if (actionProxy instanceof InfoActionProxy) {
            this.ap1 = null;
            this.logChannel.log(10000000, "InfoActionProxy Action Proxy removed");
            return;
        }
        if (actionProxy instanceof FrameworkActionProxy) {
            this.ap0 = null;
            this.logChannel.log(10000000, "FrameworkActionProxy Action Proxy removed");
            return;
        }
        if (actionProxy instanceof TunerActionProxy) {
            this.ap4 = null;
            this.logChannel.log(10000000, "TunerActionProxy Action Proxy removed");
            return;
        }
        if (actionProxy instanceof SDSManagerActionProxy) {
            this.ap2 = null;
            this.logChannel.log(10000000, "SDSManagerActionProxy Action Proxy removed");
            return;
        }
        if (actionProxy instanceof ToneActionProxy) {
            this.ap3 = null;
            this.logChannel.log(10000000, "ToneActionProxy Action Proxy removed");
            return;
        }
    }
}

