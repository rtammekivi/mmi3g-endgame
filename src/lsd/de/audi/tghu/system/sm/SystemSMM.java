/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.system.sm;

import de.audi.atip.hmi.model.ChoiceModel;
import de.audi.atip.statemachine.ActionProxy;
import de.audi.atip.statemachine.EventMediator;
import de.audi.atip.statemachine.MediatorManager;
import de.audi.atip.statemachine.SMServices;
import de.audi.atip.statemachine.ap.FrameworkActionProxy;
import de.audi.atip.statemachine.ap.MediaActionProxy;
import de.audi.atip.statemachine.ap.NavAsiaActionProxy;
import de.audi.atip.statemachine.ap.SettingsActionProxy;
import de.audi.atip.statemachine.ap.TunerActionProxy;
import de.audi.atip.sysapp.SysConst;
import de.audi.tghu.fwhmi.AndroidAutoLink;
import de.audi.tghu.statemachine.AbstractSysSMM;
import de.audi.tghu.statemachine.mediator.ChangeMediator;
import de.audi.tghu.statemachine.mediator.WaitSyncMediator;
import java.util.NoSuchElementException;

public class SystemSMM
extends AbstractSysSMM {
    public static final int TERMINAL_ID = 0;
    public static final String TERMINAL_NAME = "Main";
    public static final int MODULE_ID = 0;
    public static final String SMM_NAME = "SystemSMM";
    private FrameworkActionProxy ap0;
    private NavAsiaActionProxy ap1;
    private SettingsActionProxy ap2;
    private TunerActionProxy ap3;
    private MediaActionProxy ap4;
    private int androidAuto;
    private int androidAutoShow;
    private int androidAutoHide;
    private int androidAutoSetup;
    private int audioToMedia;
    private int audioToTuner;
    private boolean androidAutoActive;

    public SystemSMM() {
        super(0, TERMINAL_NAME, 0, SMM_NAME);
    }

    public SystemSMM(int n, String string) {
        super(0, TERMINAL_NAME, 0, SMM_NAME);
    }

    protected void init() {
        this.smmSlotList = new int[]{1, 2, 3, 4, 5, 6, 63, 7, 8, 9, 10, 11, 12, 13};
        this.smmSlotModuleIDList = new int[]{7, 10, 6, 16, 13, 5, 9, 2, 8, 4, 11, 17, 3, 1};
        this.topLevelStateID = 38;
        this.popupIDList = new int[]{1, 2, 3, 4, 5, 6, 7, 8, 9, 11, 12, 13, 14, 15, 16, 17, 18};
        this.popupPriorityList = new int[]{101, 100, 65, 55, 55, 55, 56, 54, 99, 102, 84, 20, 99, 100, 50, 80, 55};
        this.popupTopLevelStateIDList = new int[]{22, 24, 26, 28, 29, 31, 33, 35, 37, 62, 97, 100, 102, 104, 106, 132, 133};
        this.extStateIDList = new int[]{41, 46, 47, 14, 44, 45, 51, 16, 50, 19, 49, 18, 48, 54, 20, 52, 58, 56};
        this.extStateLabelList = new String[]{"SYS_CAR_INIT", "SYS_NAVI_INIT", "SYS_NET_INIT", "ADR_INIT_SYS_WAIT", "SYS_INFO_INIT", "SYS_MEDIA_INIT", "SYS_NO_MEDIA", "CAR_INIT_SYS_WAIT", "SYS_NO_INFO", "MEDIA_INIT_SYS_WAIT", "SYS_NO_CAR", "INFO_INIT_SYS_WAIT", "SYS_NO_ADR", "SYS_NO_TUNER", "NAV_INIT_SYS_WAIT", "SYS_NO_NAVI", "TUN_INIT_SYS_WAIT", "SYS_TUNER_INIT"};
        this.incSlotList = new int[]{15, 69, 70, 72, 73, 74, 75, 76, 79, 80, 81, 82, 84, 85, 86, 87, 90};
        this.incSlotStateIDList = new int[]{-17, -17, -13, -18, -19, -17, -13, -18, -19, -17, -13, -18, -19, -17, -13, -18, -19};
        this.initStates();
        this.initMediators();
        this.initTransitions();
        this.reqExtStateLabelList = new String[]{null, null, null, "AdrTLS", "AmplifierTLS", "CarTLS", "DevelopmentTLS", "EngineeringTLS", "InfoTLS", "InfoAsiaTLS", "MediaTLS", "NavJP", "NavigationTLS", "INCLUDE_DISPLAY", "SwdlTLS", "TelephoneTLS", "TunerTLS", "SETTINGS_BLUETOOTH", "SETTINGS", "TIME", "TelephoneCenter", "ADR_EDIT_INC_PROXY", "ADR_TEL_MAIN", "TEL_MEM_RECIEVED", "NAV_MAP", "MEDIA_DEKSTOP_TYPES", "NavigationDest", "TEL_MEM_DIALED_PROXY", "NAV_RG_CONFIRM", "NAV_RG_CALC_WAIT", "TUN_SELECT", "NAV_ADD_DEST_FORM_PROXY", "TUN_MEMORY_LOAD", "TEL_MEM_MISSED_ISEMPTY", "TUN_FUNC_DAB_TEXT", "TUN_FUNC_FM_TEXT", "INFO_MAIN_MENU", "AdrDetailMain", "INFO_TP_MEMO_LIST", "SK_BLUETOOTH_PROXY", "NAV_RP_CALC_LIST", "CAR_MAIN", "MEDIA_DESKTOP_TYPES_SELECT_DESKTOP", "INFO_DESKTOP_NAR_EU", "TUN_CENTER", "ADR_MAIN", "CAR_SETUP_SETTINGS_PROXY", "NAV_MEM_TOPX_LIST", "NAV_MEM_LAST_SEL", "MEDIA_SETUP_SETTINGS_PROXY", "TUN_SETUP_SETTINGS_PROXY"};
        this.initAndroidAuto();
    }

    private void initAndroidAuto() {
        int n = this.stateSuperstateList.length;
        int n2 = this.addTransition(0, new int[]{n}, new int[]{128});
        int n3 = this.addTransition(0, new int[]{n + 1}, new int[]{128});
        int n4 = this.addTransition(0, new int[]{n + 2}, new int[]{0});
        int n5 = this.addTransition(1, new int[]{-4}, new int[]{0});
        int n6 = this.addTransition(0, new int[]{92}, new int[]{144});
        this.androidAutoShow = this.addTransition(8, new int[]{n}, new int[]{128});
        this.androidAutoHide = this.addTransition(4, new int[]{45, 56, 92}, new int[]{128, 128, 144});
        this.androidAutoSetup = this.addTransition(8, new int[]{92}, new int[]{144});
        this.audioToMedia = this.addTransition(12, new int[]{n, 91}, new int[]{128, 16});
        this.audioToTuner = this.addTransition(4, new int[]{56, 91}, new int[]{0, 24});
        this.androidAuto = this.addState(91, -1, 7, new int[]{1, 1081, 1082, 111}, new int[]{n3, this.androidAutoHide, n6, this.androidAutoSetup});
        this.addState(n, 37, 0, new int[]{1083}, new int[]{n4});
        this.addIncludeSlot(n, -4, new int[]{1, 2, 3, 134}, new int[]{n5, n2, n2, n2});
        this.addTrigger(91, 1080, this.androidAutoShow);
        this.addTrigger(91, 1084, this.audioToMedia);
        this.addTrigger(91, 1085, this.audioToTuner);
    }

    private boolean under(int n) {
        return this.getHistory(92) / 10000 == n;
    }

    private boolean mediaAudio() {
        return ((ChoiceModel)this.getModel(12)).getValue() == 1;
    }

    private void audioTo(SMServices sMServices, int n, boolean bl) {
        if (n == 2) {
            if (this.ap3 != null) {
                this.ap3.audioFocusLost();
                this.ap3.releaseAudio();
            }
            if (this.ap4 != null) {
                this.ap4.takeAudio();
            }
        } else {
            if (this.ap4 != null) {
                this.ap4.audioFocusLost();
                this.ap4.releaseAudio();
            }
            if (this.ap3 != null) {
                this.ap3.takeAudio();
            }
        }
        if (this.ap0 != null) {
            if (bl) {
                this.ap0.activeApplication(n);
            } else {
                this.ap0.activeAudio(n);
            }
        }
        if (this.androidAutoActive) {
            this.androidAutoLight(sMServices);
        }
    }

    private void androidAutoLight(SMServices sMServices) {
        int n = AndroidAutoLink.litKey();
        if (n == 0) {
            n = this.mediaAudio() ? 2 : ((ChoiceModel)this.getModel(294)).getValue();
        }
        if (n >= 1 && n <= 7) {
            sMServices.getKeyboardService().setHKIlluminationExclusive(n, true);
        }
    }

    private void initStates() {
        this.stateSuperstateList = new int[]{-1, 43, -10, 43, 43, 43, 43, 45, 46, 46, -10, 42, 55, 43, 47, 91, 41, 42, 44, 45, 46, 22, -1, 24, -1, 26, -1, 28, -1, -1, 31, -1, 33, -1, 35, -1, 37, -1, -1, 29, 29, 43, 38, 92, 43, 43, 43, 43, 47, 41, 44, 45, 46, 55, 56, 92, 43, 55, 56, -1, -1, 62, -1, 43, 71, 78, 93, 89, 71, 68, 68, 47, 68, 68, 77, 77, 77, 78, 44, 77, 83, 83, 129, 93, 83, 88, 88, 88, 89, 55, 88, 42, 91, 46, 43, 43, 97, -1, 42, 100, -1, 102, -1, 104, -1, 107, -1, 106, 107, 107, 107, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, 83, -1, 132, -1, -1, 133, 133, 133};
        this.stateDHSList = new int[]{-1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, 18, -1, 19, 8, 22, 21, 16, 30, -1, 5, -1, 6, -1, 14, -1, -1, 12, -1, 10, -1, 11, -1, 13, -1, -1, 14, 9, -1, -1, 43, -1, -1, -1, -1, 26, 28, 29, 24, 27, 25, 23, -1, -1, 17, 20, -1, -1, 32, -1, -1, 35, 33, 34, 36, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, 92, -1, -1, 8, 38, -1, 39, 40, -1, 42, -1, 41, -1, 43, -1, -1, 46, 45, 44, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, 47, -1, -1, 49, 50, 48};
        this.stateFlagList = new int[]{0, 129, 129, 129, 129, 129, 129, 129, 129, 129, 129, 129, 129, 129, 0, 593, 0, 0, 0, 2, 0, 0, 1, 2, 1, 2, 1, 0, 1, 9, 0, 1, 0, 1, 0, 1, 0, 1, 1, 0, 0, 11, 9, 81, 11, 11, 11, 11, 0, 0, 0, 0, 0, 0, 0, 11, 11, 0, 2, 0, 0, 0, 1, 129, 0, 0, 0, 0, 1, 593, 593, 7, 593, 593, 593, 593, 593, 1, 7, 593, 593, 593, 593, 1, 593, 593, 593, 593, 1, 7, 593, 89, 81, 7, 1, 0, 8, 1, 0, 0, 1, 0, 1, 0, 1, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 1, 1, 0, 0, 0};
        this.stateTriggerEventList = new int[137][];
        this.stateOutTransList = new int[137][];
        this.stateTriggerEventList[1] = new int[]{1, 3, 1017};
        this.stateOutTransList[1] = new int[]{1, 2, 3};
        this.stateTriggerEventList[2] = new int[]{1};
        this.stateOutTransList[2] = new int[]{4};
        this.stateTriggerEventList[3] = new int[]{1, 3};
        this.stateOutTransList[3] = new int[]{5, 6};
        this.stateTriggerEventList[4] = new int[]{1, 152, 3};
        this.stateOutTransList[4] = new int[]{7, 8, 241};
        this.stateTriggerEventList[5] = new int[]{1, 151};
        this.stateOutTransList[5] = new int[]{9, 10};
        this.stateTriggerEventList[6] = new int[]{1, 1020, 3, 1019};
        this.stateOutTransList[6] = new int[]{11, 252, 12, 253};
        this.stateTriggerEventList[7] = new int[]{1, 3};
        this.stateOutTransList[7] = new int[]{13, 14};
        this.stateTriggerEventList[8] = new int[]{1, 3};
        this.stateOutTransList[8] = new int[]{15, 16};
        this.stateTriggerEventList[9] = new int[]{1, 40353, 40099, 40217, 3};
        this.stateOutTransList[9] = new int[]{17, 18, 19, 20, 21};
        this.stateTriggerEventList[10] = new int[]{1};
        this.stateOutTransList[10] = new int[]{22};
        this.stateTriggerEventList[11] = new int[]{1, 3, 151};
        this.stateOutTransList[11] = new int[]{23, 24, 25};
        this.stateTriggerEventList[12] = new int[]{1, 3, 30423};
        this.stateOutTransList[12] = new int[]{26, 27, 28};
        this.stateTriggerEventList[13] = new int[]{1, 3};
        this.stateOutTransList[13] = new int[]{29, 30};
        this.stateTriggerEventList[15] = new int[]{1, 2, 134};
        this.stateOutTransList[15] = new int[]{31, 32, 33};
        this.stateTriggerEventList[17] = new int[]{151, 121};
        this.stateOutTransList[17] = new int[]{34, 35};
        this.stateTriggerEventList[22] = new int[]{1};
        this.stateOutTransList[22] = new int[]{36};
        this.stateTriggerEventList[24] = new int[]{1, 111};
        this.stateOutTransList[24] = new int[]{37, 139};
        this.stateTriggerEventList[26] = new int[]{1, 111};
        this.stateOutTransList[26] = new int[]{38, 140};
        this.stateTriggerEventList[27] = new int[]{121};
        this.stateOutTransList[27] = new int[]{39};
        this.stateTriggerEventList[28] = new int[]{1};
        this.stateOutTransList[28] = new int[]{40};
        this.stateTriggerEventList[29] = new int[]{1, 1044};
        this.stateOutTransList[29] = new int[]{41, 42};
        this.stateTriggerEventList[30] = new int[]{121};
        this.stateOutTransList[30] = new int[]{43};
        this.stateTriggerEventList[31] = new int[]{1};
        this.stateOutTransList[31] = new int[]{44};
        this.stateTriggerEventList[32] = new int[]{121};
        this.stateOutTransList[32] = new int[]{45};
        this.stateTriggerEventList[33] = new int[]{1};
        this.stateOutTransList[33] = new int[]{46};
        this.stateTriggerEventList[34] = new int[]{121};
        this.stateOutTransList[34] = new int[]{47};
        this.stateTriggerEventList[35] = new int[]{1};
        this.stateOutTransList[35] = new int[]{48};
        this.stateTriggerEventList[36] = new int[]{121};
        this.stateOutTransList[36] = new int[]{49};
        this.stateTriggerEventList[37] = new int[]{1};
        this.stateOutTransList[37] = new int[]{50};
        this.stateTriggerEventList[38] = new int[]{1};
        this.stateOutTransList[38] = new int[]{51};
        this.stateTriggerEventList[39] = new int[]{121};
        this.stateOutTransList[39] = new int[]{52};
        this.stateTriggerEventList[40] = new int[]{121};
        this.stateOutTransList[40] = new int[]{53};
        this.stateTriggerEventList[41] = new int[]{1, 206, 106, 1055};
        this.stateOutTransList[41] = new int[]{54, 124, 125, 55};
        this.stateTriggerEventList[42] = new int[]{1, 204, 202, 205, 206, 201, 203, 207, 1043, 1070};
        this.stateOutTransList[42] = new int[]{56, 126, 127, 128, 129, 130, 78, 131, 94, 239};
        this.stateTriggerEventList[43] = new int[]{1, 110071, 110023, 30297, 110021};
        this.stateOutTransList[43] = new int[]{57, 89, 90, 96, 97};
        this.stateTriggerEventList[44] = new int[]{1, 2, 205, 105, 1053};
        this.stateOutTransList[44] = new int[]{102, 143, 132, 104, 105};
        this.stateTriggerEventList[45] = new int[]{1, 202, 102, 1070, 1052};
        this.stateOutTransList[45] = new int[]{106, 133, 134, 299, 107};
        this.stateTriggerEventList[46] = new int[]{1, 204, 104, 1070, 1050};
        this.stateOutTransList[46] = new int[]{108, 135, 110, 300, 111};
        this.stateTriggerEventList[47] = new int[]{1, 2, 207, 107, 1054};
        this.stateOutTransList[47] = new int[]{112, 144, 136, 114, 115};
        this.stateTriggerEventList[48] = new int[]{111};
        this.stateOutTransList[48] = new int[]{145};
        this.stateTriggerEventList[50] = new int[]{111};
        this.stateOutTransList[50] = new int[]{146};
        this.stateTriggerEventList[52] = new int[]{111};
        this.stateOutTransList[52] = new int[]{147};
        this.stateTriggerEventList[53] = new int[]{111};
        this.stateOutTransList[53] = new int[]{148};
        this.stateTriggerEventList[55] = new int[]{1, 1010, 1009, 1011, 1059, 30297, 203, 103, 1070, 1049};
        this.stateOutTransList[55] = new int[]{116, 60, 65, 75, 234, 250, 117, 118, 301, 119};
        this.stateTriggerEventList[56] = new int[]{1, 2, 101, 201, 1051};
        this.stateOutTransList[56] = new int[]{120, 149, 137, 138, 121};
        this.stateTriggerEventList[62] = new int[]{1};
        this.stateOutTransList[62] = new int[]{123};
        this.stateTriggerEventList[63] = new int[]{1, 3};
        this.stateOutTransList[63] = new int[]{142, 233};
        this.stateTriggerEventList[64] = new int[]{111, 121};
        this.stateOutTransList[64] = new int[]{152, 153};
        this.stateTriggerEventList[65] = new int[]{111, 121};
        this.stateOutTransList[65] = new int[]{158, 160};
        this.stateTriggerEventList[66] = new int[]{111, 121};
        this.stateOutTransList[66] = new int[]{164, 254};
        this.stateTriggerEventList[67] = new int[]{111, 121};
        this.stateOutTransList[67] = new int[]{167, 169};
        this.stateTriggerEventList[68] = new int[]{2, 121, 111};
        this.stateOutTransList[68] = new int[]{173, 174, 175};
        this.stateTriggerEventList[69] = new int[]{1, 2, 134};
        this.stateOutTransList[69] = new int[]{176, 177, 178};
        this.stateTriggerEventList[70] = new int[]{1, 2, 133};
        this.stateOutTransList[70] = new int[]{179, 180, 181};
        this.stateTriggerEventList[71] = new int[]{132, 131, 133, 134};
        this.stateOutTransList[71] = new int[]{150, 151, 154, 155};
        this.stateTriggerEventList[72] = new int[]{1, 2, 132};
        this.stateOutTransList[72] = new int[]{182, 183, 184};
        this.stateTriggerEventList[73] = new int[]{1, 2, 131};
        this.stateOutTransList[73] = new int[]{185, 186, 187};
        this.stateTriggerEventList[74] = new int[]{1, 2, 134};
        this.stateOutTransList[74] = new int[]{188, 189, 190};
        this.stateTriggerEventList[75] = new int[]{1, 2, 133};
        this.stateOutTransList[75] = new int[]{191, 192, 193};
        this.stateTriggerEventList[76] = new int[]{1, 2, 132};
        this.stateOutTransList[76] = new int[]{194, 195, 196};
        this.stateTriggerEventList[77] = new int[]{2, 111, 121};
        this.stateOutTransList[77] = new int[]{197, 198, 199};
        this.stateTriggerEventList[78] = new int[]{131, 132, 134, 133};
        this.stateOutTransList[78] = new int[]{156, 157, 159, 161};
        this.stateTriggerEventList[79] = new int[]{1, 2, 131};
        this.stateOutTransList[79] = new int[]{200, 201, 202};
        this.stateTriggerEventList[80] = new int[]{1, 2, 134};
        this.stateOutTransList[80] = new int[]{203, 204, 205};
        this.stateTriggerEventList[81] = new int[]{1, 2, 133};
        this.stateOutTransList[81] = new int[]{206, 207, 208};
        this.stateTriggerEventList[82] = new int[]{1, 2, 132};
        this.stateOutTransList[82] = new int[]{209, 210, 211};
        this.stateTriggerEventList[83] = new int[]{2, 121, 111};
        this.stateOutTransList[83] = new int[]{212, 213, 214};
        this.stateTriggerEventList[84] = new int[]{1, 2, 131};
        this.stateOutTransList[84] = new int[]{215, 216, 217};
        this.stateTriggerEventList[85] = new int[]{1, 2, 134};
        this.stateOutTransList[85] = new int[]{218, 219, 220};
        this.stateTriggerEventList[86] = new int[]{1, 2, 133};
        this.stateOutTransList[86] = new int[]{221, 222, 223};
        this.stateTriggerEventList[87] = new int[]{1, 2, 132};
        this.stateOutTransList[87] = new int[]{224, 225, 226};
        this.stateTriggerEventList[88] = new int[]{2, 121, 111};
        this.stateOutTransList[88] = new int[]{227, 228, 229};
        this.stateTriggerEventList[89] = new int[]{131, 133, 134, 132};
        this.stateOutTransList[89] = new int[]{168, 170, 171, 172};
        this.stateTriggerEventList[90] = new int[]{1, 2, 131};
        this.stateOutTransList[90] = new int[]{230, 231, 232};
        this.stateTriggerEventList[91] = new int[]{70155, 105, 229, 224, 1005, 1045, 1060, 1028, 1024, 1030, 1023, 152, 1022, 223, 1007, 1015, 106, 1006, 102, 101, 103, 30308, 70108, 107, 50013, 1012, 1008, 151, 104, 1062, 1031};
        this.stateOutTransList[91] = new int[]{58, 61, 62, 63, 64, 67, 238, 69, 70, 72, 73, 74, 76, 79, 80, 81, 82, 83, 85, 86, 87, 88, 91, 92, 93, 95, 98, 99, 100, 240, 101};
        this.stateTriggerEventList[92] = new int[]{1};
        this.stateOutTransList[92] = new int[]{235};
        this.stateTriggerEventList[93] = new int[]{132, 133, 131, 134};
        this.stateOutTransList[93] = new int[]{162, 163, 165, 166};
        this.stateTriggerEventList[94] = new int[]{1, 2};
        this.stateOutTransList[94] = new int[]{236, 237};
        this.stateTriggerEventList[95] = new int[]{152, 121};
        this.stateOutTransList[95] = new int[]{242, 243};
        this.stateTriggerEventList[96] = new int[]{121, 1063, 110142, 110145, 110143};
        this.stateOutTransList[96] = new int[]{246, 247, 244, 248, 245};
        this.stateTriggerEventList[97] = new int[]{1};
        this.stateOutTransList[97] = new int[]{249};
        this.stateTriggerEventList[100] = new int[]{1};
        this.stateOutTransList[100] = new int[]{251};
        this.stateTriggerEventList[102] = new int[]{1};
        this.stateOutTransList[102] = new int[]{255};
        this.stateTriggerEventList[104] = new int[]{1};
        this.stateOutTransList[104] = new int[]{256};
        this.stateTriggerEventList[106] = new int[]{1};
        this.stateOutTransList[106] = new int[]{259};
        this.stateTriggerEventList[107] = new int[]{1, 1064, 121};
        this.stateOutTransList[107] = new int[]{260, 257, 258};
        this.stateTriggerEventList[129] = new int[]{1};
        this.stateOutTransList[129] = new int[]{302};
        this.stateTriggerEventList[131] = new int[]{121, 1037};
        this.stateOutTransList[131] = new int[]{305, 304};
        this.stateTriggerEventList[132] = new int[]{1};
        this.stateOutTransList[132] = new int[]{306};
        this.stateTriggerEventList[133] = new int[]{1, 1071, 121};
        this.stateOutTransList[133] = new int[]{307, 308, 309};
        this.stateMediatorList = new int[137][];
        this.stateMediatorList[29] = new int[]{1};
        this.stateMediatorList[41] = new int[]{2};
        this.stateMediatorList[42] = new int[]{10};
        this.stateMediatorList[44] = new int[]{3};
        this.stateMediatorList[45] = new int[]{4};
        this.stateMediatorList[46] = new int[]{5};
        this.stateMediatorList[47] = new int[]{6};
        this.stateMediatorList[55] = new int[]{7};
        this.stateMediatorList[56] = new int[]{8};
        this.stateMediatorList[91] = new int[]{11, 9};
        this.stateMediatorList[96] = new int[]{12};
    }

    private void initMediators() {
        this.mediatorList = new EventMediator[13];
        this.mediatorList[1] = new ChangeMediator((MediatorManager)this, 1044, new int[]{110091});
        this.mediatorList[2] = new ChangeMediator((MediatorManager)this, 1055, new int[]{54});
        this.mediatorList[3] = new ChangeMediator((MediatorManager)this, 1053, new int[]{56});
        this.mediatorList[4] = new ChangeMediator((MediatorManager)this, 1052, new int[]{57});
        this.mediatorList[5] = new ChangeMediator((MediatorManager)this, 1050, new int[]{58});
        this.mediatorList[6] = new ChangeMediator((MediatorManager)this, 1054, new int[]{53});
        this.mediatorList[7] = new ChangeMediator((MediatorManager)this, 1049, new int[]{60});
        this.mediatorList[8] = new ChangeMediator((MediatorManager)this, 1051, new int[]{64});
        this.mediatorList[9] = new WaitSyncMediator((MediatorManager)this, 1031, 30036);
        this.mediatorList[10] = new ChangeMediator((MediatorManager)this, 1070, new int[]{298});
        this.mediatorList[11] = new ChangeMediator((MediatorManager)this, 1062, new int[]{36});
        this.mediatorList[12] = new WaitSyncMediator((MediatorManager)this, 1063, 292);
    }

    private void initTransitions() {
        this.transFlagList = new int[]{0, 1, 0, 1, 1, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 1, 1, 1, 0, 1, 1, 0, 0, 1, 0, 1, 1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 4, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 4, 4, 0, 4, 1, 0, 1, 0, 1, 1, 1, 1, 0, 1, 0, 1, 1, 0, 1, 1, 4, 1, 5, 0, 5, 1, 1, 1, 0, 1, 0, 0, 0, 4, 2, 5, 5, 1, 0, 1, 5, 1, 1, 5, 0, 0, 0, 1, 4, 0, 0, 4, 4, 4, 4, 0, 0, 0, 4, 0, 0, 4, 4, 5, 4, 0, 4, 4, 0, 0, 5, 0, 5, 5, 5, 5, 5, 5, 5, 5, 0, 5, 5, 0, 5, 8, 8, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 4, 0, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 8, 0, 0, 5, 4, 0, 0, 0, 0, 0, 0, 8, 2, 0, 1, 0, 1, 1, 0, 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 5, 4, 5, 0, 0, 0, 0, 0, 4, 0, 0};
        this.transTrgtStateList = new int[310][];
        this.transTrgtStateList[1] = new int[]{-3};
        this.transTrgtStateList[2] = new int[]{47};
        this.transTrgtStateList[3] = new int[]{-20};
        this.transTrgtStateList[4] = new int[]{-4};
        this.transTrgtStateList[5] = new int[]{-5};
        this.transTrgtStateList[6] = new int[]{41};
        this.transTrgtStateList[7] = new int[]{-6};
        this.transTrgtStateList[8] = new int[]{91};
        this.transTrgtStateList[9] = new int[]{-7};
        this.transTrgtStateList[10] = this.transTrgtStateList[8];
        this.transTrgtStateList[11] = new int[]{-8};
        this.transTrgtStateList[12] = new int[]{44};
        this.transTrgtStateList[13] = new int[]{-10};
        this.transTrgtStateList[14] = new int[]{51};
        this.transTrgtStateList[15] = new int[]{-11};
        this.transTrgtStateList[16] = new int[]{52};
        this.transTrgtStateList[17] = new int[]{-12};
        this.transTrgtStateList[18] = this.transTrgtStateList[3];
        this.transTrgtStateList[19] = this.transTrgtStateList[3];
        this.transTrgtStateList[20] = new int[]{-21};
        this.transTrgtStateList[21] = this.transTrgtStateList[16];
        this.transTrgtStateList[22] = new int[]{-13};
        this.transTrgtStateList[23] = new int[]{-14};
        this.transTrgtStateList[24] = new int[]{17};
        this.transTrgtStateList[25] = new int[]{42};
        this.transTrgtStateList[26] = new int[]{-15};
        this.transTrgtStateList[27] = new int[]{53};
        this.transTrgtStateList[28] = this.transTrgtStateList[20];
        this.transTrgtStateList[29] = new int[]{-16};
        this.transTrgtStateList[30] = new int[]{56};
        this.transTrgtStateList[31] = new int[]{-17};
        this.transTrgtStateList[32] = new int[]{92};
        this.transTrgtStateList[33] = this.transTrgtStateList[32];
        this.transTrgtStateList[34] = new int[]{11};
        this.transTrgtStateList[35] = this.transTrgtStateList[34];
        this.transTrgtStateList[36] = new int[]{21};
        this.transTrgtStateList[37] = new int[]{23};
        this.transTrgtStateList[38] = new int[]{25};
        this.transTrgtStateList[39] = new int[]{28};
        this.transTrgtStateList[40] = new int[]{27};
        this.transTrgtStateList[41] = new int[]{40, 39};
        this.transTrgtStateList[42] = this.transTrgtStateList[41];
        this.transTrgtStateList[43] = new int[]{31};
        this.transTrgtStateList[44] = new int[]{30};
        this.transTrgtStateList[45] = new int[]{33};
        this.transTrgtStateList[46] = new int[]{32};
        this.transTrgtStateList[47] = new int[]{35};
        this.transTrgtStateList[48] = new int[]{34};
        this.transTrgtStateList[49] = new int[]{37};
        this.transTrgtStateList[50] = new int[]{36};
        this.transTrgtStateList[51] = this.transTrgtStateList[25];
        this.transTrgtStateList[52] = new int[]{29};
        this.transTrgtStateList[53] = this.transTrgtStateList[52];
        this.transTrgtStateList[54] = new int[]{16, 3, 49};
        this.transTrgtStateList[55] = this.transTrgtStateList[54];
        this.transTrgtStateList[56] = this.transTrgtStateList[32];
        this.transTrgtStateList[57] = new int[]{11, 46, 55, 5, 45, 46, 41, 47, 44, 44, 56};
        this.transTrgtStateList[58] = new int[]{-22};
        this.transTrgtStateList[60] = new int[]{-23};
        this.transTrgtStateList[61] = this.transTrgtStateList[12];
        this.transTrgtStateList[62] = new int[]{-24};
        this.transTrgtStateList[63] = new int[]{-25};
        this.transTrgtStateList[64] = new int[]{-26};
        this.transTrgtStateList[65] = new int[]{-27};
        this.transTrgtStateList[67] = new int[]{-28};
        this.transTrgtStateList[69] = new int[]{-29};
        this.transTrgtStateList[70] = new int[]{-30};
        this.transTrgtStateList[72] = new int[]{-31};
        this.transTrgtStateList[73] = new int[]{-32};
        this.transTrgtStateList[74] = new int[]{4};
        this.transTrgtStateList[75] = new int[]{-33};
        this.transTrgtStateList[76] = new int[]{-34, -35};
        this.transTrgtStateList[78] = new int[]{-20, 57, 53};
        this.transTrgtStateList[79] = new int[]{-36};
        this.transTrgtStateList[80] = this.transTrgtStateList[3];
        this.transTrgtStateList[81] = new int[]{-37};
        this.transTrgtStateList[82] = this.transTrgtStateList[6];
        this.transTrgtStateList[83] = this.transTrgtStateList[3];
        this.transTrgtStateList[85] = new int[]{45};
        this.transTrgtStateList[86] = this.transTrgtStateList[30];
        this.transTrgtStateList[87] = new int[]{55, 53};
        this.transTrgtStateList[88] = new int[]{9};
        this.transTrgtStateList[89] = this.transTrgtStateList[3];
        this.transTrgtStateList[90] = this.transTrgtStateList[3];
        this.transTrgtStateList[91] = this.transTrgtStateList[64];
        this.transTrgtStateList[92] = this.transTrgtStateList[2];
        this.transTrgtStateList[93] = new int[]{-38};
        this.transTrgtStateList[94] = new int[]{55, 7, -39, 1};
        this.transTrgtStateList[95] = new int[]{-40};
        this.transTrgtStateList[96] = this.transTrgtStateList[3];
        this.transTrgtStateList[97] = this.transTrgtStateList[3];
        this.transTrgtStateList[98] = new int[]{15};
        this.transTrgtStateList[99] = this.transTrgtStateList[34];
        this.transTrgtStateList[100] = new int[]{46};
        this.transTrgtStateList[101] = this.transTrgtStateList[3];
        this.transTrgtStateList[102] = new int[]{44, 63, 18, 50, 94, 50};
        this.transTrgtStateList[104] = this.transTrgtStateList[12];
        this.transTrgtStateList[105] = this.transTrgtStateList[102];
        this.transTrgtStateList[106] = new int[]{7, 19, 51};
        this.transTrgtStateList[107] = this.transTrgtStateList[106];
        this.transTrgtStateList[108] = new int[]{8, 20, 9, 52};
        this.transTrgtStateList[110] = this.transTrgtStateList[100];
        this.transTrgtStateList[111] = this.transTrgtStateList[100];
        this.transTrgtStateList[112] = new int[]{47, 14, 48};
        this.transTrgtStateList[114] = this.transTrgtStateList[2];
        this.transTrgtStateList[115] = this.transTrgtStateList[112];
        this.transTrgtStateList[116] = new int[]{57, 12, 53};
        this.transTrgtStateList[117] = this.transTrgtStateList[78];
        this.transTrgtStateList[118] = this.transTrgtStateList[87];
        this.transTrgtStateList[119] = new int[]{55};
        this.transTrgtStateList[120] = new int[]{56, 58, 54};
        this.transTrgtStateList[121] = this.transTrgtStateList[120];
        this.transTrgtStateList[123] = new int[]{61};
        this.transTrgtStateList[124] = new int[]{16, -41, 49};
        this.transTrgtStateList[125] = this.transTrgtStateList[6];
        this.transTrgtStateList[126] = new int[]{20, 8, -24, 40015, 40028, 52};
        this.transTrgtStateList[127] = new int[]{19, -42, 51};
        this.transTrgtStateList[128] = new int[]{50, 18, -43, 50};
        this.transTrgtStateList[129] = this.transTrgtStateList[124];
        this.transTrgtStateList[130] = new int[]{58, -44, 54};
        this.transTrgtStateList[131] = new int[]{14, -45, 48};
        this.transTrgtStateList[132] = this.transTrgtStateList[128];
        this.transTrgtStateList[133] = this.transTrgtStateList[127];
        this.transTrgtStateList[134] = this.transTrgtStateList[85];
        this.transTrgtStateList[135] = this.transTrgtStateList[126];
        this.transTrgtStateList[136] = this.transTrgtStateList[131];
        this.transTrgtStateList[137] = this.transTrgtStateList[30];
        this.transTrgtStateList[138] = this.transTrgtStateList[130];
        this.transTrgtStateList[139] = this.transTrgtStateList[37];
        this.transTrgtStateList[140] = this.transTrgtStateList[38];
        this.transTrgtStateList[142] = new int[]{-9};
        this.transTrgtStateList[143] = new int[]{6};
        this.transTrgtStateList[144] = new int[]{1};
        this.transTrgtStateList[145] = new int[]{64};
        this.transTrgtStateList[146] = new int[]{65};
        this.transTrgtStateList[147] = new int[]{66};
        this.transTrgtStateList[148] = new int[]{67};
        this.transTrgtStateList[149] = new int[]{13};
        this.transTrgtStateList[150] = new int[]{72};
        this.transTrgtStateList[151] = new int[]{73};
        this.transTrgtStateList[152] = new int[]{48};
        this.transTrgtStateList[153] = this.transTrgtStateList[152];
        this.transTrgtStateList[154] = new int[]{70};
        this.transTrgtStateList[155] = new int[]{69};
        this.transTrgtStateList[156] = new int[]{79};
        this.transTrgtStateList[157] = new int[]{76};
        this.transTrgtStateList[158] = new int[]{50};
        this.transTrgtStateList[159] = new int[]{74};
        this.transTrgtStateList[160] = this.transTrgtStateList[158];
        this.transTrgtStateList[161] = new int[]{75};
        this.transTrgtStateList[162] = new int[]{82};
        this.transTrgtStateList[163] = new int[]{81};
        this.transTrgtStateList[164] = this.transTrgtStateList[16];
        this.transTrgtStateList[165] = new int[]{84};
        this.transTrgtStateList[166] = new int[]{80};
        this.transTrgtStateList[167] = this.transTrgtStateList[27];
        this.transTrgtStateList[168] = new int[]{90};
        this.transTrgtStateList[169] = this.transTrgtStateList[27];
        this.transTrgtStateList[170] = new int[]{86};
        this.transTrgtStateList[171] = new int[]{85};
        this.transTrgtStateList[172] = new int[]{87};
        this.transTrgtStateList[173] = this.transTrgtStateList[145];
        this.transTrgtStateList[174] = new int[]{68};
        this.transTrgtStateList[175] = this.transTrgtStateList[152];
        this.transTrgtStateList[176] = this.transTrgtStateList[31];
        this.transTrgtStateList[177] = this.transTrgtStateList[174];
        this.transTrgtStateList[178] = this.transTrgtStateList[174];
        this.transTrgtStateList[179] = new int[]{110089};
        this.transTrgtStateList[180] = this.transTrgtStateList[174];
        this.transTrgtStateList[181] = this.transTrgtStateList[174];
        this.transTrgtStateList[182] = new int[]{-18};
        this.transTrgtStateList[183] = this.transTrgtStateList[174];
        this.transTrgtStateList[184] = this.transTrgtStateList[174];
        this.transTrgtStateList[185] = new int[]{-19};
        this.transTrgtStateList[186] = this.transTrgtStateList[174];
        this.transTrgtStateList[187] = this.transTrgtStateList[174];
        this.transTrgtStateList[188] = this.transTrgtStateList[31];
        this.transTrgtStateList[189] = new int[]{77};
        this.transTrgtStateList[190] = this.transTrgtStateList[189];
        this.transTrgtStateList[191] = this.transTrgtStateList[179];
        this.transTrgtStateList[192] = this.transTrgtStateList[189];
        this.transTrgtStateList[193] = this.transTrgtStateList[189];
        this.transTrgtStateList[194] = this.transTrgtStateList[182];
        this.transTrgtStateList[195] = this.transTrgtStateList[189];
        this.transTrgtStateList[196] = this.transTrgtStateList[189];
        this.transTrgtStateList[197] = this.transTrgtStateList[146];
        this.transTrgtStateList[198] = this.transTrgtStateList[158];
        this.transTrgtStateList[199] = this.transTrgtStateList[189];
        this.transTrgtStateList[200] = this.transTrgtStateList[185];
        this.transTrgtStateList[201] = this.transTrgtStateList[189];
        this.transTrgtStateList[202] = this.transTrgtStateList[189];
        this.transTrgtStateList[203] = this.transTrgtStateList[31];
        this.transTrgtStateList[204] = new int[]{83};
        this.transTrgtStateList[205] = this.transTrgtStateList[204];
        this.transTrgtStateList[206] = this.transTrgtStateList[179];
        this.transTrgtStateList[207] = this.transTrgtStateList[204];
        this.transTrgtStateList[208] = this.transTrgtStateList[204];
        this.transTrgtStateList[209] = this.transTrgtStateList[182];
        this.transTrgtStateList[210] = this.transTrgtStateList[204];
        this.transTrgtStateList[211] = this.transTrgtStateList[204];
        this.transTrgtStateList[212] = new int[]{66, 46};
        this.transTrgtStateList[213] = this.transTrgtStateList[204];
        this.transTrgtStateList[214] = this.transTrgtStateList[100];
        this.transTrgtStateList[215] = this.transTrgtStateList[185];
        this.transTrgtStateList[216] = this.transTrgtStateList[204];
        this.transTrgtStateList[217] = this.transTrgtStateList[204];
        this.transTrgtStateList[218] = this.transTrgtStateList[31];
        this.transTrgtStateList[219] = new int[]{88};
        this.transTrgtStateList[220] = this.transTrgtStateList[219];
        this.transTrgtStateList[221] = this.transTrgtStateList[179];
        this.transTrgtStateList[222] = this.transTrgtStateList[219];
        this.transTrgtStateList[223] = this.transTrgtStateList[219];
        this.transTrgtStateList[224] = this.transTrgtStateList[182];
        this.transTrgtStateList[225] = this.transTrgtStateList[219];
        this.transTrgtStateList[226] = this.transTrgtStateList[219];
        this.transTrgtStateList[227] = this.transTrgtStateList[148];
        this.transTrgtStateList[228] = this.transTrgtStateList[219];
        this.transTrgtStateList[229] = this.transTrgtStateList[27];
        this.transTrgtStateList[230] = this.transTrgtStateList[185];
        this.transTrgtStateList[231] = this.transTrgtStateList[219];
        this.transTrgtStateList[232] = this.transTrgtStateList[219];
        this.transTrgtStateList[233] = this.transTrgtStateList[12];
        this.transTrgtStateList[234] = new int[]{43};
        this.transTrgtStateList[235] = this.transTrgtStateList[234];
        this.transTrgtStateList[236] = new int[]{94};
        this.transTrgtStateList[237] = this.transTrgtStateList[8];
        this.transTrgtStateList[238] = this.transTrgtStateList[100];
        this.transTrgtStateList[239] = new int[]{-46};
        this.transTrgtStateList[240] = this.transTrgtStateList[119];
        this.transTrgtStateList[241] = new int[]{95};
        this.transTrgtStateList[242] = this.transTrgtStateList[74];
        this.transTrgtStateList[243] = this.transTrgtStateList[74];
        this.transTrgtStateList[244] = new int[]{97};
        this.transTrgtStateList[245] = this.transTrgtStateList[244];
        this.transTrgtStateList[246] = this.transTrgtStateList[244];
        this.transTrgtStateList[247] = this.transTrgtStateList[244];
        this.transTrgtStateList[248] = new int[]{12};
        this.transTrgtStateList[249] = new int[]{96};
        this.transTrgtStateList[250] = this.transTrgtStateList[3];
        this.transTrgtStateList[251] = new int[]{99};
        this.transTrgtStateList[252] = new int[]{-47};
        this.transTrgtStateList[253] = new int[]{-48};
        this.transTrgtStateList[254] = this.transTrgtStateList[16];
        this.transTrgtStateList[255] = new int[]{101};
        this.transTrgtStateList[256] = new int[]{103};
        this.transTrgtStateList[257] = new int[]{106};
        this.transTrgtStateList[258] = this.transTrgtStateList[257];
        this.transTrgtStateList[259] = new int[]{107};
        this.transTrgtStateList[260] = new int[]{109, 108, 110, 105};
        this.transTrgtStateList[299] = new int[]{-49};
        this.transTrgtStateList[300] = new int[]{129};
        this.transTrgtStateList[301] = new int[]{-50};
        this.transTrgtStateList[302] = this.transTrgtStateList[162];
        this.transTrgtStateList[304] = new int[]{132};
        this.transTrgtStateList[305] = this.transTrgtStateList[304];
        this.transTrgtStateList[306] = new int[]{131};
        this.transTrgtStateList[307] = new int[]{135, 134, 136};
        this.transTrgtStateList[308] = new int[]{133};
        this.transTrgtStateList[309] = this.transTrgtStateList[308];
        this.transTrgtFlagList = new int[310][];
        this.transTrgtFlagList[1] = new int[]{0};
        this.transTrgtFlagList[2] = new int[]{64};
        this.transTrgtFlagList[3] = new int[]{128};
        this.transTrgtFlagList[4] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[5] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[6] = this.transTrgtFlagList[2];
        this.transTrgtFlagList[7] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[8] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[9] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[10] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[11] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[12] = this.transTrgtFlagList[2];
        this.transTrgtFlagList[13] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[14] = this.transTrgtFlagList[2];
        this.transTrgtFlagList[15] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[16] = this.transTrgtFlagList[2];
        this.transTrgtFlagList[17] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[18] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[19] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[20] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[21] = this.transTrgtFlagList[2];
        this.transTrgtFlagList[22] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[23] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[24] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[25] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[26] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[27] = this.transTrgtFlagList[2];
        this.transTrgtFlagList[28] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[29] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[30] = this.transTrgtFlagList[2];
        this.transTrgtFlagList[31] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[32] = new int[]{16};
        this.transTrgtFlagList[33] = this.transTrgtFlagList[32];
        this.transTrgtFlagList[34] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[35] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[36] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[37] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[38] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[39] = new int[]{32};
        this.transTrgtFlagList[40] = this.transTrgtFlagList[2];
        this.transTrgtFlagList[41] = new int[]{64, 64};
        this.transTrgtFlagList[42] = this.transTrgtFlagList[41];
        this.transTrgtFlagList[43] = this.transTrgtFlagList[39];
        this.transTrgtFlagList[44] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[45] = this.transTrgtFlagList[39];
        this.transTrgtFlagList[46] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[47] = this.transTrgtFlagList[39];
        this.transTrgtFlagList[48] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[49] = this.transTrgtFlagList[39];
        this.transTrgtFlagList[50] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[51] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[52] = this.transTrgtFlagList[39];
        this.transTrgtFlagList[53] = this.transTrgtFlagList[39];
        this.transTrgtFlagList[54] = new int[]{64, 0, 64};
        this.transTrgtFlagList[55] = this.transTrgtFlagList[54];
        this.transTrgtFlagList[56] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[57] = new int[]{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
        this.transTrgtFlagList[58] = this.transTrgtFlagList[3];
        this.transTrgtFlagList[60] = this.transTrgtFlagList[2];
        this.transTrgtFlagList[61] = this.transTrgtFlagList[3];
        this.transTrgtFlagList[62] = this.transTrgtFlagList[3];
        this.transTrgtFlagList[63] = this.transTrgtFlagList[3];
        this.transTrgtFlagList[64] = this.transTrgtFlagList[3];
        this.transTrgtFlagList[65] = this.transTrgtFlagList[2];
        this.transTrgtFlagList[67] = this.transTrgtFlagList[2];
        this.transTrgtFlagList[69] = this.transTrgtFlagList[2];
        this.transTrgtFlagList[70] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[72] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[73] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[74] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[75] = this.transTrgtFlagList[2];
        this.transTrgtFlagList[76] = new int[]{0, 0};
        this.transTrgtFlagList[78] = this.transTrgtFlagList[54];
        this.transTrgtFlagList[79] = this.transTrgtFlagList[3];
        this.transTrgtFlagList[80] = this.transTrgtFlagList[3];
        this.transTrgtFlagList[81] = this.transTrgtFlagList[3];
        this.transTrgtFlagList[82] = this.transTrgtFlagList[3];
        this.transTrgtFlagList[83] = this.transTrgtFlagList[3];
        this.transTrgtFlagList[85] = this.transTrgtFlagList[3];
        this.transTrgtFlagList[86] = this.transTrgtFlagList[3];
        this.transTrgtFlagList[87] = new int[]{128, 192};
        this.transTrgtFlagList[89] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[90] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[91] = this.transTrgtFlagList[3];
        this.transTrgtFlagList[92] = this.transTrgtFlagList[3];
        this.transTrgtFlagList[93] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[94] = new int[]{0, 0, 0, 0};
        this.transTrgtFlagList[95] = this.transTrgtFlagList[3];
        this.transTrgtFlagList[96] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[97] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[98] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[99] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[100] = this.transTrgtFlagList[3];
        this.transTrgtFlagList[101] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[102] = new int[]{32, 0, 64, 64, 0, 64};
        this.transTrgtFlagList[104] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[105] = this.transTrgtFlagList[102];
        this.transTrgtFlagList[106] = new int[]{0, 64, 64};
        this.transTrgtFlagList[107] = this.transTrgtFlagList[106];
        this.transTrgtFlagList[108] = new int[]{0, 64, 0, 64};
        this.transTrgtFlagList[110] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[111] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[112] = new int[]{32, 64, 64};
        this.transTrgtFlagList[114] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[115] = this.transTrgtFlagList[112];
        this.transTrgtFlagList[116] = this.transTrgtFlagList[54];
        this.transTrgtFlagList[117] = this.transTrgtFlagList[54];
        this.transTrgtFlagList[118] = this.transTrgtFlagList[87];
        this.transTrgtFlagList[119] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[120] = this.transTrgtFlagList[112];
        this.transTrgtFlagList[121] = this.transTrgtFlagList[112];
        this.transTrgtFlagList[123] = this.transTrgtFlagList[2];
        this.transTrgtFlagList[124] = new int[]{64, 64, 64};
        this.transTrgtFlagList[125] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[126] = new int[]{64, 0, 0, 0, 0, 64};
        this.transTrgtFlagList[127] = this.transTrgtFlagList[124];
        this.transTrgtFlagList[128] = new int[]{64, 64, 0, 64};
        this.transTrgtFlagList[129] = this.transTrgtFlagList[124];
        this.transTrgtFlagList[130] = this.transTrgtFlagList[124];
        this.transTrgtFlagList[131] = this.transTrgtFlagList[124];
        this.transTrgtFlagList[132] = this.transTrgtFlagList[128];
        this.transTrgtFlagList[133] = this.transTrgtFlagList[124];
        this.transTrgtFlagList[134] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[135] = this.transTrgtFlagList[126];
        this.transTrgtFlagList[136] = this.transTrgtFlagList[124];
        this.transTrgtFlagList[137] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[138] = this.transTrgtFlagList[124];
        this.transTrgtFlagList[139] = new int[]{8};
        this.transTrgtFlagList[140] = this.transTrgtFlagList[139];
        this.transTrgtFlagList[142] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[143] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[144] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[145] = this.transTrgtFlagList[2];
        this.transTrgtFlagList[146] = this.transTrgtFlagList[2];
        this.transTrgtFlagList[147] = this.transTrgtFlagList[2];
        this.transTrgtFlagList[148] = this.transTrgtFlagList[2];
        this.transTrgtFlagList[149] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[150] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[151] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[152] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[153] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[154] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[155] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[156] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[157] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[158] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[159] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[160] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[161] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[162] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[163] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[164] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[165] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[166] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[167] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[168] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[169] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[170] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[171] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[172] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[173] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[174] = this.transTrgtFlagList[39];
        this.transTrgtFlagList[175] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[176] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[177] = this.transTrgtFlagList[39];
        this.transTrgtFlagList[178] = this.transTrgtFlagList[39];
        this.transTrgtFlagList[179] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[180] = this.transTrgtFlagList[39];
        this.transTrgtFlagList[181] = this.transTrgtFlagList[39];
        this.transTrgtFlagList[182] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[183] = this.transTrgtFlagList[39];
        this.transTrgtFlagList[184] = this.transTrgtFlagList[39];
        this.transTrgtFlagList[185] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[186] = this.transTrgtFlagList[39];
        this.transTrgtFlagList[187] = this.transTrgtFlagList[39];
        this.transTrgtFlagList[188] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[189] = this.transTrgtFlagList[39];
        this.transTrgtFlagList[190] = this.transTrgtFlagList[39];
        this.transTrgtFlagList[191] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[192] = this.transTrgtFlagList[39];
        this.transTrgtFlagList[193] = this.transTrgtFlagList[39];
        this.transTrgtFlagList[194] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[195] = this.transTrgtFlagList[39];
        this.transTrgtFlagList[196] = this.transTrgtFlagList[39];
        this.transTrgtFlagList[197] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[198] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[199] = this.transTrgtFlagList[39];
        this.transTrgtFlagList[200] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[201] = this.transTrgtFlagList[39];
        this.transTrgtFlagList[202] = this.transTrgtFlagList[39];
        this.transTrgtFlagList[203] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[204] = this.transTrgtFlagList[39];
        this.transTrgtFlagList[205] = this.transTrgtFlagList[39];
        this.transTrgtFlagList[206] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[207] = this.transTrgtFlagList[39];
        this.transTrgtFlagList[208] = this.transTrgtFlagList[39];
        this.transTrgtFlagList[209] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[210] = this.transTrgtFlagList[39];
        this.transTrgtFlagList[211] = this.transTrgtFlagList[39];
        this.transTrgtFlagList[212] = this.transTrgtFlagList[76];
        this.transTrgtFlagList[213] = this.transTrgtFlagList[39];
        this.transTrgtFlagList[214] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[215] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[216] = this.transTrgtFlagList[39];
        this.transTrgtFlagList[217] = this.transTrgtFlagList[39];
        this.transTrgtFlagList[218] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[219] = this.transTrgtFlagList[39];
        this.transTrgtFlagList[220] = this.transTrgtFlagList[39];
        this.transTrgtFlagList[221] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[222] = this.transTrgtFlagList[39];
        this.transTrgtFlagList[223] = this.transTrgtFlagList[39];
        this.transTrgtFlagList[224] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[225] = this.transTrgtFlagList[39];
        this.transTrgtFlagList[226] = this.transTrgtFlagList[39];
        this.transTrgtFlagList[227] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[228] = this.transTrgtFlagList[39];
        this.transTrgtFlagList[229] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[230] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[231] = this.transTrgtFlagList[39];
        this.transTrgtFlagList[232] = this.transTrgtFlagList[39];
        this.transTrgtFlagList[233] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[234] = this.transTrgtFlagList[32];
        this.transTrgtFlagList[235] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[236] = new int[]{40};
        this.transTrgtFlagList[237] = this.transTrgtFlagList[32];
        this.transTrgtFlagList[238] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[239] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[240] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[241] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[242] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[243] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[244] = this.transTrgtFlagList[39];
        this.transTrgtFlagList[245] = this.transTrgtFlagList[39];
        this.transTrgtFlagList[246] = this.transTrgtFlagList[39];
        this.transTrgtFlagList[247] = this.transTrgtFlagList[236];
        this.transTrgtFlagList[249] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[250] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[251] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[252] = this.transTrgtFlagList[2];
        this.transTrgtFlagList[253] = this.transTrgtFlagList[2];
        this.transTrgtFlagList[254] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[255] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[256] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[257] = this.transTrgtFlagList[39];
        this.transTrgtFlagList[258] = this.transTrgtFlagList[39];
        this.transTrgtFlagList[259] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[260] = new int[]{64, 64, 64, 64};
        this.transTrgtFlagList[299] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[300] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[301] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[302] = this.transTrgtFlagList[1];
        this.transTrgtFlagList[304] = this.transTrgtFlagList[39];
        this.transTrgtFlagList[305] = this.transTrgtFlagList[39];
        this.transTrgtFlagList[306] = this.transTrgtFlagList[2];
        this.transTrgtFlagList[307] = this.transTrgtFlagList[124];
        this.transTrgtFlagList[308] = this.transTrgtFlagList[39];
        this.transTrgtFlagList[309] = this.transTrgtFlagList[39];
    }

    public boolean checkGuard(int n, int n2) {
        if (n == this.androidAutoHide) {
            boolean bl = this.mediaAudio();
            return n2 == 0 ? bl && this.under(1) : n2 == 1 ? !bl && this.under(2) : true;
        }
        if (n == this.audioToMedia) {
            return n2 == 1 || !this.androidAutoActive && this.under(1) && AndroidAutoLink.inSession();
        }
        if (n == this.audioToTuner) {
            return n2 == 1 || !this.androidAutoActive && this.under(2);
        }
        try {
            switch (n) {
                case 41: {
                    switch (n2) {
                        case 0: {
                            return ((ChoiceModel)this.getModel(110092)).getValue() == 0;
                        }
                        case 1: {
                            return true;
                        }
                    }
                    return false;
                }
                case 42: {
                    switch (n2) {
                        case 0: {
                            return ((ChoiceModel)this.getModel(110092)).getValue() == 0;
                        }
                        case 1: {
                            return true;
                        }
                    }
                    return false;
                }
                case 54: {
                    switch (n2) {
                        case 0: {
                            return ((ChoiceModel)this.getModel(54)).getValue() == 0;
                        }
                        case 1: {
                            return ((ChoiceModel)this.getModel(54)).getValue() == 1;
                        }
                        case 2: {
                            return true;
                        }
                    }
                    return false;
                }
                case 55: {
                    switch (n2) {
                        case 0: {
                            return ((ChoiceModel)this.getModel(54)).getValue() == 0;
                        }
                        case 1: {
                            return ((ChoiceModel)this.getModel(54)).getValue() == 1;
                        }
                        case 2: {
                            return true;
                        }
                    }
                    return false;
                }
                case 57: {
                    switch (n2) {
                        case 0: {
                            return ((ChoiceModel)this.getModel(29)).getValue() == 140;
                        }
                        case 1: {
                            return ((ChoiceModel)this.getModel(29)).getValue() == 5 && SysConst.getSysConst(52) != 8 && SysConst.getSysConst(52) != 7;
                        }
                        case 2: {
                            return ((ChoiceModel)this.getModel(29)).getValue() == 4;
                        }
                        case 3: {
                            return ((ChoiceModel)this.getModel(29)).getValue() == 139;
                        }
                        case 4: {
                            return ((ChoiceModel)this.getModel(29)).getValue() == 2;
                        }
                        case 5: {
                            return ((ChoiceModel)this.getModel(29)).getValue() == 5 && (SysConst.getSysConst(52) == 8 || SysConst.getSysConst(52) == 7);
                        }
                        case 6: {
                            return ((ChoiceModel)this.getModel(29)).getValue() == 7;
                        }
                        case 7: {
                            return ((ChoiceModel)this.getModel(29)).getValue() == 3;
                        }
                        case 8: {
                            return ((ChoiceModel)this.getModel(29)).getValue() == 6 && SysConst.getSysConst(52) != 8 && SysConst.getSysConst(52) != 7;
                        }
                        case 9: {
                            return ((ChoiceModel)this.getModel(29)).getValue() == 6 && (SysConst.getSysConst(52) == 8 || SysConst.getSysConst(52) == 7);
                        }
                        case 10: {
                            return true;
                        }
                    }
                    return false;
                }
                case 74: {
                    return ((ChoiceModel)this.getModel(293)).getValue() == 0;
                }
                case 76: {
                    switch (n2) {
                        case 0: {
                            return ((ChoiceModel)this.getModel(10006)).getValue() == 5;
                        }
                        case 1: {
                            return true;
                        }
                    }
                    return false;
                }
                case 78: {
                    switch (n2) {
                        case 0: {
                            return ((ChoiceModel)this.getModel(60)).getValue() == 1;
                        }
                        case 1: {
                            return ((ChoiceModel)this.getModel(60)).getValue() == 0 && SysConst.getSysConst(24) == 1;
                        }
                        case 2: {
                            return true;
                        }
                    }
                    return false;
                }
                case 87: {
                    switch (n2) {
                        case 0: {
                            return SysConst.getSysConst(24) == 1;
                        }
                        case 1: {
                            return true;
                        }
                    }
                    return false;
                }
                case 89: {
                    switch (n2) {
                        case 0: {
                            return true;
                        }
                    }
                    return false;
                }
                case 90: {
                    switch (n2) {
                        case 0: {
                            return true;
                        }
                    }
                    return false;
                }
                case 94: {
                    switch (n2) {
                        case 0: {
                            return ((ChoiceModel)this.getModel(110045)).getValue() == 1;
                        }
                        case 1: {
                            return ((ChoiceModel)this.getModel(110045)).getValue() == 0;
                        }
                        case 2: {
                            return ((ChoiceModel)this.getModel(110045)).getValue() == 3;
                        }
                        case 3: {
                            return true;
                        }
                    }
                    return false;
                }
                case 97: {
                    switch (n2) {
                        case 0: {
                            return true;
                        }
                    }
                    return false;
                }
                case 102: {
                    switch (n2) {
                        case 0: {
                            return ((ChoiceModel)this.getModel(56)).getValue() == 1 && SysConst.getSysConst(52) != 8 && SysConst.getSysConst(52) != 7;
                        }
                        case 1: {
                            return ((ChoiceModel)this.getModel(56)).getValue() == 1 && SysConst.getSysConst(52) == 7;
                        }
                        case 2: {
                            return ((ChoiceModel)this.getModel(56)).getValue() == 0 && SysConst.getSysConst(48) == 1;
                        }
                        case 3: {
                            return SysConst.getSysConst(48) == 0;
                        }
                        case 4: {
                            return ((ChoiceModel)this.getModel(56)).getValue() == 1 && SysConst.getSysConst(52) == 8;
                        }
                        case 5: {
                            return true;
                        }
                    }
                    return false;
                }
                case 105: {
                    switch (n2) {
                        case 0: {
                            return ((ChoiceModel)this.getModel(56)).getValue() == 1 && SysConst.getSysConst(52) != 8 && SysConst.getSysConst(52) != 7;
                        }
                        case 1: {
                            return ((ChoiceModel)this.getModel(56)).getValue() == 1 && SysConst.getSysConst(52) == 7;
                        }
                        case 2: {
                            return ((ChoiceModel)this.getModel(56)).getValue() == 0 && SysConst.getSysConst(48) == 1;
                        }
                        case 3: {
                            return SysConst.getSysConst(48) == 0;
                        }
                        case 4: {
                            return ((ChoiceModel)this.getModel(56)).getValue() == 1 && SysConst.getSysConst(52) == 8;
                        }
                        case 5: {
                            return true;
                        }
                    }
                    return false;
                }
                case 106: {
                    switch (n2) {
                        case 0: {
                            return ((ChoiceModel)this.getModel(57)).getValue() == 1;
                        }
                        case 1: {
                            return ((ChoiceModel)this.getModel(57)).getValue() == 0;
                        }
                        case 2: {
                            return true;
                        }
                    }
                    return false;
                }
                case 107: {
                    switch (n2) {
                        case 0: {
                            return ((ChoiceModel)this.getModel(57)).getValue() == 1;
                        }
                        case 1: {
                            return ((ChoiceModel)this.getModel(57)).getValue() == 0;
                        }
                        case 2: {
                            return true;
                        }
                    }
                    return false;
                }
                case 108: {
                    switch (n2) {
                        case 0: {
                            return !(SysConst.getSysConst(52) != 8 && SysConst.getSysConst(52) != 7 || ((ChoiceModel)this.getModel(58)).getValue() != 1 && ((ChoiceModel)this.getModel(58)).getValue() != 513);
                        }
                        case 1: {
                            return ((ChoiceModel)this.getModel(58)).getValue() == 0 && SysConst.getSysConst(23) == 1;
                        }
                        case 2: {
                            return SysConst.getSysConst(52) != 8 && SysConst.getSysConst(52) != 7 && (((ChoiceModel)this.getModel(58)).getValue() == 1 || ((ChoiceModel)this.getModel(58)).getValue() == 513);
                        }
                        case 3: {
                            return true;
                        }
                    }
                    return false;
                }
                case 112: {
                    switch (n2) {
                        case 0: {
                            return ((ChoiceModel)this.getModel(53)).getValue() == 1;
                        }
                        case 1: {
                            return SysConst.getSysConst(34) == 1 && ((ChoiceModel)this.getModel(53)).getValue() == 0;
                        }
                        case 2: {
                            return true;
                        }
                    }
                    return false;
                }
                case 115: {
                    switch (n2) {
                        case 0: {
                            return ((ChoiceModel)this.getModel(53)).getValue() == 1;
                        }
                        case 1: {
                            return SysConst.getSysConst(34) == 1 && ((ChoiceModel)this.getModel(53)).getValue() == 0;
                        }
                        case 2: {
                            return true;
                        }
                    }
                    return false;
                }
                case 116: {
                    switch (n2) {
                        case 0: {
                            return ((ChoiceModel)this.getModel(60)).getValue() == 0 && SysConst.getSysConst(24) == 1;
                        }
                        case 1: {
                            return ((ChoiceModel)this.getModel(60)).getValue() == 1;
                        }
                        case 2: {
                            return true;
                        }
                    }
                    return false;
                }
                case 117: {
                    switch (n2) {
                        case 0: {
                            return ((ChoiceModel)this.getModel(60)).getValue() == 1;
                        }
                        case 1: {
                            return ((ChoiceModel)this.getModel(60)).getValue() == 0 && SysConst.getSysConst(24) == 1;
                        }
                        case 2: {
                            return true;
                        }
                    }
                    return false;
                }
                case 118: {
                    switch (n2) {
                        case 0: {
                            return SysConst.getSysConst(24) == 1;
                        }
                        case 1: {
                            return true;
                        }
                    }
                    return false;
                }
                case 120: {
                    switch (n2) {
                        case 0: {
                            return ((ChoiceModel)this.getModel(64)).getValue() == 1;
                        }
                        case 1: {
                            return ((ChoiceModel)this.getModel(64)).getValue() == 0;
                        }
                        case 2: {
                            return true;
                        }
                    }
                    return false;
                }
                case 121: {
                    switch (n2) {
                        case 0: {
                            return ((ChoiceModel)this.getModel(64)).getValue() == 1;
                        }
                        case 1: {
                            return ((ChoiceModel)this.getModel(64)).getValue() == 0;
                        }
                        case 2: {
                            return true;
                        }
                    }
                    return false;
                }
                case 124: {
                    switch (n2) {
                        case 0: {
                            return ((ChoiceModel)this.getModel(54)).getValue() == 0;
                        }
                        case 1: {
                            return ((ChoiceModel)this.getModel(54)).getValue() == 1;
                        }
                        case 2: {
                            return true;
                        }
                    }
                    return false;
                }
                case 126: {
                    switch (n2) {
                        case 0: {
                            return ((ChoiceModel)this.getModel(58)).getValue() == 0 && SysConst.getSysConst(23) == 1;
                        }
                        case 1: {
                            return ((ChoiceModel)this.getModel(58)).getValue() == 1 && (SysConst.getSysConst(52) == 8 || SysConst.getSysConst(52) == 7);
                        }
                        case 2: {
                            return SysConst.getSysConst(52) != 8 && SysConst.getSysConst(52) != 7 && ((ChoiceModel)this.getModel(58)).getValue() == 1 && (((ChoiceModel)this.getModel(40571)).getValue() == 1 || ((ChoiceModel)this.getModel(40569)).getValue() == 2);
                        }
                        case 3: {
                            return SysConst.getSysConst(52) != 8 && SysConst.getSysConst(52) != 7 && ((ChoiceModel)this.getModel(58)).getValue() == 1 && ((ChoiceModel)this.getModel(40571)).getValue() != 1 && ((ChoiceModel)this.getModel(40569)).getValue() != 2 && ((ChoiceModel)this.getModel(40259)).getValue() != 1 && ((ChoiceModel)this.getModel(40259)).getStatus() != 1;
                        }
                        case 4: {
                            return SysConst.getSysConst(52) != 8 && SysConst.getSysConst(52) != 7 && ((ChoiceModel)this.getModel(58)).getValue() == 1 && ((ChoiceModel)this.getModel(40571)).getValue() != 1 && ((ChoiceModel)this.getModel(40569)).getValue() != 2 && ((ChoiceModel)this.getModel(40259)).getValue() == 1 && ((ChoiceModel)this.getModel(40259)).getStatus() == 1;
                        }
                        case 5: {
                            return true;
                        }
                    }
                    return false;
                }
                case 127: {
                    switch (n2) {
                        case 0: {
                            return ((ChoiceModel)this.getModel(57)).getValue() == 0;
                        }
                        case 1: {
                            return ((ChoiceModel)this.getModel(57)).getValue() == 1;
                        }
                        case 2: {
                            return true;
                        }
                    }
                    return false;
                }
                case 128: {
                    switch (n2) {
                        case 0: {
                            return SysConst.getSysConst(48) == 0;
                        }
                        case 1: {
                            return ((ChoiceModel)this.getModel(56)).getValue() == 0 && SysConst.getSysConst(48) == 1;
                        }
                        case 2: {
                            return ((ChoiceModel)this.getModel(56)).getValue() == 1;
                        }
                        case 3: {
                            return true;
                        }
                    }
                    return false;
                }
                case 129: {
                    switch (n2) {
                        case 0: {
                            return ((ChoiceModel)this.getModel(54)).getValue() == 0;
                        }
                        case 1: {
                            return ((ChoiceModel)this.getModel(54)).getValue() == 1;
                        }
                        case 2: {
                            return true;
                        }
                    }
                    return false;
                }
                case 130: {
                    switch (n2) {
                        case 0: {
                            return ((ChoiceModel)this.getModel(64)).getValue() == 0;
                        }
                        case 1: {
                            return ((ChoiceModel)this.getModel(64)).getValue() == 1;
                        }
                        case 2: {
                            return true;
                        }
                    }
                    return false;
                }
                case 131: {
                    switch (n2) {
                        case 0: {
                            return SysConst.getSysConst(34) == 1 && ((ChoiceModel)this.getModel(53)).getValue() == 0;
                        }
                        case 1: {
                            return ((ChoiceModel)this.getModel(53)).getValue() == 1;
                        }
                        case 2: {
                            return true;
                        }
                    }
                    return false;
                }
                case 132: {
                    switch (n2) {
                        case 0: {
                            return SysConst.getSysConst(48) == 0;
                        }
                        case 1: {
                            return ((ChoiceModel)this.getModel(56)).getValue() == 0 && SysConst.getSysConst(48) == 1;
                        }
                        case 2: {
                            return ((ChoiceModel)this.getModel(56)).getValue() == 1;
                        }
                        case 3: {
                            return true;
                        }
                    }
                    return false;
                }
                case 133: {
                    switch (n2) {
                        case 0: {
                            return ((ChoiceModel)this.getModel(57)).getValue() == 0;
                        }
                        case 1: {
                            return ((ChoiceModel)this.getModel(57)).getValue() == 1;
                        }
                        case 2: {
                            return true;
                        }
                    }
                    return false;
                }
                case 135: {
                    switch (n2) {
                        case 0: {
                            return ((ChoiceModel)this.getModel(58)).getValue() == 0 && SysConst.getSysConst(23) == 1;
                        }
                        case 1: {
                            return ((ChoiceModel)this.getModel(58)).getValue() == 1 && (SysConst.getSysConst(52) == 8 || SysConst.getSysConst(52) == 7);
                        }
                        case 2: {
                            return SysConst.getSysConst(52) != 8 && SysConst.getSysConst(52) != 7 && ((ChoiceModel)this.getModel(58)).getValue() == 1 && (((ChoiceModel)this.getModel(40571)).getValue() == 1 || ((ChoiceModel)this.getModel(40569)).getValue() == 2);
                        }
                        case 3: {
                            return SysConst.getSysConst(52) != 8 && SysConst.getSysConst(52) != 7 && ((ChoiceModel)this.getModel(58)).getValue() == 1 && ((ChoiceModel)this.getModel(40571)).getValue() != 1 && ((ChoiceModel)this.getModel(40569)).getValue() != 2 && ((ChoiceModel)this.getModel(40259)).getValue() != 1 && ((ChoiceModel)this.getModel(40259)).getStatus() != 1;
                        }
                        case 4: {
                            return SysConst.getSysConst(52) != 8 && SysConst.getSysConst(52) != 7 && ((ChoiceModel)this.getModel(58)).getValue() == 1 && ((ChoiceModel)this.getModel(40571)).getValue() != 1 && ((ChoiceModel)this.getModel(40569)).getValue() != 2 && ((ChoiceModel)this.getModel(40259)).getValue() == 1 && ((ChoiceModel)this.getModel(40259)).getStatus() == 1;
                        }
                        case 5: {
                            return true;
                        }
                    }
                    return false;
                }
                case 136: {
                    switch (n2) {
                        case 0: {
                            return SysConst.getSysConst(34) == 1 && ((ChoiceModel)this.getModel(53)).getValue() == 0;
                        }
                        case 1: {
                            return ((ChoiceModel)this.getModel(53)).getValue() == 1;
                        }
                        case 2: {
                            return true;
                        }
                    }
                    return false;
                }
                case 138: {
                    switch (n2) {
                        case 0: {
                            return ((ChoiceModel)this.getModel(64)).getValue() == 0;
                        }
                        case 1: {
                            return ((ChoiceModel)this.getModel(64)).getValue() == 1;
                        }
                        case 2: {
                            return true;
                        }
                    }
                    return false;
                }
                case 212: {
                    switch (n2) {
                        case 0: {
                            return (SysConst.getSysConst(52) == 8 || SysConst.getSysConst(52) == 7 || ((ChoiceModel)this.getModel(58)).getValue() != 1 && ((ChoiceModel)this.getModel(58)).getValue() != 513) && (((ChoiceModel)this.getModel(58)).getValue() != 0 || SysConst.getSysConst(23) != 1) && (SysConst.getSysConst(52) != 8 && SysConst.getSysConst(52) != 7 || ((ChoiceModel)this.getModel(58)).getValue() != 1 && ((ChoiceModel)this.getModel(58)).getValue() != 513);
                        }
                        case 1: {
                            return true;
                        }
                    }
                    return false;
                }
                case 239: {
                    return ((ChoiceModel)this.getModel(298)).getValue() == 1 || ((ChoiceModel)this.getModel(298)).getValue() == 2;
                }
                case 240: {
                    return ((ChoiceModel)this.getModel(36)).getValue() == 2;
                }
                case 260: {
                    switch (n2) {
                        case 0: {
                            return ((ChoiceModel)this.getModel(311)).getValue() == 3 || ((ChoiceModel)this.getModel(311)).getValue() == 4;
                        }
                        case 1: {
                            return ((ChoiceModel)this.getModel(311)).getValue() == 5 || ((ChoiceModel)this.getModel(311)).getValue() == 6;
                        }
                        case 2: {
                            return ((ChoiceModel)this.getModel(311)).getValue() == 1 || ((ChoiceModel)this.getModel(311)).getValue() == 2;
                        }
                        case 3: {
                            return true;
                        }
                    }
                    return false;
                }
                case 299: {
                    return ((ChoiceModel)this.getModel(298)).getValue() == 1 || ((ChoiceModel)this.getModel(298)).getValue() == 2;
                }
                case 300: {
                    return ((ChoiceModel)this.getModel(298)).getValue() == 1 || ((ChoiceModel)this.getModel(298)).getValue() == 2;
                }
                case 301: {
                    return ((ChoiceModel)this.getModel(298)).getValue() == 1 || ((ChoiceModel)this.getModel(298)).getValue() == 2;
                }
                case 307: {
                    switch (n2) {
                        case 0: {
                            return SysConst.getSysConst(33) == 1 && SysConst.getSysConst(28) != 2 && ((ChoiceModel)this.getModel(304)).getValue() != 1;
                        }
                        case 1: {
                            return SysConst.getSysConst(33) == 1 && SysConst.getSysConst(28) == 2 && ((ChoiceModel)this.getModel(304)).getValue() != 1;
                        }
                        case 2: {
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
        if (n == this.audioToMedia) {
            this.audioTo(sMServices, 2, this.under(1) && (this.androidAutoActive || n2 == 0));
            return;
        }
        if (n == this.audioToTuner) {
            this.audioTo(sMServices, 1, this.androidAutoActive && this.under(1));
            return;
        }
        if (n == this.androidAutoShow) {
            if (this.androidAutoActive) {
                this.androidAutoLight(sMServices);
            }
            return;
        }
        if (n == this.androidAutoSetup) {
            this.fireEvent(111);
            return;
        }
        switch (n) {
            case 139: {
                try {
                    this.ap0.hkSetupDuringPowerPopup();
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
            case 140: {
                try {
                    this.ap0.hkSetupDuringPowerPopup();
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
            case 236: {
                try {
                    this.ap1.hkInfoPressed();
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap1 == null) {
                        this.logChannel.log(100000, "Action Proxy 'NavAsiaActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                return;
            }
            case 247: {
                try {
                    this.ap2.startLangChangeFromPopup();
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap2 == null) {
                        this.logChannel.log(100000, "Action Proxy 'SettingsActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                return;
            }
        }
    }

    public void execEnterAction(SMServices sMServices, int n) {
        if (n == this.androidAuto) {
            this.androidAutoActive = true;
            this.androidAutoLight(sMServices);
            AndroidAutoLink.entered(true);
            return;
        }
        switch (n) {
            case 19: {
                try {
                    this.ap3.audioFocusLost();
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap3 == null) {
                        this.logChannel.log(100000, "Action Proxy 'TunerActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                try {
                    this.ap3.releaseAudio();
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap3 == null) {
                        this.logChannel.log(100000, "Action Proxy 'TunerActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                return;
            }
            case 23: {
                sMServices.getKeyboardService().setHKIlluminationOff();
                sMServices.getKeyboardService().setSKIlluminationOff();
                return;
            }
            case 25: {
                sMServices.getKeyboardService().setHKIlluminationOff();
                sMServices.getKeyboardService().setSKIlluminationOff();
                return;
            }
            case 41: {
                sMServices.getKeyboardService().setHKIlluminationExclusive(7, true);
                return;
            }
            case 44: {
                sMServices.getKeyboardService().setHKIlluminationExclusive(6, true);
                return;
            }
            case 45: {
                sMServices.getKeyboardService().setHKIlluminationExclusive(2, true);
                return;
            }
            case 46: {
                sMServices.getKeyboardService().setHKIlluminationExclusive(5, true);
                return;
            }
            case 47: {
                sMServices.getKeyboardService().setHKIlluminationExclusive(3, true);
                return;
            }
            case 55: {
                sMServices.getKeyboardService().setHKIlluminationExclusive(4, true);
                return;
            }
            case 56: {
                sMServices.getKeyboardService().setHKIlluminationExclusive(1, true);
                return;
            }
            case 58: {
                try {
                    this.ap4.audioFocusLost();
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap4 == null) {
                        this.logChannel.log(100000, "Action Proxy 'MediaActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                try {
                    this.ap4.releaseAudio();
                }
                catch (NullPointerException nullPointerException) {
                    if (this.ap4 == null) {
                        this.logChannel.log(100000, "Action Proxy 'MediaActionProxy' missing");
                    } else {
                        throw nullPointerException;
                    }
                }
                return;
            }
            case 71: {
                sMServices.getKeyboardService().setHKIllumination(8, true);
                return;
            }
            case 78: {
                sMServices.getKeyboardService().setHKIllumination(8, true);
                return;
            }
            case 89: {
                sMServices.getKeyboardService().setHKIllumination(8, true);
                return;
            }
            case 93: {
                sMServices.getKeyboardService().setHKIllumination(8, true);
                return;
            }
        }
    }

    public void execExitAction(SMServices sMServices, int n) {
        if (n == this.androidAuto) {
            this.androidAutoActive = false;
            AndroidAutoLink.entered(false);
            return;
        }
        switch (n) {
            case 71: {
                sMServices.getKeyboardService().setHKIllumination(8, false);
                return;
            }
            case 78: {
                sMServices.getKeyboardService().setHKIllumination(8, false);
                return;
            }
            case 89: {
                sMServices.getKeyboardService().setHKIllumination(8, false);
                return;
            }
            case 93: {
                sMServices.getKeyboardService().setHKIllumination(8, false);
                return;
            }
        }
    }

    public ActionProxy addActionProxy(int n, ActionProxy actionProxy) {
        if (actionProxy instanceof FrameworkActionProxy) {
            this.ap0 = (FrameworkActionProxy)actionProxy;
            this.logChannel.log(10000000, "FrameworkActionProxy Action Proxy added");
            return this.ap0;
        }
        if (actionProxy instanceof SettingsActionProxy) {
            this.ap2 = (SettingsActionProxy)actionProxy;
            this.logChannel.log(10000000, "SettingsActionProxy Action Proxy added");
            return this.ap2;
        }
        if (actionProxy instanceof TunerActionProxy) {
            this.ap3 = (TunerActionProxy)actionProxy;
            this.logChannel.log(10000000, "TunerActionProxy Action Proxy added");
            return this.ap3;
        }
        if (actionProxy instanceof NavAsiaActionProxy) {
            this.ap1 = (NavAsiaActionProxy)actionProxy;
            this.logChannel.log(10000000, "NavAsiaActionProxy Action Proxy added");
            return this.ap1;
        }
        if (actionProxy instanceof MediaActionProxy) {
            this.ap4 = (MediaActionProxy)actionProxy;
            this.logChannel.log(10000000, "MediaActionProxy Action Proxy added");
            return this.ap4;
        }
        return null;
    }

    public void removeActionProxy(int n, ActionProxy actionProxy) {
        if (actionProxy instanceof FrameworkActionProxy) {
            this.ap0 = null;
            this.logChannel.log(10000000, "FrameworkActionProxy Action Proxy removed");
            return;
        }
        if (actionProxy instanceof SettingsActionProxy) {
            this.ap2 = null;
            this.logChannel.log(10000000, "SettingsActionProxy Action Proxy removed");
            return;
        }
        if (actionProxy instanceof TunerActionProxy) {
            this.ap3 = null;
            this.logChannel.log(10000000, "TunerActionProxy Action Proxy removed");
            return;
        }
        if (actionProxy instanceof NavAsiaActionProxy) {
            this.ap1 = null;
            this.logChannel.log(10000000, "NavAsiaActionProxy Action Proxy removed");
            return;
        }
        if (actionProxy instanceof MediaActionProxy) {
            this.ap4 = null;
            this.logChannel.log(10000000, "MediaActionProxy Action Proxy removed");
            return;
        }
    }
}

