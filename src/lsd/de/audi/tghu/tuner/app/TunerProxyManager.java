// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.tuner.app;

import de.audi.atip.sds.SDSService;
import org.dsi.ifc.sdarstuner.ServiceStatus3;
import de.audi.tghu.tuner.app.sdars.SDARSAdvisoryHandler;
import org.dsi.ifc.sdarstuner.SignalQuality;
import org.dsi.ifc.sdarstuner.ServiceStatus;
import org.dsi.ifc.sdarstuner.CategoryInfo;
import org.dsi.ifc.sdarstuner.StationInfo;
import org.dsi.ifc.sdarstuner.ServiceStatus2;
import de.audi.tghu.tuner.ifc.ITunerSDARSGUIHandler;
import de.audi.tghu.tuner.app.dab.DABStationListHandler;
import de.audi.tghu.tuner.app.dab.DABDataServiceHandler;
import org.dsi.ifc.dabtuner.ServiceInfo;
import org.dsi.ifc.dabtuner.RadioText;
import org.dsi.ifc.dabtuner.FrequencyInfo;
import org.dsi.ifc.dabtuner.EnsembleInfo;
import org.dsi.ifc.dabtuner.DataServiceInfo;
import org.dsi.ifc.dabtuner.ComponentInfo;
import org.dsi.ifc.dabtuner.AudioStatus;
import org.dsi.ifc.base.DSIBase;
import de.audi.tghu.tuner.ifc.ITunerGUIHandler;
import de.audi.atip.hmi.model.BufferedFolderListContentModel;
import de.audi.tghu.tuner.ifc.IStationListHandler;
import de.audi.tghu.tuner.ifc.ITunerDABGUIHandler;
import de.audi.tghu.tuner.app.sdars.SDARSTuner;
import de.audi.tghu.tuner.app.dab.DABTuner;
import de.audi.atip.sysapp.SysConst;
import de.audi.tghu.tuner.app.amfm.AMFMTuner;
import de.audi.tghu.tuner.ifc.IAMFMTuner;
import de.audi.tghu.tuner.ifc.ISDSHandler;
import de.audi.tghu.tuner.ifc.ISDARSTuner;
import de.audi.tghu.tuner.ifc.IDABTuner;

public class TunerProxyManager
{
    public static boolean delaySDS;
    private static TunerProxyManager instance;
    private IDABTuner dabTuner;
    private ISDARSTuner sdarsTuner;
    private ISDSHandler sdsHandler;
    
    private TunerProxyManager() {
    }
    
    public static TunerProxyManager getInstance() {
        if (TunerProxyManager.instance == null) {
            TunerProxyManager.instance = new TunerProxyManager();
        }
        return TunerProxyManager.instance;
    }
    
    public void deinit() {
        this.dabTuner = null;
        this.sdarsTuner = null;
        this.sdsHandler = null;
    }
    
    public IAMFMTuner getAmFmTuner() {
        return AMFMTuner.getInstance();
    }
    
    public IDABTuner getDABTuner() {
        if (this.dabTuner == null) {
            if (SysConst.getSysConst(31) == 1) {
                this.dabTuner = DABTuner.getInstance();
            }
            else {
                this.dabTuner = new DummyDABTuner();
            }
        }
        return this.dabTuner;
    }
    
    public ISDARSTuner getSDARSTuner() {
        if (this.sdarsTuner == null) {
            if (SysConst.getSysConst(32) == 1) {
                this.sdarsTuner = SDARSTuner.getInstance();
            }
            else {
                this.sdarsTuner = new DummySDARSTuner();
            }
        }
        return this.sdarsTuner;
    }
    
    public ISDSHandler getSDSHandler() {
        if (this.sdsHandler == null) {
            this.sdsHandler = new DummySDSHandler();
        }
        return this.sdsHandler;
    }
    
    public void reinitSDS() {
        this.sdsHandler = null;
        this.getSDSHandler();
    }
    
    static {
        TunerProxyManager.delaySDS = true;
    }
    
    private static class DummyDABTuner implements IDABTuner, ITunerDABGUIHandler, IStationListHandler
    {
        public void updateVolumelock() {
        }
        
        public void abortAnnouncement() {
        }
        
        public void asyncException(final int n, final String s, final int n2) {
        }
        
        public void clearNotification(final short[] array) {
        }
        
        public void dabSelected() {
        }
        
        public void decrement(final int n, final int n2) {
        }
        
        public void deinit() {
        }
        
        public int getCurSyncState() {
            return 4;
        }
        
        public boolean getDsiState() {
            return false;
        }
        
        public BufferedFolderListContentModel getFullDABList() {
            return null;
        }
        
        public ITunerGUIHandler getGUIHandler() {
            return this;
        }
        
        public String getNameOfCurrentService() {
            return "";
        }
        
        public IStationListHandler getStationListHandler() {
            return this;
        }
        
        public int getType() {
            return 0;
        }
        
        public void increment(final int n, final int n2) {
        }
        
        public void init() {
        }
        
        public boolean isInitialized() {
            return false;
        }
        
        public void itemFocused(final int n, final int n2, final int n3) {
        }
        
        public void itemLongSelected(final int n, final int n2) {
        }
        
        public void itemReleased(final int n, final int n2, final int n3) {
        }
        
        public void itemSelected(final int n, final int n2, final int n3) {
        }
        
        public void keyPressed(final int n) {
        }
        
        public void keyReleased(final int n) {
        }
        
        public void keyTyped(final int n) {
        }
        
        public void resetToDefaultSettings() {
        }
        
        public void seekServiceStatus(final int n) {
        }
        
        public void seekStation(final int n) {
        }
        
        public void seekStep(final int n, final int n2) {
        }
        
        public void selectDataService(final long n, final int n2, final short n3, final int n4) {
        }
        
        public void selectDataServiceStatus(final int n) {
        }
        
        public void selectNextService(final int n, final boolean b, final boolean b2) {
        }
        
        public void selectService(final int n, final long n2, final int n3, final short n4, final int n5) {
        }
        
        public void selectServiceStatus(final int n) {
        }
        
        public void setComponentUsage(final boolean b) {
        }
        
        public void setDeviceService(final DSIBase dsiBase) {
        }
        
        public void setNotification(final short[] array) {
        }
        
        public void switchFrequencyTable(final int n) {
        }
        
        public void switchLinking(final int n) {
        }
        
        public void tune(final Object o) {
        }
        
        public void tuneEnsembleStatus(final int n) {
        }
        
        public void updateAnnouncementFilterSwitchStatus(final int n, final int n2) {
        }
        
        public void updateAnnouncementStatus(final int n, final int n2) {
        }
        
        public void updateAudioStatus(final AudioStatus audioStatus, final int n) {
        }
        
        public void updateComponentList(final ComponentInfo[] array, final int n) {
        }
        
        public void updateDRCSwitchStatus(final boolean b, final int n) {
        }
        
        public void updateDataServiceList(final DataServiceInfo[] array, final int n) {
        }
        
        public void updateDetectedDevice(final int n, final int n2) {
        }
        
        public void updateEnsembleList(final EnsembleInfo[] array, final int n) {
        }
        
        public void updateFrequencyList(final FrequencyInfo[] array, final int n) {
        }
        
        public void updateFrequencyTableSwitchStatus(final int n, final int n2) {
        }
        
        public void updateLinkingStatus(final int n, final int n2) {
        }
        
        public void updateLinkingSwitchStatus(final int n, final int n2) {
        }
        
        public void updateLinkingUsageStatus(final int n, final int n2) {
        }
        
        public void updateQuality(final short n, final int n2) {
        }
        
        public void updateQualityInfo(final String s, final int n) {
        }
        
        public void updateRadioText(final RadioText radioText, final int n) {
        }
        
        public void updateSelectedComponent(final ComponentInfo componentInfo, final int n) {
        }
        
        public void updateSelectedDataServiceList(final DataServiceInfo[] array, final int n) {
        }
        
        public void updateSelectedEnsemble(final EnsembleInfo ensembleInfo, final int n) {
        }
        
        public void updateSelectedFrequency(final FrequencyInfo frequencyInfo, final int n) {
        }
        
        public void updateSelectedService(final ServiceInfo serviceInfo, final int n) {
        }
        
        public void updateServiceList(final ServiceInfo[] array, final int n) {
        }
        
        public void updateSyncStatus(final int n, final int n2) {
        }
        
        public void switchAnnouncementMode(final int n) {
        }
        
        public void restartRadioTextTimer() {
        }
        
        public int getCurLinkState() {
            return 1;
        }
        
        public void setPowerState(final int n) {
        }
        
        public void cancelDABListBlockTimer() {
        }
        
        public DABDataServiceHandler getDabDataHandler() {
            return null;
        }
        
        public DABStationListHandler getDabListHandler() {
            return null;
        }
        
        public void setActiveTunerObject(final TunerObjectContainer tunerObjectContainer, final boolean b) {
        }
        
        public void startDABListBlockTimer() {
        }
        
        public void blockList() {
        }
        
        public boolean isListBlocked() {
            return true;
        }
        
        public void unblockList(final boolean b) {
        }
        
        public void selectEnsemble(final int n, final int n2, final int n3) {
        }
        
        public void selectServiceAndHighlight(final int n, final TunerObjectContainer tunerObjectContainer) {
        }
        
        public void occupyCommonModels() {
        }
        
        public void releaseCommonModels() {
        }
        
        public void flushModelGroup() {
        }
        
        public void scan(final int n) {
        }
    }
    
    private static class DummySDARSTuner implements ISDARSTuner, ITunerSDARSGUIHandler
    {
        public void updateVolumelock() {
        }
        
        public void scan(final int n) {
        }
        
        public void abortAnnouncement() {
        }
        
        public void updateServiceStatus2(final ServiceStatus2 serviceStatus2, final int n) {
        }
        
        public void asyncException(final int n, final String s, final int n2) {
        }
        
        public void clearNotification(final short[] array) {
        }
        
        public void decrement(final int n, final int n2) {
        }
        
        public void deinit() {
        }
        
        public boolean getDsiState() {
            return false;
        }
        
        public ITunerGUIHandler getGUIHandler() {
            return this;
        }
        
        public IStationListHandler getStationListHandler() {
            return null;
        }
        
        public int getType() {
            return 0;
        }
        
        public void increment(final int n, final int n2) {
        }
        
        public void init() {
        }
        
        public boolean isInitialized() {
            return false;
        }
        
        public void itemFocused(final int n, final int n2, final int n3) {
        }
        
        public void itemLongSelected(final int n, final int n2) {
        }
        
        public void itemReleased(final int n, final int n2, final int n3) {
        }
        
        public void itemSelected(final int n, final int n2, final int n3) {
        }
        
        public void keyPressed(final int n) {
        }
        
        public void keyReleased(final int n) {
        }
        
        public void keyTyped(final int n) {
        }
        
        public void resetToDefaultSettings() {
        }
        
        public void responseSelectStation(final int n) {
        }
        
        public void sdarsSelected() {
        }
        
        public void seekStation(final int n) {
        }
        
        public void seekStep(final int n, final int n2) {
        }
        
        public void selectNextStation(final boolean b) {
        }
        
        public void selectStation(final StationInfo stationInfo) {
        }
        
        public void selectStation(final int n, final int n2) {
        }
        
        public void setComponentUsage(final boolean b) {
        }
        
        public void setDeviceService(final DSIBase dsiBase) {
        }
        
        public void setNotification(final short[] array) {
        }
        
        public void tune(final Object o) {
        }
        
        public void updateCategoryList(final CategoryInfo[] array, final int n) {
        }
        
        public void updateDetectedDevice(final int n, final int n2) {
        }
        
        public void updateElectronicSerialCode(final String s, final int n) {
        }
        
        public void updateElectronicSerialCodeDataModule(final String s, final int n) {
        }
        
        public void updateRadioText(final org.dsi.ifc.sdarstuner.RadioText radioText, final int n) {
        }
        
        public void updateSelectedStation(final StationInfo stationInfo, final int n) {
        }
        
        public void updateServiceProvider(final int n, final int n2) {
        }
        
        public void updateServiceStatus(final ServiceStatus serviceStatus, final int n) {
        }
        
        public void updateSignalQuality(final SignalQuality signalQuality, final int n) {
        }
        
        public void updateStationList(final StationInfo[] array, final int n) {
        }
        
        public void setPowerState(final int n) {
        }
        
        public void occupyCommonModels() {
        }
        
        public void releaseCommonModels() {
        }
        
        public void flushModelGroup() {
        }
        
        public void stationListEntered() {
        }
        
        public void showAdvisory(final int n) {
        }
        
        public SDARSAdvisoryHandler getAdvisoryHandler() {
            return null;
        }
        
        public void updateServiceStatus3(final ServiceStatus3 serviceStatus3, final int n) {
        }
        
        public void selectStationAndHighlight(final StationInfo stationInfo, final boolean b) {
        }
        
        public void clearToolTip() {
        }
    }
    
    private static class DummySDSHandler implements ISDSHandler
    {
        public int[] getCommands() {
            return new int[0];
        }
        
        public int getType() {
            return 0;
        }
        
        public boolean isPTTBlocked() {
            return false;
        }
        
        public void processCommand(final int n, final String s, final String s2) {
        }
        
        public void pttTyped() {
        }
        
        public void sendPauseEvent() {
        }
        
        public void sendResumeEvent(final boolean b) {
        }
        
        public void sendVEDeleteEvent(final int n) {
        }
        
        public void sessionEnded() {
        }
        
        public void setSDSService(final SDSService sdsService) {
        }
        
        public void silentAbort() {
        }
        
        public void updateTEFContent() {
        }
        
        public void updateTEFContent(final EnsembleInfo[] array) {
        }
        
        public String getStatus(final int n) {
            return "";
        }
        
        public boolean isSDSSessionActive() {
            return false;
        }
        
        public void setIgnoreSilentAbort(final boolean b) {
        }
    }
}
