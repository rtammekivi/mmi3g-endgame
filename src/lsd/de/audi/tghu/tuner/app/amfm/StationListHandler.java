// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.tuner.app.amfm;

import org.dsi.ifc.amfmtuner.AdditionalStationInfo;
import de.audi.tghu.tuner.app.TunerProxyManager;
import de.audi.atip.hmi.modelaccess.ChoiceModelApp;
import de.audi.tghu.tuner.app.TunerAudioMgmt;
import de.audi.atip.hmi.modelaccess.BufferedFolderListModelApp;
import de.audi.tghu.tuner.app.TunerObjectContainer;
import de.audi.tghu.tuner.app.TunerStatus;
import de.audi.tghu.tuner.ifc.ISimpleTuner;
import de.audi.atip.hmi.model.ObjectListCell;
import de.audi.tghu.tuner.app.Utilities;
import java.util.Comparator;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.modelaccess.ListModelApp;
import de.audi.atip.sysapp.SysConst;
import de.audi.tghu.tuner.app.AbstractTuner;
import de.audi.atip.hmi.model.BufferedFolderListContentModel;
import org.dsi.ifc.amfmtuner.Station;
import de.audi.atip.util.SimpleIntObjectMap;
import java.util.HashMap;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.tghu.tuner.ifc.IStationListHandler;
import de.audi.tghu.tuner.app.AbstractListHandler;
import de.audi.tghu.tuner.app.amfm.AMFMTuner;
import de.audi.tghu.tuner.app.amfm.GUIHandlerAMFM;
import de.audi.tghu.tuner.app.amfm.HDStatusHandler;

public class StationListHandler extends AbstractListHandler implements IStationListHandler
{
    public static final int MODEL_ID_INNER_FM_LIST = -1;
    public static final int ALGO_ALPHABETICAL = 0;
    public static final int ALGO_PI_ASC = 1;
    public static final int ALGO_FREQ = 2;
    public static final int INDEX_ROW_ID = 0;
    public static final int INDEX_FOLDER_ID = 1;
    public static final int INDEX_IS_FOLDER = 2;
    public static final int INDEX_LD_OPEN = 3;
    public static final int INDEX_LD_CLOSED = 4;
    public static final int INDEX_NAME_RDS = 5;
    public static final int INDEX_NAME_FREQ = 6;
    public static final int INDEX_RECORD_SET = 7;
    public static final int INDEX_PI = 8;
    public static final int INDEX_FREQUENCY = 9;
    public static final int INDEX_PTY = 10;
    public static final int INDEX_ADDED_FLAG = 11;
    public static final int INDEX_STATION_OBJECT = 12;
    public static final int INDEX_PRESET_POS = 13;
    public static final int INDEX_REGION_MARKER = 14;
    public static final int INDEX_TP = 15;
    public static final int INDEX_HD_CHANNEL = 16;
    public static final int INDEX_HD_EXTENSION = 17;
    public static final int INDEX_HD_COMBI_STATUS_ICON = 18;
    public static final int INDEX_HD_COMBI_TAB = 19;
    public static final int INDEX_FREQUENCY_NAME_AM = 0;
    public static final int INDEX_FREQUENCY_AM = 1;
    public static final int INDEX_ADDED_FLAG_AM = 2;
    public static final int INDEX_STATION_OBJECT_AM = 3;
    public static final int INDEX_NAME_FREQ_AM = 4;
    public static final int INDEX_RECORD_SET_AM = 5;
    public static final int INDEX_PRESET_POS_AM = 6;
    public static final int INDEX_HD_CHANNEL_AM = 7;
    public static final int INDEX_NAME_HD_AM = 8;
    public static final int INDEX_HD_COMBI_STATUS_ICON_AM = 9;
    public static final int INDEX_HD_COMBI_TAB_AM = 10;
    public static final int NUMBER_OF_COLLS_FM = 20;
    public static final int NUMBER_OF_COLLS_AM = 11;
    public static IntegerListCell recordSetCellFM;
    public static IntegerListCell recordSetCellHD;
    public static IntegerListCell recordSetCellHDSub;
    public static IntegerListCell recordSetCellHDMute;
    public static IntegerListCell recordSetCellHDAM;
    public static TextListCell hdExtensionAM;
    public static IntegerListCell combiHDSymbol;
    public static IntegerListCell combiHDMute;
    public static IntegerListCell combiHDTab;
    public static IntegerListCell recordSetCellAM;
    static HashMap nameFreqMap;
    private SimpleIntObjectMap rowIDMapping;
    private int currentRowId;
    private Station blockedStation;
    private boolean stationListBlocked;
    private Station[] blockedList;
    private int blockedId;
    private boolean fmStationListInitialized;
    private static int activeAlgo;
    public int numberOfLastStations;
    private static SortAlgo1 sort1;
    private static SortAlgo2 sort2;
    private static SortAlgo3 sort3;
    private static SortAlgo4 sort4;
    private BufferedFolderListContentModel fmContentModel;
    private GUIHandlerAMFM guiHandler;
    
    StationListHandler(final GUIHandlerAMFM guiHandler) {
        this.rowIDMapping = new SimpleIntObjectMap();
        this.currentRowId = 20;
        this.blockedStation = null;
        this.stationListBlocked = false;
        this.blockedList = null;
        this.blockedId = -1;
        this.fmStationListInitialized = false;
        this.fmContentModel = new BufferedFolderListContentModel(AbstractTuner.getModelPool().fmStationBufferedFolderList.getID());
        this.guiHandler = guiHandler;
        switch (SysConst.getSysConst(29)) {
            case 0: {
                StationListHandler.recordSetCellFM = new IntegerListCell(0);
                StationListHandler.recordSetCellAM = new IntegerListCell(0);
                break;
            }
            case 1: {
                StationListHandler.recordSetCellFM = new IntegerListCell(2);
                StationListHandler.recordSetCellAM = new IntegerListCell(1);
                break;
            }
            default: {
                StationListHandler.recordSetCellFM = new IntegerListCell(0);
                StationListHandler.recordSetCellAM = new IntegerListCell(0);
                break;
            }
        }
        AbstractTuner.getModelPool().fmStationBufferedFolderList.setRecordSetColumn(7);
        AbstractTuner.getModelPool().fmStationBufferedFolderList.setContentModel(this.fmContentModel);
        AbstractTuner.getModelPool().tunSetupFMFilterDeactivateChoice.setValue(1);
        AbstractTuner.getTunerSetup().setStationListSortModeFromPersistence(AbstractTuner.getStorage().loadStationSortMode(), this);
    }
    
    public synchronized void setSortAlgo(final int activeAlgo) {
        switch (activeAlgo) {
            case 0: {
                if (StationListHandler.sort1 == null) {
                    StationListHandler.sort1 = new SortAlgo1();
                    if (StationListHandler.sort3 == null) {
                        StationListHandler.sort3 = new SortAlgo3();
                        break;
                    }
                }
                break;
            }
            case 1: {
                if (StationListHandler.sort2 == null) {
                    StationListHandler.sort2 = new SortAlgo2();
                    if (StationListHandler.sort3 == null) {
                        StationListHandler.sort3 = new SortAlgo3();
                        break;
                    }
                }
                break;
            }
            case 2: {
                if (StationListHandler.sort4 == null) {
                    StationListHandler.sort4 = new SortAlgo4();
                    if (StationListHandler.sort3 == null) {
                        StationListHandler.sort3 = new SortAlgo3();
                        break;
                    }
                }
                break;
            }
            default: {
                if (SysConst.getSysConst(29) == 0) {
                    this.setSortAlgo(0);
                    break;
                }
                this.setSortAlgo(2);
                break;
            }
        }
        StationListHandler.activeAlgo = activeAlgo;
    }
    
    public void sortFMStationList() {
        this.sortStationList(this.fmContentModel, true);
    }
    
    public synchronized void sortStationList(final ListModelApp listModelApp, final boolean b) {
        final int length = listModelApp.getLength();
        if (length <= 0) {
            return;
        }
        if (StationListHandler.sort3 == null) {
            StationListHandler.sort3 = new SortAlgo3();
        }
        try {
            if (listModelApp.isTransactionRunning()) {
                listModelApp.abortTransaction();
            }
            listModelApp.beginTransaction();
            listModelApp.clear();
            final ListCell[] array = new ListCell[20];
            for (int i = 0; i < length; ++i) {
                listModelApp.getRow(i, array);
                listModelApp.insertRow(array, StationListHandler.sort3);
            }
            if (b) {
                listModelApp.addHint(1);
            }
        }
        catch (final Exception ex) {
            AbstractTuner.logTunerAmFmList.log(10000, ex);
        }
        finally {
            listModelApp.endTransaction();
        }
        if (b) {
            listModelApp.resetHints();
            listModelApp.addHint(4);
        }
    }
    
    private synchronized void setAMListContent(final Station[] array, final ListModelApp listModelApp) {
        final ListCell[] array2 = new ListCell[11];
        try {
            listModelApp.beginTransaction();
            listModelApp.clear();
            listModelApp.setSelected(-1);
            String s = "";
            for (int i = 0; i < array.length; ++i) {
                if (Utilities.isNAR()) {
                    final String stationName = AMFMTuner.getHDStationNameHandler().getStationName((int)array[i].frequency);
                    if (stationName != null) {
                        s = stationName;
                        array[i].hd = true;
                    }
                    else {
                        s = "";
                        array[i].hd = false;
                    }
                    array[i].name = array[i].frequency + "";
                }
                else {
                    array[i].name = array[i].frequency + " kHz";
                }
                array2[0] = new TextListCell(array[i].name);
                array2[1] = new IntegerListCell((int)array[i].frequency, 900000000);
                if (array[i].frequency == this.guiHandler.tmpFrequency) {
                    array2[2] = new IntegerListCell(1);
                }
                else {
                    array2[2] = new IntegerListCell(0);
                }
                array2[3] = new ObjectListCell(array[i]);
                array2[4] = new TextListCell(Long.toString(array[i].frequency));
                array2[8] = new TextListCell(s);
                array2[5] = StationListHandler.recordSetCellAM;
                array2[9] = ISimpleTuner.emptyTextListCell;
                if (array[i].hd && TunerStatus.hdModeOn) {
                    array2[9] = StationListHandler.hdExtensionAM;
                    array2[5] = StationListHandler.recordSetCellHDAM;
                }
                array2[7] = new IntegerListCell(1);
                if (array[i].name == null) {
                    array[i].name = "";
                }
                array2[10] = StationListHandler.combiHDTab;
                listModelApp.addRow(array2);
            }
        }
        catch (final Exception ex) {
            AbstractTuner.logTunerAmFmList.log(10000, ex);
        }
        finally {
            listModelApp.endTransaction();
        }
    }
    
    private int getRowIdByStation(final TunerObjectContainer tunerObjectContainer) {
        if (tunerObjectContainer.type != 3) {
            return -1;
        }
        final Object[] values = this.rowIDMapping.getValues();
        int n = -1;
        for (int i = 0; i < values.length; ++i) {
            final TunerObjectContainer container = (TunerObjectContainer)values[i];
            final Station station = tunerObjectContainer.getAMFMService();
            final Station station2 = container.getAMFMService();
            if (AbstractListHandler.compareStation(station, station2)) {
                n = i;
                break;
            }
        }
        int n2;
        if (n == -1) {
            n2 = this.currentRowId++;
            this.rowIDMapping.add(n2, tunerObjectContainer);
        }
        else {
            final int[] keys = this.rowIDMapping.getKeys();
            n2 = keys[n];
        }
        return n2;
    }
    
    public Station getStationByRowId(final int n) {
        final Object value = this.rowIDMapping.get(n);
        if (value == null) {
            return null;
        }
        return (Station)value;
    }
    
    private Station syncStationName(final Station station) {
        if (station.name == null) {
            station.name = "";
        }
        if ((!station.rds || station.getName().trim().equals("")) && !Utilities.isNAR()) {
            station.name = Utilities.kHzToMHz(station.frequency) + " MHz";
        }
        if (!this.guiHandler.stationDisplayModeVar) {
            final BufferedFolderListModelApp fmStationBufferedFolderList = AbstractTuner.getModelPool().fmStationBufferedFolderList;
            for (int i = 0; i < fmStationBufferedFolderList.getLength(); ++i) {
                final ObjectListCell objectListCell = (ObjectListCell)fmStationBufferedFolderList.getCell(i, 12);
                if (objectListCell != null) {
                    final Station station2 = (Station)objectListCell.value;
                    if (AbstractListHandler.compareStation(station, station2) && station2.rds) {
                        station.name = station2.name;
                        break;
                    }
                }
            }
        }
        station.name = station.name.trim();
        return station;
    }
    
    private synchronized void setContentInnerFMList(final Station[] array) {
        final ListCell[] array2 = new ListCell[20];
        int n = -1;
        StationListHandler.nameFreqMap.clear();
        try {
            if (this.fmContentModel.isTransactionRunning()) {
                this.fmContentModel.abortTransaction();
            }
            this.fmContentModel.beginTransaction();
            this.fmContentModel.clear();
            this.fmContentModel.setSelected(-1);
            for (int i = 0; i < array.length; ++i) {
                if (array[i] == null) {
                    continue;
                }
                if (AbstractListHandler.compareStation(array[i], AMFMTuner.getActiveStationFM()) && n == -1) {
                    n = i;
                    array[i].name = AMFMTuner.getActiveStationFM().name;
                }
                array2[11] = new IntegerListCell(0);
                array2[9] = new IntegerListCell((int)array[i].getFrequency());
                array[i] = this.syncStationName(array[i]);
                array2[5] = new TextListCell(array[i].name);
                final String string = Utilities.kHzToMHz(array[i].frequency) + " MHz";
                array2[6] = new TextListCell(Utilities.kHzToMHz(array[i].frequency));
                array2[17] = ISimpleTuner.emptyTextListCell;
                array2[3] = StationListHandler.recordSetCellFM;
                array2[4] = StationListHandler.recordSetCellFM;
                array2[2] = new IntegerListCell(0);
                array2[1] = new IntegerListCell(0);
                array2[0] = new IntegerListCell(this.getRowIdByStation(new TunerObjectContainer(3, array[i], 0, 0)));
                StationListHandler.nameFreqMap.put(string, array[i].getName());
                array2[10] = new IntegerListCell(array[i].getPtyCode());
                array2[8] = new IntegerListCell(array[i].getPi());
                if (array[i].hd && TunerStatus.hdModeOn) {
                    array2[7] = StationListHandler.recordSetCellHD;
                }
                else {
                    array2[7] = StationListHandler.recordSetCellFM;
                }
                array2[12] = new ObjectListCell(array[i]);
                array2[16] = new IntegerListCell(1);
                array2[18] = StationListHandler.combiHDSymbol;
                array2[19] = StationListHandler.combiHDTab;
                this.fmContentModel.addRow(array2);
            }
            if (n == -1 && AMFMTuner.getActiveStationFM() != null) {
                array2[11] = new IntegerListCell(1);
                array2[9] = new IntegerListCell((int)AMFMTuner.getActiveStationFM().getFrequency());
                final String string2 = Utilities.kHzToMHz(AMFMTuner.getActiveStationFM().frequency) + " MHz";
                if (AMFMTuner.getActiveStationFM().name != null) {
                    String name = AMFMTuner.getActiveStationFM().getName();
                    if (Utilities.isNAR() && name.equals(Utilities.kHzToMHz(AMFMTuner.getActiveStationFM().frequency))) {
                        name = "";
                    }
                    array2[5] = new TextListCell(name);
                    array2[17] = ISimpleTuner.emptyTextListCell;
                    array2[6] = new TextListCell(Utilities.kHzToMHz(AMFMTuner.getActiveStationFM().frequency));
                    array2[17] = ISimpleTuner.emptyTextListCell;
                    StationListHandler.nameFreqMap.put(string2, AMFMTuner.getActiveStationFM().getName());
                    array2[10] = new IntegerListCell(AMFMTuner.getActiveStationFM().getPtyCode());
                    array2[8] = new IntegerListCell(AMFMTuner.getActiveStationFM().getPi());
                    if (AMFMTuner.getActiveStationFM().hd && TunerStatus.hdModeOn) {
                        array2[7] = StationListHandler.recordSetCellHD;
                    }
                    else {
                        array2[7] = StationListHandler.recordSetCellFM;
                    }
                    array2[12] = new ObjectListCell(AMFMTuner.getActiveStationFM());
                    array2[3] = StationListHandler.recordSetCellFM;
                    array2[4] = StationListHandler.recordSetCellFM;
                    array2[2] = new IntegerListCell(0);
                    array2[1] = new IntegerListCell(0);
                    array2[0] = new IntegerListCell(this.getRowIdByStation(new TunerObjectContainer(3, AMFMTuner.getActiveStationFM(), 0, 0)));
                    this.fmContentModel.addRow(array2);
                }
            }
        }
        catch (final Exception ex) {
            AbstractTuner.logTunerAmFmList.log(10000, ex);
        }
        finally {
            this.fmContentModel.endTransaction();
        }
        if (TunerStatus.hdModeOn) {
            final HDStatusHandler hdStatusHandlerFM = AMFMTuner.getHDStatusHandlerFM();
            this.setHDStationInfo(hdStatusHandlerFM.getStation(), hdStatusHandlerFM.getAddStInfo(), false);
        }
        else {
            AbstractTuner.logTunerAmFmList.log(10000000, "make FM list without HD info");
        }
        this.sortStationList(this.fmContentModel, true);
    }
    
    public void handleHkNextPrev(boolean bl, boolean bl2) {
        int n = 12;
        int n2 = 16;
        AbstractTuner.logTunerMain.log(1000000, 65767);
        int n3 = TunerAudioMgmt.getInstance().getActiveEntCon();
        ListModelApp listModelApp;
        if (n3 != 13 && n3 != 14 && n3 != 12) {
            AbstractTuner.logTunerMain.log(1000000, 65768);
            return;
        }
        switch (AbstractTuner.getBandState().getActiveTuner()) {
            case 2: {
                this.guiHandler.blockList();
                listModelApp = AbstractTuner.getModelPool().mwStationList;
                n = 3;
                n2 = 7;
                break;
            }
            case 3: {
                this.guiHandler.blockList();
                listModelApp = AbstractTuner.getModelPool().lwStationList;
                n = 3;
                n2 = 7;
                break;
            }
            default: {
                n = 12;
                n2 = 16;
                this.guiHandler.blockList();
                listModelApp = this.fmContentModel;
            }
        }
        int n4 = listModelApp.getSelected();
        if (bl) {
            if (n4 == 0) {
                n4 = listModelApp.getLength() - 1;
            }
            else if (n4 == -1) {
                n4 = 0;
            }
            else {
                --n4;
            }
        }
        else if (n4 == listModelApp.getLength() - 1) {
            n4 = 0;
        }
        else if (n4 == -1) {
            n4 = 0;
        }
        else {
            ++n4;
        }
        Station station = (Station)((ObjectListCell)listModelApp.getCell((int)n4, (int)n)).value;
        int n5 = ((IntegerListCell)listModelApp.getCell(n4, n2)).getValue();
        AbstractTuner.getStorage().storeLastStation(station);
        if (!station.hd) {
            ((ChoiceModelApp)AbstractTuner.getModelPool().getModel(10170)).setValue(0);
        }
        switch (station.waveband) {
            case 1: {
                AMFMTuner.setActiveStationFM(station);
                break;
            }
            case 3: {
                AMFMTuner.setActiveStationMW(station);
                break;
            }
            case 4: {
                AMFMTuner.setActiveStationLW(station);
                break;
            }
            default:
        }
        if (bl2) {
            listModelApp.resetHints();
            listModelApp.addHint(1);
        } else {
            listModelApp.resetHints();
            listModelApp.removeHint(1);
        }
        AbstractTuner.logTunerAmFmList.log(10000000, "handlehkNextPrev highlight: %1", (long)n4);
        listModelApp.setSelected(n4);
        this.guiHandler.setActiveStationValues(station, n4);
        AMFMTuner.setActiveStation(station);
        AbstractTuner.getMemoryState().highlightInMemoryList(station, true);
        this.guiHandler.resetRadioText();
        this.guiHandler.flushModelGroup();
        listModelApp.resetHints();
        listModelApp.addHint(4);
        AMFMTuner.getInstance().tuneStation(station.frequency, station.pi, n5);
    }
    
    public synchronized void setStationList(final int blockedId, final Station[] array) {
        switch (blockedId) {
            case 10152: {
                final int selectStatus = TunerProxyManager.getInstance().getAmFmTuner().getSelectStatus();
                if (!this.fmStationListInitialized || this.stationListBlocked || selectStatus == 1) {
                    this.blockedList = array;
                    this.blockedId = blockedId;
                    if (selectStatus == 1) {
                        this.blockList();
                    }
                    return;
                }
                this.setContentInnerFMList(array);
                this.highlightStation(AMFMTuner.getActiveStationFM(), this.fmContentModel, false);
                break;
            }
            case 10066: {
                this.setAMListContent(array, AbstractTuner.getModelPool().mwStationList);
                if (!TunerStatus.scanModeIsActive) {
                    this.highlightStation(AMFMTuner.getActiveStationMW(), AbstractTuner.getModelPool().mwStationList, true);
                    break;
                }
                break;
            }
            case 10063: {
                this.setAMListContent(array, AbstractTuner.getModelPool().lwStationList);
                if (!TunerStatus.scanModeIsActive) {
                    this.highlightStation(AMFMTuner.getActiveStationLW(), AbstractTuner.getModelPool().lwStationList, true);
                    break;
                }
                break;
            }
            default: {
                AbstractTuner.logTunerMain.log(100000, 65769);
                return;
            }
        }
        this.guiHandler.flushModelGroup();
        TunerProxyManager.getInstance().getSDSHandler().updateTEFContent();
    }
    
    public synchronized int removeTmpAddedStation(ListModelApp listModelApp, int n) {
        int n3;
        int n2;
        int n4 = -1;
        switch (listModelApp.getID()) {
            case 10152: {
                n3 = 11;
                n2 = 9;
                if (!(n == -1)) {
                    n4 = ((IntegerListCell)listModelApp.getCell((int)n, (int)9)).getValue();
                }
                break;
            }
            default: {
                n3 = 2;
                n2 = 1;
            }
        }
        int n5 = listModelApp.getLength();
        for (int n6 = 0; n6 < n5; ++n6) {
            if (n6 == n) {
                continue;
            }
            try {
                IntegerListCell integerListCell = (IntegerListCell)listModelApp.getCell((int)n6, (int)n3);
                if (1 == integerListCell.getValue()) {
                    int n7 = ((IntegerListCell)listModelApp.getCell((int)n6, (int)n2)).getValue();
                    if (n7 == n4) {
                        continue;
                    }
                    if (listModelApp.getSelected() == n6) {
                        listModelApp.setSelected((int)-1);
                    }
                    listModelApp.removeRow((int)n6);
                    return n6;
                }
            }
            catch (ClassCastException classCastException) {
                return -1;
            }
        }
        return -1;
    }
    
    private synchronized Station getTmpStation(ListModelApp listModelApp) {
        int n2;
        int n;
        switch (listModelApp.getID()) {
            case 10152: {
                n2 = 11;
                n = 12;
                break;
            }
            default: {
                n2 = 2;
                n = 3;
            }
        }
        int n3 = listModelApp.getLength();
        int n4 = 0;
        while (n4 < n3) {
            try {
                IntegerListCell integerListCell = (IntegerListCell)listModelApp.getCell((int)n4, (int)n2);
                if (1 == integerListCell.getValue()) {
                    return (Station)((ObjectListCell)listModelApp.getCell((int)n4, (int)n)).value;
                }
            }
            catch (ClassCastException classCastException) {
                return null;
            }
            ++n4;
        }
        return null;
    }
    
    public synchronized void addToStationList(final Station station, ListModelApp fmContentModel, final boolean b) {
        if (station == null) {
            return;
        }
        if (station.frequency == 0L) {
            return;
        }
        if (station.name == null) {
            if (station.waveband == 1) {
                if (Utilities.isNAR()) {
                    station.name = Utilities.kHzToMHz(station.frequency);
                }
                else {
                    station.name = Utilities.kHzToMHz(station.frequency) + " MHz";
                }
            }
            else if (Utilities.isNAR()) {
                station.name = String.valueOf(station.frequency);
            }
            else {
                station.name = String.valueOf(station.frequency) + " kHz";
            }
        }
        ListCell[] array;
        if (fmContentModel.getID() == 10152) {
            if (!this.fmStationListInitialized) {
                this.initStationList(1);
            }
            fmContentModel = this.fmContentModel;
            try {
                fmContentModel.beginTransaction();
                fmContentModel.resetHints();
                fmContentModel.addHint(4);
                array = new ListCell[20];
                String s;
                if (station.rds) {
                    s = station.name;
                }
                else if (SysConst.getSysConst(29) == 0) {
                    s = Utilities.kHzToMHz(station.frequency) + " MHz";
                }
                else {
                    s = "";
                }
                array[6] = new TextListCell(Utilities.kHzToMHz(station.frequency));
                if (!station.name.trim().equals("")) {
                    s = station.name;
                }
                array[5] = new TextListCell(s);
                array[17] = ISimpleTuner.emptyTextListCell;
                array[9] = new IntegerListCell((int)station.frequency);
                array[10] = new IntegerListCell(station.ptyCode);
                array[11] = new IntegerListCell(1);
                array[8] = new IntegerListCell(station.pi);
                array[7] = StationListHandler.recordSetCellFM;
                array[12] = new ObjectListCell(station);
                array[16] = new IntegerListCell(1);
                array[3] = StationListHandler.recordSetCellFM;
                array[4] = StationListHandler.recordSetCellFM;
                array[2] = new IntegerListCell(0);
                array[1] = new IntegerListCell(0);
                array[0] = new IntegerListCell(this.getRowIdByStation(new TunerObjectContainer(3, station, 0, 0)));
                if (StationListHandler.sort3 == null) {
                    StationListHandler.sort3 = new SortAlgo3();
                }
                final Station tmpStation = this.getTmpStation(fmContentModel);
                if (tmpStation != null && !AbstractListHandler.compareStation(tmpStation, station)) {
                    this.removeTmpAddedStation(fmContentModel, -1);
                }
                fmContentModel.insertRow(array, StationListHandler.sort3);
            }
            catch (final Exception ex) {
                AbstractTuner.logTunerAmFmList.log(10000, ex);
            }
            finally {
                fmContentModel.endTransaction();
            }
            int selected = -1;
            if (b) {
                final int length = fmContentModel.getLength();
                try {
                    fmContentModel.beginTransaction();
                    for (int i = 0; i < length; ++i) {
                        try {
                            final ObjectListCell objectListCell = (ObjectListCell)fmContentModel.getCell(i, 12);
                            final Object value = objectListCell.value;
                            if (value instanceof Station && AbstractListHandler.compareStation(station, (Station)value)) {
                                selected = i;
                                break;
                            }
                        }
                        catch (final ClassCastException ex2) {
                            selected = -1;
                        }
                    }
                    AbstractTuner.logTunerAmFmList.log(10000000, "addToStationList highlight: %1", selected);
                    fmContentModel.setSelected(selected);
                }
                catch (final Exception ex3) {
                    AbstractTuner.logTunerAmFmList.log(10000, ex3);
                }
                finally {
                    fmContentModel.endTransaction();
                }
            }
        }
        else {
            int removeTmpAddedStation = -1;
            try {
                fmContentModel.beginTransaction();
                fmContentModel.setSelected(-1);
                final Station tmpStation = this.getTmpStation(fmContentModel);
                if (tmpStation != null) {
                    removeTmpAddedStation = this.removeTmpAddedStation(fmContentModel, -1);
                }
                array = new ListCell[11];
                if (Utilities.isNAR()) {
                    array[0] = new TextListCell(String.valueOf(station.frequency));
                }
                else {
                    array[0] = new TextListCell(station.frequency + " kHz");
                }
                array[1] = new IntegerListCell((int)station.frequency);
                array[2] = new IntegerListCell(1);
                array[3] = new ObjectListCell(station);
                array[4] = new TextListCell(Long.toString(station.frequency));
                array[5] = StationListHandler.recordSetCellAM;
                array[7] = new IntegerListCell(1);
                array[9] = ISimpleTuner.emptyTextListCell;
                array[10] = StationListHandler.combiHDTab;
                IntegerListCell integerListCell;
                int length2 = -1;
                for (int length3 = fmContentModel.getLength(), j = 0; j < length3; ++j) {
                    integerListCell = (IntegerListCell)fmContentModel.getCell(j, 1);
                    if (integerListCell.getValue() > (int)station.frequency) {
                        length2 = j;
                        break;
                    }
                }
                if (length2 == -1) {
                    fmContentModel.addRow(array);
                    if (removeTmpAddedStation == -1) {
                        length2 = fmContentModel.getLength();
                    }
                    else {
                        length2 = fmContentModel.getLength() - 1;
                    }
                }
                else {
                    if (removeTmpAddedStation != -1 && removeTmpAddedStation < length2) {
                        --length2;
                    }
                    fmContentModel.insertRow(length2, array);
                }
                if (b) {
                    fmContentModel.resetHints();
                    fmContentModel.addHint(4);
                    AbstractTuner.logTunerAmFmList.log(10000000, "StListHandl#addToStationList: insertAt+highlight %1", length2);
                    fmContentModel.setSelected(length2);
                }
            }
            catch (final Exception ex4) {
                AbstractTuner.logTunerAmFmList.log(10000, ex4);
            }
            finally {
                fmContentModel.endTransaction();
            }
            fmContentModel.resetHints();
            fmContentModel.addHint(4);
        }
        AbstractTuner.logTunerMain.log(10000000, 65770, station, fmContentModel.getID());
        if (!AbstractTuner.getModelPool().funcAMManRange.getPressed() && !AbstractTuner.getModelPool().funcFMManRange.getPressed()) {
            TunerProxyManager.getInstance().getSDSHandler().updateTEFContent();
        }
    }
    
    public synchronized void switchHDMode(final boolean b) {
        if (b) {
            ListModelApp listModelApp = this.fmContentModel;
            try {
                listModelApp.beginTransaction();
                if (listModelApp.getLength() > 0) {
                    for (int i = 0; i < listModelApp.getLength(); ++i) {
                        final Object value = ((ObjectListCell)listModelApp.getCell(i, 12)).getValue();
                        final Station station;
                        if (value != null && (station = (Station)value).hd) {
                            listModelApp.setCell(i, 7, StationListHandler.recordSetCellHD);
                        }
                    }
                }
            }
            catch (final Exception ex) {
                AbstractTuner.logTunerAmFmList.log(10000, ex);
            }
            finally {
                listModelApp.endTransaction();
            }
            this.guiHandler.flushModelGroup();
            listModelApp = (ListModelApp)AbstractTuner.getModelPool().getModel(10066);
            try {
                listModelApp.beginTransaction();
                if (listModelApp.getLength() > 0) {
                    for (int j = 0; j < listModelApp.getLength(); ++j) {
                        final Object value2 = ((ObjectListCell)listModelApp.getCell(j, 3)).getValue();
                        final Station station2;
                        if (value2 != null && (station2 = (Station)value2).hd) {
                            listModelApp.setCell(j, 5, StationListHandler.recordSetCellHDAM);
                            listModelApp.setCell(j, 9, StationListHandler.hdExtensionAM);
                        }
                    }
                }
            }
            catch (final Exception ex2) {
                AbstractTuner.logTunerAmFmList.log(10000, ex2);
            }
            finally {
                listModelApp.endTransaction();
            }
            this.guiHandler.flushModelGroup();
        }
        else {
            final Station activeStationFM = AMFMTuner.getActiveStationFM();
            ListModelApp listModelApp2 = this.fmContentModel;
            int indexByStation = this.getIndexByStation(listModelApp2, 0, activeStationFM);
            if (indexByStation == -1) {
                return;
            }
            try {
                listModelApp2.beginTransaction();
                if (listModelApp2.getLength() > 0) {
                    for (int k = listModelApp2.getLength() - 1; k >= 0; --k) {
                        if (((IntegerListCell)listModelApp2.getCell(k, 16)).getValue() > 1) {
                            listModelApp2.removeRow(k);
                            if (k < indexByStation) {
                                --indexByStation;
                            }
                        }
                        else {
                            listModelApp2.setCell(k, 7, StationListHandler.recordSetCellFM);
                        }
                    }
                }
                AbstractTuner.logTunerAmFmList.log(10000000, "StationListHandler#switchHDMode: highlight %1", indexByStation);
                listModelApp2.setSelected(indexByStation);
            }
            catch (final Exception ex3) {
                AbstractTuner.logTunerAmFmList.log(10000, ex3);
            }
            finally {
                listModelApp2.endTransaction();
            }
            this.guiHandler.flushModelGroup();
            listModelApp2 = (ListModelApp)AbstractTuner.getModelPool().getModel(10066);
            try {
                listModelApp2.beginTransaction();
                if (listModelApp2.getLength() > 0) {
                    for (int l = 0; l < listModelApp2.getLength(); ++l) {
                        listModelApp2.setCell(l, 5, StationListHandler.recordSetCellAM);
                    }
                }
            }
            catch (final Exception ex4) {
                AbstractTuner.logTunerAmFmList.log(10000, ex4);
            }
            finally {
                listModelApp2.endTransaction();
            }
            this.guiHandler.flushModelGroup();
        }
    }
    
    public synchronized void setHDStationInfo(final Station station, final AdditionalStationInfo additionalStationInfo, final boolean b) {
        AbstractTuner.logTunerAmFmList.log(10000000, "setHDStationInfo %1", station);
        AbstractTuner.logTunerAmFmList.log(10000000, "setHDStationInfo %1", additionalStationInfo);
        if (!TunerStatus.hdModeOn) {
            AbstractTuner.logTunerAmFmList.log(10000000, "setHDStationInfo: set nothing, hd is off!");
            return;
        }
        try {
            String name = station.name;
            if (name == null) {
                name = "";
            }
            else if (name.equals(Utilities.kHzToMHz(station.frequency))) {
                name = "";
            }
            if (station.waveband == 1) {
                final ListModelApp fmContentModel = this.fmContentModel;
                if (additionalStationInfo.programsAvailable > 1 || !additionalStationInfo.digitalAudioAvailable) {
                    this.removeHDSubchannels();
                }
                int n = this.getIndexByStation(fmContentModel, 0, station);
                if (n == -1) {
                    AbstractTuner.logTunerAmFmList.log(10000000, "setHDStationInfo: station not found");
                    this.addToStationList(station, fmContentModel, false);
                    n = this.getIndexByStation(fmContentModel, 0, station);
                }
                try {
                    fmContentModel.beginTransaction();
                    fmContentModel.setCell(n, 7, this.getRSforHD(additionalStationInfo, 1));
                    if (additionalStationInfo.digitalAudioPlaying) {
                        fmContentModel.setCell(n, 17, new TextListCell("HD1"));
                    }
                    if (station.isHd()) {
                        fmContentModel.setCell(n, 5, new TextListCell(name));
                    }
                    final TextListCell textListCell = (TextListCell)fmContentModel.getCell(n, 5);
                    final IntegerListCell integerListCell = (IntegerListCell)fmContentModel.getCell(n, 8);
                    final TextListCell textListCell2 = (TextListCell)fmContentModel.getCell(n, 14);
                    for (int i = 2; i <= 8; ++i) {
                        final int n2 = 1 << i - 1;
                        if ((additionalStationInfo.programsAvailable & n2) == n2) {
                            final ListCell[] array = new ListCell[20];
                            array[6] = new TextListCell(Utilities.kHzToMHz(station.frequency));
                            array[5] = textListCell;
                            array[17] = new TextListCell("HD" + i);
                            array[9] = new IntegerListCell((int)station.frequency);
                            array[10] = new IntegerListCell(station.ptyCode);
                            array[11] = new IntegerListCell(0);
                            array[8] = integerListCell;
                            array[7] = this.getRSforHD(additionalStationInfo, n2);
                            array[12] = new ObjectListCell(station);
                            array[14] = textListCell2;
                            array[15] = new IntegerListCell(station.tp ? 1 : 0);
                            array[16] = new IntegerListCell(n2);
                            array[18] = (additionalStationInfo.digitalAudioPlaying ? StationListHandler.combiHDSymbol : StationListHandler.combiHDMute);
                            array[19] = StationListHandler.combiHDTab;
                            array[3] = StationListHandler.recordSetCellFM;
                            array[4] = StationListHandler.recordSetCellFM;
                            array[2] = new IntegerListCell(0);
                            array[1] = new IntegerListCell(0);
                            int rowIdByStation = this.getRowIdByStation(new TunerObjectContainer(3, station, 0, 0));
                            rowIdByStation = rowIdByStation * 10000;
                            rowIdByStation = rowIdByStation + i;
                            array[0] = new IntegerListCell(rowIdByStation);
                            fmContentModel.addRow(array);
                        }
                    }
                }
                catch (final Exception ex) {
                    AbstractTuner.logTunerAmFmList.log(10000, ex);
                }
                finally {
                    fmContentModel.endTransaction();
                }
                this.sortStationList(this.fmContentModel, false);
                n = this.getIndexByStationHD(fmContentModel, 0, station, additionalStationInfo.programPlaying);
                AbstractTuner.logTunerAmFmList.log(10000000, "setHDStationInfo highlight %1", station);
                AbstractTuner.logTunerAmFmList.log(10000000, "setHDStationInfo highlight pP %1", additionalStationInfo.programPlaying);
                AbstractTuner.logTunerAmFmList.log(10000000, "setHDStationInfo highlight index %1", n);
                if (b) {
                    fmContentModel.addHint(1);
                    fmContentModel.removeHint(4);
                    try {
                        fmContentModel.beginTransaction();
                        fmContentModel.setSelected(n);
                    }
                    catch (final Exception ex2) {
                        AbstractTuner.logTunerAmFmList.log(10000, ex2);
                    }
                    finally {
                        fmContentModel.endTransaction();
                        fmContentModel.removeHint(1);
                        fmContentModel.addHint(4);
                    }
                }
                else {
                    fmContentModel.setSelected(n);
                }
                this.guiHandler.flushModelGroup();
            }
            else if (station.waveband == 3) {
                final ListModelApp listModelApp = (ListModelApp)AbstractTuner.getModelPool().getModel(10066);
                final int indexByStation = this.getIndexByStation(listModelApp, 0, station);
                if (indexByStation == -1) {
                    return;
                }
                try {
                    listModelApp.beginTransaction();
                    final int selected = indexByStation;
                    if (additionalStationInfo.digitalAudioAvailable) {
                        try {
                            final Station station2 = (Station)((ObjectListCell)listModelApp.getCell(indexByStation, 3)).getValue();
                            station2.hd = true;
                            listModelApp.setCell(indexByStation, 3, new ObjectListCell(station2));
                        }
                        catch (final Exception ex3) {
                            AbstractTuner.logTunerAmFmHD.log(10000, ex3);
                        }
                    }
                    if (additionalStationInfo.digitalAudioPlaying) {
                        listModelApp.setCell(indexByStation, 5, StationListHandler.recordSetCellHDAM);
                        listModelApp.setCell(indexByStation, 9, StationListHandler.hdExtensionAM);
                        listModelApp.setCell(indexByStation, 8, new TextListCell(name));
                    }
                    else {
                        listModelApp.setCell(indexByStation, 5, StationListHandler.recordSetCellAM);
                        listModelApp.setCell(indexByStation, 9, ISimpleTuner.emptyTextListCell);
                    }
                    AbstractTuner.logTunerAmFmList.log(10000000, "setHDStationInfo highlight: %1", selected);
                    listModelApp.setSelected(selected);
                }
                catch (final Exception ex4) {
                    AbstractTuner.logTunerAmFmList.log(10000, ex4);
                }
                finally {
                    listModelApp.endTransaction();
                }
                this.guiHandler.flushModelGroup();
            }
        }
        catch (final NullPointerException ex5) {
            AbstractTuner.logTunerAmFmList.log(10000, ex5);
        }
    }
    
    private ListCell getRSforHD(AdditionalStationInfo additionalStationInfo, int n) {
        if (TunerStatus.hdModeOn) {
            if (n == 1) {
                if (additionalStationInfo.digitalAudioPlaying) {
                    return recordSetCellHD;
                }
                return recordSetCellFM;
            }
            if (additionalStationInfo.digitalAudioPlaying) {
                return recordSetCellHDSub;
            }
            return recordSetCellHDMute;
        }
        return recordSetCellFM;
    }
    
    private synchronized void removeHDSubchannels() {
        final ListModelApp fmContentModel = this.fmContentModel;
        try {
            fmContentModel.beginTransaction();
            if (fmContentModel.getLength() > 0) {
                for (int i = fmContentModel.getLength() - 1; i > 0; --i) {
                    if (((IntegerListCell)fmContentModel.getCell(i, 16)).getValue() > 1) {
                        fmContentModel.removeRow(i);
                    }
                }
            }
        }
        catch (final Exception ex) {
            AbstractTuner.logTunerAmFmList.log(10000, ex);
        }
        finally {
            fmContentModel.endTransaction();
        }
    }
    
    public ListModelApp getContentModel() {
        return this.fmContentModel;
    }
    
    public int getRowId() {
        final int currentRowId = this.currentRowId;
        ++this.currentRowId;
        return currentRowId;
    }
    
    public int highlightStation(final Station station, final ListModelApp listModelApp, final boolean b) {
        int playingChannel = 1;
        if (station.waveband == 1) {
            playingChannel = AMFMTuner.getHDStatusHandlerFM().getPlayingChannel();
        }
        final int indexByStationHD = this.getIndexByStationHD(listModelApp, 0, station, playingChannel);
        if (indexByStationHD == -1) {
            final int activeTuner = AbstractTuner.getBandState().getActiveTuner();
            if (station.waveband == AbstractTuner.getWavebandByComponentId(activeTuner)) {
                this.addToStationList(station, listModelApp, true);
                this.guiHandler.flushModelGroup();
                return -1;
            }
            AbstractTuner.logTunerMain.log(10000, "station is from band %1, but active is: %2", station.waveband, AbstractTuner.getWavebandByComponentId(activeTuner));
            AbstractTuner.getBandState().switchBand(activeTuner, false, false, false);
        }
        if (this.stationListBlocked && !b) {
            return -1;
        }
        int removeTmpAddedStation = -1;
        int indexByStationHD2 = -1;
        if (!listModelApp.isTransactionRunning()) {
            listModelApp.resetHints();
            listModelApp.addHint(4);
            try {
                listModelApp.beginTransaction();
                removeTmpAddedStation = this.removeTmpAddedStation(listModelApp, indexByStationHD);
                playingChannel = 1;
                if (station.waveband == 1) {
                    playingChannel = AMFMTuner.getHDStatusHandlerFM().getPlayingChannel();
                }
                indexByStationHD2 = this.getIndexByStationHD(listModelApp, 0, station, playingChannel);
                if (removeTmpAddedStation != -1 && removeTmpAddedStation <= indexByStationHD2) {
                    --indexByStationHD2;
                }
                AbstractTuner.logTunerAmFmList.log(10000000, "StListHandl#highlightStation: index %1 in model: %2", indexByStationHD2, listModelApp.getID());
                listModelApp.setSelected(indexByStationHD2);
            }
            catch (final Exception ex) {
                AbstractTuner.logTunerAmFmList.log(10000, ex);
            }
            finally {
                listModelApp.endTransaction();
            }
            AbstractTuner.logTunerHMI.log(10000000, 65771, indexByStationHD, listModelApp.getID());
            if (removeTmpAddedStation != -1) {
                TunerProxyManager.getInstance().getSDSHandler().updateTEFContent();
            }
        }
        return indexByStationHD2;
    }
    
    public synchronized void init() {
        switch (AbstractTuner.getBandState().getActiveTuner()) {
            case 1:
            case 2:
            case 3:
            case 4: {
                this.initStationList(AbstractTuner.getBandState().getActiveTuner());
                break;
            }
            default:
        }
    }
    
    public synchronized void initStationList(int n) {
        switch (n) {
            case 1: {
                if (this.fmContentModel.getMaxColumns() == 20) {
                    return;
                }
                this.fmContentModel.setMaxRows(64);
                this.fmContentModel.setMaxColumns(20);
                this.fmStationListInitialized = true;
                break;
            }
            case 2: {
                if (AbstractTuner.getModelPool().mwStationList.getMaxColumns() == 11) {
                    return;
                }
                AbstractTuner.getModelPool().mwStationList.setMaxRows(64);
                AbstractTuner.getModelPool().mwStationList.setMaxColumns(11);
                break;
            }
            case 3: {
                if (AbstractTuner.getModelPool().lwStationList.getMaxColumns() == 11) {
                    return;
                }
                AbstractTuner.getModelPool().lwStationList.setMaxRows(64);
                AbstractTuner.getModelPool().lwStationList.setMaxColumns(11);
                break;
            }
            case 4: {
                if (AbstractTuner.getModelPool().swStationList.getMaxColumns() == 11) {
                    return;
                }
                AbstractTuner.getModelPool().swStationList.setMaxRows(64);
                AbstractTuner.getModelPool().swStationList.setMaxColumns(11);
                break;
            }
            default: {
                return;
            }
        }
    }
    
    static synchronized Comparator getActiveSortAlgo() {
        if (Utilities.isNAR()) {
            StationListHandler.activeAlgo = 2;
        }
        switch (StationListHandler.activeAlgo) {
            case 0: {
                if (StationListHandler.sort1 == null) {
                    StationListHandler.sort1 = new SortAlgo1();
                    if (StationListHandler.sort3 == null) {
                        StationListHandler.sort3 = new SortAlgo3();
                    }
                }
                return StationListHandler.sort1;
            }
            case 1: {
                if (StationListHandler.sort2 == null) {
                    StationListHandler.sort2 = new SortAlgo2();
                    if (StationListHandler.sort3 == null) {
                        StationListHandler.sort3 = new SortAlgo3();
                    }
                }
                return StationListHandler.sort2;
            }
            case 2: {
                if (StationListHandler.sort4 == null) {
                    StationListHandler.sort4 = new SortAlgo4();
                    if (StationListHandler.sort3 == null) {
                        StationListHandler.sort3 = new SortAlgo3();
                    }
                }
                return StationListHandler.sort4;
            }
            default: {
                if (StationListHandler.sort1 == null) {
                    StationListHandler.sort1 = new SortAlgo1();
                    if (StationListHandler.sort3 == null) {
                        StationListHandler.sort3 = new SortAlgo3();
                    }
                }
                return StationListHandler.sort1;
            }
        }
    }
    
    public void blockList() {
        AbstractTuner.logTunerMain.log(1000000, 65772);
        this.blockedId = 10152;
        this.stationListBlocked = true;
        this.guiHandler.unblockList(false);
    }
    
    public synchronized void unblockList(final boolean b) {
        if (this.stationListBlocked) {
            AbstractTuner.logTunerMain.log(1000000, 65773);
            this.stationListBlocked = false;
            this.guiHandler.cancelFMListBlockTimer();
            this.guiHandler.blockUpdates = false;
            if (this.blockedList != null) {
                this.setStationList(this.blockedId, this.blockedList);
                this.blockedId = 0;
                this.blockedList = null;
            }
            if (this.blockedStation != null && AbstractTuner.getBandState().getActiveTuner() == 1) {
                this.guiHandler.setSelectedStation(this.blockedStation);
                this.guiHandler.flushModelGroup();
                this.blockedStation = null;
            }
        }
    }
    
    public void setSelectedInContentModel(final int selected) {
        AbstractTuner.logTunerAmFmList.log(10000000, "StListHandl#setSelectedInContentModel: index %1 ", selected);
        this.fmContentModel.setSelected(selected);
    }
    
    public boolean isListBlocked() {
        return this.stationListBlocked;
    }
    
    public Station getBlockedStation() {
        return this.blockedStation;
    }
    
    public void setBlockedStation(final Station blockedStation) {
        this.blockedStation = blockedStation;
    }
    
    public boolean isStationAsHdInList(int n, long l) {
        if (n == 1) {
            int n2 = this.getIndexByIntValue(10152, 9, (int)l);
            if (n2 != -1) {
                try {
                    return ((Station)((ObjectListCell)this.fmContentModel.getCell((int)n2, (int)12)).value).isHd();
                }
                catch (Exception exception) {
                    return false;
                }
            }
            return false;
        }
        if (n == 3) {
            int n3 = this.getIndexByIntValue(10066, 1, (int)l);
            if (n3 != -1) {
                try {
                    ListModelApp listModelApp = (ListModelApp)((Object)AbstractTuner.getModelPool().getModel(10066));
                    return ((Station)((ObjectListCell)listModelApp.getCell((int)n3, (int)3)).value).isHd();
                }
                catch (Exception exception) {
                    return false;
                }
            }
            return false;
        }
        return false;
    }
    
    static {
        StationListHandler.recordSetCellHD = new IntegerListCell(4);
        StationListHandler.recordSetCellHDSub = new IntegerListCell(5);
        StationListHandler.recordSetCellHDMute = new IntegerListCell(6);
        StationListHandler.recordSetCellHDAM = new IntegerListCell(2);
        StationListHandler.hdExtensionAM = new TextListCell("HD");
        StationListHandler.combiHDSymbol = new IntegerListCell(140);
        StationListHandler.combiHDMute = new IntegerListCell(41);
        StationListHandler.combiHDTab = new IntegerListCell(122);
        StationListHandler.nameFreqMap = new HashMap();
        StationListHandler.activeAlgo = 0;
    }
    
    static class SortAlgo1 implements Comparator
    {
        Station station1;
        Station station2;
        
        public int compare(final Object o, final Object o2) {
            final ListCell[] array = (ListCell[])(Object)o;
            final ListCell[] array2 = (ListCell[])(Object)o2;
            final ObjectListCell objectListCell = (ObjectListCell)array[12];
            final ObjectListCell objectListCell2 = (ObjectListCell)array2[12];
            this.station1 = (Station)objectListCell.value;
            this.station2 = (Station)objectListCell2.value;
            if (this.station1.rds) {
                if (this.station2.rds) {
                    if (this.station1.scrollingPS) {
                        if (this.station2.scrollingPS) {
                            final int convertPi = this.convertPi(this.station1.pi);
                            final int convertPi2 = this.convertPi(this.station2.pi);
                            if (convertPi < convertPi2) {
                                return -1;
                            }
                            if (convertPi > convertPi2) {
                                return 1;
                            }
                            return 0;
                        }
                        return 1;
                    }
                    else {
                        if (this.station2.scrollingPS) {
                            return -1;
                        }
                        if (this.station2.name.trim().length() == 0) {
                            return 1;
                        }
                        final int compareToIgnoreCase = this.station1.name.compareToIgnoreCase(this.station2.name);
                        if (compareToIgnoreCase == 0) {
                            if (this.station1.pi > this.station2.pi) {
                                return 1;
                            }
                            if (this.station1.pi < this.station2.pi) {
                                return -1;
                            }
                            return 0;
                        }
                        return compareToIgnoreCase;
                    }
                }
                return -1;
            }
            else if (this.station2.rds) {
                if (!this.station1.rds) {
                    return 1;
                }
                if (this.station2.scrollingPS) {
                    return 1;
                }
                if (this.station1.name.length() == 0 || this.station1.name.indexOf("MHz") != -1) {
                    return 1;
                }
                return this.station1.name.compareToIgnoreCase(this.station2.name);
            }
            else {
                if (this.station1.frequency < this.station2.frequency) {
                    return -1;
                }
                if (this.station1.frequency > this.station2.frequency) {
                    return 1;
                }
                return 0;
            }
        }
        
        private int convertPi(final int n) {
            int n2 = n & 0xF000;
            n2 |= (n & 0xFF) << 4;
            n2 |= (n & 0xF00) >> 8;
            return n2;
        }
    }
    
    static class SortAlgo2 implements Comparator
    {
        public int compare(final Object o, final Object o2) {
            final ListCell[] array = (ListCell[])(Object)o;
            final ListCell[] array2 = (ListCell[])(Object)o2;
            final ObjectListCell objectListCell = (ObjectListCell)array[12];
            final ObjectListCell objectListCell2 = (ObjectListCell)array2[12];
            final Station station = (Station)objectListCell.value;
            final Station station2 = (Station)objectListCell2.value;
            if (station.pi == 0) {
                if (station2.pi == 0) {
                    if (station.frequency < station2.frequency) {
                        return -1;
                    }
                    if (station.frequency > station2.frequency) {
                        return 1;
                    }
                    return 0;
                }
                return 1;
            }
            else {
                if (station2.pi == 0) {
                    return -1;
                }
                final int convertPi = this.convertPi(station.pi);
                final int convertPi2 = this.convertPi(station2.pi);
                if (convertPi < convertPi2) {
                    return -1;
                }
                if (convertPi > convertPi2) {
                    return 1;
                }
                return 0;
            }
        }
        
        private int convertPi(final int n) {
            int n2 = n & 0xF000;
            n2 |= (n & 0xFF) << 4;
            n2 |= (n & 0xF00) >> 8;
            return n2;
        }
    }
    
    static class SortAlgo3 implements Comparator
    {
        public int compare(final Object o, final Object o2) {
            return StationListHandler.getActiveSortAlgo().compare(o, o2);
        }
    }
    
    static class SortAlgo4 implements Comparator
    {
        public int compare(final Object o, final Object o2) {
            final ListCell[] array = (ListCell[])(Object)o;
            final ListCell[] array2 = (ListCell[])(Object)o2;
            final ObjectListCell objectListCell = (ObjectListCell)array[12];
            final ObjectListCell objectListCell2 = (ObjectListCell)array2[12];
            final Station station = (Station)objectListCell.value;
            final Station station2 = (Station)objectListCell2.value;
            if (station.frequency < station2.frequency) {
                return -1;
            }
            if (station.frequency > station2.frequency) {
                return 1;
            }
            final int value = ((IntegerListCell)array[16]).getValue();
            final int value2 = ((IntegerListCell)array2[16]).getValue();
            if (value < value2) {
                return -1;
            }
            if (value > value2) {
                return 1;
            }
            return 0;
        }
    }
}
