// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.tuner.app;

import de.audi.atip.storage.StorageUtils;
import de.audi.atip.util.SimpleIntIntMap;
import de.audi.tghu.tuner.ifc.ISimpleTuner;
import de.audi.atip.hmi.model.ObjectListCell;
import de.audi.atip.hmi.model.LongListCell;
import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.atip.hmi.model.ListCell;
import org.dsi.ifc.sdarstuner.StationInfo;
import org.dsi.ifc.dabtuner.EnsembleInfo;
import org.dsi.ifc.dabtuner.ServiceInfo;
import de.audi.atip.storage.StorageManager;
import de.audi.atip.storage.NoSuchDataException;
import de.audi.atip.timer.Timer;
import org.dsi.ifc.amfmtuner.Station;
import de.audi.atip.timer.TimerListener;
import de.audi.tghu.tuner.app.AbstractListHandler;
import de.audi.tghu.tuner.app.AbstractTuner;
import de.audi.tghu.tuner.app.TunerConfiguration;
import de.audi.tghu.tuner.app.TunerObjectContainer;
import de.audi.tghu.tuner.app.TunerProxyManager;
import de.audi.tghu.tuner.app.TunerSetupHandler;
import de.audi.tghu.tuner.app.TunerStatus;
import de.audi.tghu.tuner.app.Utilities;

public class TunerStorage implements TimerListener
{
    private static final int NAMESPACE;
    private static final int TUNER_APP = 1;
    private static final int TUNER_LASTMODE = 1;
    private static final int TUNER_LASTSTATION = 2;
    private static final int TUNER_FMSTATIONSORT = 4;
    private static final int TUNER_MEMORYLIST = 5;
    private static final int TUNER_AM_FM_SETUP = 6;
    private static final int TUNER_TA = 7;
    private static final int TUNER_DABLM = 8;
    private static final int TUNER_DAB_LAST_SERVICE = 9;
    private static final int TUNER_SDARS_LAST_STATION = 10;
    private static final int TUNER_SDARS_SETUP = 11;
    private static final int TUNER_DAB_SETUP = 12;
    private static final int TUNER_STATIONDISPLAYMODE = 13;
    private static final int TUNER_SDARS_ACTIVATIONSTATE = 14;
    private static final int TUNER_DABLM_KEY = 1;
    private static final int TUNER_DABLM_VALUE = 2;
    private static final int TUNER_MEM_NAME = 1;
    private static final int TUNER_MEM_FREQ = 2;
    private static final int TUNER_MEM_COMPONENTID = 3;
    private static final int TUNER_MEM_VE = 4;
    private static final int TUNER_MEM_FREQNAME = 5;
    private static final int TUNER_MEM_ABREV_MATRIX_SERVICE = 6;
    private static final int TUNER_MEM_ABREV_MATRIX_ENSEMBLE = 7;
    private static final int TUNER_MEM_PI = 8;
    private static final int TUNER_MEM_HD_CHANNEL = 9;
    private static final int[] TUNER_LASTMODE_MODE;
    private static final int[] TUNER_SETUP_STATION_SORT_MODE;
    private static final int[] TUNER_LASTSTATIONS;
    private static final int[] TUNER_LASTSTATION_NAME;
    private static final int[] TUNER_DAB_LASTSERVICE_SID;
    private static final int[] TUNER_DAB_LASTSERVICE_ENSID;
    private static final int[] TUNER_DAB_LASTSERVCIE_SERVICE_NAME_FULL;
    private static final int[] TUNER_DAB_LASTSERVICE_ENSECC;
    private static final int[] TUNER_DAB_LASTSERVICE_ENS_NAME;
    private static final int[] TUNER_DAB_LASTSERVICE_ENS_ABM;
    private static final int[] TUNER_DAB_LASTSERVICE_SERVICE_ABM;
    private static final int[] TUNER_SDARS_ACTIVATION_STATE_VALUE;
    private static final int[] TUNER_SDARS_LASTSERVCIE_STNUM;
    private static final int[] TUNER_SDARS_LASTSERVCIE_SID;
    private static final int[] TUNER_SDARS_LASTSERVCIE_STNAME;
    private static final int[] TUNER_SDARS_LASTSERVCIE_CATID;
    private static final int[] TUNER_MEMORYLIST_SIZE;
    private static final int[] TUNER_MEMORYLIST_NAME;
    private static final int[] TUNER_MEMORYLIST_FREQ;
    private static final int[] TUNER_MEMORYLIST_PI;
    private static final int[] TUNER_MEMORYLIST_HD_CHANNEL;
    private static final int[] TUNER_MEMORYLIST_COMPONENTID;
    private static final int[] TUNER_MEMORYLIST_VE;
    private static final int[] TUNER_MEMORYLIST_FREQNAME;
    private static final int[] TUNER_MEMORYLIST_ABREV_MATRIX_ENSEMBLE;
    private static final int[] TUNER_MEMORYLIST_ABREV_MATRIX_SERVICE;
    private static final int[] TUNER_TA_SETUP;
    private static final int[] TUNER_STATIONDISPLAYMODE_SETUP;
    private static final int[] TUNER_AMFM_SETUP_LIST;
    private static final int[] TUNER_SDARS_SETUP_LIST;
    private static final int[] TUNER_DAB_SETUP_LIST;
    private static final int[] TUNER_DABLM_SIZE;
    private static final int[] TUNER_DABLM_KEYS;
    private static final int[] TUNER_DABLM_VALUES;
    public static final int INDEX_FM = 0;
    public static final int INDEX_MW = 1;
    public static final int INDEX_LW = 2;
    private static final int INDEX_FM_FREQ = 0;
    private static final int INDEX_FM_PI = 1;
    private static final int INDEX_MW_FREQ = 2;
    private static final int INDEX_LW_FREQ = 3;
    private static final int INDEX_FM_RDS = 4;
    private static final int INDEX_FM_HDX = 5;
    private static final int INDEX_FM_HD_ON = 6;
    private final Station[] stations;
    private Timer flushTimer;
    private boolean flushRequested;
    boolean amFmSetupProcessed;
    int lastMode;
    private int lastHDChannel;
    private boolean earlyHDMode;
    
    public TunerStorage() {
        this.stations = new Station[3];
        this.flushTimer = null;
        this.flushRequested = false;
        this.amFmSetupProcessed = false;
        this.lastMode = 1;
        this.lastHDChannel = 1;
        this.earlyHDMode = false;
    }
    
    public int loadLastMode() {
        this.lastMode = 1;
        final StorageManager storageManager = Utilities.getStorageManager();
        if (storageManager == null) {
            AbstractTuner.logTunerMain.log(10000, 65664);
        }
        else {
            try {
                this.lastMode = storageManager.getInt(TunerStorage.TUNER_LASTMODE_MODE, 1);
                if (this.lastMode == 4 || this.lastMode > 7) {
                    this.lastMode = 1;
                }
            }
            catch (final NoSuchDataException ex) {
                AbstractTuner.logTunerMain.log(10000, 65665, ex);
            }
        }
        AbstractTuner.logTunerMain.log(1000000, 65666, this.lastMode);
        return this.lastMode;
    }
    
    public int loadStationSortMode() {
        final StorageManager storageManager = Utilities.getStorageManager();
        if (storageManager == null) {
            AbstractTuner.logTunerMain.log(10000, 65664);
        }
        else {
            try {
                this.lastMode = storageManager.getInt(TunerStorage.TUNER_SETUP_STATION_SORT_MODE, 0);
            }
            catch (final NoSuchDataException ex) {
                AbstractTuner.logTunerMain.log(10000, 65667, ex);
            }
        }
        AbstractTuner.logTunerMain.log(1000000, 65668, this.lastMode);
        return this.lastMode;
    }
    
    public Station[] loadLastAMFMStations() {
        final StorageManager storageManager = Utilities.getStorageManager();
        if (storageManager == null) {
            AbstractTuner.logTunerMain.log(10000, 65669);
        }
        else {
            try {
                final int[] intArray = storageManager.getIntArray(TunerStorage.TUNER_LASTSTATIONS, new int[] { 88300, 0, 540, 153, 0, 0, 0 });
                this.stations[0] = new Station();
                this.stations[0].frequency = intArray[0];
                this.stations[0].pi = intArray[1];
                this.stations[0].waveband = 1;
                this.stations[0].name = Utilities.kHzToMHz(intArray[0]) + " MHz";
                if (intArray.length == 7) {
                    this.stations[0].rds = (intArray[4] == 1);
                    this.lastHDChannel = intArray[5];
                    this.earlyHDMode = (intArray[6] == 1);
                    AbstractTuner.logTunerAmFmDSI.log(1000000, "lastHDChannel %1", this.lastHDChannel);
                    AbstractTuner.logTunerAmFmDSI.log(1000000, "earlyHDMode %1", this.earlyHDMode);
                }
                else if (intArray.length == 6) {
                    this.stations[0].rds = (intArray[4] == 1);
                    this.lastHDChannel = intArray[5];
                    AbstractTuner.logTunerAmFmDSI.log(1000000, "lastHDChannel %1", this.lastHDChannel);
                }
                else if (intArray.length == 5) {
                    this.stations[0].rds = (intArray[4] == 1);
                    this.lastHDChannel = 1;
                }
                else {
                    if (Utilities.isNAR()) {
                        this.stations[0].rds = false;
                    }
                    else {
                        this.stations[0].rds = true;
                    }
                    this.lastHDChannel = 1;
                }
                this.stations[1] = new Station();
                this.stations[1].frequency = intArray[2];
                this.stations[1].waveband = 3;
                this.stations[2] = new Station();
                this.stations[2].frequency = intArray[3];
                this.stations[2].waveband = 4;
                this.stations[0].name = storageManager.getString(TunerStorage.TUNER_LASTSTATION_NAME, "");
            }
            catch (final Exception ex) {
                AbstractTuner.logTunerMain.log(10000, 65670, ex);
            }
        }
        AbstractTuner.logTunerMain.log(1000000, 65671);
        return this.stations;
    }
    
    public Object[] loadLastDABService() {
        final ServiceInfo serviceInfo = new ServiceInfo();
        final EnsembleInfo ensembleInfo = new EnsembleInfo();
        ensembleInfo.FullName = "";
        ensembleInfo.ShortName = "";
        serviceInfo.FullName = "Service";
        serviceInfo.ShortName = "Service";
        serviceInfo.PTYCodes = new byte[0];
        final StorageManager storageManager = Utilities.getStorageManager();
        if (storageManager == null) {
            AbstractTuner.logTunerMain.log(10000, 65669);
        }
        else {
            try {
                serviceInfo.SID = storageManager.getInt(TunerStorage.TUNER_DAB_LASTSERVICE_SID, 0);
                serviceInfo.EnsID = storageManager.getInt(TunerStorage.TUNER_DAB_LASTSERVICE_ENSID, 0);
                serviceInfo.AbbreviationMatrix = storageManager.getInt(TunerStorage.TUNER_DAB_LASTSERVICE_SERVICE_ABM, 255);
                ensembleInfo.EnsID = serviceInfo.EnsID;
                serviceInfo.EnsECC = (short)storageManager.getInt(TunerStorage.TUNER_DAB_LASTSERVICE_ENSECC, 0);
                ensembleInfo.EnsECC = serviceInfo.EnsECC;
                serviceInfo.FullName = storageManager.getString(TunerStorage.TUNER_DAB_LASTSERVCIE_SERVICE_NAME_FULL, "");
                serviceInfo.ShortName = Utilities.getShortName(serviceInfo.FullName, serviceInfo.AbbreviationMatrix);
                ensembleInfo.FullName = storageManager.getString(TunerStorage.TUNER_DAB_LASTSERVICE_ENS_NAME, "");
                if (ensembleInfo.FullName == null) {
                    ensembleInfo.FullName = "";
                }
                ensembleInfo.AbbreviationMatrix = storageManager.getInt(TunerStorage.TUNER_DAB_LASTSERVICE_ENS_ABM, 15);
                ensembleInfo.ShortName = Utilities.getShortName(ensembleInfo.FullName, ensembleInfo.AbbreviationMatrix);
            }
            catch (final Exception ex) {
                AbstractTuner.logTunerMain.log(10000, 65670, ex);
            }
        }
        AbstractTuner.logTunerMain.log(1000000, 65672, serviceInfo);
        AbstractTuner.logTunerMain.log(1000000, 65673, ensembleInfo);
        final Object[] array = new Object[2];
        array[0] = serviceInfo;
        array[1] = ensembleInfo;
        return array;
    }
    
    public StationInfo loadLastSDARSStation() {
        final StationInfo stationInfo = new StationInfo();
        final StorageManager storageManager = Utilities.getStorageManager();
        if (storageManager == null) {
            AbstractTuner.logTunerMain.log(10000, 65669);
        }
        else {
            try {
                stationInfo.SID = (short)storageManager.getInt(TunerStorage.TUNER_SDARS_LASTSERVCIE_SID, 0);
                stationInfo.StationNumber = (short)storageManager.getInt(TunerStorage.TUNER_SDARS_LASTSERVCIE_STNUM, 0);
                stationInfo.CategoryNumber = (short)storageManager.getInt(TunerStorage.TUNER_SDARS_LASTSERVCIE_CATID, 0);
                stationInfo.ShortLabel = storageManager.getString(TunerStorage.TUNER_SDARS_LASTSERVCIE_STNAME, "Service 1");
                stationInfo.FullLabel = stationInfo.ShortLabel;
                stationInfo.Subsription = 2;
            }
            catch (final Exception ex) {
                AbstractTuner.logTunerMain.log(10000, 65670, ex);
            }
        }
        AbstractTuner.logTunerMain.log(1000000, 65674);
        return stationInfo;
    }
    
    private ListCell[] getMemoryListRow(String s, String shortLabel, final int n, final int ensID, int n2, final int n3, final int abbreviationMatrix, final int n4, final int n5, final int n6) {
        if (s == null) {
            s = "";
        }
        if (shortLabel == null) {
            shortLabel = "";
        }
        final ListCell[] array = new ListCell[16];
        array[0] = new TextListCell(s);
        if (n2 == 0) {
            n2 = 8;
        }
        array[1] = new IntegerListCell(n2);
        array[2] = new LongListCell(n);
        array[3] = new IntegerListCell(n3);
        array[4] = new IntegerListCell(ensID);
        array[5] = new IntegerListCell(abbreviationMatrix);
        array[6] = new IntegerListCell(n4);
        array[8] = new TextListCell((n5 < 9) ? ("0" + (n5 + 1) + ":") : (Integer.toString(n5 + 1) + ":"));
        array[11] = new IntegerListCell(1);
        array[10] = AbstractTuner.getMemoryState().getRsCell(false);
        TunerObjectContainer tunerObjectContainer = new TunerObjectContainer();
        switch (n2) {
            case 5:
                ServiceInfo object = new ServiceInfo();
                object.AbbreviationMatrix = abbreviationMatrix;
                object.EnsID = ensID;
                object.PTYCodes = new byte[0];
                object.SID = n;
                object.FullName = s;
                object.ShortName = Utilities.getShortName(s, abbreviationMatrix);
                tunerObjectContainer.object = object;
                tunerObjectContainer.type = 0;
                break;
            case 7:
                StationInfo object2 = new StationInfo();
                object2.ShortLabel = shortLabel;
                object2.FullLabel = s;
                object2.StationNumber = (short)abbreviationMatrix;
                object2.SID = (short)ensID;
                object2.Subsription = 2;
                tunerObjectContainer.object = object2;
                tunerObjectContainer.type = 5;
                array[11] = new IntegerListCell(1);
                array[10] = new IntegerListCell(1);
                break;
            case 1:
            case 2:
            case 3:
            case 4:
                final boolean rds = abbreviationMatrix == 1;
                tunerObjectContainer.object = new Station(s, n, ensID, (short)0, (short)0, AbstractTuner.getWavebandByComponentId(n2), rds, false, false, false, false, false);
                tunerObjectContainer.type = 3;
                break;
            default: {
                tunerObjectContainer = null;
                break;
            }
        }
        array[7] = new ObjectListCell(tunerObjectContainer);
        array[9] = new TextListCell(shortLabel);
        array[14] = new IntegerListCell(n6);
        final String hdExtension = this.getHdExtension(n6, n2);
        if (n6 == 0) {
            array[15] = ISimpleTuner.emptyTextListCell;
        }
        else {
            array[15] = new TextListCell(hdExtension);
            array[10] = AbstractTuner.getMemoryState().getRsCellHd();
        }
        return array;
    }
    
    private String getHdExtension(final int n, final int n2) {
        String s = "";
        if (n2 == 1) {
            switch (n) {
                case 1: {
                    s = "HD1";
                    break;
                }
                case 2: {
                    s = "HD2";
                    break;
                }
                case 4: {
                    s = "HD3";
                    break;
                }
                case 8: {
                    s = "HD4";
                    break;
                }
                case 16: {
                    s = "HD5";
                    break;
                }
                case 32: {
                    s = "HD6";
                    break;
                }
                case 64: {
                    s = "HD7";
                    break;
                }
                case 128: {
                    s = "HD8";
                    break;
                }
                default: {
                    break;
                }
            }
        }
        else if (n2 == 2 && n == 1) {
            s = "HD";
        }
        return s;
    }
    
    public void loadMemoryList() {
        final StorageManager storageManager = Utilities.getStorageManager();
        AbstractTuner.getMemoryState().stationsInList = 0;
        if (storageManager == null) {
            AbstractTuner.logTunerMain.log(10000, 65675);
            AbstractTuner.getMemoryState().initDefaultList();
        }
        else {
            try {
                int n = storageManager.getInt(TunerStorage.TUNER_MEMORYLIST_SIZE, 0);
                AbstractTuner.logTunerMain.log(10000000, 65676, n);
                if (n > 50) {
                    n = 50;
                }
                if (n > 0) {
                    final int[] array = new int[50];
                    final int[] array2 = new int[50];
                    final String[] array3 = new String[50];
                    for (int i = 0; i < 50; ++i) {
                        array2[i] = -1;
                        array3[i] = "";
                    }
                    final String[] stringArray = storageManager.getStringArray(TunerStorage.TUNER_MEMORYLIST_NAME, array3);
                    final String[] stringArray2 = storageManager.getStringArray(TunerStorage.TUNER_MEMORYLIST_FREQNAME, array3);
                    final int[] intArray = storageManager.getIntArray(TunerStorage.TUNER_MEMORYLIST_FREQ, array);
                    final int[] intArray2 = storageManager.getIntArray(TunerStorage.TUNER_MEMORYLIST_PI, array);
                    final int[] intArray3 = storageManager.getIntArray(TunerStorage.TUNER_MEMORYLIST_COMPONENTID, array);
                    final int[] intArray4 = storageManager.getIntArray(TunerStorage.TUNER_MEMORYLIST_VE, array2);
                    AbstractTuner.logTunerDd.log(10000000, 65677, intArray4);
                    final int[] intArray5 = storageManager.getIntArray(TunerStorage.TUNER_MEMORYLIST_ABREV_MATRIX_SERVICE, array);
                    final int[] intArray6 = storageManager.getIntArray(TunerStorage.TUNER_MEMORYLIST_ABREV_MATRIX_ENSEMBLE, array);
                    final int[] intArray7 = storageManager.getIntArray(TunerStorage.TUNER_MEMORYLIST_HD_CHANNEL, array);
                    n = stringArray.length;
                    AbstractTuner.getModelPool().memoryList.clear();
                    for (int j = 0; j < n; ++j) {
                        final ListCell[] memoryListRow = this.getMemoryListRow(stringArray[j], stringArray2[j], intArray[j], intArray2[j], intArray3[j], intArray4[j], intArray5[j], intArray6[j], j, intArray7[j]);
                        AbstractTuner.logTunerDd.log(10000000, 65678, ((TextListCell)memoryListRow[8]).getText(), ((IntegerListCell)memoryListRow[3]).getValue());
                        AbstractTuner.getModelPool().memoryList.addRow(memoryListRow);
                        if (intArray3[j] < 8) {
                            AbstractTuner.getMemoryState().convertToCombiListRow(memoryListRow);
                            ++AbstractTuner.getMemoryState().stationsInList;
                            AbstractTuner.getModelPool().combiMemoryList.addRow(memoryListRow);
                        }
                    }
                }
                for (int k = n; k < 50; ++k) {
                    final ListCell[] row = this.getMemoryListRow("", "", -1, -1, 8, -1, -1, -1, k, 0);
                    AbstractTuner.getModelPool().memoryList.addRow(row);
                }
            }
            catch (final Exception ex) {
                AbstractTuner.logTunerMain.log(1000000, 65679, ex);
                AbstractTuner.getMemoryState().initDefaultList();
            }
        }
        AbstractTuner.logTunerMain.log(1000000, 65680);
    }
    
    public int[] loadAMFMSetup() {
        final StorageManager storageManager = Utilities.getStorageManager();
        if (storageManager == null) {
            AbstractTuner.logTunerMain.log(10000, 65681);
        }
        else {
            try {
                final int[] intArray = storageManager.getIntArray(TunerStorage.TUNER_AMFM_SETUP_LIST, TunerConfiguration.getDefaultSetup());
                AbstractTuner.logTunerMain.log(10000000, "Tuner AMFM setup loaded: %1", intArray);
                return intArray;
            }
            catch (final Exception ex) {
                AbstractTuner.logTunerMain.log(10000000, 65683);
            }
        }
        return new int[0];
    }
    
    public int loadTASetup() {
        final StorageManager storageManager = Utilities.getStorageManager();
        if (storageManager == null) {
            AbstractTuner.logTunerMain.log(10000, 65681);
        }
        else {
            try {
                final int int1 = storageManager.getInt(TunerStorage.TUNER_TA_SETUP, 6);
                AbstractTuner.logTunerMain.log(10000, "Tuner TA setup loaded: %1", int1);
                return int1;
            }
            catch (final Exception ex) {
                AbstractTuner.logTunerMain.log(10000000, "TA setup loading failed");
            }
        }
        return 6;
    }
    
    public int loadStationDisplayMode() {
        final StorageManager storageManager = Utilities.getStorageManager();
        if (storageManager == null) {
            AbstractTuner.logTunerMain.log(10000, 65681);
        }
        else {
            try {
                final int int1 = storageManager.getInt(TunerStorage.TUNER_STATIONDISPLAYMODE_SETUP, 0);
                AbstractTuner.logTunerMain.log(10000, "Tuner Station name display mode loaded: %1", int1);
                return int1;
            }
            catch (final Exception ex) {
                AbstractTuner.logTunerMain.log(10000000, "Station name display mode loading failed");
            }
        }
        return 0;
    }
    
    public int loadSDARSActivationState() {
        final StorageManager storageManager = Utilities.getStorageManager();
        if (storageManager == null) {
            AbstractTuner.logTunerMain.log(10000, 65681);
        }
        else {
            try {
                final int int1 = storageManager.getInt(TunerStorage.TUNER_SDARS_ACTIVATION_STATE_VALUE, 1);
                AbstractTuner.logTunerMain.log(10000, "SDARS Activation state loaded: %1", int1);
                return int1;
            }
            catch (final Exception ex) {
                AbstractTuner.logTunerMain.log(10000000, "Failed loading tuner activation state");
            }
        }
        return 1;
    }
    
    public int[] loadSDARSetup() {
        final StorageManager storageManager = Utilities.getStorageManager();
        if (storageManager == null) {
            AbstractTuner.logTunerMain.log(10000, 65681);
        }
        else {
            try {
                final int[] intArray = storageManager.getIntArray(TunerStorage.TUNER_SDARS_SETUP_LIST, new int[] { 0, 0, 0, 1 });
                AbstractTuner.logTunerMain.log(10000000, 65684, intArray);
                return intArray;
            }
            catch (final Exception ex) {
                AbstractTuner.logTunerMain.log(10000000, 65685);
            }
        }
        return new int[4];
    }
    
    public void storeLastMode(final int lastMode) {
        AbstractTuner.logTunerMain.log(10000000, 65686, lastMode);
        this.lastMode = lastMode;
        final StorageManager storageManager = Utilities.getStorageManager();
        if (storageManager == null) {
            AbstractTuner.logTunerMain.log(10000, 65664);
            return;
        }
        storageManager.setInt(TunerStorage.TUNER_LASTMODE_MODE, lastMode);
        this.flushRequested = true;
    }
    
    public void storeLastStation(final Station station) {
        switch (station.waveband) {
            case 1: {
                if (AbstractListHandler.compareStation(station, this.stations[0])) {
                    return;
                }
                this.stations[0] = station;
                break;
            }
            case 4: {
                if (AbstractListHandler.compareStation(station, this.stations[2])) {
                    return;
                }
                this.stations[2] = station;
                break;
            }
            case 3: {
                if (AbstractListHandler.compareStation(station, this.stations[1])) {
                    return;
                }
                this.stations[1] = station;
                break;
            }
            default: {
                return;
            }
        }
        AbstractTuner.logTunerMain.log(100000000, 65687, station);
        final StorageManager storageManager = Utilities.getStorageManager();
        if (storageManager == null) {
            AbstractTuner.logTunerMain.log(10000, 65688);
        }
        else {
            if (!TunerStatus.hdModeOn) {
                this.lastHDChannel = 1;
            }
            final int[] lastStations = new int[7];
            lastStations[0] = (int)this.stations[0].frequency;
            lastStations[1] = this.stations[0].pi;
            lastStations[4] = this.stations[0].rds ? 1 : 0;
            lastStations[5] = this.lastHDChannel;
            lastStations[6] = TunerStatus.hdModeOn ? 1 : 0;
            lastStations[3] = (int)this.stations[2].frequency;
            lastStations[2] = (int)this.stations[1].frequency;
            storageManager.setIntArray(TunerStorage.TUNER_LASTSTATIONS, lastStations);
            storageManager.setString(TunerStorage.TUNER_LASTSTATION_NAME, this.stations[0].name);
            this.flushRequested = true;
        }
        this.flush(false);
    }
    
    public void storeLastFmHdChannel(final int lastHDChannel) {
        if (lastHDChannel == this.lastHDChannel) {
            return;
        }
        this.lastHDChannel = lastHDChannel;
        AbstractTuner.logTunerMain.log(100000000, "0x10097 /* $LOG-MSG$ Store last hdChannel: %1", lastHDChannel);
        final StorageManager storageManager = Utilities.getStorageManager();
        if (storageManager == null) {
            AbstractTuner.logTunerMain.log(10000, 65688);
        }
        else {
            final int[] lastStations = new int[7];
            lastStations[0] = (int)this.stations[0].frequency;
            lastStations[1] = this.stations[0].pi;
            lastStations[4] = this.stations[0].rds ? 1 : 0;
            lastStations[5] = this.lastHDChannel;
            lastStations[6] = TunerStatus.hdModeOn ? 1 : 0;
            lastStations[3] = (int)this.stations[2].frequency;
            lastStations[2] = (int)this.stations[1].frequency;
            storageManager.setIntArray(TunerStorage.TUNER_LASTSTATIONS, lastStations);
            storageManager.setString(TunerStorage.TUNER_LASTSTATION_NAME, this.stations[0].name);
            this.flushRequested = true;
        }
        this.flush(false);
    }
    
    public void storeLastDABService(final ServiceInfo serviceInfo, final EnsembleInfo ensembleInfo) {
        final StorageManager storageManager = Utilities.getStorageManager();
        if (storageManager == null) {
            AbstractTuner.logTunerMain.log(10000, 65688);
        }
        else {
            storageManager.setInt(TunerStorage.TUNER_DAB_LASTSERVICE_SID, (int)serviceInfo.SID);
            storageManager.setInt(TunerStorage.TUNER_DAB_LASTSERVICE_ENSID, serviceInfo.EnsID);
            storageManager.setInt(TunerStorage.TUNER_DAB_LASTSERVICE_ENSECC, serviceInfo.EnsECC);
            storageManager.setInt(TunerStorage.TUNER_DAB_LASTSERVICE_ENS_ABM, ensembleInfo.AbbreviationMatrix);
            storageManager.setInt(TunerStorage.TUNER_DAB_LASTSERVICE_SERVICE_ABM, serviceInfo.AbbreviationMatrix);
            storageManager.setString(TunerStorage.TUNER_DAB_LASTSERVICE_ENS_NAME, ensembleInfo.FullName);
            storageManager.setString(TunerStorage.TUNER_DAB_LASTSERVCIE_SERVICE_NAME_FULL, serviceInfo.FullName);
            this.flushRequested = true;
        }
    }
    
    public void storeLastSDARSService(final StationInfo stationInfo) {
        final StorageManager storageManager = Utilities.getStorageManager();
        if (storageManager == null) {
            AbstractTuner.logTunerMain.log(10000, 65689);
        }
        else {
            storageManager.setInt(TunerStorage.TUNER_SDARS_LASTSERVCIE_STNUM, stationInfo.StationNumber);
            storageManager.setInt(TunerStorage.TUNER_SDARS_LASTSERVCIE_SID, stationInfo.SID);
            storageManager.setInt(TunerStorage.TUNER_SDARS_LASTSERVCIE_CATID, stationInfo.CategoryNumber);
            storageManager.setString(TunerStorage.TUNER_SDARS_LASTSERVCIE_STNAME, stationInfo.ShortLabel);
            this.flushRequested = true;
        }
    }
    
    private void extractMemoryListRow(final int n, final ListCell[] array, final String[] array2, final int[] array3, final int[] array4, final int[] array5, final int[] array6, final int[] array7, final int[] array8, final String[] array9, final int[] array10) {
        array2[n] = ((TextListCell)array[0]).getText();
        array5[n] = ((IntegerListCell)array[1]).getValue();
        if (array2[n] == null) {
            array2[n] = "";
        }
        array3[n] = (int)((LongListCell)array[2]).getValue();
        array6[n] = ((IntegerListCell)array[3]).getValue();
        array4[n] = ((IntegerListCell)array[4]).getValue();
        array8[n] = ((IntegerListCell)array[5]).getValue();
        array7[n] = ((IntegerListCell)array[5]).getValue();
        array9[n] = ((TextListCell)array[9]).getText();
        try {
            array10[n] = ((IntegerListCell)array[14]).getValue();
        }
        catch (final NullPointerException ex) {
            array10[n] = 0;
        }
    }
    
    public synchronized void storeDABLM(final SimpleIntIntMap simpleIntIntMap) {
        final StorageManager storageManager = Utilities.getStorageManager();
        if (storageManager == null) {
            AbstractTuner.logTunerMain.log(10000, 65690);
        }
        else {
            final int[] keys = simpleIntIntMap.getKeys();
            final int[] values = simpleIntIntMap.getValues();
            final int length = values.length;
            try {
                storageManager.setInt(TunerStorage.TUNER_DABLM_SIZE, length);
                storageManager.setIntArray(TunerStorage.TUNER_DABLM_KEYS, keys);
                storageManager.setIntArray(TunerStorage.TUNER_DABLM_VALUES, values);
                this.flushRequested = true;
                AbstractTuner.logTunerMain.log(10000000, 65691);
            }
            catch (final NoSuchDataException ex) {
                AbstractTuner.logTunerMain.log(10000, 65692, ex);
            }
        }
    }
    
    public synchronized SimpleIntIntMap loadDABLM() {
        final SimpleIntIntMap simpleIntIntMap = new SimpleIntIntMap();
        final StorageManager storageManager = Utilities.getStorageManager();
        if (storageManager == null) {
            AbstractTuner.logTunerMain.log(10000, 65693);
        }
        else {
            try {
                final int int1 = storageManager.getInt(TunerStorage.TUNER_DABLM_SIZE, 0);
                if (int1 < 0) {
                    return simpleIntIntMap;
                }
                if (int1 > 0) {
                    final int[] intArray = storageManager.getIntArray(TunerStorage.TUNER_DABLM_KEYS, new int[int1]);
                    final int[] intArray2 = storageManager.getIntArray(TunerStorage.TUNER_DABLM_VALUES, new int[int1]);
                    if (intArray.length != int1 || intArray2.length != int1) {
                        return simpleIntIntMap;
                    }
                    for (int i = 0; i < int1; ++i) {
                        simpleIntIntMap.add(intArray[i], intArray2[i]);
                    }
                }
            }
            catch (final NoSuchDataException ex) {
                AbstractTuner.logTunerMain.log(10000, 65694, ex);
            }
            catch (final Exception ex2) {
                ex2.printStackTrace();
                return new SimpleIntIntMap();
            }
        }
        return simpleIntIntMap;
    }
    
    public synchronized void storeList(final int n) {
        ListCell[] array10;
        final StorageManager storageManager = Utilities.getStorageManager();
        switch (n) {
            case 10064: {
                if (storageManager == null) {
                    AbstractTuner.logTunerMain.log(10000, 65695);
                    break;
                }
                final String[] array = new String[50];
                final String[] array2 = new String[50];
                final int[] array3 = new int[50];
                final int[] array4 = new int[50];
                final int[] array5 = new int[50];
                final int[] array6 = new int[50];
                final int[] array7 = new int[50];
                final int[] array8 = new int[50];
                final int[] array9 = new int[50];
                array10 = new ListCell[16];
                for (int i = 0; i < 50; ++i) {
                    AbstractTuner.getModelPool().memoryList.getRow(i, array10);
                    this.extractMemoryListRow(i, array10, array, array3, array8, array4, array5, array7, array6, array2, array9);
                }
                try {
                    storageManager.setInt(TunerStorage.TUNER_MEMORYLIST_SIZE, 50);
                    storageManager.setStringArray(TunerStorage.TUNER_MEMORYLIST_NAME, array);
                    storageManager.setIntArray(TunerStorage.TUNER_MEMORYLIST_COMPONENTID, array4);
                    storageManager.setIntArray(TunerStorage.TUNER_MEMORYLIST_FREQ, array3);
                    AbstractTuner.logTunerDd.log(10000000, 65696, array5);
                    storageManager.setIntArray(TunerStorage.TUNER_MEMORYLIST_VE, array5);
                    storageManager.setIntArray(TunerStorage.TUNER_MEMORYLIST_PI, array8);
                    storageManager.setIntArray(TunerStorage.TUNER_MEMORYLIST_ABREV_MATRIX_SERVICE, array6);
                    storageManager.setIntArray(TunerStorage.TUNER_MEMORYLIST_ABREV_MATRIX_ENSEMBLE, array7);
                    storageManager.setIntArray(TunerStorage.TUNER_MEMORYLIST_HD_CHANNEL, array9);
                    storageManager.setStringArray(TunerStorage.TUNER_MEMORYLIST_FREQNAME, array2);
                    this.flushRequested = true;
                    AbstractTuner.logTunerMain.log(10000000, 65697);
                }
                catch (final NoSuchDataException ex) {
                    AbstractTuner.logTunerMain.log(10000, 65698, ex);
                }
                TunerProxyManager.getInstance().getSDSHandler().updateTEFContent();
                break;
            }
        }
        this.flush(true);
    }
    
    public void storeStationSortMode(final int n) {
        final StorageManager storageManager = Utilities.getStorageManager();
        if (storageManager == null) {
            AbstractTuner.logTunerMain.log(10000, 65699);
        }
        else {
            try {
                storageManager.setInt(TunerStorage.TUNER_SETUP_STATION_SORT_MODE, n);
                this.flushRequested = true;
                AbstractTuner.logTunerMain.log(10000000, 65700);
            }
            catch (final NoSuchDataException ex) {
                AbstractTuner.logTunerMain.log(10000, 65701, ex);
            }
        }
    }
    
    public synchronized void flush(final boolean b) {
        if (b) {
            if (!this.flushRequested) {
                return;
            }
            AbstractTuner.logTunerMain.log(10000000, 65702);
            if (this.flushTimer != null && this.flushTimer.isRunning()) {
                this.flushTimer.cancel();
            }
            final StorageManager storageManager = Utilities.getStorageManager();
            if (storageManager == null) {
                AbstractTuner.logTunerMain.log(10000, 65703);
            }
            else {
                try {
                    storageManager.flush();
                    this.flushRequested = false;
                }
                catch (final NoSuchDataException ex) {
                    AbstractTuner.logTunerMain.log(10000, 65698, ex);
                }
            }
        }
        else {
            if (this.flushTimer == null) {
                this.flushTimer = new Timer(5000L, true, this);
            }
            this.flushTimer.restart();
        }
    }
    
    public void storeAMFMSetup() {
        if (TunerSetupHandler.protectSettings) {
            AbstractTuner.logTunerMain.log(1000000, 65704);
            return;
        }
        if (!AbstractTuner.getStorage().amFmSetupProcessed) {
            AbstractTuner.logTunerMain.log(10000, " Skip setup storing, cause settings were not loaded and processed yet ");
            return;
        }
        StorageManager storageManager = Utilities.getStorageManager();
        if (storageManager == null) {
            AbstractTuner.logTunerMain.log(10000, 65703);
        } else {
            try {
                int[] nArray = new int[8];
                nArray[1] = 0;
                nArray[2] = AbstractTuner.getModelPool().regionalChoice.getValue();
                nArray[4] = AbstractTuner.getModelPool().tunSetupHDStatusChoice.getValue();
                nArray[5] = AbstractTuner.getModelPool().tunSetupHDStationInfoChoice.getValue();
                AbstractTuner.logTunerMain.log(1000000, "store AMFM Setup: %1", (Object)nArray);
                storageManager.setIntArray(TUNER_AMFM_SETUP_LIST, nArray);
                this.flushRequested = true;
                AbstractTuner.logTunerMain.log(10000000, 65705);
            }
            catch (NoSuchDataException noSuchDataException) {
                AbstractTuner.logTunerMain.log(10000, 65698, (Throwable)noSuchDataException);
            }
        }
    }
    
    public void storeTASetup(final int n) {
        if (TunerSetupHandler.protectSettings) {
            AbstractTuner.logTunerMain.log(1000000, 65704);
            return;
        }
        final StorageManager storageManager = Utilities.getStorageManager();
        if (storageManager == null) {
            AbstractTuner.logTunerMain.log(10000, 65703);
        }
        else {
            try {
                storageManager.setInt(TunerStorage.TUNER_TA_SETUP, n);
                this.flushRequested = true;
                AbstractTuner.logTunerMain.log(1000000, "TA Setup: %1 persistated", n);
            }
            catch (final NoSuchDataException ex) {
                AbstractTuner.logTunerMain.log(10000, "Error while storing TA settings");
            }
        }
    }
    
    public void storeStationDisplayMode(final int n) {
        if (TunerSetupHandler.protectSettings) {
            AbstractTuner.logTunerMain.log(1000000, 65704);
            return;
        }
        final StorageManager storageManager = Utilities.getStorageManager();
        if (storageManager == null) {
            AbstractTuner.logTunerMain.log(10000, 65703);
        }
        else {
            try {
                storageManager.setInt(TunerStorage.TUNER_STATIONDISPLAYMODE_SETUP, n);
                this.flushRequested = true;
                AbstractTuner.logTunerMain.log(10000, "Station display mode: %1 persistated", n);
            }
            catch (final NoSuchDataException ex) {
                AbstractTuner.logTunerMain.log(10000, "Error while storing Station display mode settings");
            }
        }
    }
    
    public void storeSDARSActivationState(final int n) {
        if (TunerSetupHandler.protectSettings) {
            AbstractTuner.logTunerMain.log(1000000, 65704);
            return;
        }
        final StorageManager storageManager = Utilities.getStorageManager();
        if (storageManager == null) {
            AbstractTuner.logTunerMain.log(10000, "Storage manager missing skipping activationstate storing");
        }
        else {
            try {
                storageManager.setInt(TunerStorage.TUNER_SDARS_ACTIVATION_STATE_VALUE, n);
                this.flushRequested = true;
                AbstractTuner.logTunerMain.log(10000, "ActivationState %1 persistated", n);
            }
            catch (final NoSuchDataException ex) {
                AbstractTuner.logTunerMain.log(10000, "Error while storing activation state");
            }
        }
    }
    
    public void storeSDARSSetup(final int[] array) {
        final StorageManager storageManager = Utilities.getStorageManager();
        AbstractTuner.logTunerMain.log(10000, 65706, array);
        if (storageManager == null) {
            AbstractTuner.logTunerMain.log(10000, 65707);
        }
        else {
            try {
                storageManager.setIntArray(TunerStorage.TUNER_SDARS_SETUP_LIST, array);
                this.flushRequested = true;
                AbstractTuner.logTunerMain.log(10000000, 65708);
            }
            catch (final NoSuchDataException ex) {
                AbstractTuner.logTunerMain.log(10000, 65709, ex);
            }
        }
    }
    
    public void storeDABSetup() {
        final StorageManager storageManager = Utilities.getStorageManager();
        final int[] array = new int[8];
        array[0] = AbstractTuner.getModelPool().tunSetupDABLBandChoice.getValue();
        array[1] = AbstractTuner.getModelPool().tunSetupDABStationTraceChoice.getValue();
        AbstractTuner.logTunerMain.log(10000, 65710, array);
        if (storageManager == null) {
            AbstractTuner.logTunerMain.log(10000, 65711);
        }
        else {
            try {
                storageManager.setIntArray(TunerStorage.TUNER_DAB_SETUP_LIST, array);
                this.flushRequested = true;
                AbstractTuner.logTunerMain.log(10000000, 65712);
            }
            catch (final NoSuchDataException ex) {
                AbstractTuner.logTunerMain.log(10000, 65713, ex);
            }
        }
    }
    
    public int[] loadDABSetup() {
        final StorageManager storageManager = Utilities.getStorageManager();
        if (storageManager == null) {
            AbstractTuner.logTunerMain.log(10000, 65681);
        }
        else {
            try {
                final int[] intArray = storageManager.getIntArray(TunerStorage.TUNER_DAB_SETUP_LIST, TunerConfiguration.getDefaultDABSetup());
                AbstractTuner.logTunerMain.log(10000000, 65714);
                return intArray;
            }
            catch (final Exception ex) {
                AbstractTuner.logTunerMain.log(10000000, 65715);
            }
        }
        return new int[4];
    }
    
    public void cancelTimer(final Timer timer) {
    }
    
    public void fireTimer(final Timer timer) {
        if (timer.equals(this.flushTimer)) {
            this.flush(true);
        }
    }
    
    public int getLastHdChannel() {
        return this.lastHDChannel;
    }
    
    public boolean getHDModeAtStartup() {
        return this.earlyHDMode;
    }
    
    static {
        NAMESPACE = StorageUtils.getNamespaceHash("de.audi.tghu.tuner.app");
        TUNER_LASTMODE_MODE = new int[] { TunerStorage.NAMESPACE, 1, 1, 1 };
        TUNER_SETUP_STATION_SORT_MODE = new int[] { TunerStorage.NAMESPACE, 1, 4, 1 };
        TUNER_LASTSTATIONS = new int[] { TunerStorage.NAMESPACE, 1, 2, 1 };
        TUNER_LASTSTATION_NAME = new int[] { TunerStorage.NAMESPACE, 1, 2, 2 };
        TUNER_DAB_LASTSERVICE_SID = new int[] { TunerStorage.NAMESPACE, 1, 9, 1 };
        TUNER_DAB_LASTSERVICE_ENSID = new int[] { TunerStorage.NAMESPACE, 1, 9, 2 };
        TUNER_DAB_LASTSERVCIE_SERVICE_NAME_FULL = new int[] { TunerStorage.NAMESPACE, 1, 9, 3 };
        TUNER_DAB_LASTSERVICE_ENSECC = new int[] { TunerStorage.NAMESPACE, 1, 9, 4 };
        TUNER_DAB_LASTSERVICE_ENS_NAME = new int[] { TunerStorage.NAMESPACE, 1, 9, 5 };
        TUNER_DAB_LASTSERVICE_ENS_ABM = new int[] { TunerStorage.NAMESPACE, 1, 9, 6 };
        TUNER_DAB_LASTSERVICE_SERVICE_ABM = new int[] { TunerStorage.NAMESPACE, 1, 9, 7 };
        TUNER_SDARS_ACTIVATION_STATE_VALUE = new int[] { TunerStorage.NAMESPACE, 1, 14, 0 };
        TUNER_SDARS_LASTSERVCIE_STNUM = new int[] { TunerStorage.NAMESPACE, 1, 10, 1 };
        TUNER_SDARS_LASTSERVCIE_SID = new int[] { TunerStorage.NAMESPACE, 1, 10, 2 };
        TUNER_SDARS_LASTSERVCIE_STNAME = new int[] { TunerStorage.NAMESPACE, 1, 10, 3 };
        TUNER_SDARS_LASTSERVCIE_CATID = new int[] { TunerStorage.NAMESPACE, 1, 10, 4 };
        TUNER_MEMORYLIST_SIZE = new int[] { TunerStorage.NAMESPACE, 1, 5, 0 };
        TUNER_MEMORYLIST_NAME = new int[] { TunerStorage.NAMESPACE, 1, 5, 1, 0 };
        TUNER_MEMORYLIST_FREQ = new int[] { TunerStorage.NAMESPACE, 1, 5, 2, 0 };
        TUNER_MEMORYLIST_PI = new int[] { TunerStorage.NAMESPACE, 1, 5, 8, 0 };
        TUNER_MEMORYLIST_HD_CHANNEL = new int[] { TunerStorage.NAMESPACE, 1, 5, 9, 0 };
        TUNER_MEMORYLIST_COMPONENTID = new int[] { TunerStorage.NAMESPACE, 1, 5, 3, 0 };
        TUNER_MEMORYLIST_VE = new int[] { TunerStorage.NAMESPACE, 1, 5, 4, 0 };
        TUNER_MEMORYLIST_FREQNAME = new int[] { TunerStorage.NAMESPACE, 1, 5, 5, 0 };
        TUNER_MEMORYLIST_ABREV_MATRIX_ENSEMBLE = new int[] { TunerStorage.NAMESPACE, 1, 5, 7, 0 };
        TUNER_MEMORYLIST_ABREV_MATRIX_SERVICE = new int[] { TunerStorage.NAMESPACE, 1, 5, 6, 0 };
        TUNER_TA_SETUP = new int[] { TunerStorage.NAMESPACE, 1, 7, 0 };
        TUNER_STATIONDISPLAYMODE_SETUP = new int[] { TunerStorage.NAMESPACE, 1, 13, 0 };
        TUNER_AMFM_SETUP_LIST = new int[] { TunerStorage.NAMESPACE, 1, 6, 0 };
        TUNER_SDARS_SETUP_LIST = new int[] { TunerStorage.NAMESPACE, 1, 11, 0 };
        TUNER_DAB_SETUP_LIST = new int[] { TunerStorage.NAMESPACE, 1, 12, 0 };
        TUNER_DABLM_SIZE = new int[] { TunerStorage.NAMESPACE, 1, 8, 0 };
        TUNER_DABLM_KEYS = new int[] { TunerStorage.NAMESPACE, 1, 8, 1, 0 };
        TUNER_DABLM_VALUES = new int[] { TunerStorage.NAMESPACE, 1, 8, 2, 0 };
    }
}
