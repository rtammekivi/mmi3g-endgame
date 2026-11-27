// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.navi.app.poi;

import de.audi.atip.hmi.modelaccess.ListModelApp;
import de.audi.tghu.navi.app.command.DSIResponseContainer;
import org.dsi.ifc.navigation.Location;
import de.audi.tghu.navi.app.slidinglist.poi.DistanceDifferentiationRow;
import de.audi.tghu.navi.app.slidinglist.poi.DistanceUtil;
import de.audi.tghu.navi.app.util.RouteUtil;
import org.dsi.ifc.navigation.RouteDestination;
import org.dsi.ifc.navigation.Route;
import de.audi.tghu.navi.app.HMIListenerManager;
import de.audi.tghu.navi.app.RouteManager;
import de.audi.tghu.navi.app.util.Util;
import de.audi.atip.hmi.model.ListCell;
import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.slidinglist.poi.PetrolStationRow;
import org.dsi.ifc.navigation.LIValuelistelement;
import org.dsi.ifc.navigation.LISpellerData;
import de.audi.atip.log.LogChannel;
import de.audi.tghu.navi.app.NaviModelBank;
import de.audi.atip.hmi.model.ListRow;
import de.audi.tghu.navi.app.poi.POIDistanceCalculator;
import de.audi.tghu.navi.app.poi.POIModelManager;

public class PetrolStationService
{
    public static final int ALONG_ROUTE_LIST_LENGTH = 5;
    public static final int VICINITY_LIST_LENGTH = 10;
    public static final int LISTTYPE_ALONG_ROUTE = 0;
    public static final int LISTTYPE_VICINITY = 1;
    private static PetrolStationService petrolStationService;
    private NaviModelBank modelBank;
    private LogChannel logChannel;
    private LISpellerData lastNonPopupState;
    private LISpellerData alongRouteState;
    private LISpellerData vicinityState;
    private LIValuelistelement[] alongRouteList;
    private LIValuelistelement[] vicinityList;
    private LIValuelistelement[] filteredAlongRouteList;
    private int validAlongRouteListItems;
    private LIValuelistelement[] filteredVicinityList;
    private int validVicinityListItems;
    private boolean pendingFuelWarning;
    private static PetrolStationRow tmpPetrolStationRow;
    
    private PetrolStationService() {
        this.filteredAlongRouteList = new LIValuelistelement[5];
        this.validAlongRouteListItems = 0;
        this.filteredVicinityList = new LIValuelistelement[10];
        this.validVicinityListItems = 0;
        this.pendingFuelWarning = false;
        this.modelBank = Navigation.getModelBank();
        this.logChannel = Navigation.getLogChannel();
        this.logChannel.log(1000000, 263624);
    }
    
    public static PetrolStationService getInstance() {
        if (PetrolStationService.petrolStationService == null) {
            PetrolStationService.petrolStationService = new PetrolStationService();
        }
        return PetrolStationService.petrolStationService;
    }
    
    public void reset() {
        this.lastNonPopupState = null;
        this.alongRouteList = null;
        this.vicinityList = null;
        this.alongRouteState = null;
        this.vicinityState = null;
        this.validAlongRouteListItems = 0;
        this.validVicinityListItems = 0;
        POIModelManager.updatePetrolStationLists(null, null);
    }
    
    public void updateFuelWarning(final boolean b) {
        Navigation.getLogChannel().log(10000000, 263625, b);
    }
    
    public void checkPendingEvents() {
        Navigation.getLogChannel().log(10000000, 263627, this.pendingFuelWarning);
        if (this.pendingFuelWarning) {
            this.fuelLevelLow();
        }
    }
    
    private void fuelLevelLow() {
        this.logChannel.log(1000000, 263628);
        if (!Util.isBasic()) {
            final Route route = RouteManager.getInstance().getRoute(0);
            if (route != null) {
                final RouteDestination[] routelist = route.getRoutelist();
                boolean b = false;
                for (int i = 0; i < routelist.length; ++i) {
                    final Location routeLocation = routelist[i].getRouteLocation();
                    b |= Util.isPetrolStation(routeLocation);
                    if (b) {
                        break;
                    }
                }
                if (!b) {
                    HMIListenerManager.getInstance().getPetrolStationHMIListener().popupFuelWarning();
                }
                else {
                    this.logChannel.log(1000000, 263629);
                }
            }
        }
        else {
            this.logChannel.log(1000000, 263630);
        }
    }
    
    public Route removePetrolStation(Route route) {
        Route route2 = null;
        int n2 = RouteUtil.getRouteLength(route);
        if (n2 > 1) {
            int n = (int)route.getIndexOfCurrentDestination();
            RouteDestination routeDestination;
            if (0 < n && n < n2 && Util.isPetrolStation((routeDestination = route.getDestinationAtPosition(n - 1)).getRouteLocation())) {
                this.logChannel.log(10000000, 263631);
                RouteDestination[] routeDestinationArray = new RouteDestination[n2 - 1];
                int n3;
                for (n3 = 0; n3 < n - 1; ++n3) {
                    routeDestinationArray[n3] = route.getDestinationAtPosition(n3);
                }
                for (n3 = n; n3 < n2; ++n3) {
                    routeDestinationArray[n3 - 1] = route.getDestinationAtPosition(n3);
                }
                route2 = new Route(routeDestinationArray);
                route2.setIndexOfCurrentDestination(n - 1);
            }
        }
        return route2;
    }
    
    public void updatePetrolStationLists() {
        this.logChannel.log(1000000, 263632);
        this.validAlongRouteListItems = 0;
        if (this.alongRouteList != null) {
            for (int n = 0; this.validAlongRouteListItems < 5 && n < this.alongRouteList.length; ++n) {
                if (!this.alongRouteList[n].toRefine) {
                    this.filteredAlongRouteList[this.validAlongRouteListItems] = this.alongRouteList[n];
                    ++this.validAlongRouteListItems;
                }
                else {
                    this.logChannel.log(1000000, 263633, this.alongRouteList[n]);
                }
            }
        }
        this.logChannel.log(1000000, 263634, this.validAlongRouteListItems);
        this.validVicinityListItems = 0;
        if (this.vicinityList != null) {
            final int n2 = 10 - this.validAlongRouteListItems;
            this.logChannel.log(1000000, 263635, n2);
            for (int n3 = 0; this.validVicinityListItems < n2 && n3 < this.vicinityList.length; ++n3) {
                final LIValuelistelement liValuelistelement = this.vicinityList[n3];
                if (!liValuelistelement.toRefine) {
                    if (!this.contains(this.filteredAlongRouteList, this.validAlongRouteListItems, liValuelistelement)) {
                        this.filteredVicinityList[this.validVicinityListItems] = liValuelistelement;
                        ++this.validVicinityListItems;
                    }
                    else {
                        this.logChannel.log(1000000, 263636, liValuelistelement);
                    }
                }
                else {
                    this.logChannel.log(1000000, 263633, liValuelistelement);
                }
            }
        }
        this.logChannel.log(1000000, 263637, this.validVicinityListItems);
        final ListCell[][] array = new ListCell[this.validAlongRouteListItems][PetrolStationRow.getMaxColumns()];
        for (int i = 0; i < this.validAlongRouteListItems; ++i) {
            final PetrolStationRow petrolStationRow = new PetrolStationRow(this.filteredAlongRouteList[i]);
            array[i] = petrolStationRow.getCells();
        }
        final ListCell[][] array2 = new ListCell[this.validVicinityListItems][PetrolStationRow.getMaxColumns()];
        for (int j = 0; j < this.validVicinityListItems; ++j) {
            final PetrolStationRow petrolStationRow2 = new PetrolStationRow(this.filteredVicinityList[j]);
            array2[j] = petrolStationRow2.getCells();
        }
        POIModelManager.updatePetrolStationLists(array, array2);
        POIDistanceCalculator.getInstance().nameListEntered(3);
    }
    
    public LIValuelistelement[] getVisiblePetrolStations() {
        int n = this.validAlongRouteListItems + this.validVicinityListItems;
        LIValuelistelement[] lIValuelistelementArray = new LIValuelistelement[n];
        int n2 = 0;
        int n3 = 0;
        while (n3 < this.validAlongRouteListItems) {
            lIValuelistelementArray[n2] = this.filteredAlongRouteList[n3];
            ++n3;
            ++n2;
        }
        n3 = 0;
        while (n3 < this.validVicinityListItems) {
            lIValuelistelementArray[n2] = this.filteredVicinityList[n3];
            ++n3;
            ++n2;
        }
        return lIValuelistelementArray;
    }
    
    public void updateRRDDistances(final int[] array) {
        this.logChannel.log(1000000, 263638, array.length);
        final ListCell[][] alongRouteListCells = this.getAlongRouteListCells();
        final ListCell[][] vicinityListCells = this.getVicinityListCells();
        int n = 0;
        int n2 = 0;
        for (int i = 0; i < array.length; ++i) {
            if (i < alongRouteListCells.length) {
                PetrolStationService.tmpPetrolStationRow.setCells(alongRouteListCells[n]);
                DistanceUtil.updateRRDfor(PetrolStationService.tmpPetrolStationRow, array[i]);
                ++n;
            }
            else {
                PetrolStationService.tmpPetrolStationRow.setCells(vicinityListCells[n2]);
                DistanceUtil.updateRRDfor(PetrolStationService.tmpPetrolStationRow, array[i]);
                ++n2;
            }
        }
        POIModelManager.updatePetrolStationLists(alongRouteListCells, vicinityListCells);
    }
    
    public String getAlongRouteSelectionInputFor(final int n) {
        return this.filteredAlongRouteList[n].getDataForSetInput();
    }
    
    public String getVicinitySelectionInputFor(final int n) {
        return this.filteredVicinityList[n].getDataForSetInput();
    }
    
    public LISpellerData getAlongRouteState() {
        return this.alongRouteState;
    }
    
    public void setAlongRouteState(final LISpellerData alongRouteState) {
        this.alongRouteState = alongRouteState;
    }
    
    public LISpellerData getVicinityState() {
        return this.vicinityState;
    }
    
    public void setVicinityState(final LISpellerData vicinityState) {
        this.vicinityState = vicinityState;
    }
    
    public LIValuelistelement[] getAlongRouteList() {
        return this.alongRouteList;
    }
    
    public void setAlongRouteList(final LIValuelistelement[] alongRouteList) {
        this.alongRouteList = alongRouteList;
    }
    
    public LIValuelistelement[] getVicinityList() {
        return this.vicinityList;
    }
    
    public void setVicinityList(final LIValuelistelement[] vicinityList) {
        this.vicinityList = vicinityList;
    }
    
    public LISpellerData getLastNonPopupState() {
        return this.lastNonPopupState;
    }
    
    public void setLastNonPopupState(final LISpellerData lastNonPopupState) {
        this.lastNonPopupState = lastNonPopupState;
    }
    
    public Location getCurrentPetrolStation() {
        return (Location)DSIResponseContainer.getInstance().getLiCurrentLD().clone();
    }
    
    private boolean contains(final LIValuelistelement[] array, final int n, final LIValuelistelement liValuelistelement) {
        boolean b = false;
        for (int i = 0; i < n; ++i) {
            if (this.equals(liValuelistelement, array[i])) {
                b = true;
                break;
            }
        }
        return b;
    }
    
    private boolean equals(final LIValuelistelement liValuelistelement, final LIValuelistelement liValuelistelement2) {
        return liValuelistelement.longitude == liValuelistelement2.longitude && liValuelistelement.latitude == liValuelistelement2.latitude;
    }
    
    public ListCell[][] getAlongRouteListCells() {
        final int length = this.modelBank.navMemPetrolStationFoundAlongRouteList.getLength();
        final ListCell[][] array = new ListCell[length][PetrolStationRow.getMaxColumns()];
        for (int i = 0; i < length; ++i) {
            this.modelBank.navMemPetrolStationFoundAlongRouteList.getRow(i, array[i]);
        }
        return array;
    }
    
    public ListCell[][] getVicinityListCells() {
        final int length = this.modelBank.navMemPetrolStationFoundVicinityList.getLength();
        final ListCell[][] array = new ListCell[length][PetrolStationRow.getMaxColumns()];
        for (int i = 0; i < length; ++i) {
            this.modelBank.navMemPetrolStationFoundVicinityList.getRow(i, array[i]);
        }
        return array;
    }
    
    public boolean fillPetrolStationRowAt(final int n, final int n2, final PetrolStationRow petrolStationRow) {
        boolean row;
        if (petrolStationRow == null) {
            Navigation.getLogChannel().log(100000, 263639);
            return false;
        }
        ListModelApp listModelApp;
        if (n == 0) {
            listModelApp = this.modelBank.navMemPetrolStationFoundAlongRouteList;
        }
        else {
            listModelApp = this.modelBank.navMemPetrolStationFoundVicinityList;
        }
        int length = listModelApp.getLength();
        if (0 <= n2 && n2 < length) {
            ListCell[] cells = petrolStationRow.getCells();
            if (cells == null || cells.length < PetrolStationRow.getMaxColumns()) {
                cells = new ListCell[PetrolStationRow.getMaxColumns()];
            }
            row = listModelApp.getRow(n2, cells);
            petrolStationRow.setCells(cells);
        }
        else {
            row = false;
            Navigation.getLogChannel().log(100000, 263640, n2);
        }
        return row;
    }
    
    static {
        PetrolStationService.tmpPetrolStationRow = new PetrolStationRow();
    }
}
