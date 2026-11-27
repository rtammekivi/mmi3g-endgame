// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.tuner.app.sdars;

import org.dsi.ifc.sdarstuner.ServiceStatus2;
import org.dsi.ifc.sdarstuner.SignalQuality;
import de.audi.atip.sysapp.SysApp;
import de.audi.tghu.tuner.app.MemoryListToolTipHandler;
import de.audi.atip.hmi.modelaccess.TooltipModelApp;
import de.audi.atip.hmi.modelaccess.ListModelApp;
import de.audi.atip.base.Framework;
import org.dsi.ifc.sdarstuner.CategoryInfo;
import de.audi.atip.hmi.modelaccess.ChoiceModelApp;
import de.audi.atip.hmi.model.ObjectListCell;
import de.audi.tghu.tuner.app.TunerObjectContainer;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.tghu.tuner.app.TunerConfiguration;
import de.audi.atip.hmi.model.ListRow;
import java.util.ArrayList;
import org.dsi.ifc.sdarstuner.ServiceStatus;
import org.dsi.ifc.base.DSIBase;
import de.audi.tghu.tuner.ifc.ITunerGUIHandler;
import org.dsi.ifc.sdarstuner.RadioText;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import de.audi.tghu.tuner.app.TunerStatus;
import de.audi.tghu.tuner.app.TunerAudioMgmt;
import de.audi.atip.hmi.modelaccess.LabelModelApp;
import de.audi.tghu.tuner.app.Utilities;
import de.audi.tghu.tuner.app.AppTuner;
import org.dsi.ifc.sdarstuner.StationInfo;
import de.audi.atip.log.LogChannel;
import org.dsi.ifc.sdarstuner.ServiceStatus3;
import de.audi.atip.util.SimpleIntObjectMap;
import de.audi.atip.timer.Timer;
import org.dsi.ifc.sdarstuner.DSISDARSTuner;
import de.audi.atip.timer.TimerListener;
import org.dsi.ifc.sdarstuner.DSISDARSTunerListener;
import de.audi.tghu.tuner.ifc.ISDARSTuner;
import de.audi.tghu.tuner.app.AbstractTuner;
import de.audi.tghu.tuner.app.sdars.GUIHandlerSDARS;
import de.audi.tghu.tuner.app.sdars.SDARSAdvisoryHandler;
import de.audi.tghu.tuner.app.sdars.SDARSSetupHandler;

public class SDARSTuner extends AbstractTuner implements ISDARSTuner, DSISDARSTunerListener, TimerListener
{
    private static final int SIRIUS_DEFAULT_CHANNEL = 0;
    private static final int INDEX_DEFAULT_CHANNEL = 0;
    private static final int INDEX_NULL_CHANNEL = 1;
    private static DSISDARSTuner sdarsTuner;
    private static SDARSTuner instance;
    private static GUIHandlerSDARS guiHandler;
    private static boolean sdarsDetected;
    private static Timer radioTextTimer;
    private static Timer subscriptionUpdateTimer;
    private static Timer pdtResetTimer;
    private static SimpleIntObjectMap pdtBuffer;
    private static ServiceStatus3 currentStatus;
    private SDARSAdvisoryHandler advisoryHandler;
    private int subscriptionUpdatePopupValue;
    public boolean selectRunning;
    private boolean gciUpdateRunning;
    private boolean subscriptionUpdateRunning;
    private boolean activeStationInvalid;
    private boolean antennaNotConnected;
    private boolean firstToolTipSet;
    public LogChannel logRadioText;
    private LogChannel logQuality;
    public boolean tunerDeactivated;
    private int loadedTunerActivationState;
    public int advisoryAfterBandList;
    SDARSSetupHandler setup;
    public StationInfo[] currentStationList;
    StationInfo[] receivedStationList;
    public boolean evaluateAntennaState;
    static LogChannel logTunerSDARsDSI;
    public static StationInfo activeStation;
    public StationInfo tmpStation;
    public StationInfo bufferedStation;
    private short[] attributes;
    
    private SDARSTuner(final int n) {
        this.selectRunning = false;
        this.gciUpdateRunning = true;
        this.subscriptionUpdateRunning = false;
        this.activeStationInvalid = false;
        this.antennaNotConnected = false;
        this.firstToolTipSet = false;
        this.tunerDeactivated = false;
        this.loadedTunerActivationState = 0;
        this.advisoryAfterBandList = -1;
        this.evaluateAntennaState = true;
        this.tmpStation = null;
        this.bufferedStation = null;
        this.attributes = new short[] { 6, 10, 2, 8, 11, 1, 9, 12, 3, 7 };
        SDARSTuner.instance = this;
        AppTuner.getInstance();
        if (System.getProperty("SDARSAntennaStateEvaluationDisabled") != null) {
            this.evaluateAntennaState = false;
        }
        this.loadedTunerActivationState = AbstractTuner.getStorage().loadSDARSActivationState();
        this.advisoryHandler = new SDARSAdvisoryHandler();
        SDARSTuner.currentStatus = new ServiceStatus3();
        SDARSTuner.currentStatus.Subsription = 2;
        SDARSTuner.currentStatus.ListUpdateStatus = 2;
        SDARSTuner.currentStatus.AntennaStatus = 2;
        SDARSTuner.currentStatus.AudioStatus = 2;
        SDARSTuner.currentStatus.DataSubsription = 2;
        SDARSTuner.currentStatus.DataUpdateStatus = 2;
        SDARSTuner.logTunerSDARsDSI = Utilities.getLogChannel("App.Tuner.SDARS.DSI");
        this.logRadioText = Utilities.getLogChannel("App.Tuner.SDARS.RadioText");
        this.logQuality = Utilities.getLogChannel("App.Tuner.SDARS.Quality");
        this.setup = new SDARSSetupHandler();
        SDARSTuner.guiHandler = new GUIHandlerSDARS(this);
        this.setup.setSetupArray(AbstractTuner.getStorage().loadSDARSetup());
        Utilities.getSysApp().getModelBank().tunerSdarsFunctionWheelChoice.forceUpdate(true);
        AbstractTuner.getMemoryTTH().initSDARSPart(this);
    }
    
    public static synchronized SDARSTuner getInstance() {
        if (SDARSTuner.instance == null) {
            SDARSTuner.instance = new SDARSTuner(0);
        }
        return SDARSTuner.instance;
    }
    
    public void sdarsSelected() {
        if (SDARSTuner.activeStation != null) {
            AbstractTuner.getModelPool().sdarsStationNameLabel.setText(SDARSTuner.activeStation.getFullLabel());
            AbstractTuner.getModelPool().combiStationNameLabel.setText(SDARSTuner.activeStation.getFullLabel());
        }
        ((LabelModelApp)this.getModel(10169)).setText("");
        AbstractTuner.getModelPool().moveCursorReplacementChoice.setValue(7);
        AbstractTuner.getMemoryState().unblockList();
        AbstractTuner.getMemoryState().highlightInMemoryList(SDARSTuner.activeStation, true);
        final TunerAudioMgmt instance = TunerAudioMgmt.getInstance();
        instance.requestAudioChannel(28);
        instance.demute();
        if (TunerStatus.scanModeIsActive) {
            AbstractTuner.getModelPool().scanModeLabel.setText(" Scan");
        }
        SDARSTuner.guiHandler.flushModelGroup();
        if (this.tunerDeactivated) {
            Utilities.getSysApp().getModelBank().tunerSdarsFunctionWheelChoice.setValue(1);
        }
    }
    
    public void setNotification(final short[] array) {
        try {
            SDARSTuner.sdarsTuner.setNotification(array, this);
        }
        catch (final DSIFatalException ex) {
            SDARSTuner.logTunerSDARsDSI.log(1000, "DSIFatalException occured!", ex);
        }
        catch (final DSINonFatalException ex2) {
            SDARSTuner.logTunerSDARsDSI.log(1000, "DSINonFatalException occured!", ex2);
        }
    }
    
    public void clearNotification(final short[] array) {
        try {
            SDARSTuner.sdarsTuner.setNotification(array, this);
        }
        catch (final DSIFatalException ex) {
            SDARSTuner.logTunerSDARsDSI.log(1000, "DSIFatalException occured!", ex);
        }
        catch (final DSINonFatalException ex2) {
            SDARSTuner.logTunerSDARsDSI.log(1000, "DSINonFatalException occured!", ex2);
        }
    }
    
    public void clearPDTBuffer() {
        SDARSTuner.pdtBuffer = new SimpleIntObjectMap(256);
    }
    
    public RadioText getPDTforStation(final int n) {
        this.logRadioText.log(1000000, 65942, n);
        final RadioText radioText = (RadioText)SDARSTuner.pdtBuffer.get(n);
        this.logRadioText.log(1000000, 65943, radioText);
        return radioText;
    }
    
    public void init() {
        SDARSTuner.activeStation = AbstractTuner.getStorage().loadLastSDARSStation();
        if (SDARSTuner.activeStation != null) {
            if (SDARSTuner.activeStation.StationNumber != 0) {
                this.selectStation(4, SDARSTuner.activeStation.SID);
            }
            this.currentStationList = new StationInfo[] { SDARSTuner.activeStation };
            this.receivedStationList = null;
        }
        try {
            if (this.loadedTunerActivationState == 0) {
                synchronized (this.currentStationList) {
                    if (this.currentStationList != null) {
                        SDARSTuner.logTunerSDARsDSI.log(1000000, "Loaded Activation state is FALSE, deaktivating tuner");
                        this.deactivateTuner(this.currentStationList);
                    }
                }
            }
        }
        catch (final NullPointerException ex) {
            SDARSTuner.logTunerSDARsDSI.log(1000000, "Catched NPE on deacivate  tuner, setting notifications anyway");
        }
        this.setNotification(this.attributes);
    }
    
    public void deinit() {
        this.clearNotification(this.attributes);
    }
    
    public boolean getDsiState() {
        return SDARSTuner.sdarsTuner == null ? false : true;
    }
    
    public ITunerGUIHandler getGUIHandler() {
        if (SDARSTuner.guiHandler == null) {
            SDARSTuner.guiHandler = new GUIHandlerSDARS(this);
        }
        return SDARSTuner.guiHandler;
    }
    
    public void setDeviceService(final DSIBase dsiBase) {
        if (dsiBase != null) {
            SDARSTuner.sdarsTuner = (DSISDARSTuner)dsiBase;
        }
        else {
            SDARSTuner.sdarsTuner = null;
        }
    }
    
    public void seekStep(final int n, final int n2) {
    }
    
    public void seekStation(final int n) {
        try {
            SDARSTuner.sdarsTuner.selectStation(n, (short)0);
        }
        catch (final DSINonFatalException ex) {
            SDARSTuner.logTunerSDARsDSI.log(1000, "DSINonFatalException occured!", ex);
        }
        catch (final DSIFatalException ex2) {
            SDARSTuner.logTunerSDARsDSI.log(1000, "DSIFatalException occured!", ex2);
        }
        TunerAudioMgmt.getInstance().demute();
    }
    
    public void tune(final Object o) {
    }
    
    public int getType() {
        return 3;
    }
    
    public void resetToDefaultSettings() {
        AbstractTuner.logTunerMain.log(1000000, "SDARS Tuner, reset to default settings called");
        try {
            SDARSTuner.sdarsTuner.reset(1);
            SDARSTuner.sdarsTuner.reset(2);
        }
        catch (final DSIFatalException ex) {
            SDARSTuner.logTunerSDARsDSI.log(1000000, 65793, ex);
        }
        catch (final DSINonFatalException ex2) {
            SDARSTuner.logTunerSDARsDSI.log(1000000, 65793, ex2);
        }
        this.selectStation(4, 0);
        SDARSTuner.pdtBuffer = new SimpleIntObjectMap(256);
        SDARSTuner.guiHandler.clearToolTip();
        GUIHandlerSDARS.stationListHandler.activateCatFilter(false);
        this.setup.enableStationInfoToolTip();
        SDARSTuner.guiHandler.itemSelected(10142, 0, 0);
    }
    
    public void updateServiceProvider(final int n, final int n2) {
        if (n2 == 1) {
            SDARSTuner.logTunerSDARsDSI.log(10000000, 65944, n);
        }
        else {
            SDARSTuner.logTunerSDARsDSI.log(1000000, 65945);
        }
    }
    
    public void updateServiceStatus(final ServiceStatus serviceStatus, final int n) {
    }
    
    private boolean isGivenStationContainedInList(final StationInfo stationInfo) {
        boolean b = false;
        if (this.receivedStationList != null) {
            for (int i = 0; i < this.receivedStationList.length; ++i) {
                if (this.receivedStationList[i].SID == stationInfo.SID) {
                    b = true;
                    break;
                }
            }
        }
        else {
            b = true;
        }
        return b;
    }
    
    public void updateSelectedStation(final StationInfo stationInfo, final int n) {
        if (n == 1) {
            SDARSTuner.logTunerSDARsDSI.log(10000000, 65947, stationInfo.toString());
            if (this.selectRunning) {
                this.bufferedStation = stationInfo;
                return;
            }
            if (stationInfo.Subsription == 1 || !this.isGivenStationContainedInList(stationInfo) || (stationInfo.SID == 255 && stationInfo.StationNumber == 255)) {
                if (!this.subscriptionUpdateRunning || !this.gciUpdateRunning) {
                    this.activeStationInvalid = true;
                }
                else {
                    this.activeStationInvalid = false;
                }
                SDARSTuner.logTunerSDARsDSI.log(1000000, 65948);
                this.selectStation(4, 0);
                SDARSTuner.guiHandler.clearToolTip();
                return;
            }
            int selected = SDARSTuner.guiHandler.getSdarsListHandler().getIndexByIntValue(10081, 4, stationInfo.SID);
            SDARSTuner.activeStation = stationInfo;
            if (this.tmpStation != null && stationInfo.SID != this.tmpStation.SID) {
                final ArrayList list = new ArrayList();
                for (int i = 0; i < this.currentStationList.length; ++i) {
                    if (this.currentStationList[i].SID != this.tmpStation.SID) {
                        list.add(this.currentStationList[i]);
                    }
                }
                this.currentStationList = (StationInfo[])(Object)list.toArray(new StationInfo[0]);
                SDARSTuner.guiHandler.getSdarsListHandler().setSdarsStationList(this.currentStationList, false);
                this.tmpStation = null;
                selected = SDARSTuner.guiHandler.getSdarsListHandler().getIndexByIntValue(10081, 4, stationInfo.SID);
            }
            if (selected == -1) {
                final ArrayList list2 = new ArrayList();
                for (int j = 0; j < this.currentStationList.length; ++j) {
                    if (this.tmpStation != null) {
                        if (this.currentStationList[j].SID != this.tmpStation.SID) {
                            list2.add(this.currentStationList[j]);
                        }
                    }
                    else {
                        list2.add(this.currentStationList[j]);
                    }
                }
                list2.add(stationInfo);
                this.currentStationList = (StationInfo[])(Object)list2.toArray(new StationInfo[0]);
                SDARSTuner.guiHandler.getSdarsListHandler().setSdarsStationList(this.currentStationList, false);
                selected = SDARSTuner.guiHandler.getSdarsListHandler().getIndexByIntValue(10081, 4, stationInfo.SID);
            }
            AbstractTuner.getModelPool().sdarsStationList.setSelected(selected);
            selected = SDARSTuner.guiHandler.getSdarsListHandler().getIndexByIntValue(10017, 4, stationInfo.SID);
            AbstractTuner.getModelPool().combiSDARSStationList.setSelected(selected);
            AbstractTuner.getModelPool().sdarsStationNameLabel.setText(stationInfo.FullLabel);
            AbstractTuner.getModelPool().sdarsChannelLabel.setText(Utilities.getFormatedStationNumber(stationInfo.StationNumber));
            AbstractTuner.getModelPool().sdarsCategoryNameLabel.setText(GUIHandlerSDARS.stationListHandler.getCategoryName(stationInfo.CategoryNumber, false));
            if (AbstractTuner.getModelPool().bandChoice.getValue() == 7) {
                AbstractTuner.getModelPool().combiStationNameLabel.setText(stationInfo.FullLabel);
            }
            if (AbstractTuner.getModelPool().bandChoice.getValue() == 7) {
                AbstractTuner.getMemoryState().highlightInMemoryList(stationInfo, false);
            }
            if (stationInfo.SID != SDARSTuner.activeStation.SID) {
                final RadioText pdTforStation = this.getPDTforStation(stationInfo.StationNumber);
                ListRow[] generateToolTipContent;
                if (pdTforStation == null) {
                    this.restartRadioTextTimer();
                    AbstractTuner.getModelPool().funcSDARSTextChoice.setValue(-2);
                    AbstractTuner.getModelPool().funcSDARSTextChoice.setStatus(0);
                    AbstractTuner.getModelPool().funcSDARSInfoTextLabel.setText("");
                    SDARSTuner.guiHandler.clearToolTip();
                }
                else {
                    generateToolTipContent = SDARSTuner.guiHandler.generateToolTipContent(pdTforStation, stationInfo.FullLabel);
                    SDARSTuner.guiHandler.currentToolTipData = generateToolTipContent;
                    if (AbstractTuner.getModelPool().bandChoice.getValue() == 7) {
                        SDARSTuner.guiHandler.activeTooltipStationNumber = pdTforStation.StationNumber;
                        AbstractTuner.getModelPool().sdarsStationList.addHint(4);
                        AbstractTuner.getModelPool().memoryList.addHint(4);
                        AbstractTuner.getModelPool().sdarsStationTooltip.setData(generateToolTipContent);
                        AbstractTuner.getModelPool().sdarsStationTooltip.setStatus(1);
                    }
                }
            }
            SDARSTuner.guiHandler.flushModelGroup();
            AbstractTuner.getStorage().storeLastSDARSService(stationInfo);
        }
        else {
            SDARSTuner.logTunerSDARsDSI.log(1000000, 65949);
        }
    }
    
    private void restartRadioTextTimer() {
        if (SDARSTuner.radioTextTimer == null) {
            SDARSTuner.radioTextTimer = new Timer(TunerConfiguration.getTimeIntervallRadioTextTimer(), true, this);
        }
        SDARSTuner.radioTextTimer.restart();
    }
    
    void startSubscriptionUpdateTimer(final int subscriptionUpdatePopupValue) {
        this.subscriptionUpdatePopupValue = subscriptionUpdatePopupValue;
        if (SDARSTuner.subscriptionUpdateTimer == null) {
            SDARSTuner.subscriptionUpdateTimer = new Timer(3000L, true, this);
        }
        SDARSTuner.subscriptionUpdateTimer.restart();
    }
    
    private void removeSIDFromArray(final int[] array, final int n) {
        if (array != null && array.length != 0) {
            for (int i = 0; i < array.length; ++i) {
                if (array[i] == n) {
                    array[i] = -1;
                    SDARSTuner.logTunerSDARsDSI.log(100000000, 65950, n);
                    break;
                }
            }
        }
    }
    
    private void startPDTResetTimer() {
        if (SDARSTuner.pdtResetTimer == null) {
            SDARSTuner.pdtResetTimer = new Timer("PDTResetTimer", 5, AbstractTuner.logTunerTimer, this, 60000L, true);
        }
        SDARSTuner.pdtResetTimer.restart();
    }
    
    private void cancelPDTResetTimer() {
        if (SDARSTuner.pdtResetTimer != null) {
            SDARSTuner.pdtResetTimer.cancel();
        }
    }
    
    private int removeSIDsFromMemoryList(final int[] array) {
        int n = 0;
        if (array != null && array.length != 0) {
            for (int i = 0; i < array.length; ++i) {
                if (array[i] != -1) {
                    SDARSTuner.logTunerSDARsDSI.log(1000000, 65951, array[i]);
                    AbstractTuner.getMemoryState().deleteServiceBySID(array[i]);
                    ++n;
                }
            }
        }
        return n;
    }
    
    private int synchronizeStation(final StationInfo stationInfo) {
        boolean b = false;
        AbstractTuner.logTunerMain.log(100000000, "SDARS: synchronize station: %1", stationInfo);
        int i = 0;
        while (i < AbstractTuner.getModelPool().memoryList.getLength()) {
            final ListCell[] array = new ListCell[16];
            AbstractTuner.getModelPool().memoryList.getRow(i, array);
            if (((IntegerListCell)array[1]).getValue() == 7 && ((IntegerListCell)array[4]).getValue() == stationInfo.SID) {
                final String formatedStationNumber = Utilities.getFormatedStationNumber(stationInfo.StationNumber);
                final int b2 = stationInfo.Subsription == 2 ? 1 : 0;
                if (!stationInfo.ShortLabel.equals(((TextListCell)array[0]).getText())) {
                    b = true;
                }
                else if (stationInfo.StationNumber != ((IntegerListCell)array[5]).getValue()) {
                    b = true;
                }
                else if (!formatedStationNumber.equals(((TextListCell)array[9]).getText())) {
                    b = true;
                }
                else if (b2 != ((IntegerListCell)array[11]).getValue()) {
                    b = true;
                }
                if (array[7] != null) {
                    StationInfo sdarsService = ((TunerObjectContainer)((ObjectListCell)array[7]).value).getSDARSService();
                    sdarsService.CategoryNumber = stationInfo.CategoryNumber;
                }
                if (b) {
                    final TunerObjectContainer tunerObjectContainer = new TunerObjectContainer(5, stationInfo, 0, 0);
                    array[0] = new TextListCell(stationInfo.ShortLabel);
                    array[5] = new IntegerListCell(stationInfo.StationNumber);
                    array[9] = new TextListCell(formatedStationNumber);
                    array[11] = new IntegerListCell(b2);
                    array[7] = new ObjectListCell(tunerObjectContainer);
                    AbstractTuner.getModelPool().memoryList.setRow(i, array);
                    return 1;
                }
                return 0;
            }
            else {
                ++i;
            }
        }
        return 0;
    }
    
    private boolean hasStationListSubscribedStations(final StationInfo[] array) {
        boolean b = false;
        if (array.length != 0) {
            for (int i = 0; i < array.length; ++i) {
                if (array[i].StationNumber == 0) {
                    continue;
                }
                if (array[i].SID == 255) {
                    continue;
                }
                if (array[i].Subsription == 2) {
                    b = true;
                    break;
                }
            }
        }
        return b;
    }
    
    private StationInfo[] getDefaultChannelList(final StationInfo[] array) {
        boolean b = false;
        boolean b2 = false;
        final StationInfo[] array2 = new StationInfo[2];
        if (array != null) {
            for (int i = 0; i < array.length; ++i) {
                if (array[i].SID == 0) {
                    array2[0] = array[i];
                    b2 = true;
                }
                else if (array[i].StationNumber == 0) {
                    array2[1] = array[i];
                    b = true;
                }
                if (b && b2) {
                    break;
                }
            }
        }
        if (!b2) {
            array2[1] = new StationInfo();
            array2[1].SID = 0;
            array2[1].StationNumber = 184;
            array2[1].CategoryNumber = 20;
            array2[1].FullLabel = "Weather";
            array2[1].ShortLabel = array2[1].FullLabel;
            array2[1].Subsription = 1;
        }
        if (!b) {
            array2[0] = new StationInfo();
            array2[0].SID = 255;
            array2[0].StationNumber = 0;
            array2[0].CategoryNumber = 255;
            array2[0].FullLabel = "SiriusID";
            array2[0].ShortLabel = array2[0].FullLabel;
            array2[0].Subsription = 1;
        }
        return array2;
    }
    
    public void activateTuner() {
        this.tunerDeactivated = false;
        Utilities.getSysApp().getModelBank().tunerSdarsFunctionWheelChoice.setValue(0);
        if (!this.gciUpdateRunning && !this.subscriptionUpdateRunning && SDARSTuner.guiHandler.sdarsReady) {
            this.getAdvisoryHandler().requestAdvisory(0);
        }
        AbstractTuner.getStorage().storeSDARSActivationState(1);
        SDARSTuner.logTunerSDARsDSI.log(10000000, "Tuner is activated");
    }
    
    public void deactivateTuner(StationInfo[] stationInfoArray) {
        stationInfoArray = this.getDefaultChannelList(stationInfoArray);
        this.tunerDeactivated = true;
        if (AbstractTuner.getBandState().getActiveTuner() == 7) {
            Utilities.getSysApp().getModelBank().tunerSdarsFunctionWheelChoice.setValue(1);
        }
        this.bufferedStation = stationInfoArray[0];
        this.selectStation(stationInfoArray[0]);
        this.advisoryHandler.requestAdvisory(2);
        int[] nArray = AbstractTuner.getMemoryState().getStoredSiriusSID();
        int n = 0;
        n += this.removeSIDsFromMemoryList(nArray);
        if (n > 0) {
            AbstractTuner.getStorage().storeList(10064);
        }
        GUIHandlerSDARS.stationListHandler.clearCatFilterList();
        AbstractTuner.getModelPool().tunSetupSDARCategoryList.clear();
        AbstractTuner.getStorage().storeSDARSActivationState(0);
        logTunerSDARsDSI.log(1000000, "Tuner is deactivated");
    }
    
    public void updateStationList(final StationInfo[] array, final int n) {
        if (n == 1) {
            SDARSTuner.logTunerSDARsDSI.log(10000000, 65952);
            final int[] storedSiriusSID = AbstractTuner.getMemoryState().getStoredSiriusSID();
            if (!this.hasStationListSubscribedStations(array)) {
                this.deactivateTuner(array);
                return;
            }
            if (this.tunerDeactivated) {
                this.activateTuner();
            }
            GUIHandlerSDARS.stationListHandler.chNumNameMap = new SimpleIntObjectMap(array.length);
            int n2 = 0;
            for (int i = 0; i < array.length; ++i) {
                if (array[i].FullLabel == null) {
                    final String string = "Station" + array[i].StationNumber;
                    array[i].FullLabel = string;
                    array[i].ShortLabel = string;
                }
                if (array[i].StationNumber == 0) {
                    AbstractTuner.getModelPool().sdarsChannelNullLabel.setText(array[i].FullLabel);
                }
                else {
                    GUIHandlerSDARS.stationListHandler.chNumNameMap.add(array[i].StationNumber, array[i]);
                }
                SDARSTuner.logTunerSDARsDSI.log(100000000, array[i].toString());
                if (array.length > 1 || this.tunerDeactivated) {
                    this.removeSIDFromArray(storedSiriusSID, array[i].SID);
                    n2 += this.synchronizeStation(array[i]);
                }
            }
            this.currentStationList = array;
            this.receivedStationList = array;
            SDARSTuner.guiHandler.getSdarsListHandler().setSdarsStationList(array, true);
            final CategoryInfo[] currentCategoryList = SDARSTuner.guiHandler.getSdarsListHandler().currentCategoryList;
            if (currentCategoryList != null) {
                SDARSTuner.guiHandler.getSdarsListHandler().paintCategoryList(currentCategoryList, array);
            }
            if (AbstractTuner.getBandState().getActiveTuner() == 7) {
                AbstractTuner.getMemoryState().highlightInMemoryList(SDARSTuner.activeStation, true);
            }
            if (array.length > 1 || this.tunerDeactivated) {
                n2 += this.removeSIDsFromMemoryList(storedSiriusSID);
            }
            if (n2 > 0) {
                AbstractTuner.getStorage().storeList(10064);
            }
            ((ChoiceModelApp)AbstractTuner.getModelPool().getModel(10078)).setValue(1);
        }
        else {
            SDARSTuner.logTunerSDARsDSI.log(1000000, 65953);
        }
    }
    
    public void updateCategoryList(final CategoryInfo[] sdarsCategoryList, final int n) {
        if (n == 1) {
            SDARSTuner.logTunerSDARsDSI.log(10000000, 65954);
            for (int i = 0; i < sdarsCategoryList.length; ++i) {
                SDARSTuner.logTunerSDARsDSI.log(100000000, sdarsCategoryList[i].toString());
            }
            SDARSTuner.guiHandler.getSdarsListHandler().setSdarsCategoryList(sdarsCategoryList);
        }
        else {
            SDARSTuner.logTunerSDARsDSI.log(1000000, 65955);
        }
    }
    
    public void updateRadioText(final RadioText radioText, final int n) {
        if (n == 1) {
            if (Framework.isWindows() && radioText.StationNumber == 255) {
                if (this.firstToolTipSet) {
                    radioText.StationNumber = 128;
                }
                else {
                    radioText.StationNumber = 129;
                    this.firstToolTipSet = true;
                }
            }
            this.logRadioText.log(10000000, 65956);
            this.logRadioText.log(100000000, radioText.toString());
            if (radioText.Composer.equals("") && radioText.LongArtistName.equals("") && radioText.LongProgramTitle.equals("")) {
                this.logRadioText.log(10000000, "RadioText does not contain vaild information, ignoring");
                SDARSTuner.pdtBuffer.remove(radioText.StationNumber);
                return;
            }
            if (radioText.StationNumber == SDARSTuner.activeStation.StationNumber) {
                final StringBuffer sb = new StringBuffer();
                sb.append(radioText.LongArtistName);
                sb.append("\n");
                sb.append(radioText.LongProgramTitle);
                sb.append("\n");
                sb.append(radioText.Composer);
                AbstractTuner.getModelPool().funcSDARSInfoTextLabel.setText(sb.toString());
                AbstractTuner.getModelPool().funcSDARSTextChoice.setValue(1);
                AbstractTuner.getModelPool().funcSDARSTextChoice.setStatus(1);
            }
            final MemoryListToolTipHandler memoryTTH = AbstractTuner.getMemoryTTH();
            if (memoryTTH.getActiveTooltipStationNumber() == radioText.StationNumber && !TunerStatus.sdarsTooltipDisabled && !this.tunerDeactivated) {
                final ListRow[] generateToolTipContent = SDARSTuner.guiHandler.generateToolTipContent(radioText, SDARSTuner.activeStation.FullLabel);
                memoryTTH.setCurrentToolTipData(generateToolTipContent);
                ((ListModelApp)this.getModel(10064)).addHint(4);
                ((TooltipModelApp)this.getModel(10172)).setData(generateToolTipContent);
                ((TooltipModelApp)this.getModel(10172)).setStatus(1);
            }
            if (!this.selectRunning && !GUIHandlerSDARS.stationListHandler.linkingActive && (SDARSTuner.guiHandler.activeTooltipStationNumber == radioText.StationNumber || (SDARSTuner.guiHandler.checkCursorsForTooltip() && radioText.StationNumber == SDARSTuner.activeStation.StationNumber)) && !TunerStatus.sdarsTooltipDisabled && !this.tunerDeactivated) {
                final ListRow[] generateToolTipContent2 = SDARSTuner.guiHandler.generateToolTipContent(radioText, SDARSTuner.activeStation.FullLabel);
                SDARSTuner.guiHandler.currentToolTipData = generateToolTipContent2;
                if (AbstractTuner.getModelPool().bandChoice.getValue() == 7) {
                    SDARSTuner.guiHandler.activeTooltipStationNumber = radioText.StationNumber;
                    AbstractTuner.getModelPool().sdarsStationList.addHint(4);
                    AbstractTuner.getModelPool().memoryList.addHint(4);
                    AbstractTuner.getModelPool().sdarsStationTooltip.setData(generateToolTipContent2);
                    AbstractTuner.getModelPool().sdarsStationTooltip.setStatus(1);
                }
            }
            SDARSTuner.pdtBuffer.add(radioText.StationNumber, radioText);
        }
        else {
            this.logRadioText.log(1000000, 65958);
        }
    }
    
    public void responseSelectStation(final int n) {
        SDARSTuner.logTunerSDARsDSI.log(10000000, 65808, n);
        if (n != 1) {
            if (TunerStatus.scanModeIsActive) {
                AppTuner.getInstance().scanNms(TunerConfiguration.getTimeIntervallScanMode());
            }
            this.selectRunning = false;
            if (this.bufferedStation != null) {
                SDARSTuner.logTunerSDARsDSI.log(100000000, 65959);
                this.updateSelectedStation(this.bufferedStation, 1);
                this.bufferedStation = null;
            }
        }
        else {
            this.selectRunning = true;
        }
    }
    
    public void asyncException(final int n, final String s, final int n2) {
    }
    
    public void selectStationAndHighlight(StationInfo stationInfo, boolean bl) {
        activeStation = stationInfo;
        int n = guiHandler.getSdarsListHandler().getIndexByIntValue(10081, 4, stationInfo.SID);
        if (bl) {
            AbstractTuner.getModelPool().sdarsStationList.addHint(1);
        }
        AbstractTuner.getModelPool().sdarsStationList.setSelected(n);
        AbstractTuner.getModelPool().sdarsStationList.removeHint(1);
        n = guiHandler.getSdarsListHandler().getIndexByIntValue(10017, 4, stationInfo.SID);
        AbstractTuner.getModelPool().combiSDARSStationList.setSelected(n);
        n = guiHandler.getSdarsListHandler().getIndexByIntValue(10064, 4, stationInfo.SID);
        AbstractTuner.getModelPool().memoryList.setSelected(n);
        this.selectStation(stationInfo);
    }
    
    public void selectStation(final StationInfo stationInfo) {
        SDARSTuner.logTunerSDARsDSI.log(10000000, 65960, stationInfo.SID);
        this.selectStation(4, stationInfo.SID);
    }
    
    int getCatIdBySID(final int n) {
        int categoryNumber = 0;
        if (this.currentStationList != null) {
            for (int i = 0; i < this.currentStationList.length; ++i) {
                if (this.currentStationList[i].SID == n) {
                    categoryNumber = this.currentStationList[i].CategoryNumber;
                    break;
                }
            }
        }
        return categoryNumber;
    }
    
    private StationInfo getStationByIdentifier(final int n, final int n2) {
        final StationInfo activeStation = SDARSTuner.activeStation;
        if (this.currentStationList != null) {
            for (int i = 0; i < this.currentStationList.length; ++i) {
                switch (n) {
                    case 4: {
                        if (this.currentStationList[i].SID == n2) {
                            return this.currentStationList[i];
                        }
                        break;
                    }
                    case 3: {
                        if (this.currentStationList[i].StationNumber == n2) {
                            return this.currentStationList[i];
                        }
                        break;
                    }
                }
            }
        }
        return activeStation;
    }
    
    void setPDTInformation(final int n) {
        final RadioText pdTforStation = this.getPDTforStation(n);
        if (pdTforStation != null) {
            final StringBuffer sb = new StringBuffer();
            sb.append(pdTforStation.LongArtistName);
            sb.append("\n");
            sb.append(pdTforStation.LongProgramTitle);
            sb.append("\n");
            sb.append(pdTforStation.Composer);
            AbstractTuner.getModelPool().funcSDARSInfoTextLabel.setText(sb.toString());
            if (SDARSTuner.currentStatus.AudioStatus == 1) {
                AbstractTuner.getModelPool().funcSDARSTextChoice.setStatus(0);
            }
            else {
                AbstractTuner.getModelPool().funcSDARSTextChoice.setValue(1);
                AbstractTuner.getModelPool().funcSDARSTextChoice.setStatus(1);
            }
        }
        else {
            AbstractTuner.getModelPool().funcSDARSTextChoice.setValue(-2);
            AbstractTuner.getModelPool().funcSDARSTextChoice.setStatus(0);
        }
    }
    
    public void selectStation(final int n, final int n2) {
        try {
            SDARSTuner.activeStation = this.getStationByIdentifier(n, n2);
            if (TunerStatus.hmiActive) {
                SDARSTuner.guiHandler.activeTooltipStationNumber = SDARSTuner.activeStation.StationNumber;
            }
            this.setPDTInformation(SDARSTuner.activeStation.StationNumber);
            this.selectRunning = true;
            SDARSTuner.logTunerSDARsDSI.log(10000000, 65961, n, n2);
            SDARSTuner.sdarsTuner.selectStation(n, (short)n2);
        }
        catch (final DSIFatalException ex) {
            SDARSTuner.logTunerSDARsDSI.log(1000, "DSIFatalException occured!", ex);
            this.selectRunning = false;
        }
        catch (final DSINonFatalException ex2) {
            SDARSTuner.logTunerSDARsDSI.log(1000, "DSINonFatalException occured!", ex2);
            this.selectRunning = false;
        }
        TunerAudioMgmt.getInstance().demute();
    }
    
    public void updateElectronicSerialCode(final String s, final int n) {
        if (n == 1) {
            SDARSTuner.logTunerSDARsDSI.log(10000000, 65962, s);
            AbstractTuner.getModelPool().sdarsSerialnumber1Label.setText(s);
            SysApp.getInstance().getModelBank().infoTmcSiriusESNsLabel.setText(s);
            if (AbstractTuner.getModelPool().sdarsSerialnumber2Label.getText().length() == 0) {
                SDARSTuner.logTunerSDARsDSI.log(10000000, "use Audio SN as Data SN");
                AbstractTuner.getModelPool().sdarsSerialnumber2Label.setText(s);
                SysApp.getInstance().getModelBank().infoTmcSiriusESN2Label.setText(s);
            }
        }
        else {
            SDARSTuner.logTunerSDARsDSI.log(1000000, 65963);
        }
    }
    
    public void updateElectronicSerialCodeDataModule(final String s, final int n) {
        if (n == 1) {
            SDARSTuner.logTunerSDARsDSI.log(10000000, 65964, s);
            AbstractTuner.getModelPool().sdarsSerialnumber2Label.setText(s);
            AbstractTuner.getModelPool().sdarsSerialnumber2Label.setStatus(1);
            SysApp.getInstance().getModelBank().infoTmcSiriusESN2Label.setText(s);
            SysApp.getInstance().getModelBank().infoTmcSiriusESN2Label.setStatus(1);
        }
        else {
            SDARSTuner.logTunerSDARsDSI.log(1000000, 65965);
        }
    }
    
    public void updateSignalQuality(final SignalQuality signalQuality, final int n) {
        this.logQuality.log(10000000, 65966, signalQuality.toString());
    }
    
    public void updateDetectedDevice(final int n, final int n2) {
        if (n2 == 1) {
            SDARSTuner.logTunerSDARsDSI.log(10000000, 65967, n);
            if (n == 3) {
                if (AbstractTuner.getBandState().getActiveTuner() == 7) {
                    SDARSTuner.guiHandler.occupyCommonModels();
                }
                if (!SDARSTuner.sdarsDetected) {
                    Utilities.getSysApp().getModelBank().sdarsAvailableChoice.setValue(1);
                    Utilities.getSysApp().getModelBank().sdarsAvailableChoice.setStatus(1);
                    AbstractTuner.getBandState().addToBandList(7);
                    SDARSTuner.sdarsDetected = true;
                }
                if (SDARSTuner.activeStation != null && SDARSTuner.activeStation.StationNumber != 0) {
                    this.selectStation(4, SDARSTuner.activeStation.SID);
                }
            }
            else {
                for (int length = AbstractTuner.getModelPool().combiBandList.getLength(), i = 0; i < length; ++i) {
                    if (((IntegerListCell)AbstractTuner.getModelPool().combiBandList.getCell(i, 0)).getValue() == 7) {
                        AbstractTuner.getModelPool().combiBandList.removeRow(i);
                        break;
                    }
                }
                Utilities.getSysApp().getModelBank().sdarsAvailableChoice.setValue(0);
                Utilities.getSysApp().getModelBank().sdarsAvailableChoice.setStatus(0);
                if (Utilities.isNAR()) {
                    AbstractTuner.logTunerMain.log(1000000, "System is NAR, but no Sirius RU is installed");
                    Utilities.getSysApp().getModelBank().infoTmcSiriusAvailableChoice.setValue(0);
                }
                SDARSTuner.sdarsDetected = false;
            }
            this.updateVolumelock();
        }
        else {
            SDARSTuner.logTunerSDARsDSI.log(1000000, 65968);
        }
    }
    
    public void selectNextStation(final boolean b) {
        final StationInfo nextServiceFromList = SDARSTuner.guiHandler.getSdarsListHandler().getNextServiceFromList(1, b);
        AbstractTuner.logTunerHMI.log(10000000, 65969, nextServiceFromList);
        if (nextServiceFromList != null) {
            this.selectStation(nextServiceFromList);
        }
    }
    
    public void fireTimer(final Timer timer) {
        if (timer.equals(SDARSTuner.radioTextTimer)) {
            if (AbstractTuner.getModelPool().funcSDARSTextChoice.getStatus() == 0) {
                AbstractTuner.getModelPool().funcSDARSTextChoice.setValue(-2);
                AbstractTuner.getModelPool().funcSDARSTextChoice.setStatus(1);
            }
        }
        else if (timer.equals(SDARSTuner.subscriptionUpdateTimer)) {
            this.advisoryHandler.requestAdvisory(this.subscriptionUpdatePopupValue);
        }
        else if (timer.equals(SDARSTuner.pdtResetTimer)) {
            this.clearPDTBuffer();
        }
    }
    
    public void cancelTimer(final Timer timer) {
    }
    
    public void abortAnnouncement() {
    }
    
    public void setComponentUsage(final boolean b) {
    }
    
    public void updateServiceStatus2(final ServiceStatus2 serviceStatus2, final int n) {
    }
    
    public void reRequestAdvisory(final int n) {
        this.advisoryHandler.requestAdvisory(n);
        this.advisoryHandler.flushAdvisoryGroup();
    }
    
    public void stationListEntered() {
        SDARSTuner.guiHandler.abortManTune();
    }
    
    public SDARSAdvisoryHandler getAdvisoryHandler() {
        return this.advisoryHandler;
    }
    
    public void updateServiceStatus3(final ServiceStatus3 currentStatus, final int n) {
        if (n == 1) {
            this.advisoryHandler.startAdvisoryTransaction();
            SDARSTuner.logTunerSDARsDSI.log(10000000, 65970, currentStatus.toString());
            this.advisoryHandler.requestAdvisory(0);
            if (currentStatus.ListUpdateStatus == 1) {
                this.gciUpdateRunning = true;
                if (SDARSTuner.currentStatus.ListUpdateStatus == 2) {
                    SDARSTuner.guiHandler.clearToolTip();
                    this.clearPDTBuffer();
                }
                AbstractTuner.getModelPool().tunSatUpdateChDoneLabel.setText(Short.toString(currentStatus.ListUpdatePercentage));
                if (TunerStatus.bandListVisible) {
                    this.advisoryAfterBandList = 1;
                }
                else {
                    this.advisoryHandler.requestAdvisory(1);
                }
            }
            else {
                this.gciUpdateRunning = false;
            }
            if (currentStatus.SubscriptionUpdateStatus == 1) {
                this.subscriptionUpdateRunning = true;
                if (this.gciUpdateRunning) {
                    SDARSTuner.guiHandler.clearToolTip();
                    this.clearPDTBuffer();
                }
                if (SDARSTuner.currentStatus.SubscriptionUpdateStatus == 2) {
                    SDARSTuner.guiHandler.clearToolTip();
                }
                this.advisoryHandler.requestAdvisory(4);
            }
            else if (SDARSTuner.currentStatus.SubscriptionUpdateStatus == 1 && currentStatus.SubscriptionUpdateStatus == 2) {
                this.subscriptionUpdateRunning = false;
                this.advisoryHandler.requestAdvisory(7);
                SDARSTuner.guiHandler.clearToolTip();
            }
            else {
                this.subscriptionUpdateRunning = false;
            }
            if (!this.gciUpdateRunning && !this.subscriptionUpdateRunning && this.activeStationInvalid) {
                SDARSTuner.logTunerSDARsDSI.log(10000, 65971);
                this.selectStation(4, 0);
                SDARSTuner.guiHandler.clearToolTip();
                this.activeStationInvalid = false;
            }
            if (this.evaluateAntennaState) {
                if (currentStatus.AntennaStatus == 1) {
                    this.advisoryHandler.requestAdvisory(6);
                    this.antennaNotConnected = true;
                }
                else {
                    this.antennaNotConnected = false;
                }
            }
            if (this.gciUpdateRunning || this.subscriptionUpdateRunning || this.antennaNotConnected) {
                SDARSTuner.guiHandler.setSDARSState(false);
            }
            else {
                SDARSTuner.guiHandler.setSDARSState(true);
            }
            SDARSTuner.logTunerSDARsDSI.log(1000000, 65972, SDARSTuner.currentStatus.AudioStatus, currentStatus.AudioStatus);
            if (currentStatus.AudioStatus != SDARSTuner.currentStatus.AudioStatus) {
                if (currentStatus.AudioStatus == 2) {
                    SDARSTuner.logTunerSDARsDSI.log(1000000, 65973);
                    GUIHandlerSDARS.stationListHandler.setLinking(false);
                    this.cancelPDTResetTimer();
                    if (SDARSTuner.pdtBuffer.get(SDARSTuner.activeStation.StationNumber) != null) {
                        AbstractTuner.getModelPool().funcSDARSTextChoice.setStatus(1);
                    }
                }
                else {
                    SDARSTuner.logTunerSDARsDSI.log(1000000, 65974);
                    GUIHandlerSDARS.stationListHandler.setLinking(true);
                    this.startPDTResetTimer();
                    AbstractTuner.getModelPool().funcSDARSTextChoice.setStatus(0);
                }
            }
            if (currentStatus.Subsription != SDARSTuner.currentStatus.Subsription) {
                if (currentStatus.Subsription == 1) {
                    this.deactivateTuner(this.currentStationList);
                }
                else {
                    this.activateTuner();
                }
            }
            SDARSTuner.currentStatus = currentStatus;
            this.advisoryHandler.finishAdvisoryTransaction();
            this.updateVolumelock();
        }
        else {
            SDARSTuner.logTunerSDARsDSI.log(1000000, 65975);
        }
    }
    
    public void updateVolumelock() {
        AbstractTuner.logTunerAudio.log(10000000, "SDARSTuner.updateVolumelock() --> sdarsDetected:%1, AudioStatus:%2", SDARSTuner.sdarsDetected, (SDARSTuner.currentStatus != null) ? String.valueOf(SDARSTuner.currentStatus.AudioStatus) : "null");
        if (!SDARSTuner.sdarsDetected) {
            TunerAudioMgmt.getInstance().lockVolume(7);
        }
        else if (SDARSTuner.currentStatus != null && SDARSTuner.currentStatus.AudioStatus == 2) {
            TunerAudioMgmt.getInstance().unlockVolume(7);
        }
        else {
            TunerAudioMgmt.getInstance().lockVolume(7);
        }
    }
    
    static {
        SDARSTuner.sdarsDetected = false;
        SDARSTuner.pdtBuffer = new SimpleIntObjectMap(256);
    }
}
