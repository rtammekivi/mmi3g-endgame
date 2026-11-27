// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.tuner.app.amfm;

import org.dsi.ifc.amfmtuner.HDPSDInfo;
import org.dsi.ifc.amfmtuner.AdditionalStationInfo;
import de.audi.tghu.tuner.app.TunerModelBank;
import de.audi.tghu.tuner.app.TunerConfiguration;
import org.dsi.ifc.amfmtuner.WavebandInfo;
import org.dsi.ifc.amfmtuner.RadioText;
import de.audi.atip.hmi.model.ObjectListCell;
import de.audi.tghu.tuner.app.Utilities;
import de.audi.tghu.tuner.ifc.ITunerAMFMGUIHandler;
import de.audi.tghu.tuner.app.TunerAudioMgmt;
import de.audi.tghu.tuner.app.BandListHandler;
import de.audi.tghu.tuner.app.TunerStatus;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import de.audi.tghu.tuner.ifc.ITunerGUIHandler;
import org.dsi.ifc.base.DSIBase;
import de.audi.tghu.tuner.app.AppTuner;
import de.audi.atip.timer.Timer;
import org.dsi.ifc.amfmtuner.DSIAMFMTuner;
import org.dsi.ifc.amfmtuner.Station;
import de.audi.atip.timer.TimerListener;
import de.audi.atip.interapp.AMFMTunerService;
import org.dsi.ifc.amfmtuner.DSIAMFMTunerListener;
import de.audi.tghu.tuner.ifc.IAMFMTuner;
import de.audi.tghu.tuner.app.AbstractTuner;

public class AMFMTuner extends AbstractTuner implements IAMFMTuner, DSIAMFMTunerListener, AMFMTunerService, TimerListener
{
    private static Station activeStation;
    private static Station activeStationFM;
    private static Station activeStationMW;
    private static Station activeStationLW;
    private static int requestedHDChannel;
    private static HDStatusHandler hdStateFM;
    private static HDStatusHandler hdStateAM;
    private static HDStationNameHandler hdNameHandler;
    private HDToolTipHandler hdToolTip;
    private static volatile Station lastStationUpdate;
    private GUIHandlerAMFM guiHandler;
    private boolean found;
    private boolean seekAbortedCalled;
    private boolean initialTuneDone;
    private short[] attr;
    private DSIAMFMTuner dsiTuner;
    private static AMFMTuner instance;
    private static Station[] lastStations;
    private int selectStatus;
    private boolean firstLWUpdate;
    private boolean firstMWUpdate;
    private int tiBackupComp;
    private Station tiBackupStation;
    private boolean tiMode;
    private Timer hdNameKillTimer;
    private Timer hdIconTimer;
    private boolean autostoreAbortRequested;
    private Station[] lastFMStationList;
    private boolean storeFmList;
    private boolean firstFmTuneIsHd;
    
    public AMFMTuner() {
        this.seekAbortedCalled = false;
        this.initialTuneDone = false;
        this.attr = new short[] { 10, 5, 7, 8, 2, 3, 4, 1, 6, 9, 12, 11, 13 };
        this.selectStatus = 0;
        this.firstLWUpdate = true;
        this.firstMWUpdate = true;
        this.tiBackupComp = -1;
        this.tiBackupStation = null;
        this.tiMode = false;
        this.hdNameKillTimer = null;
        this.hdIconTimer = null;
        this.autostoreAbortRequested = false;
        this.lastFMStationList = null;
        this.storeFmList = true;
        this.firstFmTuneIsHd = false;
    }
    
    private AMFMTuner(final int n) {
        this.seekAbortedCalled = false;
        this.initialTuneDone = false;
        this.attr = new short[] { 10, 5, 7, 8, 2, 3, 4, 1, 6, 9, 12, 11, 13 };
        this.selectStatus = 0;
        this.firstLWUpdate = true;
        this.firstMWUpdate = true;
        this.tiBackupComp = -1;
        this.tiBackupStation = null;
        this.tiMode = false;
        this.hdNameKillTimer = null;
        this.hdIconTimer = null;
        this.autostoreAbortRequested = false;
        this.lastFMStationList = null;
        this.storeFmList = true;
        this.firstFmTuneIsHd = false;
        AppTuner.getInstance();
        this.guiHandler = new GUIHandlerAMFM();
        new HDToolTipHandler();
        ((ITunerAMFMGUIHandler)this.guiHandler).switchStationNameDisplayMode(AbstractTuner.getStorage().loadStationDisplayMode());
    }
    
    public static synchronized AMFMTuner getInstance() {
        if (AMFMTuner.instance == null) {
            AMFMTuner.instance = new AMFMTuner(0);
            AMFMTuner.lastStations = AbstractTuner.getStorage().loadLastAMFMStations();
        }
        return AMFMTuner.instance;
    }
    
    public void setDeviceService(final DSIBase dsiBase) {
        this.dsiTuner = (DSIAMFMTuner)dsiBase;
        if (dsiBase == null) {
            this.found = false;
        }
        else {
            this.found = true;
        }
    }
    
    public synchronized ITunerGUIHandler getGUIHandler() {
        if (this.guiHandler == null) {
            this.guiHandler = new GUIHandlerAMFM();
        }
        return this.guiHandler;
    }
    
    public void setNotification(final short[] array) {
        if (this.dsiTuner != null) {
            try {
                this.dsiTuner.setNotification(array, this);
            }
            catch (final DSIFatalException ex) {
                AbstractTuner.logTunerAmFmDSI.log(1000, "DSIFatalException occured!", ex);
            }
            catch (final DSINonFatalException ex2) {
                AbstractTuner.logTunerAmFmDSI.log(10000, "DSINonFatalException occured!", ex2);
            }
        }
    }
    
    public void abortAnnouncement() {
    }
    
    public void asyncException(final int n, final String s, final int n2) {
        AbstractTuner.logTunerAmFmDSI.log(100000, 65774, s, n, n2);
    }
    
    public boolean autostore(final boolean b) {
        if ((b && TunerStatus.autostoreActive) || (!b && !TunerStatus.autostoreActive) || this.dsiTuner == null) {
            return false;
        }
        try {
            if (b) {
                AbstractTuner.logTunerAmFmDSI.log(1000000, 65775);
                this.dsiTuner.autostore(1);
                final int activeTuner = AbstractTuner.getBandState().getActiveTuner();
                if (activeTuner == 3) {
                    BandListHandler.lwAutostoreDone = true;
                }
                else if (activeTuner == 2) {
                    BandListHandler.mwAutostoreDone = true;
                }
                TunerAudioMgmt.getInstance().demute();
            }
            else {
                this.autostoreAbortRequested = true;
                AbstractTuner.logTunerAmFmDSI.log(1000000, 65776);
                this.dsiTuner.autostore(2);
            }
        }
        catch (final DSINonFatalException ex) {
            AbstractTuner.logTunerAmFmDSI.log(10000, "DSINonFatalException occured!", ex);
            return false;
        }
        catch (final DSIFatalException ex2) {
            AbstractTuner.logTunerAmFmDSI.log(1000, "DSIFatalException occured!", ex2);
            return false;
        }
        return true;
    }
    
    public void changeWaveband(final int n, final boolean b) {
        AbstractTuner.getMemoryState().unblockList();
        switch (n) {
            case 1: {
                if (TunerStatus.hasAudioFocus) {
                    TunerAudioMgmt.getInstance().requestAudioChannel(12);
                }
                this.tuneStation(getActiveStationFM().frequency, getActiveStationFM().pi, AMFMTuner.requestedHDChannel);
                if (!b) {
                    AbstractTuner.logTunerAmFmDSI.log(10000000, 65777, getActiveStationFM());
                    this.updateSelectedStation(getActiveStationFM(), 1);
                    break;
                }
                break;
            }
            case 4: {
                if (TunerStatus.hasAudioFocus) {
                    TunerAudioMgmt.getInstance().requestAudioChannel(13);
                }
                this.tuneStation(getActiveStationLW().frequency, 0, 1);
                if (BandListHandler.lwAutostoreDone) {
                    this.updateSelectedStation(getActiveStationLW(), 1);
                    break;
                }
                if (TunerStatus.activeScreen != 10064) {
                    this.autostore(true);
                    break;
                }
                this.updateSelectedStation(getActiveStationLW(), 1);
                break;
            }
            case 3: {
                if (TunerStatus.hasAudioFocus) {
                    TunerAudioMgmt.getInstance().requestAudioChannel(14);
                }
                this.tuneStation(getActiveStationMW().frequency, 0, 1);
                if (BandListHandler.mwAutostoreDone) {
                    this.updateSelectedStation(getActiveStationMW(), 1);
                    break;
                }
                if (TunerStatus.activeScreen != 10064) {
                    this.autostore(true);
                    break;
                }
                this.updateSelectedStation(getActiveStationMW(), 1);
                break;
            }
            default: {
                return;
            }
        }
    }
    
    public void clearNotification(final short[] array) {
        try {
            this.dsiTuner.clearNotification(array, this);
        }
        catch (final DSIFatalException ex) {
            AbstractTuner.logTunerAmFmDSI.log(1000, "DSIFatalException occured!", ex);
        }
        catch (final DSINonFatalException ex2) {
            AbstractTuner.logTunerAmFmDSI.log(10000, "DSINonFatalException occured!", ex2);
        }
    }
    
    public void deinit() {
        try {
            AbstractTuner.logTunerAmFmDSI.log(1000000, 65778);
            this.dsiTuner.clearNotification(this.attr, this);
        }
        catch (final DSIFatalException ex) {
            AbstractTuner.logTunerAmFmDSI.log(1000, "DSIFatalException occured!", ex);
        }
        catch (final DSINonFatalException ex2) {
            AbstractTuner.logTunerAmFmDSI.log(10000, "DSINonFatalException occured!", ex2);
        }
    }
    
    public void init() {
        setActiveStationFM(AMFMTuner.lastStations[0]);
        setActiveStationLW(AMFMTuner.lastStations[2]);
        setActiveStationMW(AMFMTuner.lastStations[1]);
        AbstractTuner.getMemoryTTH().initAMFMPart(AMFMTuner.hdStateFM, AMFMTuner.hdStateAM);
        if (AbstractTuner.getStorage().getHDModeAtStartup()) {
            getHDStatusHandlerFM().setHdStation(AMFMTuner.lastStations[0], AbstractTuner.getStorage().getLastHdChannel());
        }
        else {
            AbstractTuner.logTunerAmFmDSI.log(1000000, "first tune is no HD");
            getHDStatusHandlerFM().resetHD();
        }
        switch (AbstractTuner.getBandState().getActiveTuner()) {
            case 3: {
                setActiveStation(getActiveStationLW());
                break;
            }
            case 2: {
                setActiveStation(getActiveStationMW());
                break;
            }
            default: {
                setActiveStation(getActiveStationFM());
                break;
            }
        }
        ((ITunerAMFMGUIHandler)this.getGUIHandler()).switchStationNameDisplayMode(AbstractTuner.getStorage().loadStationDisplayMode());
        try {
            AbstractTuner.logTunerAmFmDSI.log(1000000, 65779);
            this.dsiTuner.setNotification(this.attr, this);
        }
        catch (final DSIFatalException ex) {
            AbstractTuner.logTunerAmFmDSI.log(1000, "DSIFatalException occured!", ex);
        }
        catch (final DSINonFatalException ex2) {
            AbstractTuner.logTunerAmFmDSI.log(10000, "DSINonFatalException occured!", ex2);
        }
        if (TunerStatus.activeScreen != 10024 && TunerStatus.activeScreen != 10081) {
            this.setComponentUsage(true);
        }
        else {
            this.setComponentUsage(false);
        }
        final int lastHdChannel = AbstractTuner.getStorage().getLastHdChannel();
        if (AbstractTuner.getStorage().getHDModeAtStartup() && AbstractTuner.getBandState().getComponentByFrequency((int)getActiveStation().frequency) == 1) {
            AbstractTuner.logTunerAmFmDSI.log(1000000, "first tune is HD", lastHdChannel);
            this.firstFmTuneIsHd = true;
            getHDStatusHandlerFM().setHdStation(getActiveStation(), lastHdChannel);
        }
        this.tuneStation(getActiveStation().frequency, getActiveStation().pi, lastHdChannel);
        this.firstFmTuneIsHd = false;
    }
    
    public void requestActiveStation() {
        if (this.dsiTuner == null) {
            return;
        }
        try {
            this.dsiTuner.setNotification(new short[] { 1 }, this);
        }
        catch (final DSIFatalException ex) {
            AbstractTuner.logTunerAmFmDSI.log(1000, "DSIFatalException occured!", ex);
        }
        catch (final DSINonFatalException ex2) {
            AbstractTuner.logTunerAmFmDSI.log(10000, "DSINonFatalException occured!", ex2);
        }
    }
    
    public void requestStationList() {
        if (this.dsiTuner == null) {
            return;
        }
        try {
            this.dsiTuner.setNotification(new short[] { 2 }, this);
        }
        catch (final DSIFatalException ex) {
            AbstractTuner.logTunerAmFmDSI.log(1000, "DSIFatalException occured!", ex);
        }
        catch (final DSINonFatalException ex2) {
            AbstractTuner.logTunerAmFmDSI.log(10000, "DSINonFatalException occured!", ex2);
        }
    }
    
    public void seekStation(final int n) {
        try {
            this.dsiTuner.seekStation(n);
            AbstractTuner.logTunerAmFmDSI.log(1000000, 65780, n);
        }
        catch (final DSINonFatalException ex) {
            AbstractTuner.logTunerAmFmDSI.log(10000, "DSINonFatalException occured!", ex);
        }
        catch (final DSIFatalException ex2) {
            AbstractTuner.logTunerAmFmDSI.log(1000, "DSIFatalException occured!", ex2);
        }
        TunerAudioMgmt.getInstance().demute();
    }
    
    public void seekStep(final int n, final int n2) {
        try {
            if (n == 1) {
                AbstractTuner.logTunerAmFmDSI.log(1000000, 65781, n2);
                this.dsiTuner.tuneFrequencySteps(n2);
            }
            else {
                AbstractTuner.logTunerAmFmDSI.log(1000000, 65782, n2);
                this.dsiTuner.tuneFrequencySteps(n2 * -1);
            }
        }
        catch (final DSINonFatalException ex) {
            AbstractTuner.logTunerAmFmDSI.log(10000, "DSINonFatalException occured!", ex);
        }
        catch (final DSIFatalException ex2) {
            AbstractTuner.logTunerAmFmDSI.log(1000, "DSIFatalException occured!", ex2);
        }
        TunerAudioMgmt.getInstance().demute();
    }
    
    public void switchAF(boolean b) {
        if (this.dsiTuner == null) {
            return;
        }
        if (!Utilities.isEU()) {
            b = false;
            AbstractTuner.logTunerAmFmDSI.log(10000000, "switchAF to OFF because not EU");
        }
        try {
            this.dsiTuner.switchAF(b);
            AbstractTuner.logTunerAmFmDSI.log(10000000, 65783, b);
        }
        catch (final DSINonFatalException ex) {
            AbstractTuner.logTunerAmFmDSI.log(10000, "DSINonFatalException occured!", ex);
        }
        catch (final DSIFatalException ex2) {
            AbstractTuner.logTunerAmFmDSI.log(1000, "DSIFatalException occured!", ex2);
        }
    }
    
    public void switchHD(final boolean hdMode) {
        if (this.dsiTuner == null) {
            return;
        }
        try {
            AbstractTuner.logTunerAmFmDSI.log(10000000, "switchHD to: %1", hdMode);
            if (hdMode) {
                this.dsiTuner.setModeHD(1);
            }
            else {
                getHDStatusHandlerFM().resetHD();
                this.dsiTuner.setModeHD(2);
            }
            this.guiHandler.setHDMode(hdMode);
        }
        catch (final DSINonFatalException ex) {
            AbstractTuner.logTunerAmFmDSI.log(10000, "DSINonFatalException occured!", ex);
        }
        catch (final DSIFatalException ex2) {
            AbstractTuner.logTunerAmFmDSI.log(1000, "DSIFatalException occured!", ex2);
        }
    }
    
    public void switchReg(int n) {
        if (this.dsiTuner == null) {
            return;
        }
        if (Utilities.isNAR()) {
            n = 1;
        }
        else {
            switch (n) {
                case 0: {
                    n = 3;
                    break;
                }
                case 1: {
                    n = 1;
                    break;
                }
                default: {
                    n = 3;
                    break;
                }
            }
        }
        try {
            AbstractTuner.logTunerAmFmDSI.log(10000000, 65784, n);
            this.dsiTuner.switchREG(n);
        }
        catch (final DSINonFatalException ex) {
            AbstractTuner.logTunerAmFmDSI.log(10000, "DSINonFatalException occured!", ex);
        }
        catch (final DSIFatalException ex2) {
            AbstractTuner.logTunerAmFmDSI.log(1000, "DSIFatalException occured!", ex2);
        }
    }
    
    public void tune(final Object o) {
        if (this.dsiTuner == null) {
            return;
        }
        Station station;
        try {
            station = (Station)o;
        }
        catch (final ClassCastException ex) {
            AbstractTuner.logTunerMain.log(10000, 65785, ex);
            return;
        }
        if (station.waveband == 1 && station.frequency == 0L && station.name != null) {
            final int indexByStringValue = ((StationListHandler)this.guiHandler.getStationListHandler()).getIndexByStringValue(10152, 5, station.name);
            if (indexByStringValue != -1) {
                station = (Station)((ObjectListCell)AbstractTuner.getModelPool().fmStationBufferedFolderList.getCell(indexByStringValue, 12)).value;
            }
        }
        try {
            this.selectStatus = 1;
            if (station.pi == -1) {
                station.pi = 0;
            }
            this.dsiTuner.selectStation(station.frequency, station.pi);
        }
        catch (final DSINonFatalException ex2) {
            AbstractTuner.logTunerAmFmDSI.log(10000, "DSINonFatalException occured!", ex2);
        }
        catch (final DSIFatalException ex3) {
            AbstractTuner.logTunerAmFmDSI.log(1000, "DSIFatalException occured!", ex3);
        }
        TunerAudioMgmt.getInstance().demute();
    }
    
    public void tuneStation(final long frequency, int pi, final int n) {
        if (this.dsiTuner == null) {
            return;
        }
        if (pi == -1) {
            pi = 0;
        }
        if (TunerStatus.seekActive) {
            this.abortSeek();
        }
        if (AbstractTuner.getModelPool().funcFMManRange.getPressed()) {
            final Station station = new Station();
            station.waveband = 1;
            station.frequency = frequency;
            station.pi = pi;
            station.name = "";
            this.guiHandler.setSelectedStation(station);
            setActiveStation(station);
        }
        final int componentByFrequency = AbstractTuner.getBandState().getComponentByFrequency((int)frequency);
        if (TunerStatus.autostoreActive) {
            AbstractTuner.logTunerMain.log(1000000, "Autostore is active, aborting with component: %1", componentByFrequency);
            if (componentByFrequency == 2) {
                final Station station2 = new Station();
                station2.frequency = frequency;
                station2.waveband = 3;
                station2.name = "";
                this.guiHandler.setSelectedStation(station2);
                setActiveStation(station2);
            }
            else if (componentByFrequency == 3) {
                final Station station3 = new Station();
                station3.frequency = frequency;
                station3.waveband = 4;
                station3.name = "";
                this.guiHandler.setSelectedStation(station3);
                setActiveStation(station3);
            }
            this.autostore(false);
        }
        AbstractTuner.logTunerAmFmDSI.log(1000000, 65788, frequency, pi);
        try {
            final boolean hdModeOn = TunerStatus.hdModeOn;
            this.selectStatus = 1;
            if ((hdModeOn || this.firstFmTuneIsHd) && componentByFrequency == 1) {
                AbstractTuner.logTunerAmFmDSI.log(1000000, "Tune station, HD Channel :%1", n);
                this.dsiTuner.selectStationHD(frequency, n, pi);
                AMFMTuner.hdStateFM.setProgramRequested((short)n);
                AMFMTuner.hdStateFM.resetRadioText();
                if (n == 1) {
                    if (((StationListHandler)this.guiHandler.getStationListHandler()).isStationAsHdInList(1, frequency)) {
                        if (AMFMTuner.lastStationUpdate.frequency == frequency && !AMFMTuner.hdStateFM.getAddStInfo().digitalAudioPlaying) {
                            AbstractTuner.logTunerAmFmDSI.log(1000000, "Tune station, start NO hdIconTimer");
                        }
                        else {
                            AbstractTuner.logTunerAmFmDSI.log(1000000, "Tune station, start hdIconTimer");
                            this.restartHdIconTimer();
                        }
                    }
                    else {
                        this.cancelHdIconTimer();
                    }
                }
            }
            else if (TunerStatus.hdModeOn && componentByFrequency == 2) {
                AMFMTuner.hdStateAM.resetRadioText();
                this.dsiTuner.selectStation(frequency, pi);
                if (((StationListHandler)this.guiHandler.getStationListHandler()).isStationAsHdInList(3, frequency)) {
                    AbstractTuner.logTunerAmFmDSI.log(1000000, "Tune station AM, start hdIconTimer");
                    this.restartHdIconTimer();
                }
                else {
                    this.cancelHdIconTimer();
                }
            }
            else {
                this.dsiTuner.selectStation(frequency, pi);
            }
            if (hdModeOn) {
                this.restartHdNameKillTimer();
            }
            if (n > 1) {
                TunerStatus.volumeLockFm = true;
                this.updateVolumelock();
            }
        }
        catch (final DSINonFatalException ex) {
            AbstractTuner.logTunerAmFmDSI.log(10000, "DSINonFatalException occured!", ex);
        }
        catch (final DSIFatalException ex2) {
            AbstractTuner.logTunerAmFmDSI.log(1000, "DSIFatalException occured!", ex2);
        }
        TunerAudioMgmt.getInstance().demute();
    }
    
    public void updateRadioText(final RadioText radioText, final int n) {
        if (n == 1) {
            AbstractTuner.logTunerAmFmDSI.log(10000000, 65789, radioText.text);
            this.guiHandler.setRadioText(radioText);
        }
        else {
            AbstractTuner.logTunerAmFmDSI.log(100000, 65790, radioText.text, radioText.pi);
        }
    }
    
    public void updateStationList(Station[] stationList, final int n) {
        try {
            if (n != 1) {
                AbstractTuner.logTunerAmFmDSI.log(1000000, 65791, stationList.length);
                return;
            }
            AbstractTuner.logTunerAmFmDSI.log(1000000, "New FM StationList recieved: size %1", stationList.length);
            if (stationList.length < 1) {
                if (TunerStatus.autostoreActive) {
                    AbstractTuner.logTunerAmFmDSI.log(1000000, 65765);
                    return;
                }
                AbstractTuner.logTunerAmFmDSI.log(1000000, 65766);
                stationList = new Station[] { getActiveStationFM() };
            }
            this.storeStationlist(stationList);
            if (TunerStatus.hdModeOn) {
                for (int i = 0; i < stationList.length; ++i) {
                    if (stationList[i].isHd()) {
                        stationList[i].scrollingPS = false;
                        final String stationName = AMFMTuner.hdNameHandler.getStationName(stationList[i].getFrequency());
                        if (stationName != null) {
                            stationList[i].name = stationName;
                        }
                    }
                }
            }
            this.guiHandler.setStationList(stationList);
        }
        catch (final Exception ex) {
            AbstractTuner.logTunerMain.log(10000, 65792, ex);
        }
    }
    
    private void storeStationlist(final Station[] array) {
        if (this.storeFmList) {
            this.lastFMStationList = new Station[array.length];
            for (int i = 0; i < array.length; ++i) {
                this.lastFMStationList[i] = new Station(array[i].name, array[i].frequency, array[i].pi, array[i].receptionQuality, array[i].ptyCode, array[i].waveband, array[i].rds, array[i].tp, array[i].ta, array[i].tmc, array[i].scrollingPS, array[i].hd);
            }
        }
    }
    
    public int getType() {
        return 1;
    }
    
    public boolean getDsiState() {
        return this.found;
    }
    
    public void resetToDefaultSettings() {
        this.guiHandler.itemSelected(10134, 0, 0);
        this.switchAF(true);
        this.switchReg(2);
        this.guiHandler.switchStationNameDisplayMode(0);
        try {
            this.dsiTuner.reset(1);
            this.dsiTuner.reset(2);
        }
        catch (final DSIFatalException ex) {
            AbstractTuner.logTunerAmFmDSI.log(1000000, 65793, ex);
        }
        catch (final DSINonFatalException ex2) {
            AbstractTuner.logTunerAmFmDSI.log(1000000, 65793, ex2);
        }
    }
    
    public void abortSeek() {
        if (!TunerStatus.seekActive) {
            return;
        }
        AbstractTuner.logTunerAmFmDSI.log(10000000, 65794);
        this.seekAbortedCalled = true;
        try {
            this.dsiTuner.seekStation(3);
        }
        catch (final DSIFatalException ex) {
            AbstractTuner.logTunerAmFmDSI.log(1000, "DSIFatalException occured!", ex);
        }
        catch (final DSINonFatalException ex2) {
            AbstractTuner.logTunerAmFmDSI.log(10000, "DSINonFatalException occured!", ex2);
        }
    }
    
    public void updateSelectedStation(final Station activeStation, final int n) {
        try {
            if (n != 1) {
                AbstractTuner.logTunerAmFmDSI.log(1000000, 65795);
                return;
            }
            if (TunerStatus.taVolumeAdjustmentActive || TunerStatus.tmpScreenActive || this.seekAbortedCalled) {
                AbstractTuner.logTunerAmFmDSI.log(10000000, 65796);
                return;
            }
            if (activeStation == null) {
                AbstractTuner.logTunerAmFmDSI.log(100000, 65797);
                return;
            }
            if (activeStation.frequency == 0L) {
                AbstractTuner.logTunerAmFmDSI.log(100000, 65798);
                return;
            }
            if (activeStation.name == null) {
                activeStation.name = "";
            }
            if (this.autostoreAbortRequested && activeStation.waveband != getActiveStation().waveband) {
                AbstractTuner.logTunerAmFmDSI.log(10000000, 65799);
                return;
            }
            AbstractTuner.logTunerAmFmDSI.log(10000000, "updateSelectedStation %1", activeStation);
            AMFMTuner.lastStationUpdate = activeStation;
            if (TunerStatus.hdModeOn) {
                if (activeStation.isHd() && !activeStation.isRds() && activeStation.getName().length() != 0) {
                    AMFMTuner.hdNameHandler.setStationName(activeStation);
                    this.cancelHdNameKillTimer();
                }
                else {
                    String name = null;
                    if (activeStation.getWaveband() == 1) {
                        if (((StationListHandler)this.guiHandler.getStationListHandler()).isStationAsHdInList(1, activeStation.frequency) || AMFMTuner.hdStateFM.getPlayingChannel() > 1) {
                            AbstractTuner.logTunerAmFmHD.log(10000000, "updateSelectedStation: station is as HD in FM List");
                            name = AMFMTuner.hdNameHandler.getStationName(activeStation.frequency);
                        }
                    }
                    else {
                        name = AMFMTuner.hdNameHandler.getStationName(activeStation.frequency);
                    }
                    if (name != null) {
                        AbstractTuner.logTunerAmFmHD.log(10000000, "updateSelectedStation: replace name fron Name-DB");
                        activeStation.name = name;
                    }
                }
            }
            if (activeStation.waveband == 1) {
                AMFMTuner.hdStateFM.setStation(activeStation);
            }
            else if (activeStation.waveband == 3) {
                AMFMTuner.hdStateAM.setStation(activeStation);
            }
            final int activeTuner = AbstractTuner.getBandState().getActiveTuner();
            if (activeTuner == 5 || activeTuner == 7) {
                AbstractTuner.logTunerMain.log(1000000, 65800);
                return;
            }
            if (TunerStatus.scanModeIsActive) {
                if (TunerStatus.startingScanFrequency != activeStation.frequency) {
                    TunerStatus.startingScanFrequencyLeft = true;
                }
                if (TunerStatus.startingScanFrequency == activeStation.frequency && TunerStatus.startingScanFrequencyLeft) {
                    AppTuner.getInstance().setScanMode(false);
                }
            }
            if (this.selectStatus != 1) {
                this.guiHandler.setSelectedStation(activeStation);
                this.guiHandler.flushModelGroup();
                if (activeStation.scrollingPS && !this.guiHandler.isStationDisplayModeVar() && activeStation.pi == getActiveStation().pi) {
                    AMFMTuner.activeStation.frequency = activeStation.frequency;
                }
                else {
                    setActiveStation(activeStation);
                }
            }
            if (!activeStation.scrollingPS || this.guiHandler.isStationDisplayModeVar() || activeStation.pi != getActiveStation().pi) {
                setActiveStation(activeStation);
            }
        }
        catch (final Exception ex) {
            AbstractTuner.logTunerAmFmDSI.log(10000, ex);
        }
    }
    
    public void updateWavebandInfoList(final WavebandInfo[] array, final int n) {
        if (n != 1) {
            AbstractTuner.logTunerAmFmDSI.log(1000000, 65801);
            return;
        }
        AbstractTuner.getBandState().setAvailableWaveBands(array);
        this.guiHandler.setWavebandInfo(array);
        AbstractTuner.logTunerAmFmDSI.log(10000000, 65802);
        for (int i = 0; i < array.length; ++i) {
            AbstractTuner.logTunerAmFmDSI.log(100000000, 65764, array[i]);
        }
    }
    
    public void updateAFSwitchStatus(final boolean b, final int n) {
        if (n != 1) {
            AbstractTuner.logTunerAmFmDSI.log(1000000, 65803);
            return;
        }
        AbstractTuner.getModelPool().tunSetupFMStationTraceChoice.setValue(b ? 0 : 1);
        AbstractTuner.logTunerAmFmDSI.log(10000000, 65804, b);
    }
    
    public void updateREGSwitchStatus(final int regMode, final int n) {
        if (n != 1) {
            AbstractTuner.logTunerAmFmDSI.log(1000000, 65805);
            return;
        }
        AbstractTuner.getTunerSetup().setRegMode(regMode);
        AbstractTuner.logTunerAmFmDSI.log(10000000, 65806, regMode);
    }
    
    public void tuneWavebandStatus(final int n) {
        AbstractTuner.logTunerAmFmDSI.log(10000000, 65807, n);
    }
    
    public void tuneFrequencyStepsStatus(final int n) {
    }
    
    public void selectStationStatus(final int selectStatus) {
        try {
            AbstractTuner.logTunerAmFmDSI.log(10000000, 65808, selectStatus);
            if (selectStatus != 1) {
                if (TunerStatus.scanModeIsActive) {
                    AppTuner.getInstance().scanNms(TunerConfiguration.getTimeIntervallScanMode());
                }
                this.guiHandler.setSelectedStation(AMFMTuner.lastStationUpdate);
                this.guiHandler.flushModelGroup();
                setActiveStation(AMFMTuner.lastStationUpdate);
                if (selectStatus == 2) {
                    this.initialTuneDone = true;
                }
            }
            this.selectStatus = selectStatus;
            this.updateVolumelock();
        }
        catch (final Exception ex) {
            AbstractTuner.logTunerAmFmDSI.log(10000, ex);
        }
    }
    
    public void seekStationStatus(final int n) {
        AbstractTuner.logTunerAmFmDSI.log(10000000, 65809, n);
        if (n == 1) {
            TunerStatus.seekActive = true;
        }
        else {
            this.seekAbortedCalled = false;
            TunerStatus.seekActive = false;
            if (TunerStatus.scanModeIsActive) {
                AppTuner.getInstance().scanNms(TunerConfiguration.getTimeIntervallScanMode());
            }
        }
    }
    
    public void autostoreStatus(final int n) {
        AbstractTuner.logTunerAmFmDSI.log(10000000, 65810, n);
        final TunerModelBank modelPool = AbstractTuner.getModelPool();
        if (n != 1) {
            this.autostoreAbortRequested = false;
            TunerStatus.autostoreActive = false;
            if (Utilities.isNAR() && getActiveStation().waveband != 1) {
                modelPool.combiStationNameLabel.setText(Long.toString(getActiveStation().frequency));
            }
            else if (getActiveStation().getName() != null) {
                modelPool.combiStationNameLabel.setText(getActiveStation().getName());
            }
            else {
                modelPool.combiStationNameLabel.setText(Long.toString(getActiveStation().frequency));
            }
            modelPool.tunAutostoreActiveChoice.setValue(0);
            modelPool.storeCompleteChoice.setStatus(1);
            modelPool.storeAbortButton.fireEvent(0);
            modelPool.storeAbortButton.fireEvent(1);
        }
        else {
            TunerStatus.autostoreActive = true;
            modelPool.tunAutostoreActiveChoice.setValue(1);
            modelPool.storeCompleteChoice.setStatus(0);
            this.guiHandler.flushModelGroup();
            modelPool.autostoreButton.fireEvent(0);
            if (!TunerStatus.combiMemListActive) {
                modelPool.autostoreButton.fireEvent(1);
            }
        }
        this.updateVolumelock();
    }
    
    public void amfmSelected(final int n) {
        TunerAudioMgmt.getInstance().requestAudioChannel(n);
    }
    
    public void updateLinkingUsageStatus(final int n, final int n2) {
        if (n2 == 1) {
            AbstractTuner.logTunerAmFmDSI.log(10000000, 65811, n);
        }
    }
    
    public void updateDetectedDevice(final int n, final int n2) {
        if (n2 == 1) {
            AbstractTuner.logTunerAmFmDSI.log(10000000, 65812, n);
            if (n == 3) {
                TunerAudioMgmt.getInstance().restoreEntertainmentAudio();
                final int activeTuner = AbstractTuner.getBandState().getActiveTuner();
                if (activeTuner == 1 || activeTuner == 2 || activeTuner == 3) {
                    this.guiHandler.occupyCommonModels();
                }
            }
            else if (n == 4 && Utilities.isNAR()) {
                AbstractTuner.getModelPool().hdAvailableChoice.setValue(1);
            }
        }
    }
    
    public void setComponentUsage(final boolean b) {
        int n;
        if (b) {
            n = 2;
        }
        else {
            n = 1;
        }
        if (this.dsiTuner == null) {
            return;
        }
        try {
            AbstractTuner.logTunerAmFmDSI.log(1000000, 65813, n);
            this.dsiTuner.switchLinkingDeviceUsage(n);
        }
        catch (final DSINonFatalException ex) {
            AbstractTuner.logTunerAmFmDSI.log(10000, "DSINonFatalException occured!", ex);
        }
        catch (final DSIFatalException ex2) {
            AbstractTuner.logTunerAmFmDSI.log(1000, "DSIFatalException occured!", ex2);
        }
    }
    
    public void updateStationListLW(final int[] array, final int n) {
        if (n == 1) {
            AbstractTuner.logTunerAmFmDSI.log(10000000, 65814, array.length);
            if (array.length > 0) {
                this.firstLWUpdate = false;
                BandListHandler.lwAutostoreDone = true;
            }
            else if (this.firstLWUpdate) {
                this.firstLWUpdate = false;
            }
            else {
                BandListHandler.lwAutostoreDone = true;
            }
            this.guiHandler.setRawAMList(array, 4);
        }
    }
    
    public void updateStationListMW(final int[] array, final int n) {
        if (n == 1) {
            AbstractTuner.logTunerAmFmDSI.log(10000000, 65815, array.length);
            if (array.length > 0) {
                this.firstMWUpdate = false;
                BandListHandler.mwAutostoreDone = true;
            }
            else if (this.firstMWUpdate) {
                this.firstMWUpdate = false;
            }
            else {
                BandListHandler.mwAutostoreDone = true;
            }
            this.guiHandler.setRawAMList(array, 3);
        }
    }
    
    public void selectTIStation(final long frequency, final int n) {
        AbstractTuner.logTunerHMI.log(10000000, 65816, frequency, n);
        if (!this.tiMode) {
            this.tiBackupComp = AbstractTuner.getBandState().getActiveTuner();
            if (this.tiBackupComp == 1 || this.tiBackupComp == 3 || this.tiBackupComp == 2) {
                this.tiBackupStation = getActiveStation();
            }
            this.tiMode = true;
        }
        getActiveStationMW().frequency = frequency;
        getActiveStationMW().name = Utilities.kHzToMHz(frequency) + " kHz";
        AbstractTuner.getBandState().switchBand(2, false, true, false);
    }
    
    public void resetTIStation() {
        this.tiMode = false;
        if (this.tiBackupComp != -1) {
            AbstractTuner.logTunerHMI.log(10000000, 65817);
            if (this.tiBackupStation != null) {
                switch (this.tiBackupStation.waveband) {
                    case 1: {
                        setActiveStationFM(this.tiBackupStation);
                        break;
                    }
                    case 3: {
                        setActiveStationMW(this.tiBackupStation);
                        break;
                    }
                    case 4: {
                        setActiveStationLW(this.tiBackupStation);
                        break;
                    }
                    default:
                }
            }
            AbstractTuner.getBandState().switchBand(this.tiBackupComp, false, false, false);
            this.tiBackupComp = -1;
            this.tiBackupStation = null;
        }
    }
    
    public void cancelTimer(final Timer timer) {
    }
    
    public void fireTimer(final Timer timer) {
        if (timer.equals(this.hdNameKillTimer)) {
            if (AMFMTuner.hdNameHandler.removeStationName(AMFMTuner.activeStation.frequency) && AMFMTuner.activeStation.waveband == 3) {
                AbstractTuner.logTunerAmFmDSI.log(10000000, "calling updateSelectedStation because removed StationName");
                this.updateSelectedStation(new Station(null, AMFMTuner.activeStation.frequency, 0, (short)0, (short)0, 3, false, false, false, false, false, false), 1);
            }
        }
        else if (timer.equals(this.hdIconTimer)) {
            AbstractTuner.logTunerAmFmHD.log(10000000, "hdIconTimer fired");
            if (AbstractTuner.getBandState().getActiveTuner() == 1) {
                AMFMTuner.hdStateFM.doUpdate();
            }
            else {
                AMFMTuner.hdStateAM.doUpdate();
            }
        }
    }
    
    public void updateVolumelock() {
        final int activeTuner = AbstractTuner.getBandState().getActiveTuner();
        switch (activeTuner) {
            case 1: {
                if (TunerStatus.hdModeOn && (TunerStatus.volumeLockFm || this.selectStatus == 1)) {
                    AbstractTuner.logTunerAudio.log(10000000, "AMFMTuner.updateVolumelock() FM --> lock volume");
                    TunerAudioMgmt.getInstance().lockVolume(activeTuner);
                    break;
                }
                AbstractTuner.logTunerAudio.log(10000000, "AMFMTuner.updateVolumelock() FM --> unlock volume");
                TunerAudioMgmt.getInstance().unlockVolume(activeTuner);
                break;
            }
            case 2:
            case 3: {
                AbstractTuner.logTunerAudio.log(10000000, "AMFMTuner.updateVolumelock() MW/LW --> autostoreActive:%1", TunerStatus.autostoreActive);
                if (TunerStatus.autostoreActive) {
                    TunerAudioMgmt.getInstance().lockVolume(activeTuner);
                    break;
                }
                TunerAudioMgmt.getInstance().unlockVolume(activeTuner);
                break;
            }
            default: {
                AbstractTuner.logTunerAudio.log(1000000, "AMFMTuner.updateVolumelock() --> ignore call (active band %1 isn't FM/MW/LW)", activeTuner);
                break;
            }
        }
    }
    
    public static void setActiveStation(final Station activeStation) {
        AMFMTuner.activeStation = activeStation;
    }
    
    public static Station getActiveStation() {
        return AMFMTuner.activeStation;
    }
    
    public static HDStatusHandler getHDStatusHandlerFM() {
        return AMFMTuner.hdStateFM;
    }
    
    public static HDStatusHandler getHDStatusHandlerAM() {
        return AMFMTuner.hdStateAM;
    }
    
    public static HDStationNameHandler getHDStationNameHandler() {
        return AMFMTuner.hdNameHandler;
    }
    
    public static void setActiveStationFM(final Station activeStationFM) {
        AMFMTuner.activeStationFM = activeStationFM;
    }
    
    public static Station getActiveStationFM() {
        return AMFMTuner.activeStationFM;
    }
    
    public static void setActiveStationMW(final Station activeStationMW) {
        AMFMTuner.activeStationMW = activeStationMW;
    }
    
    public static Station getActiveStationMW() {
        return AMFMTuner.activeStationMW;
    }
    
    public static void setActiveStationLW(final Station activeStationLW) {
        AMFMTuner.activeStationLW = activeStationLW;
    }
    
    public static Station getActiveStationLW() {
        return AMFMTuner.activeStationLW;
    }
    
    public void updateAdditionalStationInfo(final AdditionalStationInfo additionalStationInfo, final int n) {
        try {
            if (n != 1) {
                AbstractTuner.logTunerAmFmHD.log(1000000, "Received invalid additional station info");
                return;
            }
            AbstractTuner.logTunerAmFmHD.log(1000000, "AMFMTuner#updateAdditionalStationInfo: %1", additionalStationInfo);
            additionalStationInfo.programsAvailable |= additionalStationInfo.programPlaying;
            boolean running = false;
            if (this.hdIconTimer != null) {
                running = this.hdIconTimer.isRunning();
            }
            if (AMFMTuner.activeStation.waveband == 1) {
                AMFMTuner.hdStateFM.setHDInfo(additionalStationInfo, running, false);
            }
            else if (AMFMTuner.activeStation.waveband == 3) {
                AMFMTuner.hdStateAM.setHDInfo(additionalStationInfo, running, false);
            }
        }
        catch (final Exception ex) {
            AbstractTuner.logTunerAmFmDSI.log(10000, ex);
        }
    }
    
    public void updateHDMode(final int n, final int n2) {
        try {
            if (n2 != 1) {
                AbstractTuner.logTunerAmFmHD.log(1000000, "Received invalid HD mode");
                return;
            }
            AbstractTuner.logTunerAmFmHD.log(10000000, "AMFMTuner.updateHDMode = %1", n);
            if (n == 2) {
                AbstractTuner.getModelPool().tunSetupHDStatusChoice.setValue(1);
                TunerStatus.hdModeOn = false;
                TunerStatus.volumeLockFm = false;
                getHDStatusHandlerFM().resetHD();
                AbstractTuner.logTunerAmFmList.log(10000000, "AMFMTuner.updateHDMode: calling updateStationList");
                this.storeFmList = false;
                if (this.lastFMStationList != null) {
                    this.updateStationList(this.lastFMStationList, 1);
                }
                this.storeFmList = true;
            }
            else {
                AbstractTuner.getModelPool().tunSetupHDStatusChoice.setValue(0);
                TunerStatus.hdModeOn = true;
                AbstractTuner.logTunerAmFmList.log(10000000, "AMFMTuner.updateHDMode: calling updateStationList");
                this.storeFmList = false;
                if (this.lastFMStationList != null) {
                    this.updateStationList(this.lastFMStationList, 1);
                }
                this.storeFmList = true;
            }
        }
        catch (final Exception ex) {
            AbstractTuner.logTunerAmFmDSI.log(10000, ex);
        }
    }
    
    public void updateHDPSDInfo(final HDPSDInfo hdpsdInfo, final int n) {
        try {
            if (n != 1) {
                AbstractTuner.logTunerAmFmHD.log(1000000, "Received invalid updateHDPSDInfo");
                return;
            }
            AbstractTuner.logTunerAmFmHD.log(10000000, "AMFMTuner.updateHDPSDInfo = %1", hdpsdInfo);
            if (AMFMTuner.activeStation.waveband == 1) {
                AMFMTuner.hdStateFM.setPSDInfo(hdpsdInfo);
            }
            else if (AMFMTuner.activeStation.waveband == 3) {
                AMFMTuner.hdStateAM.setPSDInfo(hdpsdInfo);
            }
        }
        catch (final Exception ex) {
            AbstractTuner.logTunerAmFmDSI.log(10000, ex);
        }
    }
    
    public static void setRequestedHDChannel(final int requestedHDChannel) {
        AMFMTuner.requestedHDChannel = requestedHDChannel;
    }
    
    private void restartHdNameKillTimer() {
        if (TunerStatus.hdModeOn) {
            if (this.hdNameKillTimer == null) {
                this.hdNameKillTimer = new Timer("HdNameKillTimer", 5, AbstractTuner.logTunerTimer, this, 20000L, true);
            }
            this.hdNameKillTimer.restart();
        }
    }
    
    private void cancelHdNameKillTimer() {
        if (this.hdNameKillTimer != null) {
            this.hdNameKillTimer.cancel();
        }
    }
    
    private void restartHdIconTimer() {
        if (this.hdIconTimer == null) {
            this.hdIconTimer = new Timer("HdIconTimer", 5, AbstractTuner.logTunerTimer, this, 7500L, true);
        }
        this.hdIconTimer.restart();
    }
    
    private void cancelHdIconTimer() {
        if (this.hdIconTimer != null) {
            this.hdIconTimer.cancel();
        }
    }
    
    public int getSelectStatus() {
        if (this.initialTuneDone) {
            return this.selectStatus;
        }
        return 2;
    }
    
    static {
        AMFMTuner.activeStation = new Station();
        AMFMTuner.activeStationFM = new Station();
        AMFMTuner.activeStationMW = new Station();
        AMFMTuner.activeStationLW = new Station();
        AMFMTuner.requestedHDChannel = 1;
        AMFMTuner.hdStateFM = new HDStatusHandler();
        AMFMTuner.hdStateAM = new HDStatusHandler();
        AMFMTuner.hdNameHandler = new HDStationNameHandler();
        AMFMTuner.lastStationUpdate = new Station();
    }
}
