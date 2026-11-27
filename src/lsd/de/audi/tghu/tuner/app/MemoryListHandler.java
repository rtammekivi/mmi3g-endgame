/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.tuner.app;

import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.ListListener;
import de.audi.atip.hmi.model.LongListCell;
import de.audi.atip.hmi.model.ObjectListCell;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.atip.hmi.modelaccess.ListModelApp;
import de.audi.atip.sysapp.SysConst;
import de.audi.atip.timer.Timer;
import de.audi.atip.timer.TimerListener;
import de.audi.tghu.tuner.app.AbstractListHandler;
import de.audi.tghu.tuner.app.AbstractTuner;
import de.audi.tghu.tuner.app.AppTuner;
import de.audi.tghu.tuner.app.TunerObjectContainer;
import de.audi.tghu.tuner.app.TunerProxyManager;
import de.audi.tghu.tuner.app.TunerStatus;
import de.audi.tghu.tuner.app.Utilities;
import de.audi.tghu.tuner.app.amfm.AMFMTuner;
import de.audi.tghu.tuner.app.amfm.GUIHandlerAMFM;
import de.audi.tghu.tuner.app.amfm.HDStatusHandler;
import de.audi.tghu.tuner.app.amfm.StationListHandler;
import de.audi.tghu.tuner.app.dab.DABStationListHandler;
import de.audi.tghu.tuner.app.dab.DABTuner;
import de.audi.tghu.tuner.app.dab.GUIHandlerDAB;
import de.audi.tghu.tuner.app.sdars.GUIHandlerSDARS;
import de.audi.tghu.tuner.app.sdars.SDARSTuner;
import de.audi.tghu.tuner.ifc.ISimpleTuner;
import java.util.Arrays;
import java.util.Comparator;
import org.dsi.ifc.amfmtuner.Station;
import org.dsi.ifc.dabtuner.EnsembleInfo;
import org.dsi.ifc.dabtuner.ServiceInfo;
import org.dsi.ifc.sdarstuner.StationInfo;

public class MemoryListHandler
extends AbstractListHandler
implements TimerListener {
    public static final int DELETE_MODE = 2;
    public static final int LOAD_MODE = 0;
    public static final int STORE_MODE = 1;
    public static final int MOVE_MODE = 3;
    public static final int NUMBER_OF_COLLS = 16;
    public static final int INDEX_STATION_NAME = 0;
    public static final int INDEX_COMPONENT_ID = 1;
    public static final int INDEX_FREQUENCY = 2;
    public static final int INDEX_DAB_SID = 2;
    public static final int INDEX_SDS_VE = 3;
    public static final int INDEX_DAB_ENSID = 4;
    public static final int INDEX_SDARS_SID = 4;
    public static final int INDEX_PI = 4;
    public static final int INDEX_DAB_ABREV_SERVICE = 5;
    public static final int INDEX_SDARS_STATION_NUMBER = 5;
    public static final int INDEX_FM_RDS_FLAG = 5;
    public static final int INDEX_DAB_ABREV_ENSEMBLE = 6;
    public static final int INDEX_STATION_OBJ = 7;
    public static final int INDEX_LIST_INDEX = 8;
    public static final int INDEX_FREQ_NAME = 9;
    public static final int INDEX_DAB_ENSEMBLE_NAME = 9;
    public static final int INDEX_SDARS_CH_NUM_STRING = 9;
    public static final int INDEX_RS = 10;
    public static final int INDEX_DISABLED = 11;
    public static final int INDEX_TP = 12;
    public static final int INDEX_STATION_SHORTNAME = 13;
    public static final int INDEX_HD_CHANNEL = 14;
    public static final int INDEX_HD_EXTENSION = 15;
    public static final String STRING_DP = ":";
    public static final String STRING_0 = "0";
    private int bufferedSelection = -1;
    private int highlightRequest = 0;
    private boolean highlightBlocked = false;
    private Timer unblockTimer;
    private Timer tuneBlocker;
    private Station blockedStation = null;
    private StationInfo blockedStationInfo = null;
    private ServiceInfo blockedService = null;
    private int operationMode = 0;
    private IntegerListCell rsCell = new IntegerListCell(0);
    private IntegerListCell rsCellHd = new IntegerListCell(0);
    private IntegerListCell rsCellCombi = new IntegerListCell(0);
    private CombiListComparator combiComp = new CombiListComparator();
    public int stationsInList = 0;
    private TunerObjectContainer movingStation = null;
    private TunerObjectContainer bufferedTunerObject = null;

    private void restartUnblockTimer() {
        if (this.unblockTimer == null) {
            this.unblockTimer = new Timer("MemBlockTimer", 5, AbstractTuner.logTunerHMI, this, 5000L, true);
        }
        this.unblockTimer.restart();
    }

    private void restartTuneBlockTimer(TunerObjectContainer tunerObjectContainer) {
        this.bufferedTunerObject = tunerObjectContainer;
        if (this.tuneBlocker == null) {
            this.tuneBlocker = new Timer("MemBlockTimer", 5, AbstractTuner.logTunerHMI, this, 300L, true);
        }
        this.tuneBlocker.restart();
    }

    public void disableStationNames(boolean bl) {
        if (bl) {
            this.rsCell.setValue(2);
            this.rsCellHd.setValue(4);
            this.rsCellCombi.setValue(1);
        } else if (Utilities.isNAR()) {
            this.rsCell.setValue(1);
            this.rsCellHd.setValue(3);
            this.rsCellCombi.setValue(1);
        } else {
            this.rsCell.setValue(0);
            this.rsCellCombi.setValue(0);
        }
    }

    public MemoryListHandler() {
        switch (SysConst.getSysConst(29)) {
            case 0: {
                this.rsCell.setValue(0);
                this.rsCellCombi.setValue(0);
                break;
            }
            case 1: {
                if (TunerStatus.displayStationNames) {
                    this.rsCell.setValue(1);
                    this.rsCellHd.setValue(3);
                    this.rsCellCombi.setValue(1);
                    break;
                }
                this.rsCell.setValue(2);
                this.rsCellHd.setValue(4);
                this.rsCellCombi.setValue(1);
                break;
            }
            default: {
                this.rsCell.setValue(0);
                this.rsCellCombi.setValue(0);
            }
        }
        AbstractTuner.getModelPool().combiMemoryListCursorChoice.setValue(-1);
        AbstractTuner.getModelPool().combiMemoryListCursorChoice.setStatus(2);
        AbstractTuner.getModelPool().memoryList.setMaxColumns(16);
        AbstractTuner.getModelPool().memoryList.setMaxRows(50);
        AbstractTuner.getModelPool().combiMemoryList.setMaxColumns(16);
        AbstractTuner.getModelPool().combiMemoryList.setMaxRows(50);
    }

    public void resetSelection() {
        AbstractTuner.getModelPool().memoryList.setSelected(this.bufferedSelection);
    }

    public void clearMemoryList() {
        this.stationsInList = 0;
        AbstractTuner.getModelPool().combiMemoryListCursorChoice.setValue(-1);
        ListCell[] listCellArray = new ListCell[16];
        for (int i = 0; i < 50; ++i) {
            AbstractTuner.getModelPool().memoryList.getRow(i, listCellArray);
            ((TextListCell)listCellArray[0]).setText("");
            ((IntegerListCell)listCellArray[1]).setValue(8);
            ((LongListCell)listCellArray[2]).setValue(-1L);
            ((IntegerListCell)listCellArray[3]).setValue(-1);
            ((IntegerListCell)listCellArray[4]).setValue(-1);
            ((IntegerListCell)listCellArray[5]).setValue(0);
            ((IntegerListCell)listCellArray[6]).setValue(0);
            if (i < 9) {
                ((TextListCell)listCellArray[8]).setText(STRING_0 + (i + 1) + STRING_DP);
            } else {
                ((TextListCell)listCellArray[8]).setText("" + (i + 1) + STRING_DP);
            }
            listCellArray[7] = new ObjectListCell(null);
            ((TextListCell)listCellArray[9]).setText("");
            listCellArray[10] = this.rsCell;
            ((IntegerListCell)listCellArray[11]).setValue(1);
            ((IntegerListCell)listCellArray[14]).setValue(0);
            listCellArray[15] = ISimpleTuner.emptyTextListCell;
            AbstractTuner.getModelPool().memoryList.setRow(i, listCellArray);
        }
        AbstractTuner.getModelPool().tunMemLoadModeChoice.setValue(0);
        AbstractTuner.getModelPool().memoryList.setSelected(-1);
        AbstractTuner.getModelPool().combiMemoryList.setSelected(-1);
        AbstractTuner.getModelPool().combiMemoryList.clear();
        AbstractTuner.logTunerMain.log(10000000, 65651);
        AbstractTuner.getStorage().storeList(10064);
    }

    public synchronized void storeStationAtIndex(int n, TunerObjectContainer tunerObjectContainer, int n2) {
        ListCell[] listCellArray;
        listCellArray = new ListCell[16];
        if (n < 9) {
            listCellArray[8] = new TextListCell(STRING_0 + (n + 1) + STRING_DP);
        } else {
            listCellArray[8] = new TextListCell("" + (n + 1) + STRING_DP);
        }
        AbstractTuner.logTunerHMI.log(10000000, 65652);
        if (this.movingStation != null) {
            this.movingStation = null;
        }
        listCellArray[3] = new IntegerListCell(n2);
        listCellArray[7] = new ObjectListCell(tunerObjectContainer);
        listCellArray[10] = this.rsCell;
        listCellArray[11] = new IntegerListCell(1);
        listCellArray[14] = new IntegerListCell(0);
        listCellArray[15] = ISimpleTuner.emptyTextListCell;
        ++this.stationsInList;
        if (this.stationsInList != 0) {
            AbstractTuner.getModelPool().combiMemoryListCursorChoice.setValue(1);
            AbstractTuner.getModelPool().combiMemoryListCursorChoice.setStatus(3);
        }
        switch (tunerObjectContainer.type) {
            case 0:
            ServiceInfo serviceInfo = tunerObjectContainer.getDABService();
            AbstractTuner.logTunerHMI.log(10000000, 65653, (Object)serviceInfo.toString());
            int ensID = serviceInfo.getEnsID();
            EnsembleInfo ensembleInfo = ((DABStationListHandler)TunerProxyManager.getInstance().getDABTuner().getGUIHandler().getStationListHandler()).getEnsembleById(ensID, serviceInfo.EnsECC);
            listCellArray[0] = new TextListCell(serviceInfo.FullName);
            listCellArray[1] = new IntegerListCell(5);
            listCellArray[2] = new LongListCell(serviceInfo.SID);
            listCellArray[4] = new IntegerListCell(serviceInfo.EnsID);
            listCellArray[5] = new IntegerListCell(serviceInfo.AbbreviationMatrix);
            if (ensembleInfo == null) {
                if (DABTuner.getActiveEnsemble().EnsID == serviceInfo.EnsID) {
                    listCellArray[6] = new IntegerListCell(DABTuner.getActiveEnsemble().AbbreviationMatrix);
                    listCellArray[9] = new TextListCell(DABTuner.getActiveEnsemble().FullName);
                    break;
                }
                listCellArray[6] = new IntegerListCell(255);
                listCellArray[9] = new TextListCell("Ensemble");
                break;
            }
            listCellArray[6] = new IntegerListCell(ensembleInfo.AbbreviationMatrix);
            listCellArray[9] = new TextListCell(ensembleInfo.FullName);
            break;
            case 5:
            StationInfo stationInfo = tunerObjectContainer.getSDARSService();
            AbstractTuner.logTunerHMI.log(10000000, 65653, (Object)stationInfo.toString());
            listCellArray[0] = new TextListCell(stationInfo.ShortLabel);
            listCellArray[1] = new IntegerListCell(7);
            listCellArray[2] = new LongListCell(-1L);
            listCellArray[4] = new IntegerListCell(stationInfo.SID);
            listCellArray[5] = new IntegerListCell(stationInfo.StationNumber);
            listCellArray[6] = new IntegerListCell(-1);
            listCellArray[9] = new TextListCell(Utilities.getFormatedStationNumber(stationInfo.StationNumber));
            listCellArray[10] = new IntegerListCell(1);
            break;
            default:
            int n4;
            String string = "";
            String string2 = "";
            String string3 = " kHz";
            Station station = tunerObjectContainer.getAMFMService();
            AbstractTuner.logTunerHMI.log(10000000, 65653, (Object)station.toString());
            switch (station.waveband) {
                case 1: {
                    n4 = 1;
                    string2 = Utilities.kHzToMHz(station.frequency);
                    string3 = " MHz";
                    if (Utilities.isNAR()) {
                        station.name = AMFMTuner.getActiveStation().name;
                        if (station.name != null && !station.name.equals(string2)) {
                            string = station.name;
                        }
                        HDStatusHandler hDStatusHandler = AMFMTuner.getHDStatusHandlerFM();
                        if (hDStatusHandler.getAddStInfo().digitalAudioPlaying || hDStatusHandler.getAddStInfo().programPlaying > 1) {
                            listCellArray[14] = new IntegerListCell(AMFMTuner.getHDStatusHandlerFM().getPlayingChannel());
                            listCellArray[10] = this.rsCellHd;
                        }
                        if (station.waveband == 1) {
                            listCellArray[15] = new TextListCell(AMFMTuner.getHDStatusHandlerFM().getPlayingHDExtension());
                        }
                    }
                    else {
                        station.name = AbstractTuner.getModelPool().stationNameLabel.getText();
                        string = station.name;
                    }
                    break;
                }
                case 4: {
                    n4 = 3;
                    if (SysConst.getSysConst(29) != 1) {
                        string = station.frequency + string3;
                    }
                    string2 = Long.toString(station.frequency);
                    break;
                }
                case 3: {
                    n4 = 2;
                    if (Utilities.isNAR()) {
                        string = station.name;
                        HDStatusHandler hDStatusHandler = AMFMTuner.getHDStatusHandlerAM();
                        if (hDStatusHandler.getAddStInfo().digitalAudioPlaying) {
                            listCellArray[14] = new IntegerListCell(1);
                            listCellArray[15] = new TextListCell("HD");
                            listCellArray[10] = this.rsCellHd;
                        } else {
                            listCellArray[14] = new IntegerListCell(0);
                            listCellArray[15] = new TextListCell("");
                        }
                    } else {
                        string = station.frequency + string3;
                    }
                    string2 = Long.toString(station.frequency);
                    break;
                }
                case 2: {
                    n4 = 4;
                    if (SysConst.getSysConst(29) != 1) {
                        string = station.frequency + string3;
                    }
                    break;
                }
                default: {
                    string = station.frequency + string3;
                    string2 = Long.toString(station.frequency);
                    n4 = 8;
                }
            }
            listCellArray[0] = new TextListCell(string);
            listCellArray[1] = new IntegerListCell(n4);
            listCellArray[2] = new LongListCell(station.frequency);
            listCellArray[4] = new IntegerListCell(station.pi == 0 ? -1 : station.pi);
            listCellArray[5] = new IntegerListCell(station.rds ? 1 : 0);
            listCellArray[6] = new IntegerListCell(0);
            listCellArray[9] = new TextListCell(string2);
        }
        AbstractTuner.getModelPool().memoryList.setRow(n, listCellArray);
        System.out.println(((TunerObjectContainer)((ObjectListCell)listCellArray[7]).value).toString());
        this.convertToCombiListRow(listCellArray);
        int n5 = this.getIndexByStringValue(10016, 8, ((TextListCell)listCellArray[8]).getText());
        listCellArray[10] = this.rsCellCombi;
        if (n5 == -1) {
            AbstractTuner.getModelPool().combiMemoryList.insertRow(listCellArray, this.combiComp);
        } else {
            AbstractTuner.getModelPool().combiMemoryList.setRow(n5, listCellArray);
        }
        int n3 = -1;
        switch (tunerObjectContainer.type) {
            case 0: {
                n3 = this.getIndexByLongValue(10016, 2, tunerObjectContainer.getDABService().SID);
                break;
            }
            case 5: {
                n3 = this.getIndexByIntValue(10016, 5, tunerObjectContainer.getSDARSService().StationNumber);
                break;
            }
            default: {
                n3 = this.getIndexByStation(AbstractTuner.getModelPool().combiMemoryList, 0, tunerObjectContainer.getAMFMService());
            }
        }
        AbstractTuner.getModelPool().combiMemoryList.setSelected(n3);
        AbstractTuner.getModelPool().tunMemLoadModeChoice.setValue(1);
        AbstractTuner.getModelPool().memoryList.setSelected(n);
        AbstractTuner.logTunerMain.log(10000000, 65654, (long)n);
        AbstractTuner.getStorage().storeList(10064);
    }

    public void deleteAllVE() {
        AbstractTuner.logTunerMain.log(10000000, 65655);
        for (int length = AbstractTuner.getModelPool().memoryList.getLength(), i = 0; i < length; ++i) {
            final IntegerListCell integerListCell = (IntegerListCell)AbstractTuner.getModelPool().memoryList.getCell(i, 3);
            integerListCell.setValue(-1);
            AbstractTuner.getModelPool().memoryList.setCell(i, 3, integerListCell);
        }
        TunerProxyManager.getInstance().getSDSHandler().updateTEFContent();
    }

    public void deleteServiceBySID(int n) {
        int n2 = this.getIndexByIntValue(10064, 4, n);
        if (n2 != -1) {
            this.deleteStationAtIndex(n2);
        }
    }

    public void deleteStationAtIndex(final int n) {
        if (n == -1) {
            return;
        }
        final ListCell[] array = new ListCell[16];
        AbstractTuner.getModelPool().memoryList.getRow(n, array);
        if (array == null) {
            return;
        }
        int selected = AbstractTuner.getModelPool().combiMemoryList.getSelected();
        if (array[7] != null) {
            final int indexByObjectContainer = this.getIndexByObjectContainer(AbstractTuner.getModelPool().combiMemoryList, 7, (TunerObjectContainer)((ObjectListCell)array[7]).value);
            if (indexByObjectContainer != -1) {
                AbstractTuner.getModelPool().combiMemoryList.removeRow(indexByObjectContainer);
                if (selected == indexByObjectContainer) {
                    AbstractTuner.getModelPool().combiMemoryList.setSelected(-1);
                }
                else if (selected > n) {
                    --selected;
                    AbstractTuner.getModelPool().combiMemoryList.setSelected(-1);
                    AbstractTuner.getModelPool().combiMemoryList.setSelected(selected);
                }
            }
        }
        ((TextListCell)array[0]).setText("");
        ((IntegerListCell)array[1]).setValue(8);
        ((LongListCell)array[2]).setValue(-1L);
        ((IntegerListCell)array[3]).setValue(-1);
        ((IntegerListCell)array[4]).setValue(-1);
        ((IntegerListCell)array[5]).setValue(0);
        ((IntegerListCell)array[6]).setValue(0);
        if (n < 9) {
            ((TextListCell)array[8]).setText("0" + (n + 1) + ":");
        }
        else {
            ((TextListCell)array[8]).setText(Integer.toString(n + 1) + ":");
        }
        array[7] = new ObjectListCell(null);
        ((TextListCell)array[9]).setText("");
        array[10] = this.rsCell;
        ((IntegerListCell)array[11]).setValue(1);
        try {
            ((IntegerListCell)array[14]).setValue(0);
        }
        catch (final NullPointerException ex) {
            array[14] = new IntegerListCell(0);
        }
        array[15] = ISimpleTuner.emptyTextListCell;
        AbstractTuner.getModelPool().memoryList.setRow(n, array);
        if (AbstractTuner.getModelPool().memoryList.getSelected() == n && !TunerStatus.memoryLongpressActive) {
            AbstractTuner.getModelPool().memoryList.setSelected(-1);
            AbstractTuner.getModelPool().tunMemLoadModeChoice.setValue(0);
        }
        --this.stationsInList;
        if (this.stationsInList == 0) {
            AbstractTuner.getModelPool().combiMemoryListCursorChoice.setValue(-1);
        }
        AbstractTuner.logTunerMain.log(10000000, 65656, n);
    }

    protected void initMemoryList() {
        AbstractTuner.getStorage().loadMemoryList();
        this.setOperationMode(0);
        TunerStatus.memoryListInitialized = true;
        try {
            switch (this.highlightRequest) {
                case 1: {
                    this.highlightInMemoryList(AMFMTuner.getActiveStation(), true);
                    break;
                }
                case 5: {
                    this.highlightInMemoryList(DABTuner.getActiveService(), true);
                    break;
                }
                case 7: {
                    this.highlightInMemoryList(SDARSTuner.activeStation, true);
                    break;
                }
                default:
            }
            this.highlightRequest = 0;
        }
        catch (Exception exception) {
            exception.printStackTrace();
        }
        AbstractTuner.logTunerMain.log(10000000, 65657);
    }

    void initDefaultList() {
        AbstractTuner.getModelPool().memoryList.clear();
        AbstractTuner.getModelPool().memoryList.addHint(4);
        ListCell[] listCellArray;
        for (int i = 0; i < 50; ++i) {
            listCellArray = new ListCell[16];
            listCellArray[0] = new TextListCell("");
            listCellArray[1] = new IntegerListCell(8);
            listCellArray[2] = new LongListCell(-1L);
            listCellArray[3] = new IntegerListCell(-1);
            listCellArray[4] = new IntegerListCell(-1);
            listCellArray[5] = new IntegerListCell(0);
            listCellArray[6] = new IntegerListCell(0);
            if (i < 9) {
                listCellArray[8] = new TextListCell(STRING_0 + (i + 1) + STRING_DP);
            } else {
                listCellArray[8] = new TextListCell(Integer.toString(i + 1) + STRING_DP);
            }
            listCellArray[7] = new ObjectListCell(null);
            listCellArray[9] = new TextListCell("");
            listCellArray[10] = this.rsCell;
            listCellArray[11] = new IntegerListCell(1);
            listCellArray[14] = new IntegerListCell(0);
            listCellArray[15] = ISimpleTuner.emptyTextListCell;
            AbstractTuner.getModelPool().memoryList.addRow(listCellArray);
        }
        this.stationsInList = 0;
        AbstractTuner.getModelPool().combiMemoryListCursorChoice.setValue(-1);
    }

    public int getOperationMode() {
        return this.operationMode;
    }

    public void setOperationMode(final int operationMode) {
        if (this.movingStation != null) {
            this.storeStationAtIndex(this.movingStation.parameter1, this.movingStation, this.movingStation.parameter2);
            this.movingStation = null;
        }
        if (operationMode == 1) {
            this.bufferedSelection = AbstractTuner.getModelPool().memoryList.getSelected();
            AbstractTuner.getModelPool().memoryList.setSelected(this.getNextEmptyIndex());
        }
        else if (operationMode == 3) {
            final int selected = AbstractTuner.getModelPool().memoryList.getSelected();
            if (selected != -1) {
                final ObjectListCell objectListCell = (ObjectListCell)AbstractTuner.getModelPool().memoryList.getCell(selected, 7);
                if (objectListCell.value != null) {
                    this.movingStation = (TunerObjectContainer)objectListCell.value;
                    this.movingStation.parameter1 = selected;
                    this.movingStation.parameter2 = ((IntegerListCell)AbstractTuner.getModelPool().memoryList.getCell(selected, 3)).getValue();
                    this.deleteStationAtIndex(selected);
                    AbstractTuner.getModelPool().memoryList.setSelected(selected);
                }
            }
        }
        this.operationMode = operationMode;
    }

    public int getNextEmptyIndex() {
        int n = AbstractTuner.getModelPool().memoryList.getLength();
        for (int i = 0; i < n; ++i) {
            IntegerListCell integerListCell = (IntegerListCell)AbstractTuner.getModelPool().memoryList.getCell(i, 1);
            if (integerListCell.getValue() == 8) {
                return i;
            }
        }
        return -1;
    }

    public int getIndexOfNextStation() {
        IntegerListCell integerListCell;
        ListModelApp listModelApp = AbstractTuner.getModelPool().memoryList;
        int n;
        for (int n2 = n = listModelApp.getSelected() + 1; n2 < 50; ++n2) {
            integerListCell = (IntegerListCell)listModelApp.getCell(n2, 1);
            if (integerListCell.getValue() == 8) {
                continue;
            }
            integerListCell = (IntegerListCell)listModelApp.getCell(n2, 11);
            if (integerListCell.getValue() == 0) {
                continue;
            }
            return n2;
        }
        for (int n2 = 0; n2 < 50; ++n2) {
            if (n == n2) {
                return -1;
            }
            integerListCell = (IntegerListCell)listModelApp.getCell(n2, 1);
            if (integerListCell.getValue() == 8) {
                continue;
            }
            integerListCell = (IntegerListCell)listModelApp.getCell(n2, 11);
            if (integerListCell.getValue() == 0) {
                continue;
            }
            return n2;
        }
        return -1;
    }

    public int getIndexOfStaionInCombiListByIndexInMainList(int n) {
        if (n == -1) {
            AbstractTuner.logTunerMain.log(10000, 65658);
            return -1;
        }
        ObjectListCell objectListCell = (ObjectListCell)AbstractTuner.getModelPool().memoryList.getCell(n, 7);
        if (objectListCell.value == null) {
            return -1;
        }
        TunerObjectContainer tunerObjectContainer = (TunerObjectContainer)objectListCell.value;
        return this.getIndexByObjectContainer(AbstractTuner.getModelPool().combiMemoryList, 7, tunerObjectContainer);
    }

    public int getIndexByService(long l, int n) {
        ListModelApp listModelApp = AbstractTuner.getModelPool().memoryList;
        int n2 = listModelApp.getLength();
        ListCell[] listCellArray = new ListCell[16];
        int n3 = -1;
        for (int i = 0; i < n2; ++i) {
            listModelApp.getRow(i, listCellArray);
            if (((IntegerListCell)listCellArray[1]).getValue() != 5) continue;
            long l2 = ((LongListCell)listCellArray[2]).getValue();
            int n4 = ((IntegerListCell)listCellArray[4]).getValue();
            if (n == n4 && l == l2) {
                return i;
            }
        }
        return n3;
    }

    public int getIndexOfPrevStation() {
        IntegerListCell integerListCell;
        ListModelApp listModelApp = AbstractTuner.getModelPool().memoryList;
        int n2 = listModelApp.getSelected() - 1;
        if (n2 == -1) {
            n2 = 49;
        }
        int n;
        for (n = n2; n >= 0; --n) {
            integerListCell = (IntegerListCell)listModelApp.getCell(n, 1);
            if (integerListCell.getValue() == 8) {
                continue;
            }
            integerListCell = (IntegerListCell)listModelApp.getCell(n, 11);
            if (integerListCell.getValue() == 0) {
                continue;
            }
            return n;
        }
        for (n = 49; n > n2; --n) {
            integerListCell = (IntegerListCell)listModelApp.getCell(n, 1);
            if (integerListCell.getValue() == 8) {
                continue;
            }
            integerListCell = (IntegerListCell)listModelApp.getCell(n, 11);
            if (integerListCell.getValue() == 0) {
                continue;
            }
            return n;
        }
        return -1;
    }

    public void blockList() {
    }

    public void unblockList() {
        this.highlightBlocked = false;
    }

    public void disableSiriusChannel(int n) {
        int n2 = this.getIndexByIntValue(10064, 4, n);
        if (n2 != -1) {
            AbstractTuner.getModelPool().memoryList.setCell(n2, 11, new IntegerListCell(0));
        }
    }

    public void enableSiriusChannel(int n) {
        int n2 = this.getIndexByIntValue(10064, 4, n);
        if (n2 != -1) {
            AbstractTuner.getModelPool().memoryList.setCell(n2, 11, new IntegerListCell(1));
        }
    }

    public int[] getStoredSiriusSID() {
        int[] nArray = new int[50];
        Arrays.fill(nArray, -1);
        ListCell[] listCellArray = new ListCell[16];
        for (int i = 0; i < AbstractTuner.getModelPool().memoryList.getLength(); ++i) {
            AbstractTuner.getModelPool().memoryList.getRow(i, listCellArray);
            if (!(listCellArray == null || ((IntegerListCell)listCellArray[1]).getValue() != 7)) {
                nArray[i] = ((IntegerListCell)listCellArray[4]).getValue();
            }
        }
        return nArray;
    }

    public boolean isListBlocked() {
        return this.highlightBlocked;
    }

    public synchronized void tuneFromMemoryList(int n, int n2) {
        int n4;
        n4 = this.getIntValueByIndex(n2, 1, n);
        boolean bl = n2 == 10016;
        AbstractTuner.logTunerHMI.log(10000000, 65659, bl, (long)n);
        if (n4 >= 8) {
            if (AbstractTuner.timerLongPress != null) {
                AbstractTuner.timerLongPress.cancel();
            }
            return;
        }
        if (n4 == 7 && !TunerProxyManager.getInstance().getSDARSTuner().getGUIHandler().isInitialized()) {
            return;
        }
        if (Utilities.isNAR()) {
            try {
                if (n4 != 7) {
                    ((GUIHandlerSDARS)TunerProxyManager.getInstance().getSDARSTuner().getGUIHandler()).clearToolTip();
                } else {
                    AbstractTuner.getModelPool().memoryList.addHint(4);
                }
            }
            catch (ClassCastException classCastException) {
                AbstractTuner.logTunerMain.log(10000000, "SDARS Tuner is dummy, cannot clear tooltip");
            }
        }
        if (TunerStatus.taVolumeAdjustmentActive) {
            Utilities.getHMIService().fireSMEvent(0, 100013);
        }
        ListModelApp listModelApp;
        int n3;
        if ((n3 = ((IntegerListCell)(listModelApp = (ListModelApp)((Object)AbstractTuner.getModelPool().getModel(n2))).getCell(n, 11)).getValue()) != 0) {
            this.highlightInMemoryList(n, bl, true);
        }
        else {
            return;
        }
        TunerObjectContainer tunerObjectContainer = (TunerObjectContainer)((ObjectListCell)listModelApp.getCell((int)n, (int)7)).value;
        tunerObjectContainer.parameter1 = bl ? 1 : 0;
        switch (tunerObjectContainer.type) {
            case 3:
                GUIHandlerAMFM gUIHandlerAMFM = (GUIHandlerAMFM)TunerProxyManager.getInstance().getAmFmTuner().getGUIHandler();
                gUIHandlerAMFM.setActiveStationValues(tunerObjectContainer.getAMFMService(), -1);
                int n6 = AbstractTuner.getComponentIdByWaveband(tunerObjectContainer.getAMFMService().waveband);
                AbstractTuner.getModelPool().moveCursorReplacementChoice.setValue(n6);
                StationListHandler stationListHandler = (StationListHandler)gUIHandlerAMFM.getStationListHandler();
                Station station = tunerObjectContainer.getAMFMService();
                if (station.waveband == 1) {
                    int n7 = this.getIntValueByIndex(n2, 14, n);
                    if (n7 > 0 && !TunerStatus.hdModeOn) {
                        ((ListListener)AMFMTuner.getInstance().getGUIHandler()).itemSelected(10167, 0, 0);
                    }
                    if (n7 >= 1) {
                        AMFMTuner.setActiveStation(station);
                        AMFMTuner.getHDStatusHandlerFM().setHdStation(station, n7);
                    }
                    else {
                        AMFMTuner.getHDStatusHandlerFM().setNonHdStation(station);
                        stationListHandler.highlightStation(station, stationListHandler.getContentModel(), true);
                    }
                }
                else if (station.waveband == 3) {
                    int n5 = this.getIntValueByIndex(n2, 14, n);
                    if (n5 > 0 && !TunerStatus.hdModeOn) {
                        ((ListListener)AMFMTuner.getInstance().getGUIHandler()).itemSelected(10167, 0, 0);
                    }
                }
                break;
            case 0: {
                ServiceInfo serviceInfo = tunerObjectContainer.getDABService();
                serviceInfo.ShortName = Utilities.getShortName(serviceInfo.FullName, serviceInfo.AbbreviationMatrix);
                ((GUIHandlerDAB)TunerProxyManager.getInstance().getDABTuner().getGUIHandler()).setActiveTunerObject(tunerObjectContainer, true);
                AbstractTuner.getModelPool().moveCursorReplacementChoice.setValue(5);
                break;
            }
            case 5: {
                TunerProxyManager.getInstance().getSDARSTuner().updateSelectedStation(tunerObjectContainer.getSDARSService(), 1);
                AbstractTuner.getModelPool().moveCursorReplacementChoice.setValue(7);
                break;
            }
            default:
        }
        TunerProxyManager.getInstance().getAmFmTuner().getGUIHandler().flushModelGroup();
        TunerProxyManager.getInstance().getDABTuner().getGUIHandler().flushModelGroup();
        TunerProxyManager.getInstance().getSDARSTuner().getGUIHandler().flushModelGroup();
        if (n4 == 7) {
            tunerObjectContainer.parameter2 = this.getIntValueByIndex(n2, 11, n);
        } else if (n4 == 1) {
            tunerObjectContainer.hdChannel = this.getIntValueByIndex(n2, 14, n);
            if (tunerObjectContainer.hdChannel == 0) {
                tunerObjectContainer.hdChannel = 1;
            }
        }
        this.restartTuneBlockTimer(tunerObjectContainer);
    }

    public IntegerListCell getRsCell(boolean bl) {
        if (bl) {
            return this.rsCellCombi;
        }
        return this.rsCell;
    }

    public ListCell getRsCellHd() {
        return this.rsCellHd;
    }

    public void highlightInMemoryList(Station station, boolean bl) {
        AbstractTuner.logTunerHMI.log(10000000, "highlightInMemoryList called - Station");
        if (TunerStatus.memoryListInitialized) {
            if (AbstractTuner.getComponentIdByWaveband(station.waveband) != AbstractTuner.getBandState().getActiveTuner()) {
                AbstractTuner.logTunerHMI.log(10000000, "highlightInMemoryList called for worng waveband, ignoring");
                return;
            }
            int n = -1;
            int n2 = -1;
            this.blockedStation = null;
            this.blockedService = null;
            this.blockedStationInfo = null;
            int n3 = 1;
            if (station.waveband == 1) {
                n3 = AMFMTuner.getHDStatusHandlerFM().getPlayingChannel();
            }
            if ((n = this.getIndexByStationHD((ListModelApp)((Object)AbstractTuner.getModelPool().getModel(10064)), 0, station, n3)) != -1) {
                n2 = this.getIndexOfStaionInCombiListByIndexInMainList(n);
            }
            if (!this.highlightBlocked || bl) {
                this.highlightInMemoryList(n, n2, false);
            } else {
                this.blockedStation = station;
                this.restartUnblockTimer();
            }
            AbstractTuner.getModelPool().moveCursorReplacementChoice.setValue(AbstractTuner.getModelPool().bandChoice.getValue());
        } else {
            this.highlightRequest = 1;
        }
    }

    public void highlightInMemoryList(ServiceInfo serviceInfo, boolean bl) {
        AbstractTuner.logTunerHMI.log(10000000, "highlightInMemoryList called - ServiceInfo");
        this.blockedStation = null;
        this.blockedService = null;
        this.blockedStationInfo = null;
        if (!TunerStatus.memoryListInitialized) {
            this.highlightRequest = 5;
            return;
        }
        if (serviceInfo == null) {
            return;
        }
        int n = this.getIndexByService(serviceInfo.SID, serviceInfo.EnsID);
        int n2 = -1;
        if (n != -1) {
            n2 = this.getIndexOfStaionInCombiListByIndexInMainList(n);
        }
        if (!this.highlightBlocked || bl) {
            this.highlightInMemoryList(n, n2, false);
        } else {
            this.blockedService = serviceInfo;
            this.restartUnblockTimer();
        }
    }

    public void highlightInMemoryList(StationInfo stationInfo, boolean bl) {
        this.blockedStation = null;
        this.blockedService = null;
        this.blockedStationInfo = null;
        if (!TunerStatus.memoryListInitialized) {
            this.highlightRequest = 7;
            return;
        }
        if (stationInfo == null) {
            return;
        }
        int n = this.getIndexByIntValue(10064, 4, stationInfo.SID);
        int n2 = -1;
        if (n != -1) {
            n2 = this.getIndexOfStaionInCombiListByIndexInMainList(n);
        }
        if (!this.highlightBlocked || bl) {
            this.highlightInMemoryList(n, n2, false);
        } else {
            this.blockedStationInfo = stationInfo;
            this.restartUnblockTimer();
        }
    }

    public void highlightInMemoryList(int n, boolean bl, boolean bl2) {
        this.blockedStation = null;
        this.blockedService = null;
        this.blockedStationInfo = null;
        AbstractTuner.logTunerHMI.log(10000000, 65660, bl, (long)n);
        int n2 = -1;
        if (bl) {
            n2 = n;
            String string = ((TextListCell)AbstractTuner.getModelPool().combiMemoryList.getCell(n, 8)).getText();
            n = this.getIndexByStringValue(10064, 8, string);
        } else if (n != -1) {
            n2 = this.getIndexOfStaionInCombiListByIndexInMainList(n);
        }
        AbstractTuner.logTunerHMI.log(10000000, 65661, (long)n2, (long)n);
        this.highlightInMemoryList(n, n2, bl2);
    }

    private void highlightInMemoryList(int n, int n2, boolean bl) {
        if (TunerStatus.activeScreen == 10064 || TunerStatus.combiMemListActive) {
            if (this.highlightBlocked) {
                this.restartUnblockTimer();
            } else {
                this.highlightBlocked = true;
            }
        }
        if (n == -1) {
            AbstractTuner.getModelPool().tunMemLoadModeChoice.setValue(0);
        } else {
            AbstractTuner.getModelPool().tunMemLoadModeChoice.setValue(1);
            String string = ((TextListCell)AbstractTuner.getModelPool().memoryList.getCell(n, 8)).getText();
            AbstractTuner.getModelPool().moveCursorCurrentEntryLabel.setText(string);
        }
        if (this.operationMode == 0) {
            if (bl) {
                AbstractTuner.getModelPool().memoryList.addHint(1);
            }
            AbstractTuner.getModelPool().memoryList.setSelected(n);
            AbstractTuner.getModelPool().memoryList.removeHint(1);
            AbstractTuner.logTunerHMI.log(10000000, 65662, (long)n);
        }
        AbstractTuner.logTunerHMI.log(10000000, 65663, (long)n2);
        AbstractTuner.getModelPool().combiMemoryList.setSelected(n2);
    }

    public void cancelTimer(Timer timer) {
    }

    public void cancelTuneBlock() {
        if (this.tuneBlocker != null) {
            this.tuneBlocker.cancel();
        }
        this.bufferedTunerObject = null;
    }

    public void fireTimer(final Timer timer) {
        if (timer.equals(this.unblockTimer)) {
            if (this.operationMode != 3) {
                this.highlightBlocked = false;
                if (this.blockedStation != null) {
                    this.highlightInMemoryList(this.blockedStation, true);
                }
                else if (this.blockedStationInfo != null) {
                    this.highlightInMemoryList(this.blockedStationInfo, true);
                }
                else if (this.blockedService != null) {
                    this.highlightInMemoryList(this.blockedService, true);
                }
            }
        }
        else if (timer.equals(this.tuneBlocker) && this.bufferedTunerObject != null) {
            switch (this.bufferedTunerObject.type) {
                case 3:
                    final Station amfmService = this.bufferedTunerObject.getAMFMService();
                    final int componentIdByWaveband = AbstractTuner.getComponentIdByWaveband(amfmService.waveband);
                    if (componentIdByWaveband == AbstractTuner.getModelPool().bandChoice.getValue()) {
                        AMFMTuner.getInstance().tuneStation(amfmService.frequency, amfmService.pi, this.bufferedTunerObject.hdChannel);
                        break;
                    }
                    switch (componentIdByWaveband) {
                        case 1: {
                            AMFMTuner.setActiveStationFM(amfmService);
                            AMFMTuner.setRequestedHDChannel(this.bufferedTunerObject.hdChannel);
                            break;
                        }
                        case 2: {
                            AMFMTuner.setActiveStationMW(amfmService);
                            break;
                        }
                        case 3: {
                            AMFMTuner.setActiveStationLW(amfmService);
                            break;
                        }
                        default: {
                            return;
                        }
                    }
                    AppTuner.getInstance().itemSelected(10006, componentIdByWaveband, this.bufferedTunerObject.parameter1);
                    break;
                case 0: {
                    TunerProxyManager.getInstance().getDABTuner().getGUIHandler().getStationListHandler().unblockList(false);
                    TunerProxyManager.getInstance().getDABTuner().selectServiceAndHighlight(2, this.bufferedTunerObject);
                    if (5 != AbstractTuner.getModelPool().bandChoice.getValue()) {
                        AppTuner.getInstance().itemSelected(10006, 5, this.bufferedTunerObject.parameter1);
                    }
                    break;
                }
                case 5:
                    final StationInfo sdarsService = this.bufferedTunerObject.getSDARSService();
                    if (this.bufferedTunerObject.parameter2 == 1) {
                        TunerProxyManager.getInstance().getSDARSTuner().selectStationAndHighlight(sdarsService, false);
                        if (AbstractTuner.getModelPool().bandChoice.getValue() != 7) {
                            AppTuner.getInstance().itemSelected(10006, 7, this.bufferedTunerObject.parameter1);
                        }
                    }
                    else {
                        TunerProxyManager.getInstance().getSDARSTuner().getAdvisoryHandler().requestAdvisory(3);
                    }
                    break;
                default:
            }
        }
    }

    public void convertToCombiListRow(ListCell[] listCellArray) {
        int n;
        if (Utilities.isNAR() && (n = ((IntegerListCell)listCellArray[1]).getValue()) != 7) {
            String string = ((TextListCell)listCellArray[9]).getText();
            StringBuffer stringBuffer = new StringBuffer();
            stringBuffer.append(string);
            stringBuffer.append(" ");
            String string2 = ((TextListCell)listCellArray[15]).getText().trim();
            if (string2.length() != 0) {
                stringBuffer.append(string2);
            } else if (n == 1) {
                stringBuffer.append("FM");
            } else if (n == 2) {
                stringBuffer.append("AM");
            }
            listCellArray[0] = new TextListCell(stringBuffer.toString());
        }
        listCellArray[10] = this.rsCellCombi;
    }

    private class CombiListComparator
    implements Comparator {
        private CombiListComparator() {
        }

        public int compare(Object object, Object object2) {
            String string = ((TextListCell)((ListCell[])(Object)object)[8]).getText();
            String string2 = ((TextListCell)((ListCell[])(Object)object2)[8]).getText();
            return string.compareToIgnoreCase(string2);
        }
    }
}

