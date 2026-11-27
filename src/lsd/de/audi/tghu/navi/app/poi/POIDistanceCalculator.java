/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.poi;

import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.ListRow;
import de.audi.atip.hmi.model.ListRowComparator;
import de.audi.atip.hmi.modelaccess.SlidingListModelApp;
import de.audi.atip.timer.Timer;
import de.audi.atip.timer.TimerListener;
import de.audi.tghu.navi.app.NaviModelBank;
import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.poi.POIContext;
import de.audi.tghu.navi.app.poi.POIContextManager;
import de.audi.tghu.navi.app.poi.POIModelManager;
import de.audi.tghu.navi.app.poi.PetrolStationService;
import de.audi.tghu.navi.app.poi.RRDCalculator;
import de.audi.tghu.navi.app.poi.google.GoogleSearchListener;
import de.audi.tghu.navi.app.sds.NaviSDSPOIHandler;
import de.audi.tghu.navi.app.sds.SDSPOINameRow;
import de.audi.tghu.navi.app.slidinglist.NavigationSlidingListRow;
import de.audi.tghu.navi.app.slidinglist.poi.DistanceDifferentiationRow;
import de.audi.tghu.navi.app.slidinglist.poi.GoogleListRow;
import de.audi.tghu.navi.app.slidinglist.poi.PetrolStationRow;
import de.audi.tghu.navi.app.util.Util;
import org.dsi.ifc.navigation.LIValuelistelement;
import org.dsi.ifc.navigation.PosPosition;
import de.audi.atip.log.LogChannel;

public class POIDistanceCalculator
implements TimerListener {
    public static final int DEFAULT_MAX_ROWS_TO_CALC = 10;
    public static final int POS_MAX_ROWS_TO_CALC = 9;
    public static final int SDS_MAX_ROWS_TO_CALC = 5;
    public static final int AR_MAX_ROWS_TO_CALC = 20;
    public static final int MAX_ROWS_TO_CALC = 20;
    public static final long AIR_DELAY = 5000L;
    public static final long RRD_DELAY = 60000L;
    private static POIDistanceCalculator calculator;
    private static SectionComparator sectionComparator;
    private static OverallSectionComparator overallSectionComparator;
    private static PetrolStationRow tmpPetrolStationRow;
    private static SDSPOINameRow tmpSDSPOINameRow;
    private static GoogleListRow tmpGoogleListRow;
    private NaviModelBank modelBank = Navigation.getModelBank();
    private RRDCalculator rrdCalculator = new RRDCalculator();
    private Timer updateAirdistanceTimer = new Timer("UpdateAirDistanceTimer", 5, null, this, 5000L, false);
    private Timer updateRRDTimer = new Timer("UpdateRRDTimer", 5, null, this, 60000L, false);

    private POIDistanceCalculator() {
    }

    public static POIDistanceCalculator getInstance() {
        if (calculator == null) {
            calculator = new POIDistanceCalculator();
        }
        return calculator;
    }

    public void nameListEntered(int n) {
        Navigation.getLogChannel().log(1000000, 263542, (long)n);
        this.rrdCalculator.stopRRDCalculation();
        this.cancelTimers();
        POIContext pOIContext = POIContextManager.getInstance().getCurrentContext();
        POIContext.DistanceContainer distanceContainer = pOIContext.getDistanceContainer();
        distanceContainer.setListType(n);
        int n2 = this.getRRDCalculationLimit(n);
        if (n2 > 0) {
            this.triggerRRDCalculation(n);
            this.updateRRDTimer.restart();
        }
        if (this.performDirectionAndAirDistanceUpdates(n)) {
            this.updateAirdistanceTimer.restart();
        }
    }

    public void nameListLeft(int n) {
        Navigation.getLogChannel().log(1000000, 263543, (long)n);
        this.rrdCalculator.stopRRDCalculation();
        this.cancelTimers();
    }

    public int getStoredRRD(int n) {
        int n2 = -1;
        POIContext pOIContext = POIContextManager.getInstance().getCurrentContext();
        if (pOIContext == null) {
            Navigation.getLogChannel().log(100000, 263544);
        } else {
            POIContext.DistanceContainer distanceContainer = pOIContext.getDistanceContainer();
            n2 = distanceContainer.getDistance(n);
        }
        return n2;
    }

    public synchronized void updateRRDCalculationInfo(int[] nArray) {
        Navigation.getLogChannel().log(1000000, 263545);
        if (!this.updateRRDTimer.isRunning()) {
            Navigation.getLogChannel().log(1000000, 263546);
            return;
        }
        POIContext pOIContext = POIContextManager.getInstance().getCurrentContext();
        if (pOIContext == null) {
            Navigation.getLogChannel().log(100000, 263547);
            return;
        }
        POIContext.DistanceContainer distanceContainer = pOIContext.getDistanceContainer();
        distanceContainer.storeRRDDistances(nArray);
        int n = distanceContainer.getListType();
        switch (n) {
            case 3: {
                PetrolStationService.getInstance().updateRRDDistances(nArray);
                break;
            }
            case 0: 
            case 1: 
            case 2: {
                SlidingListModelApp slidingListModelApp = this.getCurrentInfiniteList(n);
                int n2 = this.getRRDCalculationLimit(n);
                if (slidingListModelApp != null && n2 > 0) {
                    ListRow[] listRowArray = this.getSection(slidingListModelApp, 0, n2 - 1);
                    POIModelManager.updateRRDDistances(slidingListModelApp, listRowArray, n, nArray);
                    break;
                }
                Navigation.getLogChannel().log(100000, 263548, (Object)slidingListModelApp, (long)n2);
                break;
            }
            case 4: {
                Navigation.getInstance().getSdsHandler().getPOIHandler().updateRRDDistances(nArray);
                break;
            }
            default: {
                Navigation.getLogChannel().log(100000, 263549, (long)n);
            }
        }
    }

    private int getRRDCalculationLimit(int n) {
        int n2 = 0;
        int n3 = POIContextManager.getInstance().getCurrentContext().getPOIInputType();
        if (Util.isBasic()) {
            Navigation.getLogChannel().log(1000000, 263550);
        } else if (n == 1) {
            Navigation.getLogChannel().log(1000000, 263551);
        } else if (n == 4) {
            boolean bl = Navigation.getInstance().getSdsHandler().getPOIHandler().hasGeoPositions(5);
            Navigation.getLogChannel().log(10000000, 263552, bl, (long)n3);
            if (bl) {
                switch (n3) {
                    case 5: 
                    case 6: 
                    case 9: {
                        n2 = 5;
                        break;
                    }
                    default: {
                        n2 = 0;
                    }
                }
            }
        } else if (n == 5) {
            Navigation.getLogChannel().log(1000000, 263553);
        } else {
            switch (n3) {
                case 6: {
                    n2 = 9;
                    break;
                }
                case 5: {
                    n2 = 20;
                    break;
                }
                case 9: {
                    n2 = 10;
                    break;
                }
                case 10: {
                    n2 = 10;
                    break;
                }
                default: {
                    n2 = 0;
                }
            }
        }
        Navigation.getLogChannel().log(1000000, 263554, (long)n2);
        return n2;
    }

    private SlidingListModelApp getCurrentInfiniteList(int n) {
        SlidingListModelApp slidingListModelApp = null;
        switch (n) {
            case 0: {
                slidingListModelApp = this.modelBank.navDestPOIClassCatListSlidingList;
                break;
            }
            case 1: {
                slidingListModelApp = this.modelBank.navDestPOIClassNameinputListSlidingList;
                break;
            }
            case 2: {
                slidingListModelApp = this.modelBank.navMemPOIFoundSlidingList;
                break;
            }
            default: {
                Navigation.getLogChannel().log(100000, 263555, (long)n);
                slidingListModelApp = null;
            }
        }
        return slidingListModelApp;
    }

    private boolean performDirectionAndAirDistanceUpdates(int n) {
        int n2 = POIContextManager.getInstance().getCurrentContext().getPOIInputType();
        boolean bl = false;
        switch (n2) {
            case 5: 
            case 6: 
            case 9: 
            case 10: 
            case 12: {
                if (n == 4) {
                    bl = Navigation.getInstance().getSdsHandler().getPOIHandler().hasGeoPositions(5);
                    break;
                }
                bl = true;
                break;
            }
            default: {
                bl = false;
            }
        }
        Navigation.getLogChannel().log(10000000, 263556, bl, (long)n2);
        return bl;
    }

    private void triggerRRDCalculation(int n) {
        Navigation.getLogChannel().log(10000000, 263557, (long)n);
        int n2 = this.getRRDCalculationLimit(n);
        if (n2 <= 0) {
            Navigation.getLogChannel().log(100000, 263558, (long)n2);
            return;
        }
        switch (n) {
            case 3:
                LIValuelistelement[] lIValuelistelementArray = PetrolStationService.getInstance().getVisiblePetrolStations();
                this.rrdCalculator.startRRDCalculation(lIValuelistelementArray);
                break;
            case 0: 
            case 1: 
            case 2:
                SlidingListModelApp slidingListModelApp = this.getCurrentInfiniteList(n);
                if (slidingListModelApp != null && n2 > 0) {
                    ListRow[] listRowArray = this.getSection(slidingListModelApp, 0, n2 - 1);
                    this.rrdCalculator.startRRDCalculation(listRowArray);
                    break;
                }
                Navigation.getLogChannel().log(100000, 263559, (Object)slidingListModelApp, (long)n2);
                break;
            case 4:
                lIValuelistelementArray = Navigation.getInstance().getSdsHandler().getPOIHandler().getGeoPositions(n2);
                this.rrdCalculator.startRRDCalculation(lIValuelistelementArray);
                break;
            default: {
                Navigation.getLogChannel().log(100000, 263560, (long)n);
            }
        }
    }

    private synchronized void updateDirectionAndAirDistance(int n) {
        Navigation.getLogChannel().log(1000000, 263561);
        PosPosition posPosition = Util.getVehiclePosition();
        int n2 = posPosition.longitude;
        int n3 = posPosition.latitude;
        switch (n) {
            case 3:
                ListCell[][] listCellArray = PetrolStationService.getInstance().getAlongRouteListCells();
                for (int i = 0; i < listCellArray.length; ++i) {
                    tmpPetrolStationRow.setCells(listCellArray[i]);
                    this.updateDirection(tmpPetrolStationRow, posPosition);
                    this.updateAirDistance(tmpPetrolStationRow, n2, n3);
                }
                ListCell[][] listCellArray2 = PetrolStationService.getInstance().getVicinityListCells();
                for (int i = 0; i < listCellArray2.length; ++i) {
                    tmpPetrolStationRow.setCells(listCellArray2[i]);
                    this.updateDirection(tmpPetrolStationRow, posPosition);
                    this.updateAirDistance(tmpPetrolStationRow, n2, n3);
                }
                POIModelManager.updatePetrolStationLists(listCellArray, listCellArray2);
                break;
            case 0: 
            case 1: 
            case 2:
                SlidingListModelApp slidingListModelApp = this.getCurrentInfiniteList(n);
                ListRow[] listRowArray = this.getOverallSection(slidingListModelApp);
                if (slidingListModelApp != null && listRowArray != null) {
                    for (int i = 0; i < listRowArray.length; ++i) {
                        if (listRowArray[i] instanceof DistanceDifferentiationRow) {
                            DistanceDifferentiationRow distanceDifferentiationRow = (DistanceDifferentiationRow)((Object)listRowArray[i]);
                            this.updateDirection(distanceDifferentiationRow, posPosition);
                            this.updateAirDistance(distanceDifferentiationRow, n2, n3);
                        }
                    }
                    slidingListModelApp.addHint(8);
                    slidingListModelApp.updateRows(listRowArray);
                    break;
                }
                Navigation.getLogChannel().log(100000, 263562, (Object)slidingListModelApp, (Object)listRowArray);
                break;
            case 4:
                ListCell[][] listCellArray3 = Navigation.getInstance().getSdsHandler().getPOIHandler().getPOINameListCells();
                for (int i = 0; i < listCellArray3.length; ++i) {
                    tmpSDSPOINameRow.setCells(listCellArray3[i]);
                    this.updateDirection(tmpSDSPOINameRow, posPosition);
                    this.updateAirDistance(tmpSDSPOINameRow, n2, n3);
                }
                Navigation.getInstance().getSdsHandler().getPOIHandler().updatePOINameList(listCellArray3);
                break;
            case 5:
                ListCell[][] listCellArray4 = GoogleSearchListener.getInstance().getGoogleSearchService().getPOINameListCells();
                for (int i = 0; i < listCellArray4.length; ++i) {
                    tmpGoogleListRow.setCells(listCellArray4[i]);
                    this.updateDirection(tmpGoogleListRow, posPosition);
                    this.updateAirDistance(tmpGoogleListRow, n2, n3);
                }
                GoogleSearchListener.getInstance().getGoogleSearchService().updateGoogleList(listCellArray4);
                break;
            default: {
                Navigation.getLogChannel().log(100000, 263563, (long)n);
            }
        }
    }

    private void updateDirection(DistanceDifferentiationRow distanceDifferentiationRow, PosPosition posPosition) {
        int n = Util.computeAbsoluteDirection(posPosition, distanceDifferentiationRow.getLongitude(), distanceDifferentiationRow.getLatitude());
        int n2 = Util.convertRotatingDirection(n, posPosition.heading);
        int n3 = distanceDifferentiationRow.getDirection();
        Navigation.getLogChannel().log(100000000, 263564, (long)n3, (long)n2);
        distanceDifferentiationRow.setDirection(n2);
    }

    private void updateAirDistance(DistanceDifferentiationRow distanceDifferentiationRow, int n, int n2) {
        int n3 = distanceDifferentiationRow.getDistance();
        if (!distanceDifferentiationRow.isMarkedAsRRD()) {
            int n4 = Util.computeAirDistance(n, n2, distanceDifferentiationRow.getLongitude(), distanceDifferentiationRow.getLatitude());
            distanceDifferentiationRow.setAirDistance(n4);
            Navigation.getLogChannel().log(100000000, 263565, (long)n3, (long)n4);
        } else {
            Navigation.getLogChannel().log(100000000, 263566, (long)n3);
        }
    }

    private ListRow[] getSection(SlidingListModelApp slidingListModelApp, int n, int n2) {
        ListRow[] listRowArray = null;
        if (slidingListModelApp != null && n < n2) {
            sectionComparator.init(n, n2);
            listRowArray = slidingListModelApp.getRows(sectionComparator);
        }
        return listRowArray;
    }

    private ListRow[] getOverallSection(SlidingListModelApp slidingListModelApp) {
        ListRow[] listRowArray = null;
        if (slidingListModelApp != null) {
            listRowArray = slidingListModelApp.getRows(overallSectionComparator);
        }
        return listRowArray;
    }

    public void cancelTimer(Timer timer) {
        Navigation.getLogChannel().log(1000000, 263567, (Object)timer);
    }

    public void fireTimer(Timer timer) {
        Navigation.getLogChannel().log(1000000, 263568, (Object)timer);
        POIContext pOIContext = POIContextManager.getInstance().getCurrentContext();
        if (pOIContext == null) {
            Navigation.getLogChannel().log(100000, 263569);
            return;
        }
        POIContext.DistanceContainer distanceContainer = pOIContext.getDistanceContainer();
        int n = distanceContainer.getListType();
        if (timer == this.updateAirdistanceTimer) {
            this.updateDirectionAndAirDistance(n);
        } else if (timer == this.updateRRDTimer) {
            this.triggerRRDCalculation(n);
        } else {
            Navigation.getLogChannel().log(100000, 263570, (Object)timer);
        }
    }

    private void cancelTimers() {
        this.updateAirdistanceTimer.cancel();
        this.updateRRDTimer.cancel();
    }

    public void unitsChanged() {
        Navigation.getLogChannel().log(10000000, 263571);
        this.refreshList(this.modelBank.navMemPOIFoundSlidingList);
        this.refreshList(this.modelBank.navDestPOIClassCatListSlidingList);
        this.refreshList(this.modelBank.navDestPOIClassNameinputListSlidingList);
        final NaviSDSPOIHandler poiHandler = Navigation.getInstance().getSdsHandler().getPOIHandler();
        if (poiHandler != null) {
            final ListCell[][] poiNameListCells = poiHandler.getPOINameListCells();
            if (poiNameListCells.length > 0) {
                Navigation.getLogChannel().log(10000000, 263572, poiNameListCells.length);
                for (int i = 0; i < poiNameListCells.length; ++i) {
                    POIDistanceCalculator.tmpSDSPOINameRow.setCells(poiNameListCells[i]);
                    POIDistanceCalculator.tmpSDSPOINameRow.reformatDistance();
                }
                Navigation.getInstance().getSdsHandler().getPOIHandler().updatePOINameList(poiNameListCells);
            }
        }
        final ListCell[][] poiNameListCells2 = GoogleSearchListener.getInstance().getGoogleSearchService().getPOINameListCells();
        if (poiNameListCells2.length > 0) {
            Navigation.getLogChannel().log(10000000, 263573, poiNameListCells2.length);
            for (int j = 0; j < poiNameListCells2.length; ++j) {
                POIDistanceCalculator.tmpGoogleListRow.setCells(poiNameListCells2[j]);
                POIDistanceCalculator.tmpGoogleListRow.reformatDistance();
            }
            GoogleSearchListener.getInstance().getGoogleSearchService().updateGoogleList(poiNameListCells2);
        }
        final ListCell[][] alongRouteListCells = PetrolStationService.getInstance().getAlongRouteListCells();
        final ListCell[][] vicinityListCells = PetrolStationService.getInstance().getVicinityListCells();
        if (alongRouteListCells.length > 0 || vicinityListCells.length > 0) {
            Navigation.getLogChannel().log(10000000, 263574, alongRouteListCells.length + vicinityListCells.length);
            for (int k = 0; k < alongRouteListCells.length; ++k) {
                POIDistanceCalculator.tmpPetrolStationRow.setCells(alongRouteListCells[k]);
                POIDistanceCalculator.tmpPetrolStationRow.reformatDistance();
            }
            for (int l = 0; l < vicinityListCells.length; ++l) {
                POIDistanceCalculator.tmpPetrolStationRow.setCells(vicinityListCells[l]);
                POIDistanceCalculator.tmpPetrolStationRow.reformatDistance();
            }
            POIModelManager.updatePetrolStationLists(alongRouteListCells, vicinityListCells);
        }
    }

    private void refreshList(SlidingListModelApp slidingListModelApp) {
        ListRow[] listRowArray = this.getOverallSection(slidingListModelApp);
        if (slidingListModelApp != null && listRowArray != null && listRowArray.length > 0) {
            Navigation.getLogChannel().log(10000000, 263575, (long)slidingListModelApp.getID(), (long)listRowArray.length);
            for (int i = 0; i < listRowArray.length; ++i) {
                DistanceDifferentiationRow distanceDifferentiationRow = (DistanceDifferentiationRow)((Object)listRowArray[i]);
                distanceDifferentiationRow.reformatDistance();
            }
            slidingListModelApp.addHint(8);
            slidingListModelApp.updateRows(listRowArray);
        }
    }

    static {
        sectionComparator = new SectionComparator();
        overallSectionComparator = new OverallSectionComparator();
        tmpPetrolStationRow = new PetrolStationRow();
        tmpSDSPOINameRow = new SDSPOINameRow();
        tmpGoogleListRow = new GoogleListRow();
    }

    private static class SectionComparator
    implements ListRowComparator {
        private int startOffset;
        private int endOffset;

        private SectionComparator() {
        }

        public void init(int n, int n2) {
            this.startOffset = n;
            this.endOffset = n2;
        }

        public boolean equals(ListRow listRow) {
            boolean bl = false;
            if (listRow != null) {
                NavigationSlidingListRow navigationSlidingListRow = (NavigationSlidingListRow)listRow;
                int n = navigationSlidingListRow.getOffset();
                bl = this.startOffset <= n && n <= this.endOffset;
            }
            return bl;
        }
    }

    private static class OverallSectionComparator
    implements ListRowComparator {
        private OverallSectionComparator() {
        }

        public boolean equals(ListRow listRow) {
            return listRow != null;
        }
    }
}

