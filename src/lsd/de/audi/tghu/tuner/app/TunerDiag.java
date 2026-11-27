/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.tuner.app;

import de.audi.atip.diag.DiagnosisApplication;
import de.audi.atip.diag.sw.SwDiagnosisGateway;
import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.ListListener;
import de.audi.atip.hmi.model.ObjectListCell;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.atip.hmi.modelaccess.ListModelApp;
import de.audi.atip.interapp.AMFMTunerService;
import de.audi.atip.timer.Timer;
import de.audi.atip.timer.TimerListener;
import de.audi.tghu.tuner.app.AbstractTuner;
import de.audi.tghu.tuner.app.AnnouncementHandler;
import de.audi.tghu.tuner.app.AppTuner;
import de.audi.tghu.tuner.app.TunerAudioMgmt;
import de.audi.tghu.tuner.app.TunerProxyManager;
import de.audi.tghu.tuner.app.TunerSetupHandler;
import de.audi.tghu.tuner.app.TunerStatus;
import de.audi.tghu.tuner.app.Utilities;
import de.audi.tghu.tuner.app.amfm.AMFMTuner;
import de.audi.tghu.tuner.app.amfm.GUIHandlerAMFM;
import de.audi.tghu.tuner.app.amfm.StationListHandler;
import de.audi.tghu.tuner.app.dab.DABTuner;
import de.audi.tghu.tuner.app.sdars.GUIHandlerSDARS;
import de.audi.tghu.tuner.app.sdars.SDARSStationListHandler;
import de.audi.tghu.tuner.app.sdars.SDARSTuner;
import org.dsi.ifc.amfmtuner.AdditionalStationInfo;
import org.dsi.ifc.amfmtuner.Station;
import org.dsi.ifc.amfmtuner.WavebandInfo;
import org.dsi.ifc.dabtuner.ComponentInfo;
import org.dsi.ifc.dabtuner.EnsembleInfo;
import org.dsi.ifc.dabtuner.ServiceInfo;
import org.dsi.ifc.sdarstuner.RadioText;
import org.dsi.ifc.sdarstuner.ServiceStatus3;
import org.dsi.ifc.sdarstuner.StationInfo;

public class TunerDiag
implements SwDiagnosisGateway,
DiagnosisApplication,
TimerListener {
    private static final String CMD_HD_noHD = "HD_SwitchTo_analog";
    private static final String CMD_HD1 = "HD_SwitchToHD1";
    private static final String CMD_HD3 = "HD_SwitchToHD3";
    private static final String CMD_HD3_MUTE = "HD_SwitchToHD3_Mute";
    private static final String CMD_HD_DIG_PLAY_TRUE_FM = "HD_DigitalPlayingTrueFM";
    private static final String CMD_HD_DIG_PLAY_FALSE_FM = "HD_DigitalPlayingFalseFM";
    private static final String CMD_HD_DIG_PLAY_TRUE_AM = "HD_DigitalPlayingTrueAM";
    private static final String CMD_HD_DIG_PLAY_FALSE_AM = "HD_DigitalPlayingFalseAM";
    private static final String[] keys = new String[]{"DSIAudiomanagement_found", "DSIAMFMTuner_found", "DSIDABTuner_found", "DSISDARSTuner_found", "isAudible", "hasAudioConnection", "activeEntertainmentConnection", "memoryListInitialized", "scanModeActive", "seekActive", "announcementState", "hmiActive", "MemoryList-opMode", "scanTimerStarted", "AMFM_activeStation", "activeWaveband", "NumberOfStationsInStationList", "NumberOfStationsInMemoryList", "isAfModeOn", "isLastStationModeOn", "fastTuneActive", "isRecepPrefModeLocal", "isRegModeActive", "isStationDisplayModeFix", "ModelBank", "DAB_activeService", "DAB_activeCompomonent"};
    private static final String[] cmds = new String[]{"enableSOP2Features", "amSetLWList", "dabSimSetDABList", "dabSimStationTune", "dabswitchLinkingState", "dabswitchSyncState", "SDARS#startGCIUpdate", "SDARS#updateServiceStatus#SignalLost", "SDARS#updateSubscription", "SDARS#updateServiceStatus#Update", "SDARS#updateServiceStatus#Normal", "SDARS#updateServiceStatus#NoAntenna", "enableDAB", "switchPTY31", "switchTA", "storeDABList", "loadDABList", "switchExtManTunnig", "setTextToStationNameLabel", "fm_insertRow(index)", "fm_insertBlock(size-index)", "readHuVersion", "readHuVersion2", "fm_removeRow(index)", "fm_removeBlock(size-index)", "fm_scrollStationName(index)", "resortSDARSList", "itemSelectedonDABCombi", "fm_removeFirstStation", "fm_ItemSelectedOnFmList", "fm_removeLastStation", "fm_HK_NEXT", "fm_HK_PREV", "updateWithRDS", "updateStationFromWaveband", "updateAvailableWavebands", "PG_setValue", "PG_setStatus", "setDABSimUpdateIntervall", "setTIFrequency", "fm_updateRadiotext", "dab_updateRadiotext", "dabSLSStatus", "dabSLSValue", "switchBandByCombi", "itemSelectedOnActiveCombiList", "changePI", "SDARS#disableAntennaState", "Reg1", "Reg2", "Reg3", "Reg4", "SDARS#updateServiceList", "itemSelectedonSDARSCombi", "itemSelectedonPresetCombi", "SDARS#deactivateTuner", "SDARSupdatePDT", "HD_SwitchToHD1", "HD_SwitchToHD3", "HD_SwitchToHD3_Mute", "HD_SwitchTo_analog", "HD_DigitalPlayingFalseAM", "HD_DigitalPlayingTrueAM", "HD_DigitalPlayingFalseFM", "HD_DigitalPlayingTrueFM"};
    private DABSim dabSim;
    private StationListSimulation sim;
    private Timer gciTimer;
    private int gci = 0;

    public String[] getCommands() {
        return cmds;
    }

    public int getId() {
        return AppTuner.getInstance().getId();
    }

    public String[] getKeys() {
        return keys;
    }

    public String getName() {
        return "AppTuner";
    }

    public Object getValue(String string) {
        if (string.equals((Object)"isAudible")) {
            return TunerAudioMgmt.isAudible ? Boolean.TRUE : Boolean.FALSE;
        }
        if (string.equals((Object)"fastTuneActive")) {
            return Boolean.FALSE;
        }
        if (string.equals((Object)"activeEntertainmentConnection")) {
            return new Integer((int)TunerAudioMgmt.getInstance().getActiveEntCon());
        }
        if (string.equals((Object)"memoryListInitialized")) {
            return TunerStatus.memoryListInitialized ? Boolean.TRUE : Boolean.FALSE;
        }
        if (string.equals((Object)"scanModeActive")) {
            return TunerStatus.scanModeIsActive ? Boolean.TRUE : Boolean.FALSE;
        }
        if (string.equals((Object)"seekActive")) {
            return TunerStatus.seekActive ? Boolean.TRUE : Boolean.FALSE;
        }
        if (string.equals((Object)"announcementState")) {
            switch (TunerAudioMgmt.activeAnnouncement) {
                case 14: {
                    return "ANNOUNCEMENT_OFF";
                }
                case 33: {
                    return "ANNOUNCEMENT_PTY31";
                }
                case 31: {
                    return "ANNOUNCEMENT_TA";
                }
                case 32: {
                    return "ANNOUNCEMENT_DAB_TA";
                }
                case 34: {
                    return "ANNOUNCEMENT_DAB_PTY31";
                }
            }
            return "ANNOUNCEMENT_UNDEFINED";
        }
        if (string.equals((Object)"ModelBank")) {
            return AbstractTuner.getModelPool();
        }
        if (string.equals((Object)"hmiActive")) {
            return TunerStatus.hmiActive ? Boolean.TRUE : Boolean.FALSE;
        }
        if (string.equals((Object)"scanTimerStarted")) {
            return TunerStatus.scanTimerStarted ? Boolean.TRUE : Boolean.FALSE;
        }
        if (string.equals((Object)"hasAudioConnection")) {
            return TunerAudioMgmt.hasAudioConnection ? Boolean.TRUE : Boolean.FALSE;
        }
        if (string.equals((Object)"AMFM_activeStation")) {
            StringBuffer stringBuffer = new StringBuffer();
            stringBuffer.append((String)"active station: ");
            stringBuffer.append((Object)AMFMTuner.getActiveStation());
            stringBuffer.append((String)"\n");
            stringBuffer.append((String)"active stationFM: ");
            stringBuffer.append((Object)AMFMTuner.getActiveStationFM());
            stringBuffer.append((String)"\n");
            stringBuffer.append((String)"active stationMW: ");
            stringBuffer.append((Object)AMFMTuner.getActiveStationMW());
            stringBuffer.append((String)"\n");
            stringBuffer.append((String)"active stationLW: ");
            stringBuffer.append((Object)AMFMTuner.getActiveStationLW());
            stringBuffer.append((String)"\n");
            return stringBuffer.toString();
        }
        if (string.equals((Object)"NumberOfStationsInStationList")) {
            return new Integer((int)AbstractTuner.getModelPool().fmStationBufferedFolderList.getLength());
        }
        if (string.equals((Object)"MemoryList-opMode")) {
            return new Integer((int)AbstractTuner.getMemoryState().getOperationMode());
        }
        if (string.equals((Object)"NumberOfStationsInMemoryList")) {
            return new Integer((int)AbstractTuner.getMemoryState().stationsInList);
        }
        if (string.equals((Object)"isLastStationModeOn")) {
            return AbstractTuner.getTunerSetup().isLastStationModeOn() ? Boolean.TRUE : Boolean.FALSE;
        }
        if (string.equals((Object)"isRecepPrefModeLocal")) {
            return AbstractTuner.getTunerSetup().isRecepPrefModeLocal() ? Boolean.TRUE : Boolean.FALSE;
        }
        if (string.equals((Object)"isRegModeActive")) {
            return new Integer((int)AbstractTuner.getTunerSetup().getRegMode());
        }
        if (string.equals((Object)"isStationDisplayModeFix")) {
            return ((GUIHandlerAMFM)AMFMTuner.getInstance().getGUIHandler()).isStationDisplayModeVar() ? Boolean.FALSE : Boolean.TRUE;
        }
        if (string.equals((Object)"DSIAudiomanagement_found")) {
            return TunerAudioMgmt.found ? Boolean.TRUE : Boolean.FALSE;
        }
        if (string.equals((Object)"DSIAMFMTuner_found")) {
            return TunerProxyManager.getInstance().getAmFmTuner().getDsiState() ? Boolean.TRUE : Boolean.FALSE;
        }
        if (string.equals((Object)"DSIDABTuner_found")) {
            return TunerProxyManager.getInstance().getDABTuner().getDsiState() ? Boolean.TRUE : Boolean.FALSE;
        }
        if (string.equals((Object)"DSISDARSTuner_found")) {
            return TunerProxyManager.getInstance().getSDARSTuner().getDsiState() ? Boolean.TRUE : Boolean.FALSE;
        }
        if (string.equals((Object)"DAB_activeService")) {
            return DABTuner.getActiveService();
        }
        if (string.equals((Object)"DAB_activeCompomonent")) {
            return DABTuner.getActiveComponent();
        }
        if (string.equals((Object)"activeWaveband")) {
            switch (AMFMTuner.getActiveStation().waveband) {
                case 1: {
                    return "FM";
                }
                case 4: {
                    return "LW";
                }
                case 3: {
                    return "MW";
                }
                case 2: {
                    return "SW";
                }
            }
            return "unknown";
        }
        return null;
    }

    public void init() {
        Utilities.getDiagnosisApp().addDiagnosisApplication((int)1, (DiagnosisApplication)this);
    }

    public void performAction(int n, Object object) {
        long l;
        switch (n) {
            case 4: {
                l = ((Long)object).longValue();
                TunerProxyManager.getInstance().getAmFmTuner().tuneStation((long)l, (int)0, (int)1);
                break;
            }
            case 3: {
                Station station = new Station();
                station.frequency = 0L;
                station.name = (String)object;
                station.waveband = 1;
                TunerProxyManager.getInstance().getAmFmTuner().tune((Object)station);
                break;
            }
            case 1: {
                break;
            }
            default:
        }
    }

    public void performAction(int n, int n2) {
        if (n == 7) {
            AbstractTuner.logTunerMain.log((int)1000000, (int)65716);
            TunerSetupHandler.protectSettings = true;
            AnnouncementHandler.getInstance().switchTrafficAnnouncements((n2 == 1));
        } else if (n == 5) {
            int n3 = -1;
            switch (n2) {
                case 3: {
                    n3 = 5;
                    break;
                }
                case 1: {
                    n3 = 2;
                    break;
                }
                case 2: {
                    n3 = 1;
                    break;
                }
                case 4: {
                    n3 = 7;
                    break;
                }
                default:
            }
            if (n3 != -1) {
                AppTuner.getInstance().itemSelected((int)10006, (int)n3, (int)0);
            }
        }
    }

    private void processFmRemoveFirstStation(Object object) {
        ListModelApp listModelApp = ((StationListHandler)AMFMTuner.getInstance().getGUIHandler().getStationListHandler()).getContentModel();
        int n = listModelApp.getLength();
        Station[] stationArray = new Station[n - 1];
        for (int i = 1; i < n; ++i) {
            stationArray[i - 1] = (Station)((ObjectListCell)listModelApp.getCell((int)i, (int)12)).value;
        }
        AMFMTuner.getInstance().updateStationList(stationArray, (int)1);
    }

    private void processAmSetLWList(Object object) {
        int[] nArray = new int[]{531, 756, 1001};
        AMFMTuner.getInstance().updateStationListLW(nArray, (int)1);
    }

    private void processDABInfoSLSStatus(Object object) {
        int n = Integer.parseInt((String)object);
        AbstractTuner.getModelPool().tunFuncDABInfoSLSContentAvailableChoice.setStatus((int)n);
    }

    private void processItemSelectedOnFmList(Object object) {
        int n = Integer.parseInt((String)object);
        ((ListListener)AMFMTuner.getInstance().getGUIHandler()).itemSelected((int)10152, (int)n, (int)1);
        AMFMTuner.getInstance().getGUIHandler().itemReleased((int)10152, (int)n, (int)1);
    }

    private void processDABInfoSLSValue(Object object) {
        int n = Integer.parseInt((String)object);
        AbstractTuner.getModelPool().tunFuncDABInfoSLSContentAvailableChoice.setValue((int)n);
    }

    private void processFmUpdateRadioText(Object object) {
        if (object == null) {
            object = "";
        }
        AMFMTuner.getInstance().updateRadioText((org.dsi.ifc.amfmtuner.RadioText)new org.dsi.ifc.amfmtuner.RadioText((int)AMFMTuner.getActiveStation().pi, (String)((String)object)), (int)1);
    }

    private void processDabUpdateRadioText(Object object) {
        if (object == null) {
            object = "";
        }
        TunerProxyManager.getInstance().getDABTuner().updateRadioText((org.dsi.ifc.dabtuner.RadioText)new org.dsi.ifc.dabtuner.RadioText((int)DABTuner.getActiveService().EnsID, (short)DABTuner.getActiveService().EnsECC, (int)((int)DABTuner.getActiveService().SID), (int)0, (String)((String)object)), (int)1);
    }

    private void processFmHKPREV(Object object) {
        if (this.sim == null) {
            this.sim = new StationListSimulation();
        }
        this.sim.handleHK((boolean)Boolean.getBoolean((String)((String)object)));
    }

    private void processPDTUpdate(Object object) {
        RadioText radioText = new RadioText();
        radioText.StationNumber = SDARSTuner.activeStation.StationNumber;
        radioText.ArtistID = "a";
        radioText.Composer = "Composer";
        radioText.LongArtistName = "LongArtistName";
        radioText.LongProgramTitle = "LongProgramTitle";
        radioText.ShortArtistName = "afhdjka";
        radioText.ShortProgramTitle = "dhfjhfda";
        ((SDARSTuner)TunerProxyManager.getInstance().getSDARSTuner()).updateRadioText((RadioText)radioText, (int)1);
    }

    private void processDisableSDARSAntennaState(Object object) {
        ((SDARSTuner)TunerProxyManager.getInstance().getSDARSTuner()).evaluateAntennaState = false;
    }

    private void processFmRemoveLastStation(Object object) {
        ListModelApp listModelApp = ((StationListHandler)AMFMTuner.getInstance().getGUIHandler().getStationListHandler()).getContentModel();
        int n = listModelApp.getLength() - 1;
        Station[] stationArray = new Station[n];
        for (int i = 0; i < n; ++i) {
            stationArray[i] = (Station)((ObjectListCell)listModelApp.getCell((int)i, (int)12)).value;
        }
        AMFMTuner.getInstance().updateStationList(stationArray, (int)1);
    }

    private void processDABswitchLinkingState(Object object) {
        TunerProxyManager.getInstance().getDABTuner().updateLinkingStatus((int)(Boolean.valueOf((String)((String)object)).booleanValue() ? 2 : 1), (int)1);
    }

    private void processDABswitchSyncState(Object object) {
        int n = Integer.parseInt((String)object);
        TunerProxyManager.getInstance().getDABTuner().updateSyncStatus((int)n, (int)1);
    }

    private void processFMupdateAvailableWavebands(Object object) {
        WavebandInfo[] wavebandInfoArray = new WavebandInfo[3];
        wavebandInfoArray[0] = new WavebandInfo(1, 87500L, 1080000L, 100L, 1000L);
        wavebandInfoArray[1] = new WavebandInfo(3, 531L, 1620L, 9L, 1000L);
        wavebandInfoArray[2] = new WavebandInfo(4, 0L, 0L, 0L, 0L);
        AMFMTuner.getInstance().updateWavebandInfoList(wavebandInfoArray, (int)1);
    }

    private void processDABsetSimUpdateIntervall(Object object) {
        long l = Long.parseLong((String)((String)object));
        if (this.dabSim == null) {
            this.dabSim = new DABSim();
        }
        this.dabSim.setUpdateIntervall((long)l);
    }

    private int processFMupdateStationFromWaveband(Object object) {
        int n = Integer.parseInt((String)object);
        Station station = new Station();
        station.waveband = n;
        switch (n) {
            case 1: {
                station.frequency = 107000L;
                break;
            }
            case 3: {
                station.frequency = 1020L;
                break;
            }
            case 4: {
                station.frequency = 180L;
                break;
            }
            default: {
                return -3;
            }
        }
        TunerProxyManager.getInstance().getAmFmTuner().updateSelectedStation((Station)station, (int)1);
        return 0;
    }

    private int processUpdateRegStation1Name1(Object object) {
        Station station = new Station();
        station.name = "RegName1";
        station.waveband = 1;
        station.frequency = 92100L;
        station.rds = true;
        station.pi = 54033;
        TunerProxyManager.getInstance().getAmFmTuner().updateSelectedStation((Station)station, (int)1);
        return 0;
    }

    private int processChangeSDARSTunerActivationState(Object object) {
        SDARSTuner sDARSTuner = (SDARSTuner)TunerProxyManager.getInstance().getSDARSTuner();
        if (Boolean.valueOf((String)((String)object)).booleanValue()) {
            sDARSTuner.deactivateTuner(sDARSTuner.currentStationList);
        } else {
            sDARSTuner.activateTuner();
        }
        return 0;
    }

    private int processUpdateRegStation2Name1(Object object) {
        Station station = new Station();
        station.name = "RegName1";
        station.waveband = 1;
        station.frequency = 92100L;
        station.pi = 55313;
        station.rds = true;
        TunerProxyManager.getInstance().getAmFmTuner().updateSelectedStation((Station)station, (int)1);
        return 0;
    }

    private int processUpdateRegStation2Name2(Object object) {
        Station station = new Station();
        station.name = "RegName2";
        station.waveband = 1;
        station.frequency = 92100L;
        station.rds = true;
        station.pi = 55313;
        TunerProxyManager.getInstance().getAmFmTuner().updateSelectedStation((Station)station, (int)1);
        return 0;
    }

    private int processUpdateRegStation1Name2(Object object) {
        Station station = new Station();
        station.name = "RegName2";
        station.waveband = 1;
        station.frequency = 92100L;
        station.pi = 54033;
        station.rds = true;
        TunerProxyManager.getInstance().getAmFmTuner().updateSelectedStation((Station)station, (int)1);
        return 0;
    }

    private void processAMsetTIFrequency(Object object) {
        int n = Integer.parseInt((String)object);
        ((AMFMTunerService)((Object)TunerProxyManager.getInstance().getAmFmTuner())).selectTIStation((long)((long)n), (int)0);
    }

    private void processResortSDARSList(Object object) {
        int n = Integer.parseInt((String)object);
        SDARSStationListHandler sDARSStationListHandler = ((GUIHandlerSDARS)SDARSTuner.getInstance().getGUIHandler()).getSdarsListHandler();
        switch (n) {
            case 1: {
                sDARSStationListHandler.setSortAlgo((int)1);
                break;
            }
            case 2: {
                sDARSStationListHandler.setSortAlgo((int)2);
                break;
            }
            case 3: {
                sDARSStationListHandler.setSortAlgo((int)3);
                break;
            }
            case 4: {
                sDARSStationListHandler.setSortAlgo((int)4);
                break;
            }
            default: {
                sDARSStationListHandler.setSortAlgo((int)1);
            }
        }
        sDARSStationListHandler.resortStationList();
    }

    private void processEnableSOP2Features() {
        AbstractTuner.getModelPool().tunerEnableSOP2FeaturesChoice.setValue((int)1);
    }

    private void processSDARSupdateServiceStatusNormal(Object object) {
        ServiceStatus3 serviceStatus3 = new ServiceStatus3();
        serviceStatus3.ListUpdateStatus = 2;
        serviceStatus3.AntennaStatus = 2;
        serviceStatus3.AudioStatus = 2;
        TunerProxyManager.getInstance().getSDARSTuner().updateServiceStatus3((ServiceStatus3)serviceStatus3, (int)1);
    }

    private void processSDARSstartGCIUpdate(Object object) {
        if (this.gciTimer == null) {
            this.gciTimer = new Timer((long)300L, (boolean)false, (TimerListener)this);
        } else {
            this.gciTimer.cancel();
            this.gciTimer = new Timer((long)300L, (boolean)false, (TimerListener)this);
        }
        this.gciTimer.restart();
    }

    private void processSDARSupdateServiceStatusUpdate(Object object) {
        int n = Integer.parseInt((String)object);
        ServiceStatus3 serviceStatus3 = new ServiceStatus3();
        serviceStatus3.Subsription = 2;
        serviceStatus3.AntennaStatus = 2;
        if (n == -1) {
            serviceStatus3.ListUpdateStatus = 2;
            serviceStatus3.ListUpdatePercentage = 0;
        } else {
            serviceStatus3.ListUpdateStatus = 1;
            serviceStatus3.ListUpdatePercentage = (short)n;
        }
        serviceStatus3.AudioStatus = 2;
        TunerProxyManager.getInstance().getSDARSTuner().updateServiceStatus3((ServiceStatus3)serviceStatus3, (int)1);
    }

    private void processSDARSupdateServiceStatusSignalLost(Object object) {
        ServiceStatus3 serviceStatus3 = new ServiceStatus3();
        serviceStatus3.AudioStatus = 1;
        TunerProxyManager.getInstance().getSDARSTuner().updateServiceStatus3((ServiceStatus3)serviceStatus3, (int)1);
    }

    private void processSDARSupdateServiceStatusNoAntenna(Object object) {
        ServiceStatus3 serviceStatus3 = new ServiceStatus3();
        serviceStatus3.AntennaStatus = 1;
        serviceStatus3.DataSubsription = 1;
        TunerProxyManager.getInstance().getSDARSTuner().updateServiceStatus3((ServiceStatus3)serviceStatus3, (int)1);
    }

    private void processSDARSupdateSubscriptionUpdate(Object object) {
        int n = Integer.parseInt((String)object);
        ServiceStatus3 serviceStatus3 = new ServiceStatus3();
        serviceStatus3.SubscriptionUpdateStatus = n == 1 ? 1 : 2;
        serviceStatus3.AudioStatus = 2;
        TunerProxyManager.getInstance().getSDARSTuner().updateServiceStatus3((ServiceStatus3)serviceStatus3, (int)1);
    }

    private int processDABitemSelectedonCombi(Object object) {
        int n2 = Integer.parseInt((String)object);
        int n = AbstractTuner.getModelPool().combiDABStationBufferedFolderList.getLength();
        if (n2 >= n) {
            return -3;
        }
        ((ListListener)TunerProxyManager.getInstance().getDABTuner().getGUIHandler()).itemSelected((int)10015, (int)n2, (int)0);
        return 0;
    }

    private int processSDARSitemSelectedonCombi(Object object) {
        int n2 = Integer.parseInt((String)object);
        int n = AbstractTuner.getModelPool().combiSDARSStationList.getLength();
        if (n2 >= n) {
            return -3;
        }
        ((ListListener)TunerProxyManager.getInstance().getSDARSTuner().getGUIHandler()).itemSelected((int)10017, (int)n2, (int)0);
        return 0;
    }

    private int processPresetitemSelectedonCombi(Object object) {
        int n2 = Integer.parseInt((String)object);
        int n = AbstractTuner.getModelPool().combiMemoryList.getLength();
        if (n2 >= n) {
            return -3;
        }
        AppTuner.getInstance().itemSelected((int)10016, (int)n2, (int)0);
        return 0;
    }

    private int processChangePI(Object object) {
        AMFMTuner.getActiveStation().pi = AMFMTuner.getActiveStation().pi + 111;
        TunerProxyManager.getInstance().getAmFmTuner().updateSelectedStation((Station)AMFMTuner.getActiveStation(), (int)1);
        return 0;
    }

    private int processSwitchBandByCombi(Object object) {
        int n = Integer.parseInt((String)object);
        AppTuner.getInstance().itemSelected((int)10012, (int)n, (int)1);
        return 0;
    }

    private int itemSelectedOnActiveCombiList(Object object) {
        int n = Integer.parseInt((String)object);
        int n2 = AbstractTuner.getModelPool().bandChoice.getValue();
        switch (n2) {
            case 1: {
                ((ListListener)TunerProxyManager.getInstance().getAmFmTuner().getGUIHandler()).itemSelected((int)10152, (int)n, (int)0);
                TunerProxyManager.getInstance().getAmFmTuner().getGUIHandler().itemReleased((int)10152, (int)n, (int)0);
                break;
            }
            case 2: {
                ((ListListener)TunerProxyManager.getInstance().getAmFmTuner().getGUIHandler()).itemSelected((int)10066, (int)n, (int)0);
                TunerProxyManager.getInstance().getAmFmTuner().getGUIHandler().itemReleased((int)10066, (int)n, (int)0);
                break;
            }
            case 3: {
                ((ListListener)TunerProxyManager.getInstance().getAmFmTuner().getGUIHandler()).itemSelected((int)10063, (int)n, (int)0);
                TunerProxyManager.getInstance().getAmFmTuner().getGUIHandler().itemReleased((int)10063, (int)n, (int)0);
                break;
            }
            case 5: {
                ((ListListener)TunerProxyManager.getInstance().getDABTuner().getGUIHandler()).itemSelected((int)10015, (int)n, (int)0);
                TunerProxyManager.getInstance().getDABTuner().getGUIHandler().itemReleased((int)10015, (int)n, (int)0);
                break;
            }
            default:
        }
        return 0;
    }

    private int processSDARSupdateServiceList(Object object) {
        int n = Integer.parseInt((String)object);
        StationInfo[] stationInfoArray = new StationInfo[3];
        if (n == 0) {
            StationInfo stationInfo = new StationInfo();
            stationInfo.CategoryNumber = 1;
            stationInfo.FullLabel = new String((String)"Full N 1");
            stationInfo.ShortLabel = new String((String)"s 1");
            stationInfo.SID = 1;
            stationInfo.StationNumber = (short)128;
            stationInfo.Subsription = 2;
            stationInfoArray[0] = stationInfo;
            stationInfo = new StationInfo();
            stationInfo.CategoryNumber = (short)2;
            stationInfo.FullLabel = new String((String)"Full N 2");
            stationInfo.ShortLabel = new String((String)"s 2");
            stationInfo.SID = (short)2;
            stationInfo.StationNumber = (short)129;
            stationInfo.Subsription = 2;
            stationInfoArray[1] = stationInfo;
            stationInfo = new StationInfo();
            stationInfo.CategoryNumber = 1;
            stationInfo.FullLabel = new String((String)"Full N W");
            stationInfo.ShortLabel = new String((String)"s w");
            stationInfo.SID = 0;
            stationInfo.StationNumber = (short)184;
            stationInfo.Subsription = 2;
            stationInfoArray[2] = stationInfo;
        } else {
            stationInfoArray = new StationInfo[4];
            StationInfo stationInfo = new StationInfo();
            stationInfo.CategoryNumber = 1;
            stationInfo.FullLabel = new String((String)"Full N 1n");
            stationInfo.ShortLabel = new String((String)"s 1n");
            stationInfo.SID = 1;
            stationInfo.StationNumber = (short)128;
            stationInfo.Subsription = 2;
            stationInfoArray[0] = stationInfo;
            stationInfo = new StationInfo();
            stationInfo.CategoryNumber = (short)2;
            stationInfo.FullLabel = new String((String)"Full N 2n");
            stationInfo.ShortLabel = new String((String)"s 2n");
            stationInfo.SID = (short)2;
            stationInfo.StationNumber = (short)129;
            stationInfo.Subsription = 2;
            stationInfoArray[1] = stationInfo;
            stationInfo = new StationInfo();
            stationInfo.CategoryNumber = (short)3;
            stationInfo.FullLabel = new String((String)"Full N 3n");
            stationInfo.ShortLabel = new String((String)"s 3n");
            stationInfo.SID = (short)3;
            stationInfo.StationNumber = (short)131;
            stationInfo.Subsription = 2;
            stationInfoArray[2] = stationInfo;
            stationInfo = new StationInfo();
            stationInfo.CategoryNumber = 1;
            stationInfo.FullLabel = new String((String)"Full N W");
            stationInfo.ShortLabel = new String((String)"s w");
            stationInfo.SID = 0;
            stationInfo.StationNumber = (short)184;
            stationInfo.Subsription = 2;
            stationInfoArray[3] = stationInfo;
        }
        TunerProxyManager.getInstance().getSDARSTuner().updateStationList(stationInfoArray, (int)1);
        return 0;
    }

    public int processCommand(String string, Object object) {
        try {
            if (string.equals((Object)CMD_HD_noHD)) {
                AdditionalStationInfo additionalStationInfo = new AdditionalStationInfo((boolean)false, (boolean)false, (short)1, (short)1, (short)42, (String)"", (String)"", (String)"", (String)"");
                AMFMTuner.getInstance().updateAdditionalStationInfo((AdditionalStationInfo)additionalStationInfo, (int)1);
            } else if (string.equals((Object)CMD_HD1)) {
                AdditionalStationInfo additionalStationInfo = new AdditionalStationInfo((boolean)true, (boolean)true, (short)1, (short)1, (short)42, (String)"", (String)"", (String)"", (String)"");
                AMFMTuner.getInstance().updateAdditionalStationInfo((AdditionalStationInfo)additionalStationInfo, (int)1);
            } else if (string.equals((Object)CMD_HD3)) {
                AdditionalStationInfo additionalStationInfo = new AdditionalStationInfo((boolean)true, (boolean)true, (short)4, (short)5, (short)42, (String)"longStationname", (String)"", (String)"", (String)"");
                AMFMTuner.getInstance().updateAdditionalStationInfo((AdditionalStationInfo)additionalStationInfo, (int)1);
            } else if (string.equals((Object)CMD_HD3)) {
                AdditionalStationInfo additionalStationInfo = new AdditionalStationInfo((boolean)true, (boolean)true, (short)4, (short)5, (short)42, (String)"longStationname", (String)"", (String)"", (String)"");
                AMFMTuner.getInstance().updateAdditionalStationInfo((AdditionalStationInfo)additionalStationInfo, (int)1);
            } else if (string.equals((Object)CMD_HD3_MUTE)) {
                AdditionalStationInfo additionalStationInfo = new AdditionalStationInfo((boolean)false, (boolean)true, (short)4, (short)5, (short)42, (String)"longStationname", (String)"", (String)"", (String)"");
                AMFMTuner.getInstance().updateAdditionalStationInfo((AdditionalStationInfo)additionalStationInfo, (int)1);
            } else if (string.equals((Object)"fm_removeFirstStation")) {
                this.processFmRemoveFirstStation((Object)object);
            } else if (string.equals((Object)"SDARSupdatePDT")) {
                this.processPDTUpdate((Object)object);
            } else if (string.equals((Object)"SDARS#disableAntennaState")) {
                this.processDisableSDARSAntennaState((Object)object);
            } else if (string.equals((Object)"fm_updateRadiotext")) {
                this.processFmUpdateRadioText((Object)object);
            } else if (string.equals((Object)"Reg1")) {
                this.processUpdateRegStation1Name1(null);
            } else if (string.equals((Object)CMD_HD_DIG_PLAY_TRUE_FM)) {
                AdditionalStationInfo additionalStationInfo = AMFMTuner.getHDStatusHandlerFM().getAddStInfo();
                additionalStationInfo.digitalAudioAvailable = true;
                additionalStationInfo.digitalAudioPlaying = true;
                AMFMTuner.getInstance().updateAdditionalStationInfo((AdditionalStationInfo)additionalStationInfo, (int)1);
            } else if (string.equals((Object)CMD_HD_DIG_PLAY_FALSE_FM)) {
                AdditionalStationInfo additionalStationInfo = AMFMTuner.getHDStatusHandlerFM().getAddStInfo();
                additionalStationInfo.digitalAudioPlaying = false;
                AMFMTuner.getInstance().updateAdditionalStationInfo((AdditionalStationInfo)additionalStationInfo, (int)1);
            } else if (string.equals((Object)CMD_HD_DIG_PLAY_TRUE_AM)) {
                AdditionalStationInfo additionalStationInfo = AMFMTuner.getHDStatusHandlerAM().getAddStInfo();
                additionalStationInfo.digitalAudioAvailable = true;
                additionalStationInfo.digitalAudioPlaying = true;
                AMFMTuner.getInstance().updateAdditionalStationInfo((AdditionalStationInfo)additionalStationInfo, (int)1);
            } else if (string.equals((Object)CMD_HD_DIG_PLAY_FALSE_AM)) {
                AdditionalStationInfo additionalStationInfo = AMFMTuner.getHDStatusHandlerAM().getAddStInfo();
                additionalStationInfo.digitalAudioPlaying = false;
                AMFMTuner.getInstance().updateAdditionalStationInfo((AdditionalStationInfo)additionalStationInfo, (int)1);
            } else if (string.equals((Object)"SDARS#deactivateTuner")) {
                this.processChangeSDARSTunerActivationState((Object)object);
            } else if (string.equals((Object)"SDARS#startGCIUpdate")) {
                this.processSDARSstartGCIUpdate((Object)object);
            } else if (string.equals((Object)"Reg2")) {
                this.processUpdateRegStation2Name1(null);
            } else if (string.equals((Object)"Reg3")) {
                this.processUpdateRegStation2Name2(null);
            } else if (string.equals((Object)"Reg4")) {
                this.processUpdateRegStation1Name2(null);
            } else if (string.equals((Object)"changePI")) {
                this.processChangePI((Object)object);
            } else if (string.equals((Object)"dab_updateRadiotext")) {
                this.processDabUpdateRadioText((Object)object);
            } else if (string.equals((Object)"fm_ItemSelectedOnFmList")) {
                this.processItemSelectedOnFmList((Object)object);
            } else if (string.equals((Object)"enableSOP2Features")) {
                this.processEnableSOP2Features();
            } else if (string.equals((Object)"switchBandByCombi")) {
                this.processSwitchBandByCombi((Object)object);
            } else if (string.equals((Object)"itemSelectedOnActiveCombiList")) {
                this.itemSelectedOnActiveCombiList((Object)object);
            } else if (string.equals((Object)"dabSLSStatus")) {
                this.processDABInfoSLSStatus((Object)object);
            } else if (string.equals((Object)"dabSLSValue")) {
                this.processDABInfoSLSValue((Object)object);
            } else if (string.equals((Object)"amSetLWList")) {
                this.processAmSetLWList((Object)object);
            } else if (string.equals((Object)"fm_HK_PREV")) {
                this.processFmHKPREV((Object)object);
            } else if (string.equals((Object)"updateAvailableWavebands")) {
                this.processFMupdateAvailableWavebands((Object)object);
            } else if (string.equals((Object)"fm_HK_NEXT")) {
                this.processFmHKPREV((Object)object);
            } else if (string.equals((Object)"fm_removeLastStation")) {
                this.processFmRemoveLastStation((Object)object);
            } else if (string.equals((Object)"dabswitchLinkingState")) {
                this.processDABswitchLinkingState((Object)object);
            } else if (string.equals((Object)"dabswitchSyncState")) {
                this.processDABswitchSyncState((Object)object);
            } else if (string.equals((Object)"setDABSimUpdateIntervall")) {
                this.processDABsetSimUpdateIntervall((Object)object);
            } else if (string.equals((Object)"updateStationFromWaveband")) {
                return this.processFMupdateStationFromWaveband((Object)object);
            } else if (string.equals((Object)"setTIFrequency")) {
                this.processAMsetTIFrequency((Object)object);
            } else if (string.equals((Object)"resortSDARSList")) {
                this.processResortSDARSList((Object)object);
            } else if (string.equals((Object)"SDARS#updateServiceStatus#Update")) {
                this.processSDARSupdateServiceStatusUpdate((Object)object);
            } else if (string.equals((Object)"SDARS#updateServiceStatus#Normal")) {
                this.processSDARSupdateServiceStatusNormal((Object)object);
            } else if (string.equals((Object)"SDARS#updateServiceStatus#SignalLost")) {
                this.processSDARSupdateServiceStatusSignalLost((Object)object);
            } else if (string.equals((Object)"SDARS#updateServiceStatus#NoAntenna")) {
                this.processSDARSupdateServiceStatusNoAntenna((Object)object);
            } else if (string.equals((Object)"SDARS#updateSubscription")) {
                this.processSDARSupdateSubscriptionUpdate((Object)object);
            } else if (string.equals((Object)"itemSelectedonDABCombi")) {
                return this.processDABitemSelectedonCombi((Object)object);
            } else if (string.equals((Object)"itemSelectedonSDARSCombi")) {
                return this.processSDARSitemSelectedonCombi((Object)object);
            } else if (string.equals((Object)"itemSelectedonPresetCombi")) {
                return this.processPresetitemSelectedonCombi((Object)object);
            } else if (string.equals((Object)"setTextToStationNameLabel")) {
                AbstractTuner.getModelPool().stationNameLabel.setText((String)((String)object));
            } else if (string.equals((Object)"fm_removeBlock(size-index)")) {
                {
                    String string2 = (String)object;
                    int n = string2.indexOf((int)45);
                    if (n == -1) {
                        return -3;
                    }
                    int n2 = Integer.parseInt((String)string2.substring((int)0, (int)n));
                    int n3 = Integer.parseInt((String)string2.substring((int)(n + 1)));
                    if (n2 > 0 && n3 >= 0) {
                        if (this.sim == null) {
                            this.sim = new StationListSimulation();
                        }
                        this.sim.removeBlock((int)n2, (int)n3);
                    } else {
                        return -3;
                    }
                }
            } else if (string.equals((Object)"fm_removeRow(index)")) {
                {
                    int n = Integer.parseInt((String)object);
                    if (n >= 0) {
                        if (this.sim == null) {
                            this.sim = new StationListSimulation();
                        }
                        this.sim.removeRow((int)n);
                    } else {
                        return -3;
                    }
                }
            } else if (string.equals((Object)"fm_scrollStationName(index)")) {
                {
                    int n = Integer.parseInt((String)object);
                    if (n >= 0) {
                        if (this.sim == null) {
                            this.sim = new StationListSimulation();
                        }
                        this.sim.scrollStationName((int)n);
                    } else {
                        return -3;
                    }
                }
            } else if (string.equals((Object)"fm_insertRow(index)")) {
                {
                    int n = Integer.parseInt((String)object);
                    if (n >= 0) {
                        if (this.sim == null) {
                            this.sim = new StationListSimulation();
                        }
                        this.sim.insertRow((int)n);
                    } else {
                        return -3;
                    }
                }
            } else if (string.equals((Object)"PG_setValue")) {
                int n = Integer.parseInt((String)object);
                AbstractTuner.getModelPool().funcDABInfoListProgressChoice.setValue((int)n);
            } else if (string.equals((Object)"PG_setStatus")) {
                int n = Integer.parseInt((String)object);
                AbstractTuner.getModelPool().funcDABInfoListProgressChoice.setStatus((int)n);
            } else if (string.equals((Object)"fm_insertBlock(size-index)")) {
                {
                    String string3 = (String)object;
                    int n = string3.indexOf((int)45);
                    if (n == -1) {
                        return -3;
                    }
                    int n4 = Integer.parseInt((String)string3.substring((int)0, (int)n));
                    int n5 = Integer.parseInt((String)string3.substring((int)(n + 1)));
                    if (n4 > 0 && n5 >= 0) {
                        if (this.sim == null) {
                            this.sim = new StationListSimulation();
                        }
                        this.sim.insertBlock((int)n4, (int)n5);
                    } else {
                        return -3;
                    }
                }
            } else if (string.equals((Object)"dabSimSetDABList")) {
                int n;
                if (this.dabSim == null) {
                    this.dabSim = new DABSim();
                }
                if ((n = Integer.parseInt((String)object)) == 1000) {
                    this.dabSim.startUpdate();
                    return 0;
                }
                if (n == 1001) {
                    this.dabSim.stopUpdate();
                    return 0;
                }
                if (n > 3) {
                    n = 3;
                }
                TunerProxyManager.getInstance().getDABTuner().updateEnsembleList(this.dabSim.getEnsembles((int)n), (int)1);
                TunerProxyManager.getInstance().getDABTuner().updateServiceList(this.dabSim.getServices((int)n), (int)1);
                TunerProxyManager.getInstance().getDABTuner().updateComponentList(this.dabSim.getComponents((int)n), (int)1);
            } else if (string.equals((Object)"dabSimStationTune")) {
                if (this.dabSim == null) {
                    this.dabSim = new DABSim();
                }
                int n = Integer.parseInt((String)object);
                ServiceInfo serviceInfo = this.dabSim.services[n];
                EnsembleInfo ensembleInfo = new EnsembleInfo();
                ensembleInfo.EnsID = serviceInfo.EnsID;
                ensembleInfo.EnsECC = serviceInfo.EnsECC;
                ensembleInfo.FullName = "";
                ensembleInfo.ShortName = "";
                TunerProxyManager.getInstance().getDABTuner().selectServiceStatus((int)1);
                TunerProxyManager.getInstance().getDABTuner().updateSelectedEnsemble((EnsembleInfo)ensembleInfo, (int)1);
                TunerProxyManager.getInstance().getDABTuner().updateSelectedService((ServiceInfo)serviceInfo, (int)1);
                TunerProxyManager.getInstance().getDABTuner().updateSelectedComponent((ComponentInfo)new ComponentInfo(), (int)1);
                TunerProxyManager.getInstance().getDABTuner().selectServiceStatus((int)3);
            } else if (string.equals((Object)"enableDAB")) {
                if (Boolean.valueOf((String)((String)object)).booleanValue()) {
                    TunerProxyManager.getInstance().getDABTuner().updateDetectedDevice((int)3, (int)1);
                } else {
                    TunerProxyManager.getInstance().getDABTuner().updateDetectedDevice((int)1, (int)1);
                }
            } else if (string.equals((Object)"switchTA")) {
                if (Boolean.valueOf((String)((String)object)).booleanValue()) {
                    AnnouncementHandler.getInstance().updateStatus((int)1, (int)1);
                } else {
                    AnnouncementHandler.getInstance().updateStatus((int)14, (int)1);
                }
            } else if (string.equals((Object)"switchPTY31")) {
                if (Boolean.valueOf((String)((String)object)).booleanValue()) {
                    AnnouncementHandler.getInstance().updateStatus((int)2, (int)1);
                } else {
                    AnnouncementHandler.getInstance().updateStatus((int)14, (int)1);
                }
            } else if (string.equals((Object)"updateWithRDS")) {
                Station station = new Station();
                station.waveband = 1;
                station.frequency = 101110L;
                station.name = "Test";
                station.scrollingPS = false;
                if (Boolean.valueOf((String)((String)object)).booleanValue()) {
                    station.rds = true;
                    station.pi = 5;
                } else {
                    station.rds = false;
                    station.pi = 0;
                }
                AMFMTuner.getInstance().updateSelectedStation((Station)station, (int)1);
            } else if (string.equals((Object)"SDARS#updateServiceList")) {
                return this.processSDARSupdateServiceList((Object)object);
            } else {
                return -10;
            }
        }
        catch (Exception exception) {
            AbstractTuner.logTunerMain.log((int)10000, (int)65717);
            exception.printStackTrace();
            return -1;
        }
        return 0;
    }

    public void cancelTimer(Timer timer) {
    }

    public void fireTimer(Timer timer) {
        if (timer.equals((Object)this.gciTimer)) {
            if (this.gci < 101) {
                this.processSDARSupdateServiceStatusUpdate((Object)Integer.toString((int)this.gci));
                ++this.gci;
            } else {
                this.gci = 0;
                this.gciTimer.cancel();
                this.processSDARSupdateServiceStatusNormal(null);
            }
        }
    }

    static class DABSim
    implements TimerListener {
        EnsembleInfo[] ensembles = new EnsembleInfo[3];
        ServiceInfo[] services = new ServiceInfo[12];
        ServiceInfo[] services0 = new ServiceInfo[5];
        ServiceInfo[] services1 = new ServiceInfo[3];
        ServiceInfo[] services2 = new ServiceInfo[4];
        private long updateIntervall = 5000L;
        private Timer updateTimer;
        int count = 1;
        ComponentInfo[] comp = new ComponentInfo[1];

        DABSim() {
            int n;
            for (n = 0; n < this.ensembles.length; ++n) {
                this.ensembles[n] = new EnsembleInfo();
                this.ensembles[n].EnsID = n + 100;
                this.ensembles[n].FullName = "Ens " + (n + 1);
                this.ensembles[n].ShortName = "Ens " + (n + 1);
            }
            for (n = 0; n < this.services.length; ++n) {
                this.services[n] = new ServiceInfo();
                this.services[n].SID = (long)(n + 1000);
                this.services[n].FullName = "Serv " + (n + 1);
                this.services[n].ShortName = "Serv " + (n + 1);
                this.services[n].PTYCodes = new byte[]{(byte)n};
            }
            this.comp[0] = new ComponentInfo();
            this.comp[0].EnsID = this.services[0].EnsID;
            this.comp[0].EnsID = (int)this.services[0].EnsECC;
            this.comp[0].SID = this.services[0].SID;
            this.comp[0].FullName = "Component 1";
            this.comp[0].ShortName = "Comp 1";
            this.services[0].EnsID = 100;
            this.services[1].EnsID = 100;
            this.services[2].EnsID = 100;
            this.services[3].EnsID = 100;
            this.services[4].EnsID = 100;
            this.services[5].EnsID = 101;
            this.services[6].EnsID = 101;
            this.services[7].EnsID = 101;
            this.services[8].EnsID = 102;
            this.services[9].EnsID = 102;
            this.services[10].EnsID = 102;
            this.services[11].EnsID = 102;
            this.services0[0] = this.services[0];
            this.services0[1] = this.services[1];
            this.services0[2] = this.services[2];
            this.services0[3] = this.services[3];
            this.services0[4] = this.services[4];
            this.services1[0] = this.services[5];
            this.services1[1] = this.services[6];
            this.services1[2] = this.services[7];
            this.services2[0] = this.services[8];
            this.services2[1] = this.services[9];
            this.services2[2] = this.services[10];
            this.services2[3] = this.services[11];
        }

        public void setUpdateIntervall(long l) {
            this.updateIntervall = l;
            if (this.updateTimer != null) {
                this.updateTimer.cancel();
                this.startUpdate();
            }
        }

        public void startUpdate() {
            this.count = 1;
            TunerProxyManager.getInstance().getDABTuner().updateEnsembleList(this.getEnsembles((int)this.count), (int)1);
            TunerProxyManager.getInstance().getDABTuner().updateServiceList(this.getServices((int)this.count), (int)1);
            TunerProxyManager.getInstance().getDABTuner().updateComponentList(this.getComponents((int)this.count), (int)1);
            this.updateTimer = new Timer((long)this.updateIntervall, (boolean)false, (TimerListener)this);
            this.updateTimer.start();
        }

        public void stopUpdate() {
            if (this.updateTimer != null) {
                this.updateTimer.cancel();
            }
        }

        public EnsembleInfo[] getEnsembles(int n) {
            EnsembleInfo[] ensembleInfoArray;
            if (n == 100 || n == 101) {
                ensembleInfoArray = new EnsembleInfo[]{new EnsembleInfo()};
                ensembleInfoArray[0].EnsID = 1111;
                ensembleInfoArray[0].EnsECC = 1;
                ensembleInfoArray[0].FullName = "Test 1";
            } else {
                if (n == 3) {
                    ensembleInfoArray = new EnsembleInfo[2];
                    ensembleInfoArray[0] = this.ensembles[0];
                    ensembleInfoArray[1] = this.ensembles[2];
                    return ensembleInfoArray;
                }
                ensembleInfoArray = new EnsembleInfo[n + 1];
                System.arraycopy((Object)this.ensembles, (int)0, (Object)ensembleInfoArray, (int)0, (int)(n + 1));
            }
            return ensembleInfoArray;
        }

        public ComponentInfo[] getComponents(int n) {
            if (n == 101) {
                return new ComponentInfo[]{new ComponentInfo()};
            }
            if (n == 100) {
                ComponentInfo[] componentInfoArray = new ComponentInfo[]{new ComponentInfo()};
                componentInfoArray[0].EnsID = 1111;
                componentInfoArray[0].EnsECC = 1;
                componentInfoArray[0].SID = 22L;
                componentInfoArray[0].SCIDI = 2;
                componentInfoArray[0].IsPrimaryService = false;
                componentInfoArray[0].FullName = "TestComp 1";
                return componentInfoArray;
            }
            return this.comp;
        }

        public ServiceInfo[] getServices(int n) {
            ServiceInfo[] serviceInfoArray;
            switch (n) {
                case 0: {
                    return this.services0;
                }
                case 1: {
                    serviceInfoArray = new ServiceInfo[8];
                    serviceInfoArray[0] = this.services0[0];
                    serviceInfoArray[1] = this.services0[1];
                    serviceInfoArray[2] = this.services0[2];
                    serviceInfoArray[3] = this.services0[3];
                    serviceInfoArray[4] = this.services0[4];
                    serviceInfoArray[5] = this.services1[0];
                    serviceInfoArray[6] = this.services1[1];
                    serviceInfoArray[7] = this.services1[2];
                    break;
                }
                case 2: {
                    serviceInfoArray = new ServiceInfo[12];
                    serviceInfoArray[0] = this.services0[0];
                    serviceInfoArray[1] = this.services0[1];
                    serviceInfoArray[2] = this.services0[2];
                    serviceInfoArray[3] = this.services0[3];
                    serviceInfoArray[4] = this.services0[4];
                    serviceInfoArray[5] = this.services1[0];
                    serviceInfoArray[6] = this.services1[1];
                    serviceInfoArray[7] = this.services1[2];
                    serviceInfoArray[8] = this.services2[0];
                    serviceInfoArray[9] = this.services2[1];
                    serviceInfoArray[10] = this.services2[2];
                    serviceInfoArray[11] = this.services2[3];
                    break;
                }
                case 3: {
                    serviceInfoArray = new ServiceInfo[9];
                    serviceInfoArray[0] = this.services0[0];
                    serviceInfoArray[1] = this.services0[1];
                    serviceInfoArray[2] = this.services0[2];
                    serviceInfoArray[3] = this.services0[3];
                    serviceInfoArray[4] = this.services0[4];
                    serviceInfoArray[5] = this.services2[0];
                    serviceInfoArray[6] = this.services2[1];
                    serviceInfoArray[7] = this.services2[2];
                    serviceInfoArray[8] = this.services2[3];
                    break;
                }
                case 100: 
                case 101: {
                    serviceInfoArray = new ServiceInfo[]{new ServiceInfo()};
                    serviceInfoArray[0].EnsID = 1111;
                    serviceInfoArray[0].EnsECC = 1;
                    serviceInfoArray[0].SID = 22L;
                    serviceInfoArray[0].FullName = "TestServ 1";
                    break;
                }
                default: {
                    serviceInfoArray = new ServiceInfo[0];
                }
            }
            return serviceInfoArray;
        }

        public void cancelTimer(Timer timer) {
        }

        public void fireTimer(Timer timer) {
            ++this.count;
            if (this.count > 3) {
                this.count = 1;
            }
            TunerProxyManager.getInstance().getDABTuner().updateEnsembleList(this.getEnsembles((int)this.count), (int)1);
            TunerProxyManager.getInstance().getDABTuner().updateServiceList(this.getServices((int)this.count), (int)1);
            TunerProxyManager.getInstance().getDABTuner().updateComponentList(this.getComponents((int)this.count), (int)1);
        }
    }

    static class StationListSimulation {
        private ListCell[] cells;
        private int stationCounter = 0;
        private int stationFreq = 10000;
        private int stationPi = 1;
        private short stationPty = 1;

        StationListSimulation() {
        }

        public void insertBlock(int n, int n2) {
            ListModelApp listModelApp = ((StationListHandler)AMFMTuner.getInstance().getGUIHandler().getStationListHandler()).getContentModel();
            int n3 = listModelApp.getSelected();
            if (n2 <= n3) {
                n3 += n;
            }
            listModelApp.beginTransaction();
            for (int i = 0; i < n; ++i) {
                this.cells = new ListCell[20];
                Station station = this.getUniqueStation();
                this.cells[5] = new TextListCell((String)station.name);
                this.cells[6] = new TextListCell((String)Utilities.kHzToMHz((long)station.frequency));
                this.cells[9] = new IntegerListCell((int)((int)station.frequency));
                this.cells[8] = new IntegerListCell((int)station.pi);
                this.cells[10] = new IntegerListCell((int)station.ptyCode);
                this.cells[7] = StationListHandler.recordSetCellFM;
                this.cells[12] = new ObjectListCell((Object)station);
                this.cells[11] = new IntegerListCell((int)0);
                this.cells[3] = StationListHandler.recordSetCellFM;
                this.cells[4] = StationListHandler.recordSetCellFM;
                this.cells[2] = new IntegerListCell((int)0);
                this.cells[1] = new IntegerListCell((int)0);
                this.cells[0] = new IntegerListCell((int)((StationListHandler)AMFMTuner.getInstance().getGUIHandler().getStationListHandler()).getRowId());
                listModelApp.insertRow((int)n2, this.cells);
            }
            listModelApp.setSelected((int)n3);
            listModelApp.endTransaction();
            ((GUIHandlerAMFM)AMFMTuner.getInstance().getGUIHandler()).flushModelGroup();
        }

        public void insertRow(int n) {
            ListModelApp listModelApp = ((StationListHandler)AMFMTuner.getInstance().getGUIHandler().getStationListHandler()).getContentModel();
            int n2 = listModelApp.getSelected();
            if (n <= n2) {
                ++n2;
            }
            this.cells = new ListCell[20];
            Station station = this.getUniqueStation();
            this.cells[5] = new TextListCell((String)station.name);
            this.cells[6] = new TextListCell((String)Utilities.kHzToMHz((long)station.frequency));
            this.cells[9] = new IntegerListCell((int)((int)station.frequency));
            this.cells[8] = new IntegerListCell((int)station.pi);
            this.cells[10] = new IntegerListCell((int)station.ptyCode);
            this.cells[7] = StationListHandler.recordSetCellFM;
            this.cells[12] = new ObjectListCell((Object)station);
            this.cells[11] = new IntegerListCell((int)0);
            this.cells[3] = StationListHandler.recordSetCellFM;
            this.cells[4] = StationListHandler.recordSetCellFM;
            this.cells[2] = new IntegerListCell((int)0);
            this.cells[1] = new IntegerListCell((int)0);
            this.cells[0] = new IntegerListCell((int)((StationListHandler)AMFMTuner.getInstance().getGUIHandler().getStationListHandler()).getRowId());
            listModelApp.beginTransaction();
            listModelApp.insertRow((int)n, this.cells);
            listModelApp.setSelected((int)n2);
            listModelApp.endTransaction();
            ((GUIHandlerAMFM)AMFMTuner.getInstance().getGUIHandler()).flushModelGroup();
        }

        public void removeBlock(int n, int n2) {
            ListModelApp listModelApp = ((StationListHandler)AMFMTuner.getInstance().getGUIHandler().getStationListHandler()).getContentModel();
            int n3 = listModelApp.getLength();
            int n4 = listModelApp.getSelected();
            if (n4 > n2 + n) {
                n4 -= n;
            } else if (n4 >= n2 && n4 <= n2 + n) {
                n4 = -1;
            }
            if (n2 + n > n3) {
                n = n3 - n2;
            }
            listModelApp.beginTransaction();
            for (int i = n2 + n; i > n2; --i) {
                listModelApp.removeRow((int)n2);
            }
            listModelApp.setSelected((int)n4);
            listModelApp.endTransaction();
            ((GUIHandlerAMFM)AMFMTuner.getInstance().getGUIHandler()).flushModelGroup();
        }

        public void removeRow(int n) {
            ListModelApp listModelApp = ((StationListHandler)AMFMTuner.getInstance().getGUIHandler().getStationListHandler()).getContentModel();
            int n2 = listModelApp.getSelected();
            if (n2 > n) {
                --n2;
            } else if (n2 == n) {
                n2 = -1;
            }
            listModelApp.beginTransaction();
            listModelApp.removeRow((int)n);
            listModelApp.setSelected((int)n2);
            listModelApp.endTransaction();
            ((GUIHandlerAMFM)AMFMTuner.getInstance().getGUIHandler()).flushModelGroup();
        }

        public void scrollStationName(int n) {
            ListCell[] listCellArray = new ListCell[20];
            AbstractTuner.getModelPool().fmStationBufferedFolderList.getRow((int)n, listCellArray);
            String string = ((TextListCell)listCellArray[5]).getText();
            String string2 = string.substring((int)0, (int)1);
            String string3 = string.substring((int)1);
            string = string3 + string2;
            Station station = (Station)((ObjectListCell)listCellArray[12]).value;
            station.scrollingPS = true;
            station.name = string;
            AMFMTuner.getInstance().updateSelectedStation((Station)station, (int)1);
        }

        public void handleHK(boolean bl) {
            ListModelApp listModelApp = ((StationListHandler)AMFMTuner.getInstance().getGUIHandler().getStationListHandler()).getContentModel();
            int n = listModelApp.getSelected();
            int n2 = -1;
            if (bl) {
                if (n == listModelApp.getLength() - 1) {
                    n2 = 0;
                }
                else {
                    n2 = ++n;
                }
            }
            else if (n == 0) {
                n2 = listModelApp.getLength() - 1;
            }
            else {
                n2 = --n;
            }
            listModelApp.beginTransaction();
            listModelApp.setSelected((int)n2);
            listModelApp.addHint((int)1);
            listModelApp.endTransaction();
            ((GUIHandlerAMFM)AMFMTuner.getInstance().getGUIHandler()).flushModelGroup();
            listModelApp.resetHints();
        }

        private Station getUniqueStation() {
            Station station = new Station();
            station.frequency = (long)this.stationFreq;
            this.stationFreq = this.stationFreq + 1000;
            station.name = "Station " + this.stationCounter++;
            station.pi = this.stationPi++;
            station.ptyCode = this.stationPty++;
            if (this.stationPty == 30) {
                this.stationPty = 0;
            }
            return station;
        }
    }
}

