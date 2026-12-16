/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.combi.sm;

import de.audi.atip.hmi.model.BufferedListModel;
import de.audi.atip.hmi.model.ChoiceModel;
import de.audi.atip.hmi.model.ListModel;
import de.audi.atip.statemachine.ActionProxy;
import de.audi.atip.statemachine.EventMediator;
import de.audi.atip.statemachine.MediatorManager;
import de.audi.atip.statemachine.SMServices;
import de.audi.atip.statemachine.ap.CombiActionProxy;
import de.audi.atip.statemachine.ap.MediaActionProxy;
import de.audi.atip.statemachine.ap.TunerActionProxy;
import de.audi.atip.sysapp.SysConst;
import de.audi.tghu.statemachine.AbstractSMM;
import de.audi.tghu.statemachine.AbstractSysSMM;
import de.audi.tghu.statemachine.mediator.ChangeMediator;
import de.audi.tghu.statemachine.mediator.DataUpdateMediator;
import de.audi.tghu.statemachine.mediator.WaitScreenMediator;
import de.audi.tghu.statemachine.mediator.WaitSyncMediator;
import de.audi.tghu.statemachine.mediator.WaitTimerMediator;
import java.util.NoSuchElementException;

public class CombiSMM
extends AbstractSysSMM {
    public static final int TERMINAL_ID = 1;
    public static final String TERMINAL_NAME = "Combi";
    public static final int MODULE_ID = 0;
    public static final String SMM_NAME = "CombiSMM";
    private TunerActionProxy ap0;
    private MediaActionProxy ap1;
    private CombiActionProxy ap2;

    public CombiSMM() {
        super(1, TERMINAL_NAME, 0, SMM_NAME);
    }

    public CombiSMM(int n, String string) {
        super(1, TERMINAL_NAME, 0, SMM_NAME);
    }

    protected void init() {
        this.smmSlotList = new int[0];
        this.smmSlotModuleIDList = new int[0];
        this.topLevelStateID = 100;
        this.popupIDList = AbstractSMM.EMPTY_INT_LIST;
        this.popupPriorityList = AbstractSMM.EMPTY_INT_LIST;
        this.popupTopLevelStateIDList = AbstractSMM.EMPTY_INT_LIST;
        this.extStateIDList = new int[]{81};
        this.extStateLabelList = new String[]{"KOMBI_RADIO"};
        this.incSlotList = AbstractSMM.EMPTY_INT_LIST;
        this.incSlotStateIDList = AbstractSMM.EMPTY_INT_LIST;
        this.initStates();
        this.initMediators();
        this.initTransitions();
    }

    private void initStates() {
        this.stateSuperstateList = new int[]{-1, 79, 9, 1, 9, 7, 7, 9, 9, 3, 9, 9, 3, 36, 19, 19, 73, 73, 111, 22, 128, 128, 18, 128, 128, -1, 128, 29, -1, 109, 16, 16, 17, 17, 128, 128, 22, 36, 36, 14, 39, 39, 39, 135, 39, 39, 39, 136, 135, 136, 137, 36, -1, 36, 37, 36, 36, 15, 15, 15, 36, 15, 15, 37, 15, 15, 15, 22, 133, 133, 133, 133, 36, 109, 137, 125, 99, 99, 99, 75, 79, 96, 93, 82, 93, 93, 93, 94, 139, 139, 139, 139, 139, 138, 93, 138, 75, 138, 96, 75, -1, 102, 117, 104, 102, 106, 102, 102, 100, 110, 108, 109, 104, 118, 117, 116, 114, 127, 114, 114, 114, 106, 109, 122, 129, 127, 7, 111, 73, 128, 9, 128, 67, 67, 3, 44, 44, 44, 81, 81, 139, 128};
        this.stateDHSList = new int[]{-1, -1, 190013, -1, 190007, 190006, 190017, -1, 190102, -1, 190005, 190012, 190016, 190028, -1, -1, -1, -1, -1, -1, 190053, 190046, -1, 190049, 190050, -1, 190047, 190051, -1, -1, 190054, 190073, 190055, 190074, 190056, 190057, -1, -1, 190024, -1, 190043, 190041, 190044, 190059, -1, 190045, 190042, 190060, 190063, 190064, 190061, 190071, -1, 190070, 190026, 190023, 190069, 190032, 190034, 190033, 190067, 190036, 190035, 190027, 190024, 190031, 190030, -1, 190039, 190040, 190038, 190037, 190068, -1, 190065, -1, 190001, 190004, 190003, -1, 190014, -1, -1, 190080, 190078, 190083, 190082, 190079, 190089, 190087, 190090, 190088, 190091, -1, -1, 190077, -1, 190076, 190086, -1, -1, 190002, -1, 190010, -1, 190075, -1, 190062, -1, -1, -1, 18, 190015, 190019, -1, 190020, -1, -1, -1, 190022, 190021, 190085, -1, 190066, 190025, -1, 190098, 117, -1, -1, 190096, 190052, 190038, -1, 190099, -1, -1, -1, 93, -1, 190100, 190101};
        this.stateFlagList = new int[]{0, 1, 0, 15, 0, 0, 0, 9, 0, 9, 0, 0, 0, 0, 9, 1, 1, 1, 9, 9, 0, 0, 9, 0, 0, 0, 0, 8, 0, 1, 0, 0, 0, 0, 0, 0, 1, 1, 0, 9, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 9, 0, 0, 0, 0, 0, 9, 0, 9, 0, 0, 0, 1, 0, 9, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 9, 1, 6, 1, 8, 0, 9, 1, 0, 9, 0, 1, 0, 1, 8, 9, 9, 9, 81, 0, 0, 9, 0, 1, 9, 1, 8, 0, 0, 1, 8, 0, 1, 8, 49, 1, 9, 0, 0, 0, 1, 0, 9, 9, 9, 81, 9, 0, 0};
        this.stateTriggerEventList = new int[142][];
        this.stateOutTransList = new int[142][];
        this.stateTriggerEventList[1] = new int[]{1, 2, 20113, 20149};
        this.stateOutTransList[1] = new int[]{1, 2, 120, 137};
        this.stateTriggerEventList[3] = new int[]{20025, 20024, 20023, 20022};
        this.stateOutTransList[3] = new int[]{4, 5, 6, 7};
        this.stateTriggerEventList[7] = new int[]{1, 20125, 20108};
        this.stateOutTransList[7] = new int[]{8, 131, 9};
        this.stateTriggerEventList[9] = new int[]{1, 20043};
        this.stateOutTransList[9] = new int[]{10, 3};
        this.stateTriggerEventList[10] = new int[]{20042};
        this.stateOutTransList[10] = new int[]{11};
        this.stateTriggerEventList[14] = new int[]{1, 2, 30002};
        this.stateOutTransList[14] = new int[]{12, 13, 14};
        this.stateTriggerEventList[15] = new int[]{1, 134, 30302};
        this.stateOutTransList[15] = new int[]{15, 16, 17};
        this.stateTriggerEventList[16] = new int[]{1};
        this.stateOutTransList[16] = new int[]{18};
        this.stateTriggerEventList[17] = new int[]{1};
        this.stateOutTransList[17] = new int[]{19};
        this.stateTriggerEventList[18] = new int[]{1, 2, 150, 30014, 30235, 30386};
        this.stateOutTransList[18] = new int[]{20, 21, 22, 23, 121, 122};
        this.stateTriggerEventList[19] = new int[]{1, 2, 30001};
        this.stateOutTransList[19] = new int[]{24, 25, 26};
        this.stateTriggerEventList[22] = new int[]{1, 2, 30302, 30007};
        this.stateOutTransList[22] = new int[]{27, 28, 29, 30};
        this.stateTriggerEventList[27] = new int[]{30404, 30315};
        this.stateOutTransList[27] = new int[]{129, 31};
        this.stateTriggerEventList[29] = new int[]{1, 2};
        this.stateOutTransList[29] = new int[]{32, 33};
        this.stateTriggerEventList[36] = new int[]{1, 2, 134, 30302};
        this.stateOutTransList[36] = new int[]{34, 35, 36, 37};
        this.stateTriggerEventList[39] = new int[]{1, 2, 30001, 30007, 30311, 30312};
        this.stateOutTransList[39] = new int[]{38, 39, 149, 150, 40, 41};
        this.stateTriggerEventList[40] = new int[]{150, 30310};
        this.stateOutTransList[40] = new int[]{42, 43};
        this.stateTriggerEventList[41] = new int[]{30328, 30309, 30329, 30327};
        this.stateOutTransList[41] = new int[]{44, 45, 46, 47};
        this.stateTriggerEventList[42] = new int[]{30313, 150};
        this.stateOutTransList[42] = new int[]{48, 49};
        this.stateTriggerEventList[44] = new int[]{150, 30368};
        this.stateOutTransList[44] = new int[]{50, 51};
        this.stateTriggerEventList[45] = new int[]{30314};
        this.stateOutTransList[45] = new int[]{52};
        this.stateTriggerEventList[46] = new int[]{30368, 150};
        this.stateOutTransList[46] = new int[]{53, 54};
        this.stateTriggerEventList[67] = new int[]{1, 2, 30002};
        this.stateOutTransList[67] = new int[]{134, 135, 57};
        this.stateTriggerEventList[73] = new int[]{1, 2, 150, 30014, 30002, 30386};
        this.stateOutTransList[73] = new int[]{58, 59, 60, 126, 61, 123};
        this.stateTriggerEventList[75] = new int[]{1, 2, 150, 10086, 10049};
        this.stateOutTransList[75] = new int[]{62, 63, 64, 65, 66};
        this.stateTriggerEventList[79] = new int[]{1, 2};
        this.stateOutTransList[79] = new int[]{67, 68};
        this.stateTriggerEventList[81] = new int[]{1, 2, 10047, 10013, 10073, 10066};
        this.stateOutTransList[81] = new int[]{69, 70, 74, 71, 75, 78};
        this.stateTriggerEventList[82] = new int[]{1};
        this.stateOutTransList[82] = new int[]{72};
        this.stateTriggerEventList[93] = new int[]{1, 10046, 10093};
        this.stateOutTransList[93] = new int[]{73, 76, 148};
        this.stateTriggerEventList[94] = new int[]{1};
        this.stateOutTransList[94] = new int[]{77};
        this.stateTriggerEventList[95] = new int[]{10074, 10046};
        this.stateOutTransList[95] = new int[]{79, 80};
        this.stateTriggerEventList[96] = new int[]{1, 2};
        this.stateOutTransList[96] = new int[]{81, 82};
        this.stateTriggerEventList[97] = new int[]{10014, 10052};
        this.stateOutTransList[97] = new int[]{83, 84};
        this.stateTriggerEventList[99] = new int[]{1, 10087};
        this.stateOutTransList[99] = new int[]{85, 86};
        this.stateTriggerEventList[100] = new int[]{1};
        this.stateOutTransList[100] = new int[]{87};
        this.stateTriggerEventList[102] = new int[]{1, 10086, 1032};
        this.stateOutTransList[102] = new int[]{88, 89, 90};
        this.stateTriggerEventList[104] = new int[]{1};
        this.stateOutTransList[104] = new int[]{91};
        this.stateTriggerEventList[106] = new int[]{1};
        this.stateOutTransList[106] = new int[]{92};
        this.stateTriggerEventList[107] = new int[]{1056};
        this.stateOutTransList[107] = new int[]{93};
        this.stateTriggerEventList[108] = new int[]{1, 1039};
        this.stateOutTransList[108] = new int[]{94, 95};
        this.stateTriggerEventList[109] = new int[]{1, 1033};
        this.stateOutTransList[109] = new int[]{96, 97};
        this.stateTriggerEventList[110] = new int[]{1, 1035};
        this.stateOutTransList[110] = new int[]{98, 99};
        this.stateTriggerEventList[111] = new int[]{1};
        this.stateOutTransList[111] = new int[]{100};
        this.stateTriggerEventList[114] = new int[]{1, 10086, 1036, 1034};
        this.stateOutTransList[114] = new int[]{101, 102, 103, 104};
        this.stateTriggerEventList[116] = new int[]{1};
        this.stateOutTransList[116] = new int[]{105};
        this.stateTriggerEventList[117] = new int[]{1, 1038, 150, 1042, 1041};
        this.stateOutTransList[117] = new int[]{106, 107, 108, 109, 110};
        this.stateTriggerEventList[118] = new int[]{1};
        this.stateOutTransList[118] = new int[]{111};
        this.stateTriggerEventList[119] = new int[]{1057};
        this.stateOutTransList[119] = new int[]{112};
        this.stateTriggerEventList[122] = new int[]{1, 2, 150};
        this.stateOutTransList[122] = new int[]{113, 114, 115};
        this.stateTriggerEventList[123] = new int[]{1058};
        this.stateOutTransList[123] = new int[]{116};
        this.stateTriggerEventList[125] = new int[]{1};
        this.stateOutTransList[125] = new int[]{118};
        this.stateTriggerEventList[126] = new int[]{20126, 20127};
        this.stateOutTransList[126] = new int[]{132, 133};
        this.stateTriggerEventList[127] = new int[]{1};
        this.stateOutTransList[127] = new int[]{119};
        this.stateTriggerEventList[128] = new int[]{150};
        this.stateOutTransList[128] = new int[]{125};
        this.stateTriggerEventList[129] = new int[]{30399, 30398};
        this.stateOutTransList[129] = new int[]{127, 128};
        this.stateTriggerEventList[130] = new int[]{20124};
        this.stateOutTransList[130] = new int[]{130};
        this.stateTriggerEventList[133] = new int[]{1, 2};
        this.stateOutTransList[133] = new int[]{56, 136};
        this.stateTriggerEventList[135] = new int[]{1, 30444};
        this.stateOutTransList[135] = new int[]{138, 139};
        this.stateTriggerEventList[136] = new int[]{1, 30445};
        this.stateOutTransList[136] = new int[]{140, 141};
        this.stateTriggerEventList[137] = new int[]{1, 30446};
        this.stateOutTransList[137] = new int[]{142, 143};
        this.stateTriggerEventList[138] = new int[]{1};
        this.stateOutTransList[138] = new int[]{144};
        this.stateTriggerEventList[139] = new int[]{1, 2, 10046};
        this.stateOutTransList[139] = new int[]{145, 146, 147};
        this.stateMediatorList = new int[142][];
        this.stateMediatorList[3] = new int[]{3};
        this.stateMediatorList[7] = new int[]{2};
        this.stateMediatorList[9] = new int[]{1};
        this.stateMediatorList[14] = new int[]{4};
        this.stateMediatorList[18] = new int[]{32, 34};
        this.stateMediatorList[19] = new int[]{5};
        this.stateMediatorList[22] = new int[]{6};
        this.stateMediatorList[27] = new int[]{38};
        this.stateMediatorList[39] = new int[]{10, 9};
        this.stateMediatorList[67] = new int[]{7};
        this.stateMediatorList[73] = new int[]{8, 35};
        this.stateMediatorList[75] = new int[]{12, 11};
        this.stateMediatorList[81] = new int[]{14};
        this.stateMediatorList[93] = new int[]{13, 44};
        this.stateMediatorList[97] = new int[]{16};
        this.stateMediatorList[99] = new int[]{15};
        this.stateMediatorList[102] = new int[]{18, 17};
        this.stateMediatorList[107] = new int[]{19};
        this.stateMediatorList[108] = new int[]{20};
        this.stateMediatorList[109] = new int[]{21};
        this.stateMediatorList[110] = new int[]{29};
        this.stateMediatorList[114] = new int[]{24, 22, 23};
        this.stateMediatorList[117] = new int[]{25, 26};
        this.stateMediatorList[119] = new int[]{27};
        this.stateMediatorList[123] = new int[]{28};
        this.stateMediatorList[126] = new int[]{39};
        this.stateMediatorList[129] = new int[]{37};
        this.stateMediatorList[135] = new int[]{40};
        this.stateMediatorList[136] = new int[]{41};
        this.stateMediatorList[137] = new int[]{42};
        this.stateMediatorList[139] = new int[]{43};
    }

    private void initMediators() {
        this.mediatorList = new EventMediator[45];
        this.mediatorList[1] = new ChangeMediator((MediatorManager)this, 20043, new int[]{20030, 20167});
        this.mediatorList[2] = new ChangeMediator((MediatorManager)this, 20108, new int[]{20153});
        this.mediatorList[3] = new DataUpdateMediator(this, 20024, 20022, 20023, 20025, 20003);
        this.mediatorList[4] = new ChangeMediator((MediatorManager)this, 30002, new int[]{301});
        this.mediatorList[5] = new ChangeMediator(this, 30001, true, new int[]{30176});
        this.mediatorList[6] = new ChangeMediator(this, 30007, true, new int[]{30214});
        this.mediatorList[7] = new ChangeMediator((MediatorManager)this, 30002, new int[]{30095});
        this.mediatorList[8] = new ChangeMediator((MediatorManager)this, 30002, new int[]{301});
        this.mediatorList[9] = new WaitSyncMediator((MediatorManager)this, 30312, 30131);
        this.mediatorList[10] = new WaitSyncMediator((MediatorManager)this, 30311, 30132);
        this.mediatorList[11] = new ChangeMediator((MediatorManager)this, 10049, new int[]{12});
        this.mediatorList[12] = new ChangeMediator((MediatorManager)this, 10086, new int[]{23});
        this.mediatorList[13] = new ChangeMediator((MediatorManager)this, 10046, new int[]{10006});
        this.mediatorList[14] = new ChangeMediator((MediatorManager)this, 10066, new int[]{10119});
        this.mediatorList[15] = new ChangeMediator((MediatorManager)this, 10087, new int[]{50033});
        this.mediatorList[16] = new WaitScreenMediator((MediatorManager)this, 10052, 10091);
        this.mediatorList[17] = new ChangeMediator((MediatorManager)this, 1032, new int[]{12});
        this.mediatorList[18] = new ChangeMediator((MediatorManager)this, 10086, new int[]{23});
        this.mediatorList[19] = new ChangeMediator((MediatorManager)this, 1056, new int[]{36});
        this.mediatorList[20] = new ChangeMediator((MediatorManager)this, 1039, new int[]{36, 301});
        this.mediatorList[21] = new ChangeMediator((MediatorManager)this, 1033, new int[]{20});
        this.mediatorList[22] = new ChangeMediator((MediatorManager)this, 1036, new int[]{12});
        this.mediatorList[23] = new ChangeMediator((MediatorManager)this, 1034, new int[]{21});
        this.mediatorList[24] = new ChangeMediator((MediatorManager)this, 10086, new int[]{23});
        this.mediatorList[25] = new ChangeMediator((MediatorManager)this, 1042, new int[]{11});
        this.mediatorList[26] = new ChangeMediator((MediatorManager)this, 1041, new int[]{36});
        this.mediatorList[27] = new ChangeMediator((MediatorManager)this, 1057, new int[]{36});
        this.mediatorList[28] = new ChangeMediator((MediatorManager)this, 1058, new int[]{60});
        this.mediatorList[29] = new ChangeMediator((MediatorManager)this, 1035, new int[]{17});
        this.mediatorList[32] = new ChangeMediator((MediatorManager)this, 30235, new int[]{30286});
        this.mediatorList[34] = new ChangeMediator((MediatorManager)this, 30386, new int[]{30296});
        this.mediatorList[35] = new ChangeMediator((MediatorManager)this, 30386, new int[]{30296});
        this.mediatorList[37] = new DataUpdateMediator(this, 30399, 30398, 30399, -1, 30293);
        this.mediatorList[38] = new WaitTimerMediator(this, 30404);
        this.mediatorList[39] = new WaitSyncMediator((MediatorManager)this, 20127, 20026);
        this.mediatorList[40] = new ChangeMediator((MediatorManager)this, 30444, new int[]{30302, 30215});
        this.mediatorList[41] = new ChangeMediator((MediatorManager)this, 30445, new int[]{30303, 30215});
        this.mediatorList[42] = new ChangeMediator((MediatorManager)this, 30446, new int[]{30304, 30215});
        this.mediatorList[43] = new ChangeMediator((MediatorManager)this, 10046, new int[]{10006});
        this.mediatorList[44] = new ChangeMediator((MediatorManager)this, 10093, new int[]{10098});
    }

    private void initTransitions() {
        this.transFlagList = new int[]{0, 0, 0, 0, 4, 0, 4, 0, 4, 4, 4, 0, 4, 0, 0, 4, 0, 0, 4, 4, 0, 0, 4, 0, 4, 0, 0, 4, 0, 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 4, 4, 0, 2, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 4, 0, 4, 8, 4, 0, 4, 0, 0, 0, 0, 4, 0, 4, 0, 0, 0, 4, 0, 0, 4, 0, 0, 0, 0, 4, 0, 0, 0, 4, 4, 0, 4, 0, 0, 0, 0, 4, 0, 4, 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 4, 12, 12, 0, 4, 0, 4, 4, 0, 4, 4, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2, 0, 4, 0, 0, 0, 4, 0, 4, 0, 4, 0, 0, 4, 0, 4, 4, 4, 4};
        this.transTrgtStateList = new int[151][];
        this.transTrgtStateList[1] = new int[]{3};
        this.transTrgtStateList[2] = new int[]{79};
        this.transTrgtStateList[3] = new int[]{9};
        this.transTrgtStateList[4] = new int[]{134, 12};
        this.transTrgtStateList[5] = this.transTrgtStateList[3];
        this.transTrgtStateList[6] = this.transTrgtStateList[4];
        this.transTrgtStateList[7] = new int[]{12};
        this.transTrgtStateList[8] = new int[]{6, 5};
        this.transTrgtStateList[9] = this.transTrgtStateList[8];
        this.transTrgtStateList[10] = new int[]{8, 4, 11, 2, 7, 130, 130};
        this.transTrgtStateList[11] = new int[]{1};
        this.transTrgtStateList[12] = new int[]{39, 73};
        this.transTrgtStateList[13] = new int[]{19};
        this.transTrgtStateList[14] = new int[]{14};
        this.transTrgtStateList[15] = new int[]{58, 62, 61, 66, 65, 59, 57, 64};
        this.transTrgtStateList[16] = new int[]{67};
        this.transTrgtStateList[17] = new int[]{127};
        this.transTrgtStateList[18] = new int[]{31, 30};
        this.transTrgtStateList[19] = new int[]{32, 33};
        this.transTrgtStateList[20] = new int[]{22};
        this.transTrgtStateList[21] = this.transTrgtStateList[17];
        this.transTrgtStateList[22] = new int[]{117, 125};
        this.transTrgtStateList[23] = new int[]{29};
        this.transTrgtStateList[24] = new int[]{67, 14, 15};
        this.transTrgtStateList[25] = this.transTrgtStateList[20];
        this.transTrgtStateList[26] = this.transTrgtStateList[13];
        this.transTrgtStateList[27] = new int[]{67, 19, 36};
        this.transTrgtStateList[28] = new int[]{18};
        this.transTrgtStateList[29] = this.transTrgtStateList[28];
        this.transTrgtStateList[30] = this.transTrgtStateList[20];
        this.transTrgtStateList[31] = this.transTrgtStateList[23];
        this.transTrgtStateList[32] = new int[]{27};
        this.transTrgtStateList[33] = this.transTrgtStateList[28];
        this.transTrgtStateList[34] = new int[]{51, 54, 63, 13, 55, 72, 60, 38};
        this.transTrgtStateList[35] = this.transTrgtStateList[28];
        this.transTrgtStateList[36] = this.transTrgtStateList[16];
        this.transTrgtStateList[37] = this.transTrgtStateList[17];
        this.transTrgtStateList[38] = new int[]{41};
        this.transTrgtStateList[39] = this.transTrgtStateList[14];
        this.transTrgtStateList[40] = new int[]{46, 40};
        this.transTrgtStateList[41] = new int[]{42, 40, 45};
        this.transTrgtStateList[42] = this.transTrgtStateList[38];
        this.transTrgtStateList[43] = this.transTrgtStateList[3];
        this.transTrgtStateList[44] = new int[]{136};
        this.transTrgtStateList[45] = new int[]{10};
        this.transTrgtStateList[46] = new int[]{137};
        this.transTrgtStateList[47] = new int[]{135};
        this.transTrgtStateList[48] = new int[]{42};
        this.transTrgtStateList[49] = new int[]{40};
        this.transTrgtStateList[50] = this.transTrgtStateList[38];
        this.transTrgtStateList[51] = this.transTrgtStateList[38];
        this.transTrgtStateList[52] = this.transTrgtStateList[49];
        this.transTrgtStateList[53] = this.transTrgtStateList[38];
        this.transTrgtStateList[54] = this.transTrgtStateList[38];
        this.transTrgtStateList[56] = new int[]{71, 68, 69, 133, 70};
        this.transTrgtStateList[57] = new int[]{133};
        this.transTrgtStateList[58] = new int[]{67, 34, 26, 23, 73, 21, 16, 17, 35, 24, 131, 141, 24, 20};
        this.transTrgtStateList[59] = new int[]{111};
        this.transTrgtStateList[60] = this.transTrgtStateList[22];
        this.transTrgtStateList[61] = new int[]{73};
        this.transTrgtStateList[62] = new int[]{99, 79, 96};
        this.transTrgtStateList[63] = new int[]{117};
        this.transTrgtStateList[64] = this.transTrgtStateList[63];
        this.transTrgtStateList[65] = new int[]{75};
        this.transTrgtStateList[66] = this.transTrgtStateList[65];
        this.transTrgtStateList[67] = this.transTrgtStateList[11];
        this.transTrgtStateList[68] = this.transTrgtStateList[65];
        this.transTrgtStateList[69] = new int[]{139, 97, 138};
        this.transTrgtStateList[70] = new int[]{96};
        this.transTrgtStateList[71] = new int[]{97};
        this.transTrgtStateList[72] = new int[]{83};
        this.transTrgtStateList[73] = new int[]{97, 82, 86, 85, 94, 139, 84};
        this.transTrgtStateList[74] = new int[]{95};
        this.transTrgtStateList[75] = new int[]{81};
        this.transTrgtStateList[76] = this.transTrgtStateList[73];
        this.transTrgtStateList[77] = new int[]{87};
        this.transTrgtStateList[78] = new int[]{139};
        this.transTrgtStateList[79] = this.transTrgtStateList[75];
        this.transTrgtStateList[80] = new int[]{93};
        this.transTrgtStateList[81] = this.transTrgtStateList[75];
        this.transTrgtStateList[82] = this.transTrgtStateList[65];
        this.transTrgtStateList[83] = this.transTrgtStateList[80];
        this.transTrgtStateList[84] = this.transTrgtStateList[80];
        this.transTrgtStateList[85] = new int[]{76, 78, 77};
        this.transTrgtStateList[86] = this.transTrgtStateList[85];
        this.transTrgtStateList[87] = new int[]{108};
        this.transTrgtStateList[88] = new int[]{107, 101, 104, 106};
        this.transTrgtStateList[89] = new int[]{102};
        this.transTrgtStateList[90] = this.transTrgtStateList[89];
        this.transTrgtStateList[91] = new int[]{103};
        this.transTrgtStateList[92] = new int[]{105};
        this.transTrgtStateList[93] = this.transTrgtStateList[89];
        this.transTrgtStateList[94] = new int[]{110};
        this.transTrgtStateList[95] = new int[]{117, 73};
        this.transTrgtStateList[96] = this.transTrgtStateList[59];
        this.transTrgtStateList[97] = this.transTrgtStateList[63];
        this.transTrgtStateList[98] = new int[]{109};
        this.transTrgtStateList[99] = this.transTrgtStateList[63];
        this.transTrgtStateList[100] = this.transTrgtStateList[63];
        this.transTrgtStateList[101] = new int[]{119, 120, 116, 118};
        this.transTrgtStateList[102] = new int[]{114};
        this.transTrgtStateList[103] = this.transTrgtStateList[102];
        this.transTrgtStateList[104] = this.transTrgtStateList[63];
        this.transTrgtStateList[105] = new int[]{115};
        this.transTrgtStateList[106] = new int[]{114, 102};
        this.transTrgtStateList[107] = this.transTrgtStateList[65];
        this.transTrgtStateList[108] = new int[]{125, 122};
        this.transTrgtStateList[109] = this.transTrgtStateList[63];
        this.transTrgtStateList[110] = this.transTrgtStateList[63];
        this.transTrgtStateList[111] = new int[]{113};
        this.transTrgtStateList[112] = this.transTrgtStateList[102];
        this.transTrgtStateList[113] = new int[]{122, 123};
        this.transTrgtStateList[114] = this.transTrgtStateList[28];
        this.transTrgtStateList[115] = this.transTrgtStateList[22];
        this.transTrgtStateList[116] = new int[]{122};
        this.transTrgtStateList[118] = this.transTrgtStateList[65];
        this.transTrgtStateList[119] = this.transTrgtStateList[17];
        this.transTrgtStateList[120] = this.transTrgtStateList[11];
        this.transTrgtStateList[121] = this.transTrgtStateList[20];
        this.transTrgtStateList[122] = new int[]{124};
        this.transTrgtStateList[123] = this.transTrgtStateList[122];
        this.transTrgtStateList[125] = new int[]{39};
        this.transTrgtStateList[126] = this.transTrgtStateList[23];
        this.transTrgtStateList[127] = this.transTrgtStateList[28];
        this.transTrgtStateList[128] = this.transTrgtStateList[122];
        this.transTrgtStateList[129] = this.transTrgtStateList[23];
        this.transTrgtStateList[130] = this.transTrgtStateList[11];
        this.transTrgtStateList[131] = new int[]{126};
        this.transTrgtStateList[132] = this.transTrgtStateList[125];
        this.transTrgtStateList[133] = new int[]{7};
        this.transTrgtStateList[134] = new int[]{132, 133};
        this.transTrgtStateList[135] = this.transTrgtStateList[20];
        this.transTrgtStateList[136] = this.transTrgtStateList[16];
        this.transTrgtStateList[137] = this.transTrgtStateList[11];
        this.transTrgtStateList[138] = new int[]{48, 43};
        this.transTrgtStateList[139] = this.transTrgtStateList[47];
        this.transTrgtStateList[140] = new int[]{49, 47};
        this.transTrgtStateList[141] = this.transTrgtStateList[44];
        this.transTrgtStateList[142] = new int[]{74, 50};
        this.transTrgtStateList[143] = this.transTrgtStateList[46];
        this.transTrgtStateList[144] = new int[]{138};
        this.transTrgtStateList[145] = new int[]{88, 92, 91, 90, 89, 140, 139};
        this.transTrgtStateList[146] = this.transTrgtStateList[80];
        this.transTrgtStateList[147] = this.transTrgtStateList[78];
        this.transTrgtStateList[148] = this.transTrgtStateList[71];
        this.transTrgtStateList[149] = this.transTrgtStateList[125];
        this.transTrgtStateList[150] = this.transTrgtStateList[125];
        this.transTrgtFlagList = new int[151][];
        this.transTrgtFlagList[1] = new int[]{0};
        this.transTrgtFlagList[2] = new int[]{32};
        this.transTrgtFlagList[3] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[4] = new int[]{0, 64};
        this.transTrgtFlagList[5] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[6] = this.transTrgtFlagList[4];
        this.transTrgtFlagList[7] = new int[]{64};
        this.transTrgtFlagList[8] = new int[]{0, 0};
        this.transTrgtFlagList[9] = this.transTrgtFlagList[8];
        this.transTrgtFlagList[10] = new int[]{64, 64, 64, 64, 0, 64, 64};
        this.transTrgtFlagList[11] = this.transTrgtFlagList[2];
        this.transTrgtFlagList[12] = this.transTrgtFlagList[8];
        this.transTrgtFlagList[13] = this.transTrgtFlagList[2];
        this.transTrgtFlagList[14] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[15] = new int[]{64, 64, 64, 64, 64, 64, 64, 64};
        this.transTrgtFlagList[16] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[17] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[18] = new int[]{64, 64};
        this.transTrgtFlagList[19] = this.transTrgtFlagList[18];
        this.transTrgtFlagList[20] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[21] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[22] = this.transTrgtFlagList[8];
        this.transTrgtFlagList[23] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[24] = new int[]{0, 0, 0};
        this.transTrgtFlagList[25] = this.transTrgtFlagList[2];
        this.transTrgtFlagList[26] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[27] = this.transTrgtFlagList[24];
        this.transTrgtFlagList[28] = this.transTrgtFlagList[2];
        this.transTrgtFlagList[29] = this.transTrgtFlagList[2];
        this.transTrgtFlagList[30] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[31] = this.transTrgtFlagList[2];
        this.transTrgtFlagList[32] = this.transTrgtFlagList[7];
        this.transTrgtFlagList[33] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[34] = this.transTrgtFlagList[15];
        this.transTrgtFlagList[35] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[36] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[37] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[38] = this.transTrgtFlagList[7];
        this.transTrgtFlagList[39] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[40] = this.transTrgtFlagList[4];
        this.transTrgtFlagList[41] = new int[]{64, 0, 64};
        this.transTrgtFlagList[42] = this.transTrgtFlagList[7];
        this.transTrgtFlagList[44] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[46] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[47] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[48] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[49] = this.transTrgtFlagList[7];
        this.transTrgtFlagList[50] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[51] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[52] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[53] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[54] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[56] = new int[]{64, 64, 64, 32, 64};
        this.transTrgtFlagList[57] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[58] = new int[]{0, 64, 64, 64, 32, 64, 0, 0, 64, 64, 0, 0, 64, 0};
        this.transTrgtFlagList[59] = new int[]{24};
        this.transTrgtFlagList[60] = this.transTrgtFlagList[8];
        this.transTrgtFlagList[61] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[62] = this.transTrgtFlagList[24];
        this.transTrgtFlagList[63] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[64] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[65] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[66] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[67] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[68] = this.transTrgtFlagList[2];
        this.transTrgtFlagList[69] = new int[]{0, 64, 0};
        this.transTrgtFlagList[70] = this.transTrgtFlagList[2];
        this.transTrgtFlagList[71] = this.transTrgtFlagList[7];
        this.transTrgtFlagList[72] = this.transTrgtFlagList[7];
        this.transTrgtFlagList[73] = new int[]{64, 0, 64, 64, 0, 0, 64};
        this.transTrgtFlagList[74] = this.transTrgtFlagList[7];
        this.transTrgtFlagList[75] = this.transTrgtFlagList[2];
        this.transTrgtFlagList[76] = this.transTrgtFlagList[73];
        this.transTrgtFlagList[77] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[78] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[79] = this.transTrgtFlagList[2];
        this.transTrgtFlagList[80] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[81] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[82] = this.transTrgtFlagList[2];
        this.transTrgtFlagList[83] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[84] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[85] = new int[]{64, 64, 64};
        this.transTrgtFlagList[86] = this.transTrgtFlagList[85];
        this.transTrgtFlagList[87] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[88] = new int[]{64, 64, 0, 0};
        this.transTrgtFlagList[89] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[90] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[91] = this.transTrgtFlagList[7];
        this.transTrgtFlagList[92] = this.transTrgtFlagList[7];
        this.transTrgtFlagList[93] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[94] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[95] = this.transTrgtFlagList[8];
        this.transTrgtFlagList[96] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[97] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[98] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[99] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[100] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[101] = this.transTrgtFlagList[88];
        this.transTrgtFlagList[102] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[103] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[104] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[105] = this.transTrgtFlagList[7];
        this.transTrgtFlagList[106] = this.transTrgtFlagList[8];
        this.transTrgtFlagList[107] = new int[]{8};
        this.transTrgtFlagList[108] = this.transTrgtFlagList[8];
        this.transTrgtFlagList[109] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[110] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[111] = this.transTrgtFlagList[7];
        this.transTrgtFlagList[112] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[113] = new int[]{32, 64};
        this.transTrgtFlagList[114] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[115] = this.transTrgtFlagList[8];
        this.transTrgtFlagList[116] = this.transTrgtFlagList[2];
        this.transTrgtFlagList[118] = this.transTrgtFlagList[107];
        this.transTrgtFlagList[119] = new int[]{16};
        this.transTrgtFlagList[120] = this.transTrgtFlagList[2];
        this.transTrgtFlagList[121] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[122] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[123] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[125] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[126] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[127] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[128] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[129] = this.transTrgtFlagList[2];
        this.transTrgtFlagList[130] = this.transTrgtFlagList[2];
        this.transTrgtFlagList[131] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[133] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[134] = this.transTrgtFlagList[8];
        this.transTrgtFlagList[135] = this.transTrgtFlagList[2];
        this.transTrgtFlagList[136] = this.transTrgtFlagList[2];
        this.transTrgtFlagList[137] = this.transTrgtFlagList[2];
        this.transTrgtFlagList[138] = this.transTrgtFlagList[18];
        this.transTrgtFlagList[139] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[140] = this.transTrgtFlagList[18];
        this.transTrgtFlagList[141] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[142] = this.transTrgtFlagList[18];
        this.transTrgtFlagList[143] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[144] = this.transTrgtFlagList[119];
        this.transTrgtFlagList[145] = new int[]{64, 64, 64, 64, 64, 64, 32};
        this.transTrgtFlagList[146] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[147] = this.transTrgtFlagList[2];
        this.transTrgtFlagList[148] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[149] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[150] = this.transTrgtFlagList[1];
        this.initStreamList();
    }

    private void initStreamList() {
        int n = this.addState(9, 190097, 0, null, null);
        this.transTrgtStateList[10] = new int[]{n, 8, 4, 11, 2, 7, 130, 130};
        this.transTrgtFlagList[10] = new int[]{64, 64, 64, 64, 64, 0, 64, 64};
    }

    public boolean checkGuard(int n, int n2) {
        try {
            if (n == 10) {
                if (n2 == 0) {
                    int n3 = ((ChoiceModel)this.getModel(20167)).getValue();
                    return n3 == 11 || n3 == 12;
                }
                --n2;
            }
            switch (n) {
                case 4: {
                    switch (n2) {
                        case 0: {
                            return ((ChoiceModel)this.getModel(20167)).getValue() == 9 || ((ChoiceModel)this.getModel(20167)).getValue() == 10;
                        }
                        case 1: {
                            return true;
                        }
                    }
                    return false;
                }
                case 6: {
                    switch (n2) {
                        case 0: {
                            return ((ChoiceModel)this.getModel(20167)).getValue() == 9 || ((ChoiceModel)this.getModel(20167)).getValue() == 10;
                        }
                        case 1: {
                            return true;
                        }
                    }
                    return false;
                }
                case 8: {
                    switch (n2) {
                        case 0: {
                            return ((ChoiceModel)this.getModel(20153)).getValue() == 0;
                        }
                        case 1: {
                            return true;
                        }
                    }
                    return false;
                }
                case 9: {
                    switch (n2) {
                        case 0: {
                            return ((ChoiceModel)this.getModel(20153)).getValue() == 0;
                        }
                        case 1: {
                            return true;
                        }
                    }
                    return false;
                }
                case 10: {
                    switch (n2) {
                        case 0: {
                            return ((ChoiceModel)this.getModel(20030)).getValue() == 4;
                        }
                        case 1: {
                            return ((ChoiceModel)this.getModel(20030)).getValue() == 0;
                        }
                        case 2: {
                            return ((ChoiceModel)this.getModel(20030)).getValue() == 5;
                        }
                        case 3: {
                            return ((ChoiceModel)this.getModel(20030)).getValue() == 6;
                        }
                        case 4: {
                            return ((ChoiceModel)this.getModel(20030)).getValue() == 1;
                        }
                        case 5: {
                            return ((ChoiceModel)this.getModel(20030)).getValue() == 7;
                        }
                        case 6: {
                            return true;
                        }
                    }
                    return false;
                }
                case 12: {
                    switch (n2) {
                        case 0: {
                            return ((ChoiceModel)this.getModel(301)).getValue() == 0;
                        }
                        case 1: {
                            return true;
                        }
                    }
                    return false;
                }
                case 15: {
                    switch (n2) {
                        case 0: {
                            return ((ChoiceModel)this.getModel(30176)).getValue() == 6;
                        }
                        case 1: {
                            return ((ChoiceModel)this.getModel(30176)).getValue() == 9;
                        }
                        case 2: {
                            return ((ChoiceModel)this.getModel(30176)).getValue() == 10;
                        }
                        case 3: {
                            return ((ChoiceModel)this.getModel(30176)).getValue() == 52;
                        }
                        case 4: {
                            return ((ChoiceModel)this.getModel(30176)).getValue() == 53;
                        }
                        case 5: {
                            return ((ChoiceModel)this.getModel(30176)).getValue() == 4;
                        }
                        case 6: {
                            return ((ChoiceModel)this.getModel(30176)).getValue() == 1;
                        }
                        case 7: {
                            return true;
                        }
                    }
                    return false;
                }
                case 18: {
                    switch (n2) {
                        case 0: {
                            return ((ChoiceModel)this.getModel(30309)).getValue() == 1;
                        }
                        case 1: {
                            return true;
                        }
                    }
                    return false;
                }
                case 19: {
                    switch (n2) {
                        case 0: {
                            return ((ChoiceModel)this.getModel(30338)).getValue() > 0 || ((ChoiceModel)this.getModel(30308)).getValue() == 1;
                        }
                        case 1: {
                            return true;
                        }
                    }
                    return false;
                }
                case 22: {
                    switch (n2) {
                        case 0: {
                            return ((ChoiceModel)this.getModel(301)).getValue() > 0;
                        }
                        case 1: {
                            return true;
                        }
                    }
                    return false;
                }
                case 24: {
                    switch (n2) {
                        case 0: {
                            return ((ChoiceModel)this.getModel(30286)).getValue() == 1;
                        }
                        case 1: {
                            return ((ChoiceModel)this.getModel(30176)).getValue() == 0;
                        }
                        case 2: {
                            return true;
                        }
                    }
                    return false;
                }
                case 27: {
                    switch (n2) {
                        case 0: {
                            return ((ChoiceModel)this.getModel(30286)).getValue() == 1;
                        }
                        case 1: {
                            return ((ChoiceModel)this.getModel(30214)).getValue() == 9;
                        }
                        case 2: {
                            return true;
                        }
                    }
                    return false;
                }
                case 34: {
                    switch (n2) {
                        case 0: {
                            return ((ChoiceModel)this.getModel(30214)).getValue() == 12;
                        }
                        case 1: {
                            return ((ChoiceModel)this.getModel(30214)).getValue() == 4;
                        }
                        case 2: {
                            return ((ChoiceModel)this.getModel(30214)).getValue() == 5;
                        }
                        case 3: {
                            return ((ChoiceModel)this.getModel(30214)).getValue() == 6;
                        }
                        case 4: {
                            return ((ChoiceModel)this.getModel(30214)).getValue() == 3 || ((ChoiceModel)this.getModel(30214)).getValue() == 7;
                        }
                        case 5: {
                            return ((ChoiceModel)this.getModel(30214)).getValue() == 8;
                        }
                        case 6: {
                            return ((ChoiceModel)this.getModel(30214)).getValue() == 10;
                        }
                        case 7: {
                            return true;
                        }
                    }
                    return false;
                }
                case 40: {
                    switch (n2) {
                        case 0: {
                            return ((ChoiceModel)this.getModel(30130)).getValue() == 1;
                        }
                        case 1: {
                            return true;
                        }
                    }
                    return false;
                }
                case 41: {
                    switch (n2) {
                        case 0: {
                            return ((ListModel)this.getModel(30129)).getLength() > 1;
                        }
                        case 1: {
                            return ((ListModel)this.getModel(30129)).getLength() == 1;
                        }
                        case 2: {
                            return true;
                        }
                    }
                    return false;
                }
                case 56: {
                    switch (n2) {
                        case 0: {
                            return ((ChoiceModel)this.getModel(30095)).getValue() == 4;
                        }
                        case 1: {
                            return ((ChoiceModel)this.getModel(30095)).getValue() == 2;
                        }
                        case 2: {
                            return ((ChoiceModel)this.getModel(30095)).getValue() == 17;
                        }
                        case 3: {
                            return ((ChoiceModel)this.getModel(30095)).getValue() == 0;
                        }
                        case 4: {
                            return true;
                        }
                    }
                    return false;
                }
                case 58: {
                    switch (n2) {
                        case 0: {
                            return ((ChoiceModel)this.getModel(30286)).getValue() == 1;
                        }
                        case 1: {
                            return ((ChoiceModel)this.getModel(301)).getValue() == 7;
                        }
                        case 2: {
                            return ((ChoiceModel)this.getModel(301)).getValue() == 2 || ((ChoiceModel)this.getModel(301)).getValue() == 12;
                        }
                        case 3: {
                            return ((ChoiceModel)this.getModel(301)).getValue() == 5;
                        }
                        case 4: {
                            return ((ChoiceModel)this.getModel(301)).getValue() == 0;
                        }
                        case 5: {
                            return ((ChoiceModel)this.getModel(301)).getValue() == 3 || ((ChoiceModel)this.getModel(301)).getValue() == 9 || ((ChoiceModel)this.getModel(301)).getValue() == 16;
                        }
                        case 6: {
                            return ((ChoiceModel)this.getModel(301)).getValue() == 1;
                        }
                        case 7: {
                            return ((ChoiceModel)this.getModel(301)).getValue() == 6;
                        }
                        case 8: {
                            return ((ChoiceModel)this.getModel(301)).getValue() == 10;
                        }
                        case 9: {
                            return ((ChoiceModel)this.getModel(301)).getValue() == 8;
                        }
                        case 10: {
                            return ((ChoiceModel)this.getModel(301)).getValue() == 4 || ((ChoiceModel)this.getModel(301)).getValue() == 11 || ((ChoiceModel)this.getModel(301)).getValue() == 13;
                        }
                        case 11: {
                            return ((ChoiceModel)this.getModel(301)).getValue() == 14;
                        }
                        case 12: {
                            return ((ChoiceModel)this.getModel(301)).getValue() == 15;
                        }
                        case 13: {
                            return true;
                        }
                    }
                    return false;
                }
                case 60: {
                    switch (n2) {
                        case 0: {
                            return ((ChoiceModel)this.getModel(301)).getValue() > 0;
                        }
                        case 1: {
                            return true;
                        }
                    }
                    return false;
                }
                case 62: {
                    switch (n2) {
                        case 0: {
                            return ((ChoiceModel)this.getModel(23)).getValue() == 1;
                        }
                        case 1: {
                            return ((ChoiceModel)this.getModel(12)).getValue() == 1;
                        }
                        case 2: {
                            return true;
                        }
                    }
                    return false;
                }
                case 67: {
                    switch (n2) {
                        case 0: {
                            return true;
                        }
                    }
                    return false;
                }
                case 69: {
                    switch (n2) {
                        case 0: {
                            return ((ChoiceModel)this.getModel(10119)).getValue() > 0 && ((ChoiceModel)this.getModel(10006)).getValue() == 7;
                        }
                        case 1: {
                            return ((ChoiceModel)this.getModel(10098)).getValue() == 1;
                        }
                        case 2: {
                            return true;
                        }
                    }
                    return false;
                }
                case 73: {
                    switch (n2) {
                        case 0: {
                            return ((ChoiceModel)this.getModel(10098)).getValue() == 1;
                        }
                        case 1: {
                            return ((ChoiceModel)this.getModel(10006)).getValue() == 5;
                        }
                        case 2: {
                            return ((ChoiceModel)this.getModel(10006)).getValue() == 2;
                        }
                        case 3: {
                            return ((ChoiceModel)this.getModel(10006)).getValue() == 3;
                        }
                        case 4: {
                            return ((ChoiceModel)this.getModel(10006)).getValue() == 7 && ((ChoiceModel)this.getModel(10119)).getValue() == 0;
                        }
                        case 5: {
                            return ((ChoiceModel)this.getModel(10006)).getValue() == 7 && ((ChoiceModel)this.getModel(10119)).getValue() > 0;
                        }
                        case 6: {
                            return true;
                        }
                    }
                    return false;
                }
                case 76: {
                    switch (n2) {
                        case 0: {
                            return ((ChoiceModel)this.getModel(10098)).getValue() == 1;
                        }
                        case 1: {
                            return ((ChoiceModel)this.getModel(10006)).getValue() == 5;
                        }
                        case 2: {
                            return ((ChoiceModel)this.getModel(10006)).getValue() == 2;
                        }
                        case 3: {
                            return ((ChoiceModel)this.getModel(10006)).getValue() == 3;
                        }
                        case 4: {
                            return ((ChoiceModel)this.getModel(10006)).getValue() == 7 && ((ChoiceModel)this.getModel(10119)).getValue() == 0;
                        }
                        case 5: {
                            return ((ChoiceModel)this.getModel(10006)).getValue() == 7 && ((ChoiceModel)this.getModel(10119)).getValue() > 0;
                        }
                        case 6: {
                            return true;
                        }
                    }
                    return false;
                }
                case 81: {
                    switch (n2) {
                        case 0: {
                            return true;
                        }
                    }
                    return false;
                }
                case 85: {
                    switch (n2) {
                        case 0: {
                            return ((ChoiceModel)this.getModel(50033)).getValue() == 1;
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
                case 86: {
                    switch (n2) {
                        case 0: {
                            return ((ChoiceModel)this.getModel(50033)).getValue() == 1;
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
                case 88: {
                    switch (n2) {
                        case 0: {
                            return ((ChoiceModel)this.getModel(36)).getValue() != 0;
                        }
                        case 1: {
                            return ((ChoiceModel)this.getModel(23)).getValue() == 1;
                        }
                        case 2: {
                            return ((ChoiceModel)this.getModel(12)).getValue() == 1;
                        }
                        case 3: {
                            return true;
                        }
                    }
                    return false;
                }
                case 93: {
                    return ((ChoiceModel)this.getModel(36)).getValue() == 0;
                }
                case 95: {
                    if (((ChoiceModel)this.getModel(301)).getValue() != 1 && ((ChoiceModel)this.getModel(301)).getValue() != 6 && ((ChoiceModel)this.getModel(301)).getValue() != 7 && ((ChoiceModel)this.getModel(301)).getValue() != 10 && ((ChoiceModel)this.getModel(301)).getValue() != 3 && ((ChoiceModel)this.getModel(301)).getValue() != 9 && ((ChoiceModel)this.getModel(301)).getValue() != 16) {
                        return false;
                    }
                    switch (n2) {
                        case 0: {
                            return ((ChoiceModel)this.getModel(295)).getValue() == 0;
                        }
                        case 1: {
                            return true;
                        }
                    }
                    return false;
                }
                case 101: {
                    switch (n2) {
                        case 0: {
                            return ((ChoiceModel)this.getModel(36)).getValue() != 0;
                        }
                        case 1: {
                            return ((ChoiceModel)this.getModel(23)).getValue() == 1;
                        }
                        case 2: {
                            return ((ChoiceModel)this.getModel(12)).getValue() == 1;
                        }
                        case 3: {
                            return true;
                        }
                    }
                    return false;
                }
                case 106: {
                    switch (n2) {
                        case 0: {
                            return ((ChoiceModel)this.getModel(18)).getValue() == 2 && ((ChoiceModel)this.getModel(11)).getValue() == 1;
                        }
                        case 1: {
                            return true;
                        }
                    }
                    return false;
                }
                case 107: {
                    return ((ChoiceModel)this.getModel(295)).getValue() == 1;
                }
                case 108: {
                    if (((ChoiceModel)this.getModel(295)).getValue() != 1) {
                        return false;
                    }
                    switch (n2) {
                        case 0: {
                            return SysConst.getSysConst(24) == 0;
                        }
                        case 1: {
                            return true;
                        }
                    }
                    return false;
                }
                case 110: {
                    return ((ChoiceModel)this.getModel(301)).getValue() == 0;
                }
                case 112: {
                    return ((ChoiceModel)this.getModel(36)).getValue() == 0;
                }
                case 113: {
                    switch (n2) {
                        case 0: {
                            return ((ChoiceModel)this.getModel(60)).getValue() == 1;
                        }
                        case 1: {
                            return true;
                        }
                    }
                    return false;
                }
                case 115: {
                    switch (n2) {
                        case 0: {
                            return ((ChoiceModel)this.getModel(301)).getValue() > 0;
                        }
                        case 1: {
                            return true;
                        }
                    }
                    return false;
                }
                case 116: {
                    return ((ChoiceModel)this.getModel(60)).getValue() == 1;
                }
                case 134: {
                    switch (n2) {
                        case 0: {
                            return ((ChoiceModel)this.getModel(30095)).getValue() == 0;
                        }
                        case 1: {
                            return true;
                        }
                    }
                    return false;
                }
                case 138: {
                    switch (n2) {
                        case 0: {
                            return ((BufferedListModel)this.getModel(30302)).getLength() == 0 || ((ChoiceModel)this.getModel(30215)).getValue() == 0;
                        }
                        case 1: {
                            return true;
                        }
                    }
                    return false;
                }
                case 140: {
                    switch (n2) {
                        case 0: {
                            return ((BufferedListModel)this.getModel(30303)).getLength() == 0 || ((ChoiceModel)this.getModel(30215)).getValue() == 0;
                        }
                        case 1: {
                            return true;
                        }
                    }
                    return false;
                }
                case 142: {
                    switch (n2) {
                        case 0: {
                            return ((BufferedListModel)this.getModel(30304)).getLength() == 0 || ((ChoiceModel)this.getModel(30215)).getValue() == 0;
                        }
                        case 1: {
                            return true;
                        }
                    }
                    return false;
                }
                case 145: {
                    switch (n2) {
                        case 0: {
                            return ((ChoiceModel)this.getModel(10119)).getValue() == 6;
                        }
                        case 1: {
                            return ((ChoiceModel)this.getModel(10119)).getValue() == 4;
                        }
                        case 2: {
                            return ((ChoiceModel)this.getModel(10119)).getValue() == 3 || ((ChoiceModel)this.getModel(10119)).getValue() == 2;
                        }
                        case 3: {
                            return ((ChoiceModel)this.getModel(10119)).getValue() == 5;
                        }
                        case 4: {
                            return ((ChoiceModel)this.getModel(10119)).getValue() == 1;
                        }
                        case 5: {
                            return ((ChoiceModel)this.getModel(10119)).getValue() == 7;
                        }
                        case 6: {
                            return true;
                        }
                    }
                    return false;
                }
                case 147: {
                    return ((ChoiceModel)this.getModel(10006)).getValue() != 7;
                }
                case 148: {
                    return ((ChoiceModel)this.getModel(10098)).getValue() == 1;
                }
                case 149: {
                    return ((ChoiceModel)this.getModel(30176)).getValue() == 0;
                }
                case 150: {
                    return ((ChoiceModel)this.getModel(295)).getValue() == 9;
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
            case 59: {
                try {
                    this.ap0.combiStationListEntered(1);
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap0 == null) {
                        this.logChannel.log(100000, "Action Proxy 'TunerActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                try {
                    this.ap1.combiMediaListEntered(1);
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap1 == null) {
                        this.logChannel.log(100000, "Action Proxy 'MediaActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                return;
            }
            case 107: {
                try {
                    this.ap2.checkForPrioMessage();
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap2 == null) {
                        this.logChannel.log(100000, "Action Proxy 'CombiActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                try {
                    this.ap0.combiStationListEntered(1);
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap0 == null) {
                        this.logChannel.log(100000, "Action Proxy 'TunerActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                try {
                    this.ap1.combiMediaListEntered(1);
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap1 == null) {
                        this.logChannel.log(100000, "Action Proxy 'MediaActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                return;
            }
            case 108: {
                try {
                    this.ap2.checkForPrioMessage();
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap2 == null) {
                        this.logChannel.log(100000, "Action Proxy 'CombiActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                switch (n2) {
                    default: 
                }
                return;
            }
            case 118: {
                try {
                    this.ap1.combiMediaListEntered(0);
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap1 == null) {
                        this.logChannel.log(100000, "Action Proxy 'MediaActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                try {
                    this.ap0.combiStationListEntered(0);
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap0 == null) {
                        this.logChannel.log(100000, "Action Proxy 'TunerActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                return;
            }
        }
    }

    public void execEnterAction(SMServices sMServices, int n) {
        switch (n) {
            case 3: {
                try {
                    this.ap1.combiHMIActivated();
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap1 == null) {
                        this.logChannel.log(100000, "Action Proxy 'MediaActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                return;
            }
            case 95: {
                try {
                    this.ap0.combiMemoryListEntered();
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap0 == null) {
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
            case 3: {
                try {
                    this.ap1.combiHMIDeactivated();
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap1 == null) {
                        this.logChannel.log(100000, "Action Proxy 'MediaActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                return;
            }
            case 95: {
                try {
                    this.ap0.combiMemoryListLeft();
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap0 == null) {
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
        if (actionProxy instanceof CombiActionProxy) {
            this.ap2 = (CombiActionProxy)actionProxy;
            this.logChannel.log(10000000, "CombiActionProxy Action Proxy added");
            return this.ap2;
        }
        if (actionProxy instanceof TunerActionProxy) {
            this.ap0 = (TunerActionProxy)actionProxy;
            this.logChannel.log(10000000, "TunerActionProxy Action Proxy added");
            return this.ap0;
        }
        if (actionProxy instanceof MediaActionProxy) {
            this.ap1 = (MediaActionProxy)actionProxy;
            this.logChannel.log(10000000, "MediaActionProxy Action Proxy added");
            return this.ap1;
        }
        return null;
    }

    public void removeActionProxy(int n, ActionProxy actionProxy) {
        if (actionProxy instanceof CombiActionProxy) {
            this.ap2 = null;
            this.logChannel.log(10000000, "CombiActionProxy Action Proxy removed");
            return;
        }
        if (actionProxy instanceof TunerActionProxy) {
            this.ap0 = null;
            this.logChannel.log(10000000, "TunerActionProxy Action Proxy removed");
            return;
        }
        if (actionProxy instanceof MediaActionProxy) {
            this.ap1 = null;
            this.logChannel.log(10000000, "MediaActionProxy Action Proxy removed");
            return;
        }
    }
}

