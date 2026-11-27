/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.info.app;

import de.audi.atip.hmi.model.AbstractModelBank;
import de.audi.atip.hmi.model.BufferedDynamicListModel;
import de.audi.atip.hmi.model.ButtonModel;
import de.audi.atip.hmi.model.ChoiceModel;
import de.audi.atip.hmi.model.HMIModel;
import de.audi.atip.hmi.model.LabelModel;
import de.audi.atip.hmi.model.ListModel;
import de.audi.atip.hmi.model.MetricsModel;
import de.audi.atip.hmi.modelaccess.ButtonModelApp;
import de.audi.atip.hmi.modelaccess.ChoiceModelApp;
import de.audi.atip.hmi.modelaccess.DynamicListModelApp;
import de.audi.atip.hmi.modelaccess.LabelModelApp;
import de.audi.atip.hmi.modelaccess.ListModelApp;
import de.audi.atip.hmi.modelaccess.MetricsModelApp;
import de.audi.atip.metrics.DateMetric;
import java.util.Date;

public class InfoModelBank
extends AbstractModelBank {
    public static final int INFO_SETUP_AUTO_REDIR_INFO_CHOICE = 50002;
    public static final int INFO_T_PMEMO_SETUP_RESET_CHOICE = 50036;
    public static final int NEXT_BUTTON = 50005;
    public static final int PREVIOUS_BUTTON = 50006;
    public static final int SETUP_T_M_C_ANNOUNCEMENT_CHOICE = 50007;
    public static final int SETUP_TEL_ANNOUNCEMENT_CHOICE = 50008;
    public static final int SETUP_TIMER1_METRICS = 50009;
    public static final int SETUP_TIMER2_METRICS = 50010;
    public static final int TMC_DETAIL_RETURN_BUTTON = 50011;
    public static final int TMC_DETAL_LIST = 50012;
    public static final int TMC_ENABLE_NEXT_MESSAGE_CHOICE = 50013;
    public static final int TMC_EXTREME_LIST = 50035;
    public static final int TMC_INFO_AVAILABLE_CHOICE = 50015;
    public static final int TMC_INFO_DETAIL_LIST = 50016;
    public static final int TMC_INFO_DETAIL_LAST_ENTRY_CHOICE = 50017;
    public static final int TMC_INFO_DETAIL_NEXT_BUTTON = 50018;
    public static final int TMC_INFO_DETAIL_PREV_BUTTON = 50019;
    public static final int TMC_INFO_DETAIL_TITLE_LABEL = 50020;
    public static final int TMC_INFO_MAIN_TITLE_LABEL = 50021;
    public static final int TMC_OVERVIEW_DYNAMIC_LIST = 50024;
    public static final int TMC_OVERVIEW_COUNT_LABEL = 50025;
    public static final int TMC_READ_OUT_VISIBLE_DYNAMIC_LIST = 50027;
    public static final int TMC_RETURN_TO_DETAIL_VIEW_BUTTON = 50028;
    public static final int TMC_RETURN_TO_OVERVIEW_LIST_BUTTON = 50029;
    public static final int TMC_RETURN_TO_OVERVIEW_LIST_CHOICE = 50039;
    public static final int TMC_SHOW_IN_MAP_POSSIBLE_CHOICE = 50037;
    public static final int TMC_TIMERSTATUS_CHOICE = 50032;
    public static final int TP_INFO_AVAILABLE_CHOICE = 50033;
    public static final int TP_MEMO_LIST = 50034;
    public ChoiceModelApp infoSetupAutoRedirInfoChoice = new ChoiceModel(50002);
    public ChoiceModelApp infoTPmemoSetupResetChoice = new ChoiceModel(50036);
    public ButtonModelApp nextButton = new ButtonModel(50005);
    public ButtonModelApp previousButton = new ButtonModel(50006);
    public ChoiceModelApp setupTMCAnnouncementChoice = new ChoiceModel(50007);
    public ChoiceModelApp setupTelAnnouncementChoice = new ChoiceModel(50008);
    public MetricsModelApp setupTimer1Metrics = new MetricsModel(50009, new DateMetric(new Date(1129024800000L), 1));
    public MetricsModelApp setupTimer2Metrics = new MetricsModel(50010, new DateMetric(new Date(1129024800000L), 1));
    public ButtonModelApp tmcDetailReturnButton = new ButtonModel(50011, 50005);
    public ListModelApp tmcDetalList = new ListModel(50012);
    public ChoiceModelApp tmcEnableNextMessageChoice = new ChoiceModel(50013);
    public ListModelApp tmcExtremeList = new ListModel(50035);
    public ChoiceModelApp tmcInfoAvailableChoice = new ChoiceModel(50015);
    public ListModelApp tmcInfoDetailList = new ListModel(50016);
    public ChoiceModelApp tmcInfoDetailLastEntryChoice = new ChoiceModel(50017);
    public ButtonModelApp tmcInfoDetailNextButton = new ButtonModel(50018, 50007);
    public ButtonModelApp tmcInfoDetailPrevButton = new ButtonModel(50019);
    public LabelModelApp tmcInfoDetailTitleLabel = new LabelModel(50020);
    public LabelModelApp tmcInfoMainTitleLabel = new LabelModel(50021);
    public DynamicListModelApp tmcOverviewDynamicList = new BufferedDynamicListModel(50024, 50003, 6);
    public LabelModelApp tmcOverviewCountLabel = new LabelModel(50025);
    public DynamicListModelApp tmcReadOutVisibleDynamicList = new BufferedDynamicListModel(50027, 50003, 6);
    public ButtonModelApp tmcReturnToDetailViewButton = new ButtonModel(50028, 50005);
    public ButtonModelApp tmcReturnToOverviewListButton = new ButtonModel(50029, 50014);
    public ChoiceModelApp tmcReturnToOverviewListChoice = new ChoiceModel(50039);
    public ChoiceModelApp tmcShowInMapPossibleChoice = new ChoiceModel(50037);
    public ChoiceModelApp tmcTimerstatusChoice = new ChoiceModel(50032);
    public ChoiceModelApp tpInfoAvailableChoice = new ChoiceModel(50033);
    public ListModelApp tpMemoList = new ListModel(50034);

    public InfoModelBank() {
        super(5, 40, 29);
        this.models[2] = (HMIModel)((Object)this.infoSetupAutoRedirInfoChoice);
        this.models[36] = (HMIModel)((Object)this.infoTPmemoSetupResetChoice);
        this.models[5] = (HMIModel)((Object)this.nextButton);
        this.models[6] = (HMIModel)((Object)this.previousButton);
        this.models[7] = (HMIModel)((Object)this.setupTMCAnnouncementChoice);
        this.models[8] = (HMIModel)((Object)this.setupTelAnnouncementChoice);
        this.models[9] = (HMIModel)((Object)this.setupTimer1Metrics);
        this.models[10] = (HMIModel)((Object)this.setupTimer2Metrics);
        this.models[11] = (HMIModel)((Object)this.tmcDetailReturnButton);
        this.models[12] = (HMIModel)((Object)this.tmcDetalList);
        this.models[13] = (HMIModel)((Object)this.tmcEnableNextMessageChoice);
        this.models[35] = (HMIModel)((Object)this.tmcExtremeList);
        this.models[15] = (HMIModel)((Object)this.tmcInfoAvailableChoice);
        this.models[16] = (HMIModel)((Object)this.tmcInfoDetailList);
        this.models[17] = (HMIModel)((Object)this.tmcInfoDetailLastEntryChoice);
        this.models[18] = (HMIModel)((Object)this.tmcInfoDetailNextButton);
        this.models[19] = (HMIModel)((Object)this.tmcInfoDetailPrevButton);
        this.models[20] = (HMIModel)((Object)this.tmcInfoDetailTitleLabel);
        this.models[21] = (HMIModel)((Object)this.tmcInfoMainTitleLabel);
        this.models[24] = (HMIModel)((Object)this.tmcOverviewDynamicList);
        this.models[25] = (HMIModel)((Object)this.tmcOverviewCountLabel);
        this.models[27] = (HMIModel)((Object)this.tmcReadOutVisibleDynamicList);
        this.models[28] = (HMIModel)((Object)this.tmcReturnToDetailViewButton);
        this.models[29] = (HMIModel)((Object)this.tmcReturnToOverviewListButton);
        this.models[39] = (HMIModel)((Object)this.tmcReturnToOverviewListChoice);
        this.models[37] = (HMIModel)((Object)this.tmcShowInMapPossibleChoice);
        this.models[32] = (HMIModel)((Object)this.tmcTimerstatusChoice);
        this.models[33] = (HMIModel)((Object)this.tpInfoAvailableChoice);
        this.models[34] = (HMIModel)((Object)this.tpMemoList);
    }
}

