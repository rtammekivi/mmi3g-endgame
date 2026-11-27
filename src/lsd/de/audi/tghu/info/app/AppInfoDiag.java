/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.info.app;

import de.audi.atip.diag.sw.SwDiagnosisGateway;
import de.audi.atip.log.LogChannelFactory;
import de.audi.atip.metrics.DateMetric;
import de.audi.tghu.info.app.ModelAccess;
import de.audi.tghu.info.app.tim.AppTIMTuner;
import de.audi.tghu.info.app.tmc.AppTMC;
import de.audi.tghu.info.app.tmc.TMCConst;
import de.audi.tghu.info.app.tmc.TMCSimulationFacade;
import de.audi.tghu.info.app.tmc.commands.TMCCmdListManager;
import de.audi.tghu.info.app.tmc.readout.AppTMCReadOut;
import org.dsi.ifc.base.DSIBase;
import org.dsi.ifc.timtuner.TIMMessage;
import org.dsi.ifc.timtuner.TIMStatus;
import org.dsi.ifc.tmc.DSITmcListener;
import org.dsi.ifc.tmc.TmcMessageExt;

public class AppInfoDiag
implements SwDiagnosisGateway {
    private static final String[] DIRECTION;
    private static TmcMessageExt[] TMC_MESSAGES_ON_ROUTE;
    private static TmcMessageExt[] TMC_MESSAGES_ON_ROAD;
    private static TmcMessageExt[] TMC_MESSAGES_URGENT;
    private static final String TMC_SESSION_STARTED = "tmc_session_started";
    private static final String TMC_SESSION_STOPPED = "tmc_session_stopped";
    private static final String SPEAK_CURRENT_DETAIL_MESSAGE = "speak_current_detail_message";
    private static final String GET_TMC_WINDOW_PARAMETERS = "get_tmc_window_params";
    private static final String SET_TMC_SIMULATION = "set_tmc_simulation";
    private static final String TMC_SPEAKING_FINISHED = "tmc_speaking_finished";
    private static final String TMC_WINDOW_CHANGED_OVERVIEW_LIST = "tmc_window_changed_overview_list";
    private static final String TMC_WINDOW_CHANGED_READ_OUT_LIST = "tmc_window_changed_read_out_list";
    private static final String TMC_WINDOW_CHANGED_READ_OUT_LIST_BROWSE = "tmc_window_changed_read_out_list_browse";
    private static final String UPDATE_DISTANCE_VEHICLE_DESTINATION = "update_distance_vehicle_destination";
    private static final String UPDATE_OVERVIEW_WINDOW_FOR_TESTING_DETAIL_VIEW = "update_overview_window_for_testing_detail_view";
    private static final String UPDATE_IS_ENGINEERING_MODE = "update_is_engineering_mode";
    private static final String SHOW_NEXT_TMC_MESSAGE = "show_next_tmc_message";
    private static final String READ_OUT_NEXT_TMC_MESSAGE = "read_out_next_tmc_message";
    private static final String READ_OUT_PREVIOUS_TMC_MESSAGE = "read_out_previous_tmc_message";
    private static final String SPEAK_VIA_DETAIL_VIEW_SPEAKER = "speak_via_detail_view_speaker";
    private static final String ABORT_VIA_DETAIL_VIEW_SPEAKER = "abort_via_detail_view_speaker";
    private static final String SPEAK_VIA_URGENT_ROUTE_ROAD_SPEAKER = "speak_via_urgent_route_road_speaker";
    private static final String UPDATE_TIME_TO_NEXT_ANNOUNCEMENT_IN_SEC = "update_time_to_next_announcement_in_sec";
    private static final String UPDATE_TMC_MESSAGES_ON_ROUTE = "update_tmc_messages_on_route";
    private static final String UPDATE_TMC_MESSAGES_ON_ROAD = "update_tmc_messages_on_road";
    private static final String SET_RG_ACTIVE = "set_route_guidance_active";
    private static final String ON_ROUTE_QUEUE = "on_route_queue";
    private static final String ON_ROAD_QUEUE = "on_road_queue";
    private static final String EXTRA_URGENT_QUEUE = "extra_urgent_queue";
    private static final String TIM_UPDATE_STATUS_RECORD = "tim_update_status_record";
    private static final String TIM_UPDATE_STATUS_STOP = "tim_update_status_stop";
    private static final String TIM_EMPTY_LIST = "tim_empty_list";
    private static final String UPDATE_TMC_STATE = "update_tmc_state";
    private static final String UPDATE_DYNAMIC_RG_ACTIVE = "update_dynamic_rg_active";
    private static final String UPDATE_TMC_MESSAGES_URGENT = "update_tmc_messages_urgent";
    private static final String UPDATE_TOTAL_EVENTS = "update_total_events";
    private static final String CHANGE_TIME_FORMAT_AM_PM = "change_time_format_am_pm";
    private static final String CHANGE_TIME_FORMAT_24H = "change_time_format_24h";
    private AppTMC tmcApp;
    private AppTIMTuner timTunerApp;
    private String[] keys = new String[]{"DSIAudiomanagement_found", "DSITmc_found", "DSITpMemo_found", "hmiActive", "ModelBank", "get_tmc_window_params", "on_route_queue", "on_road_queue", "extra_urgent_queue"};
    private String[] commandsStrings = new String[]{"set_tmc_simulation", "speak_current_detail_message", "tmc_speaking_finished", "tmc_session_started", "tmc_session_stopped", "tmc_window_changed_overview_list", "tmc_window_changed_read_out_list", "tmc_window_changed_read_out_list_browse", "update_distance_vehicle_destination", "update_overview_window_for_testing_detail_view", "update_is_engineering_mode", "show_next_tmc_message", "read_out_next_tmc_message", "read_out_previous_tmc_message", "speak_via_detail_view_speaker", "abort_via_detail_view_speaker", "speak_via_urgent_route_road_speaker", "update_time_to_next_announcement_in_sec", "update_tmc_messages_on_route", "update_tmc_messages_on_road", "update_tmc_messages_urgent", "set_route_guidance_active", "tim_update_status_record", "tim_empty_list", "tim_update_status_stop", "update_tmc_state", "update_dynamic_rg_active", "update_total_events", "change_time_format_am_pm", "change_time_format_24h"};
    private LogChannelFactory logChFactory;
    private AppTMCReadOut tmcReadOutApp;

    public AppInfoDiag(AppTMC appTMC, AppTMCReadOut appTMCReadOut, AppTIMTuner appTIMTuner, LogChannelFactory logChannelFactory) {
        this.tmcApp = appTMC;
        this.timTunerApp = appTIMTuner;
        this.tmcReadOutApp = appTMCReadOut;
        this.logChFactory = logChannelFactory;
    }

    public int getId() {
        return 5;
    }

    public String[] getKeys() {
        return this.keys;
    }

    public String getName() {
        return "AppInfo";
    }

    public Object getValue(String string) {
        if (string.equals((Object)"ModelBank")) {
            return ModelAccess.getModels();
        }
        if (string.equals((Object)ON_ROAD_QUEUE)) {
            return this.tmcReadOutApp.getGeneralReadOutQueue().getOnRoadQueueContent();
        }
        if (string.equals((Object)ON_ROUTE_QUEUE)) {
            return this.tmcReadOutApp.getGeneralReadOutQueue().getOnRouteQueueContent();
        }
        if (string.equals((Object)EXTRA_URGENT_QUEUE)) {
            return this.tmcReadOutApp.getGeneralReadOutQueue().getUrgentQueueContent();
        }
        if (string.equals((Object)GET_TMC_WINDOW_PARAMETERS)) {
            StringBuffer stringBuffer = new StringBuffer((int)100);
            stringBuffer.append((String)"window size: ");
            stringBuffer.append((int)TMCConst.WINDOW_SIZE);
            stringBuffer.append((String)", offset: ");
            stringBuffer.append((int)TMCConst.OFFSET);
            stringBuffer.append((String)", upper limit: ");
            stringBuffer.append((int)TMCConst.UPPER_BARRIER);
            stringBuffer.append((String)", lower limit: ");
            stringBuffer.append((int)TMCConst.LOWER_BARRIER);
            return stringBuffer.toString();
        }
        return null;
    }

    public String[] getCommands() {
        return this.commandsStrings;
    }

    public int processCommand(String string, Object object) {
            try {
                if (string.equals((Object)SPEAK_CURRENT_DETAIL_MESSAGE)) {
                    this.tmcApp.speakSelectedTmcMessage();
                } else if (string.equals((Object)SET_TMC_SIMULATION)) {
                    ((TMCCmdListManager)this.tmcApp.getCmdListManagerOverview()).clear();
                    ((TMCCmdListManager)this.tmcApp.getCmdListManagerInvisibleReadout()).clear();
                    ((TMCCmdListManager)this.tmcApp.getCmdListManagerVisibleReadout()).clear();
                    this.tmcApp.setTmcService((DSIBase)new TMCSimulationFacade((DSITmcListener)this.tmcApp.getTMCHandler(), (LogChannelFactory)this.logChFactory));
                } else if (string.equals((Object)TMC_SPEAKING_FINISHED)) {
                    this.tmcApp.getReadOutManager().speakingFinished();
                } else if (string.equals((Object)TMC_SESSION_STARTED)) {
                    this.tmcApp.getReadOutManager().sessionStarted();
                } else if (string.equals((Object)TMC_SESSION_STOPPED)) {
                    this.tmcApp.getReadOutManager().sessionStopped();
                } else if (string.equals((Object)TMC_WINDOW_CHANGED_OVERVIEW_LIST)) {
                    this.tmcApp.tmcWindowChanged((long)1L);
                } else if (string.equals((Object)TMC_WINDOW_CHANGED_READ_OUT_LIST)) {
                    this.tmcApp.tmcWindowChanged((long)2L);
                } else if (string.equals((Object)TMC_WINDOW_CHANGED_READ_OUT_LIST_BROWSE)) {
                    this.tmcApp.tmcWindowChanged((long)3L);
                } else if (string.equals((Object)UPDATE_DISTANCE_VEHICLE_DESTINATION)) {
                    this.tmcApp.updateDistanceToDestination((long)Long.parseLong((String)object.toString()));
                } else if (string.equals((Object)UPDATE_OVERVIEW_WINDOW_FOR_TESTING_DETAIL_VIEW)) {
                    TmcMessageExt[] tmcMessageExtArray = new TmcMessageExt[]{new TmcMessageExt((long)4711L, (long)4711L, (String)"Foo", (String)"N\u00fcrnberg", (String)"Ausfahrt M\u00f6hrendorf", (String)"Erlangen-Nord", new String[]{"Stau", "4 km Stau", "stehender Verkehr"}, new int[]{8001}, (boolean)true, (long)60L, (long)6000000L, (boolean)false, (boolean)true, (long)1L, (long)2L, (long)4000000L, (long)5000L, (long)1L, (long)1L, (long)1L, (long)1L, (String)"Default-Provider", (long)System.currentTimeMillis(), (String)"A4711", (boolean)false, (boolean)true, (String)"A4711", (boolean)false, (long)0L, (long)1L, (String)"", (short)0, (String)"", new int[0], (String)"", (long)0L)};
                    this.tmcApp.updateTmcWindow(tmcMessageExtArray, (long)1L, (int)4711, (long)1L);
                } else if (string.equals((Object)UPDATE_IS_ENGINEERING_MODE)) {
                    this.tmcApp.getTMCHandler().updateIsEngineeringMode((boolean)new Boolean((String)((String)object)).booleanValue(), (int)1);
                } else if (string.equals((Object)READ_OUT_NEXT_TMC_MESSAGE)) {
                    this.tmcApp.getHMIListener().readOutNextTmcMessageInDetailView();
                } else if (string.equals((Object)READ_OUT_PREVIOUS_TMC_MESSAGE)) {
                    this.tmcApp.getHMIListener().readOutPreviousTmcMessageInDetailView();
                } else if (string.equals((Object)SHOW_NEXT_TMC_MESSAGE)) {
                    this.tmcApp.getHMIListener().enterPressedInTMCDetailScreen();
                } else if (string.equals((Object)SPEAK_VIA_DETAIL_VIEW_SPEAKER)) {
                    TmcMessageExt tmcMessageExt = new TmcMessageExt((long)0L, (long)0L, (String)"Erlangen", (String)"Bamberg", (String)"Ausfahrt M\u00f6hrendorf", (String)"Erlangen-Nord", new String[]{"Stau", "4 km Stau"}, new int[0], (boolean)true, (long)60L, (long)6000000L, (boolean)false, (boolean)true, (long)1L, (long)2L, (long)4000000L, (long)5000L, (long)1L, (long)1L, (long)10L, (long)5L, (String)"Default-Provider", (long)System.currentTimeMillis(), (String)"A1", (boolean)false, (boolean)true, (String)"A1", (boolean)false, (long)0L, (long)1L, (String)"", (short)0, (String)"", new int[0], (String)"", (long)0L);
                    this.tmcApp.getDetailViewSpeaker().speak((TmcMessageExt)tmcMessageExt);
                } else if (string.equals((Object)ABORT_VIA_DETAIL_VIEW_SPEAKER)) {
                    this.tmcApp.getDetailViewSpeaker().abort();
                } else if (string.equals((Object)SPEAK_VIA_URGENT_ROUTE_ROAD_SPEAKER)) {
                    this.tmcReadOutApp.getTTSManager().singleSpeak((String)object.toString());
                } else if (string.equals((Object)UPDATE_TIME_TO_NEXT_ANNOUNCEMENT_IN_SEC)) {
                    int n = Integer.parseInt((String)object.toString());
                    this.tmcReadOutApp.setTimeForAnnouncement((long)((long)(n * 1000)));
                } else if (string.equals((Object)UPDATE_TMC_MESSAGES_ON_ROUTE)) {
                    this.tmcReadOutApp.updateTmcMessagesAhead(TMC_MESSAGES_ON_ROUTE, (int)1);
                } else if (string.equals((Object)UPDATE_TMC_MESSAGES_URGENT)) {
                    this.tmcReadOutApp.updateUrgentMessages(TMC_MESSAGES_URGENT, (int)1);
                } else if (string.equals((Object)UPDATE_TMC_MESSAGES_ON_ROAD)) {
                    this.tmcReadOutApp.updateTmcMessagesAhead(TMC_MESSAGES_ON_ROAD, (int)1);
                } else if (string.equals((Object)SET_RG_ACTIVE)) {
                    this.tmcApp.setRgActive((boolean)new Boolean((String)object.toString()).booleanValue());
                } else if (string.equals((Object)TIM_UPDATE_STATUS_RECORD)) {
                    this.timTunerApp.getTIMTunerListener().updateTIMStatus((TIMStatus)new TIMStatus((int)6, (int)0), (int)1);
                } else if (string.equals((Object)TIM_UPDATE_STATUS_STOP)) {
                    this.timTunerApp.getTIMTunerListener().updateTIMStatus((TIMStatus)new TIMStatus((int)1, (int)0), (int)1);
                } else if (string.equals((Object)TIM_EMPTY_LIST)) {
                    this.timTunerApp.getTIMTunerListener().updateTIMMessageList(new TIMMessage[0], (int)1);
                } else if (string.equals((Object)UPDATE_TMC_STATE)) {
                    this.tmcApp.getTMCHandler().tmcState((int)new Integer((String)object.toString()).intValue(), (int)1);
                } else if (string.equals((Object)UPDATE_DYNAMIC_RG_ACTIVE)) {
                    this.tmcApp.updateDynamicRgActive((boolean)new Boolean((String)object.toString()).booleanValue());
                } else if (string.equals((Object)UPDATE_TOTAL_EVENTS)) {
                    this.tmcApp.getTMCHandler().updateEventsTotal((long)new Long((String)object.toString()).longValue(), (int)1);
                } else if (string.equals((Object)CHANGE_TIME_FORMAT_AM_PM)) {
                    DateMetric.timeFormat = 11;
                    this.timTunerApp.processMessage((int)34);
                } else if (string.equals((Object)CHANGE_TIME_FORMAT_24H)) {
                    DateMetric.timeFormat = 10;
                    this.timTunerApp.processMessage((int)34);
                } else {
                    return -10;
                }
            }
            catch (Exception exception) {
                exception.printStackTrace();
                return -1;
            }
        return 0;
    }

    static {
        int n;
        DIRECTION = new String[]{"Ebermannstadt", "W\u00fcrzburg", "Pegnitz", "Aachen", "Hamburg", "Kaiserslautern", "Erlangen", "Buttenheim", "Dortmund", "Frankfurt"};
        TMC_MESSAGES_ON_ROUTE = new TmcMessageExt[10];
        TMC_MESSAGES_ON_ROAD = new TmcMessageExt[10];
        TMC_MESSAGES_URGENT = new TmcMessageExt[5];
        for (n = 0; n < 10; ++n) {
            AppInfoDiag.TMC_MESSAGES_ON_ROUTE[n] = new TmcMessageExt((long)((long)n), (long)((long)n), (String)DIRECTION[n], (String)"Bamberg", (String)"Ausfahrt M\u00f6hrendorf", (String)"Erlangen-Nord", new String[]{"Stau", "4 km Stau"}, new int[0], (boolean)true, (long)60L, (long)6000000L, (boolean)false, (boolean)true, (long)1L, (long)2L, (long)4000000L, (long)((long)(n + 1) * 5000L), (long)((long)(n + 1)), (long)1L, (long)((long)((n + 1) * 5000 + 1000)), (long)((long)((n + 1) * 5000 + 500)), (String)"Default-Provider", (long)System.currentTimeMillis(), (String)("A" + n), (boolean)false, (boolean)true, (String)("A" + n), (boolean)false, (long)0L, (long)1L, (String)"", (short)0, (String)"", new int[0], (String)"", (long)0L);
        }
        for (n = 0; n < 5; ++n) {
            AppInfoDiag.TMC_MESSAGES_URGENT[n] = new TmcMessageExt((long)((long)n), (long)0L, (String)DIRECTION[n], (String)"Bamberg", (String)"Ausfahrt M\u00f6hrendorf", (String)"Erlangen-Nord", new String[]{"Stau", "4 km Stau"}, new int[0], (boolean)true, (long)60L, (long)6000000L, (boolean)false, (boolean)true, (long)1L, (long)2L, (long)4000000L, (long)((long)(n + 1) * 5000L), (long)((long)(n + 1)), (long)1L, (long)((long)((n + 1) * 5000 + 1000)), (long)((long)((n + 1) * 5000 + 500)), (String)"Default-Provider", (long)System.currentTimeMillis(), (String)("A" + n), (boolean)false, (boolean)true, (String)("A" + n), (boolean)false, (long)0L, (long)1L, (String)"", (short)0, (String)"", new int[0], (String)"", (long)0L);
        }
        for (n = 0; n < 10; ++n) {
            AppInfoDiag.TMC_MESSAGES_ON_ROAD[n] = new TmcMessageExt((long)((long)n), (long)((long)n), (String)DIRECTION[n], (String)"Bamberg", (String)"Ausfahrt M\u00f6hrendorf", (String)"Erlangen-Nord", new String[]{"Stau", "4 km Stau"}, new int[0], (boolean)false, (long)60L, (long)6000000L, (boolean)false, (boolean)true, (long)1L, (long)2L, (long)4000000L, (long)((long)(n + 1) * 5000L), (long)((long)(n + 1)), (long)1L, (long)((long)((n + 1) * 5000 + 1000)), (long)((long)((n + 1) * 5000 + 500)), (String)"Default-Provider", (long)System.currentTimeMillis(), (String)("A" + n), (boolean)false, (boolean)true, (String)("A" + n), (boolean)false, (long)0L, (long)1L, (String)"", (short)0, (String)"", new int[0], (String)"", (long)0L);
        }
    }
}

