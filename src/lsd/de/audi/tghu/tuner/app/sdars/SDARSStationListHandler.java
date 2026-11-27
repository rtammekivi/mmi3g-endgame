/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.tuner.app.sdars;

import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.ObjectListCell;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.atip.hmi.modelaccess.ListModelApp;
import de.audi.atip.util.SimpleIntObjectMap;
import de.audi.tghu.tuner.app.AbstractListHandler;
import de.audi.tghu.tuner.app.AbstractTuner;
import de.audi.tghu.tuner.app.Utilities;
import de.audi.tghu.tuner.app.sdars.GUIHandlerSDARS;
import de.audi.tghu.tuner.app.sdars.SDARSTuner;
import de.audi.tghu.tuner.ifc.IStationListHandler;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.Comparator;
import org.dsi.ifc.sdarstuner.CategoryInfo;
import org.dsi.ifc.sdarstuner.RadioText;
import org.dsi.ifc.sdarstuner.StationInfo;

public class SDARSStationListHandler
extends AbstractListHandler
implements IStationListHandler {
    public static final int INDEX_CAT_FULL_NAME = 0;
    public static final int INDEX_CAT_SHORT_NAME = 1;
    public static final int INDEX_CAT_ID = 2;
    public static final int INDEX_CAT_SELECTED = 3;
    public static final int INDEX_SETUP_CAT_FULL_NAME = 0;
    public static final int INDEX_SETUP_CAT_SELECTED = 1;
    public static final int INDEX_SETUP_CAT_DISABLED = 2;
    public static final int INDEX_SETUP_CAT_ID = 3;
    public static final int INDEX_ST_NAME = 1;
    public static final int INDEX_ST_CHNUM = 0;
    public static final int INDEX_ST_CATID = 2;
    public static final int INDEX_ST_SID = 4;
    public static final int INDEX_ST_OBJECT = 5;
    public static final int INDEX_ST_SUBSCRIPTION = 3;
    public static final int ALGO_ST_NAME = 1;
    public static final int ALGO_ST_NUMBER = 2;
    public static final int ALGO_CAT_STNUM = 3;
    public static final int ALGO_CAT_STNAM = 4;
    public boolean linkingActive = false;
    public boolean scanPaused = false;
    public IntegerListCell disabledCell = new IntegerListCell(1);
    private int activeSortAlgo = 2;
    private SortAlgoName algoStName;
    private SortAlgoStNumber algoStNumber;
    private SortAlgoCatAndStNumber algoCatStNumber;
    private SortAlgoCatAndName algoCatStName;
    CategoryInfo[] currentCategoryList;
    SimpleIntObjectMap chNumNameMap = new SimpleIntObjectMap();
    private GUIHandlerSDARS guiHandler;
    private boolean catFilterActive = false;
    private int[] filterCatIds = null;

    SDARSStationListHandler(GUIHandlerSDARS gUIHandlerSDARS) {
        this.guiHandler = gUIHandlerSDARS;
    }

    public void blockList() {
    }

    public boolean isListBlocked() {
        return false;
    }

    private void sortCategroryList(CategoryInfo[] categoryInfoArray) {
        AbstractTuner.logTunerHMI.log(10000000, 65938);
        if (categoryInfoArray != null) {
            Arrays.sort(categoryInfoArray, new SortAlgoCategory());
        }
    }

    private boolean hasCategorySubscribedStations(int n, StationInfo[] stationInfoArray) {
        boolean bl = false;
        if (n != 255) {
            for (int i = 0; i < stationInfoArray.length; ++i) {
                if (!(stationInfoArray[i].CategoryNumber != n || stationInfoArray[i].Subsription != 2)) {
                    bl = true;
                    break;
                }
            }
        }
        return bl;
    }

    public void repaintCategoryList() {
        this.paintCategoryList(this.currentCategoryList, SDARSTuner.getInstance().currentStationList);
    }

    void paintCategoryList(CategoryInfo[] categoryInfoArray, StationInfo[] stationInfoArray) {
        ListModelApp listModelApp = AbstractTuner.getModelPool().tunSelectSatCategoryOverList;
        listModelApp.clear();
        int n;
        for (n = 0; n < categoryInfoArray.length; ++n) {
            boolean bl = false;
            if (this.catFilterActive) {
                for (int i = 0; i < this.filterCatIds.length; ++i) {
                    if (this.filterCatIds[i] == categoryInfoArray[n].CategoryNumber) {
                        if (this.hasCategorySubscribedStations(categoryInfoArray[n].CategoryNumber, stationInfoArray)) {
                            bl = true;
                            break;
                        }
                        this.filterCatIds[i] = -1;
                        break;
                    }
                }
                if (!bl) continue;
            }
            if (this.hasCategorySubscribedStations(categoryInfoArray[n].CategoryNumber, stationInfoArray)) {
                ListCell[] listCellArray = new ListCell[4];
                listCellArray[2] = new IntegerListCell(categoryInfoArray[n].CategoryNumber);
                listCellArray[0] = new TextListCell(categoryInfoArray[n].FullLabel);
                listCellArray[1] = new TextListCell(categoryInfoArray[n].ShortLabel);
                listCellArray[3] = new IntegerListCell(0);
                listModelApp.addRow(listCellArray);
            }
        }
        AbstractTuner.getModelPool().tunSetupSDARCategoryList.clear();
        for (n = 0; n < categoryInfoArray.length; ++n) {
            if (this.hasCategorySubscribedStations(categoryInfoArray[n].CategoryNumber, stationInfoArray)) {
                ListCell[] listCellArray = new ListCell[4];
                listCellArray[3] = new IntegerListCell(categoryInfoArray[n].CategoryNumber);
                listCellArray[0] = new TextListCell(categoryInfoArray[n].FullLabel);
                listCellArray[2] = this.disabledCell;
                listCellArray[1] = new IntegerListCell(this.getCatFilterState(categoryInfoArray[n].CategoryNumber));
                AbstractTuner.getModelPool().tunSetupSDARCategoryList.addRow(listCellArray);
            }
        }
    }

    public void setSdarsCategoryList(CategoryInfo[] categoryInfoArray) {
        if (categoryInfoArray == null) {
            if (this.currentCategoryList == null) {
                return;
            }
            categoryInfoArray = this.currentCategoryList;
        }
        if (categoryInfoArray.length == 0) {
            return;
        }
        this.sortCategroryList(categoryInfoArray);
        if (this.filterCatIds == null) {
            this.filterCatIds = SDARSTuner.getInstance().setup.getLastCatFilterIds();
        }
        if (this.filterCatIds.length < categoryInfoArray.length) {
            int[] nArray = new int[categoryInfoArray.length];
            System.arraycopy((Object)this.filterCatIds, 0, (Object)nArray, 0, this.filterCatIds.length);
            Arrays.fill(nArray, this.filterCatIds.length, categoryInfoArray.length, -1);
            this.filterCatIds = nArray;
        }
        this.currentCategoryList = categoryInfoArray;
    }

    private int getCatFilterState(int n) {
        int n2 = 0;
        for (int i = 0; i < this.filterCatIds.length; ++i) {
            if (n == this.filterCatIds[i]) {
                n2 = 1;
                break;
            }
        }
        return n2;
    }

    public void setSdarsStationList(StationInfo[] formatSdarsStationList, final boolean b) {
        if (formatSdarsStationList == null) {
            return;
        }
        AbstractTuner.logTunerHMI.log(10000000, "setSdarsStationListCalled, stationList length is %2, callUpdate is: %1", b, formatSdarsStationList.length);
        if (formatSdarsStationList.length == 0) {
            return;
        }
        formatSdarsStationList = this.formatSdarsStationList(formatSdarsStationList);
        ListModelApp listModelApp = AbstractTuner.getModelPool().sdarsStationList;
        for (int i = 0; i < 2; ++i) {
            try {
                if (i == 0) {
                    listModelApp = AbstractTuner.getModelPool().sdarsStationList;
                }
                else {
                    listModelApp = AbstractTuner.getModelPool().combiSDARSStationList;
                }
                listModelApp.beginTransaction();
                AbstractTuner.logTunerHMI.log(100000000, "setSdarsStationList, transaction started, clearing model");
                listModelApp.clear();
                for (int j = 0; j < formatSdarsStationList.length; ++j) {
                    if (formatSdarsStationList[j] == null) continue;
                    if (formatSdarsStationList[j].StationNumber == 0) continue;
                    if (formatSdarsStationList[j].SID == SDARSTuner.activeStation.SID) {
                        SDARSTuner.activeStation = formatSdarsStationList[j];
                    }
                    this.chNumNameMap.add(formatSdarsStationList[j].StationNumber, formatSdarsStationList[j]);
                    final ListCell[] array = new ListCell[6];
                    if (this.linkingActive) {
                        array[2] = new TextListCell("Linking");
                    }
                    else {
                        array[2] = new TextListCell(this.getCategoryName(formatSdarsStationList[j].CategoryNumber, false));
                    }
                    array[1] = new TextListCell(formatSdarsStationList[j].ShortLabel);
                    array[0] = new TextListCell(Utilities.getFormatedStationNumber(formatSdarsStationList[j].StationNumber));
                    array[5] = new ObjectListCell(formatSdarsStationList[j]);
                    array[4] = new IntegerListCell(formatSdarsStationList[j].SID);
                    if (formatSdarsStationList[j].Subsription == 2) {
                        array[3] = new IntegerListCell(1);
                    }
                    else {
                        array[3] = new IntegerListCell(0);
                        if (i == 1) {
                            continue;
                        }
                    }
                    listModelApp.addRow(array);
                }
                AbstractTuner.logTunerHMI.log(100000000, "setSdarsStationList, transaction finished");
                listModelApp.endTransaction();
            }
            catch (final Exception ex) {
                AbstractTuner.logTunerHMI.log(10000, "setSdarsStationList->Exception");
                AbstractTuner.logTunerHMI.log(10000, "ExP2", ex.getMessage());
                ex.printStackTrace();
                listModelApp.abortTransaction();
            }
            catch (final Error error) {
                AbstractTuner.logTunerHMI.log(10000, "setSdarsStationList->Error");
                AbstractTuner.logTunerHMI.log(10000, error.getMessage());
                error.printStackTrace();
                listModelApp.abortTransaction();
            }
        }
        if (b) {
            SDARSTuner.getInstance().updateSelectedStation(SDARSTuner.activeStation, 1);
        }
    }

    public String getCategoryName(int n, boolean bl) {
        if (this.currentCategoryList == null) {
            return "";
        }
        for (int i = 0; i < this.currentCategoryList.length; ++i) {
            if (this.currentCategoryList[i] == null) continue;
            if (this.currentCategoryList[i].getCategoryNumber() == n) {
                if (bl) {
                    return this.currentCategoryList[i].getFullLabel();
                }
                return this.currentCategoryList[i].getShortLabel();
            }
        }
        return "";
    }

    public void clearCatFilterList() {
        AbstractTuner.getModelPool().tunSetupSDARCategoryList.clear();
        int n = SDARSTuner.getInstance().getCatIdBySID(0);
        if (this.currentCategoryList != null) {
            CategoryInfo categoryInfo = null;
            for (int i = 0; i < this.currentCategoryList.length; ++i) {
                if (this.currentCategoryList[i].CategoryNumber == n) {
                    categoryInfo = this.currentCategoryList[i];
                    break;
                }
            }
            if (categoryInfo != null) {
                ListCell[] listCellArray = new ListCell[4];
                listCellArray[2] = new IntegerListCell(categoryInfo.CategoryNumber);
                listCellArray[0] = new TextListCell(categoryInfo.FullLabel);
                listCellArray[1] = new TextListCell(categoryInfo.ShortLabel);
                listCellArray[3] = new IntegerListCell(0);
                AbstractTuner.getModelPool().tunSetupSDARCategoryList.addRow(listCellArray);
            }
        }
    }

    private void uncheckAllFilters() {
        if (this.filterCatIds == null) {
            this.filterCatIds = SDARSTuner.getInstance().setup.getLastCatFilterIds();
        }
        ListModelApp listModelApp = AbstractTuner.getModelPool().tunSetupSDARCategoryList;
        for (int i = 0; i < listModelApp.getLength(); ++i) {
            listModelApp.setCell(i, 1, new IntegerListCell(0));
        }
        Arrays.fill(this.filterCatIds, -1);
    }

    public synchronized void activateCatFilter(boolean bl) {
        this.catFilterActive = bl;
        if (bl) {
            AbstractTuner.getModelPool().tunSetupSDARCategoryDeactivateChoice.setValue(0);
            AbstractTuner.getModelPool().tunSetupSDARCategoryDeactivateFilterChoice.setValue(1);
            AbstractTuner.getModelPool().categoryFilterDeactivateChoice.setValue(1);
            SDARSTuner.getInstance().setup.enableCatFilter();
        } else {
            AbstractTuner.getModelPool().tunSetupSDARCategoryDeactivateChoice.setValue(1);
            AbstractTuner.getModelPool().tunSetupSDARCategoryDeactivateFilterChoice.setValue(0);
            AbstractTuner.getModelPool().categoryFilterDeactivateChoice.setValue(0);
            this.uncheckAllFilters();
            SDARSTuner sDARSTuner = SDARSTuner.getInstance();
            sDARSTuner.setup.disableCatFilter();
            sDARSTuner.tmpStation = null;
            if (sDARSTuner.receivedStationList != null) {
                sDARSTuner.currentStationList = sDARSTuner.receivedStationList;
            }
        }
        this.setSdarsStationList(SDARSTuner.getInstance().currentStationList, true);
    }

    synchronized Comparator getActiveSortAlgo() {
        switch (this.activeSortAlgo) {
            case 1: {
                if (this.algoStName == null) {
                    this.algoStName = new SortAlgoName();
                }
                return this.algoStName;
            }
            case 2: {
                if (this.algoStNumber == null) {
                    this.algoStNumber = new SortAlgoStNumber();
                }
                return this.algoStNumber;
            }
            case 4: {
                if (this.algoCatStName == null) {
                    this.algoCatStName = new SortAlgoCatAndName();
                }
                return this.algoCatStName;
            }
            case 3: {
                if (this.algoCatStNumber == null) {
                    this.algoCatStNumber = new SortAlgoCatAndStNumber();
                }
                return this.algoCatStNumber;
            }
        }
        this.setSortAlgo(2);
        return this.algoStNumber;
    }

    void storeToolTipText(RadioText radioText) {
    }

    void addCatIdToFilterList(short s) {
        for (int i = 0; i < this.currentCategoryList.length; ++i) {
            if (!(this.filterCatIds[i] != -1)) {
                this.filterCatIds[i] = s;
                break;
            }
        }
        SDARSTuner.getInstance().setup.setCatFilterIds(this.filterCatIds);
    }

    void removeCatIdFromFilterList(int n) {
        for (int i = 0; i < this.currentCategoryList.length; ++i) {
            if (this.filterCatIds[i] == n) {
                this.filterCatIds[i] = -1;
                break;
            }
        }
        SDARSTuner.getInstance().setup.setCatFilterIds(this.filterCatIds);
    }

    public synchronized void setSortAlgo(int n) {
        switch (n) {
            case 1: {
                if (this.algoStName == null) {
                    this.algoStName = new SortAlgoName();
                }
                break;
            }
            case 2: {
                if (this.algoStNumber == null) {
                    this.algoStNumber = new SortAlgoStNumber();
                }
                break;
            }
            case 4: {
                if (this.algoCatStName == null) {
                    this.algoCatStName = new SortAlgoCatAndName();
                }
                break;
            }
            case 3: {
                if (this.algoCatStNumber == null) {
                    this.algoCatStNumber = new SortAlgoCatAndStNumber();
                }
                break;
            }
            default: {
                this.setSortAlgo(2);
            }
        }
        this.activeSortAlgo = n;
        SDARSTuner.getInstance().setup.setSortAlgo(n);
    }

    public synchronized void resortStationList() {
        this.setSdarsStationList(SDARSTuner.getInstance().currentStationList, true);
    }

    public void unblockList(boolean bl) {
    }

    protected StationInfo getNextServiceFromList(int n, boolean bl) {
        int n2 = AbstractTuner.getModelPool().sdarsStationList.getSelected();
        StationInfo stationInfo = null;
        while (true) {
            switch (n) {
                case 1: {
                    if (n2 == AbstractTuner.getModelPool().sdarsStationList.getLength() - 1) {
                        n2 = 0;
                        break;
                    }
                    ++n2;
                    break;
                }
                case 2: {
                    if (n2 == 0) {
                        n2 = AbstractTuner.getModelPool().sdarsStationList.getLength() - 1;
                        break;
                    }
                    --n2;
                    break;
                }
                default:
            }
            stationInfo = (StationInfo)((ObjectListCell)AbstractTuner.getModelPool().sdarsStationList.getCell((int)n2, (int)5)).value;
            if (!bl || stationInfo.Subsription == 2 || n2 < 0 || n2 > AbstractTuner.getModelPool().sdarsStationList.getLength() - 1) {
                break;
            }
        }
        return stationInfo;
    }

    private StationInfo[] formatSdarsStationList(StationInfo[] array) {
        AbstractTuner.logTunerHMI.log(10000000, "formatSdarsStationList");
        if (this.isCatFilterActive()) {
            if (this.filterCatIds == null) {
                this.filterCatIds = SDARSTuner.getInstance().setup.getLastCatFilterIds();
            }
            boolean b = false;
            final ArrayList list = new ArrayList();
            for (int i = 0; i < array.length; ++i) {
                int j = 0;
                while (j < this.filterCatIds.length) {
                    if (array[i].CategoryNumber == this.filterCatIds[j]) {
                        if (array[i].Subsription == 2) {
                            list.add(array[i]);
                            break;
                        }
                        break;
                    }
                    else {
                        if (this.filterCatIds[j] == SDARSTuner.activeStation.CategoryNumber) {
                            b = true;
                        }
                        ++j;
                    }
                }
            }
            if (!b) {
                list.add(SDARSTuner.activeStation);
                SDARSTuner.getInstance().tmpStation = SDARSTuner.activeStation;
            }
            array = (StationInfo[])(Object)list.toArray(new StationInfo[0]);
        }
        try {
            Arrays.sort(array, this.getActiveSortAlgo());
        }
        catch (final Exception ex) {
            AbstractTuner.logTunerMain.log(100000, 65939, ex);
        }
        return array;
    }

    public boolean isCatFilterActive() {
        return this.catFilterActive;
    }

    public synchronized void setLinking(final boolean linkingActive) {
        this.linkingActive = linkingActive;
        SDARSTuner.logTunerSDARsDSI.log(10000000, 65940, this.linkingActive);
        if (linkingActive) {
            this.guiHandler.emptyToolTip();
            AbstractTuner.getModelPool().sdarsStationList.beginTransaction();
            for (int length = AbstractTuner.getModelPool().sdarsStationList.getLength(), i = 0; i < length; ++i) {
                final TextListCell textListCell = (TextListCell)AbstractTuner.getModelPool().sdarsStationList.getCell(i, 2);
                textListCell.setText("Linking");
                AbstractTuner.getModelPool().sdarsStationList.setCell(i, 2, textListCell);
            }
            AbstractTuner.getModelPool().sdarsStationList.addHint(4);
            AbstractTuner.getModelPool().sdarsStationList.endTransaction();
            this.guiHandler.flushModelGroup();
        }
        else {
            this.setSdarsStationList(SDARSTuner.getInstance().currentStationList, true);
            if (this.scanPaused) {
                AbstractTuner.logTunerHMI.log(10000000, 65941);
                this.guiHandler.scan(2);
                this.scanPaused = false;
            }
        }
    }

    public int[] getFilterCatIds() {
        return this.filterCatIds;
    }

    public void setFilterCatIds(int[] nArray) {
        this.filterCatIds = nArray;
        if (SDARSTuner.getInstance().currentStationList.length != 0) {
            this.resortStationList();
        }
    }

    private static class SortAlgoCatAndName
    implements Comparator {
        private SortAlgoCatAndName() {
        }

        public int compare(Object object, Object object2) {
            StationInfo stationInfo = (StationInfo)object;
            StationInfo stationInfo2 = (StationInfo)object2;
            if (stationInfo.CategoryNumber > stationInfo2.CategoryNumber) {
                return 1;
            }
            if (stationInfo.CategoryNumber < stationInfo2.CategoryNumber) {
                return -1;
            }
            if (stationInfo.ShortLabel == null) {
                return 1;
            }
            if (stationInfo2.ShortLabel == null) {
                return -1;
            }
            return stationInfo.ShortLabel.compareToIgnoreCase(stationInfo2.ShortLabel);
        }
    }

    private static class SortAlgoCatAndStNumber
    implements Comparator {
        private SortAlgoCatAndStNumber() {
        }

        public int compare(Object object, Object object2) {
            StationInfo stationInfo = (StationInfo)object;
            StationInfo stationInfo2 = (StationInfo)object2;
            if (stationInfo.CategoryNumber > stationInfo2.CategoryNumber) {
                return 1;
            }
            if (stationInfo.CategoryNumber < stationInfo2.CategoryNumber) {
                return -1;
            }
            if (stationInfo.StationNumber > stationInfo2.StationNumber) {
                return 1;
            }
            if (stationInfo.StationNumber < stationInfo2.StationNumber) {
                return -1;
            }
            return 0;
        }
    }

    private static class SortAlgoName
    implements Comparator {
        private SortAlgoName() {
        }

        public int compare(Object object, Object object2) {
            StationInfo stationInfo = (StationInfo)object;
            StationInfo stationInfo2 = (StationInfo)object2;
            if (stationInfo.ShortLabel == null) {
                return 1;
            }
            if (stationInfo2.ShortLabel == null) {
                return -1;
            }
            return stationInfo.ShortLabel.compareToIgnoreCase(stationInfo2.ShortLabel);
        }
    }

    private static class SortAlgoCategory
    implements Comparator {
        private SortAlgoCategory() {
        }

        public int compare(Object object, Object object2) {
            CategoryInfo categoryInfo = (CategoryInfo)object;
            CategoryInfo categoryInfo2 = (CategoryInfo)object2;
            if (categoryInfo.FullLabel == null) {
                return 1;
            }
            if (categoryInfo2.FullLabel == null) {
                return -1;
            }
            return categoryInfo.FullLabel.compareToIgnoreCase(categoryInfo2.FullLabel);
        }
    }

    private static class SortAlgoStNumber
    implements Comparator {
        private SortAlgoStNumber() {
        }

        public int compare(Object object, Object object2) {
            StationInfo stationInfo = (StationInfo)object;
            StationInfo stationInfo2 = (StationInfo)object2;
            if (stationInfo.StationNumber > stationInfo2.StationNumber) {
                return 1;
            }
            if (stationInfo.StationNumber < stationInfo2.StationNumber) {
                return -1;
            }
            return 0;
        }
    }
}

