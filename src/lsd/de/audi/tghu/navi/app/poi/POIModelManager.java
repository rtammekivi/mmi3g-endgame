/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.poi;

import de.audi.atip.hmi.model.IconCell;
import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.ListRow;
import de.audi.atip.hmi.model.ObjectListCell;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.atip.hmi.modelaccess.ListModelApp;
import de.audi.atip.hmi.modelaccess.MatchspellerModelApp;
import de.audi.atip.hmi.modelaccess.SlidingListModelApp;
import de.audi.tghu.navi.app.NaviModelBank;
import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.RouteManager;
import de.audi.tghu.navi.app.poi.POIContext;
import de.audi.tghu.navi.app.poi.POIContextManager;
import de.audi.tghu.navi.app.slidinglist.poi.AmbiguousSelCityRow;
import de.audi.tghu.navi.app.slidinglist.poi.CategoryListRow;
import de.audi.tghu.navi.app.slidinglist.poi.ClassListRow;
import de.audi.tghu.navi.app.slidinglist.poi.DistanceUtil;
import de.audi.tghu.navi.app.slidinglist.poi.POINameListModuleRow;
import de.audi.tghu.navi.app.slidinglist.poi.POINameRow;
import de.audi.tghu.navi.app.slidinglist.poi.POINameSearchModuleRow;
import de.audi.tghu.navi.app.slidinglist.poi.POINameUniqueListModuleRow;
import de.audi.tghu.navi.app.slidinglist.poi.POINameUniqueSearchModuleRow;
import de.audi.tghu.navi.app.slidinglist.poi.ParentChildCategoryRow;
import de.audi.tghu.navi.app.slidinglist.poi.ParentChildNameRow;
import de.audi.tghu.navi.app.slidinglist.poi.PetrolStationRow;
import de.audi.tghu.navi.app.slidinglist.poi.SelCityRow;
import de.audi.tghu.navi.app.slidinglist.poi.TOPCategoryRow;
import de.audi.tghu.navi.app.slidinglist.poi.TOPPOINameRow;
import de.audi.tghu.navi.app.slidinglist.poi.TelListRow;
import de.audi.tghu.navi.app.slidinglist.poi.TelUniqueListRow;
import de.audi.tghu.navi.app.util.LocationFormatter;
import de.audi.tghu.navi.app.util.RouteUtil;
import de.audi.tghu.navi.app.util.Title;
import de.audi.tghu.navi.app.util.Util;
import java.util.ArrayList;
import org.dsi.ifc.navigation.LIValuelist;
import org.dsi.ifc.navigation.LIValuelistelement;
import org.dsi.ifc.navigation.Location;
import org.dsi.ifc.navigation.Route;
import org.dsi.ifc.navigation.RouteDestination;
import de.audi.tghu.navi.app.slidinglist.poi.DistanceDifferentiationRow;

public class POIModelManager {
    private static final int MAX_PREVIEW_COUNT = 4;
    private static final int MAX_LAST_CITY_COUNT = 4;
    public static final int TOP_POI_LIST_LENGTH = 10;
    public static final int ALONG_ROUTE_LIST_LENGTH = 20;
    public static final int CATEGORY_SUBTITLE_DEFAULT = 0;
    public static final int CATEGORY_SUBTITLE_ALLENTRIES = 1;
    public static final int STOPOVERTYPE_NONE = 0;
    public static final int STOPOVERTYPE_SINGLE = 1;
    public static final int STOPOVERTYPE_MULTIPLE = 2;
    public static int[] sortedNextCategoryList;
    private static ArrayList providedTOPCategoryList;

    public static void initResources() {
        POIModelManager.initModels();
        if (Util.isHURegion(1)) {
            sortedNextCategoryList = new int[]{120, 121, 122, 123, 124, 125, 126, 127, 128, 129};
        } else {
            sortedNextCategoryList = new int[]{101, 102, 103, 104, 105, 106, 107, 108, 109};
        }
        providedTOPCategoryList = new ArrayList(sortedNextCategoryList.length);
    }

    private static void initModels() {
        NaviModelBank naviModelBank = Navigation.getModelBank();
        naviModelBank.navDestPOIClassSlidingList.setMaxColumns(ClassListRow.getMaxColumns());
        naviModelBank.navDestPOIClassCatSlidingList.setMaxColumns(CategoryListRow.getMaxColumns());
        naviModelBank.navDestPOIClassCatListSlidingList.setMaxColumns(POINameRow.getMaxColumns());
        naviModelBank.navDestPOIClassCatListUniqSlidingList.setMaxColumns(POINameUniqueListModuleRow.getMaxColumns());
        naviModelBank.navDestPOITelSlidingList.setMaxColumns(TelListRow.getMaxColumns());
        naviModelBank.navDestPOITelUniqueSlidingList.setMaxColumns(TelUniqueListRow.getMaxColumns());
        naviModelBank.navDestPOINameinputList.setMaxColumns(3);
        naviModelBank.navDestPOISelCityListSlidingList.setMaxColumns(SelCityRow.getMaxColumns());
        naviModelBank.navDestPOISelAmbCitySlidingList.setMaxColumns(AmbiguousSelCityRow.getMaxColumns());
        naviModelBank.navDestPOIClassNameinputListSlidingList.setMaxColumns(POINameRow.getMaxColumns());
        naviModelBank.navDestPOIClassNameinputListUniqSlidingList.setMaxColumns(POINameUniqueSearchModuleRow.getMaxColumns());
        naviModelBank.navMemTopPOISelSlidingList.setMaxColumns(TOPCategoryRow.getMaxColumns());
        naviModelBank.navMemPOIFoundSlidingList.setMaxColumns(TOPPOINameRow.getMaxColumns());
        naviModelBank.navDestPOIParentChildSlidingList.setMaxColumns(ParentChildCategoryRow.getMaxColumns());
        naviModelBank.navDestPOIParentChildFoundAlphaSlidingList.setMaxColumns(ParentChildNameRow.getMaxColumns());
        naviModelBank.navDestPOIAreaDefList.setMaxColumns(4);
        naviModelBank.navDestPOIAreaDefList.setMaxRows(11);
        naviModelBank.navDestPOISelCityList.setMaxColumns(2);
        naviModelBank.navDestPOISelCityList.setMaxRows(4);
        naviModelBank.navMemPetrolStationFoundAlongRouteList.setMaxColumns(PetrolStationRow.getMaxColumns());
        naviModelBank.navMemPetrolStationFoundAlongRouteList.setMaxRows(5);
        naviModelBank.navMemPetrolStationFoundVicinityList.setMaxColumns(PetrolStationRow.getMaxColumns());
        naviModelBank.navMemPetrolStationFoundVicinityList.setMaxRows(10);
        naviModelBank.navDestPOISelCitySpellerPreviewList.setMaxColumns(2);
        naviModelBank.navDestPOISelCitySpellerPreviewList.setMaxRows(4);
        naviModelBank.navDestEditPOITelPreviewList.setMaxColumns(1);
        naviModelBank.navDestEditPOITelPreviewList.setMaxRows(4);
        naviModelBank.navDestPOIClassNameinputSpellerPreviewList.setMaxColumns(1);
        naviModelBank.navDestPOIClassNameinputSpellerPreviewList.setMaxRows(4);
        naviModelBank.navDestPOIDetailsDataList.setMaxColumns(1);
        naviModelBank.navDestPOIDetailsDataList.setMaxRows(2);
        naviModelBank.navDestPOIDetailsParentChildDataList.setMaxColumns(1);
        naviModelBank.navDestPOIDetailsParentChildDataList.setMaxRows(2);
        naviModelBank.navMemPetrolStationDetailsPOIDataList.setMaxColumns(1);
        naviModelBank.navMemPetrolStationDetailsPOIDataList.setMaxRows(2);
    }

    public static int getTOPPOICategoryNameIndex(int n) {
        int n2 = 0;
        switch (n) {
            case 101: {
                n2 = 0;
                break;
            }
            case 102: {
                n2 = 1;
                break;
            }
            case 103: {
                n2 = 2;
                break;
            }
            case 104: {
                n2 = 3;
                break;
            }
            case 105: {
                n2 = 4;
                break;
            }
            case 106: {
                n2 = 5;
                break;
            }
            case 107: {
                n2 = 6;
                break;
            }
            case 108: {
                n2 = 7;
                break;
            }
            case 109: {
                n2 = 8;
                break;
            }
            case 120: {
                n2 = 9;
                break;
            }
            case 121: {
                n2 = 10;
                break;
            }
            case 122: {
                n2 = 11;
                break;
            }
            case 123: {
                n2 = 12;
                break;
            }
            case 124: {
                n2 = 13;
                break;
            }
            case 125: {
                n2 = 14;
                break;
            }
            case 126: {
                n2 = 15;
                break;
            }
            case 127: {
                n2 = 16;
                break;
            }
            case 128: {
                n2 = 17;
                break;
            }
            case 129: {
                n2 = 18;
                break;
            }
            default: {
                Navigation.getLogChannel().log(100000, 263588, (long)n);
            }
        }
        return n2;
    }

    public static void updateClassList(LIValuelist lIValuelist, long l) {
        Navigation.getLogChannel().log(10000000, 263589, l);
        LIValuelistelement[] lIValuelistelementArray = lIValuelist.getList();
        int n = lIValuelistelementArray.length;
        ListRow[] listRowArray = new ListRow[n];
        for (int i = 0; i < n; ++i) {
            listRowArray[i] = new ClassListRow(lIValuelistelementArray[i], i);
        }
        NaviModelBank naviModelBank = Navigation.getModelBank();
        naviModelBank.navDestPOIClassSlidingList.clear();
        naviModelBank.navDestPOIClassSlidingList.set(listRowArray, true, (long)n >= l, n);
    }

    public static void updateCategoryList(LIValuelist lIValuelist, long l) {
        Navigation.getLogChannel().log(10000000, 263590, l);
        LIValuelistelement[] lIValuelistelementArray = lIValuelist.getList();
        int n = lIValuelistelementArray.length;
        ListRow[] listRowArray = new ListRow[n];
        for (int i = 0; i < n; ++i) {
            listRowArray[i] = new CategoryListRow(lIValuelistelementArray[i], i);
        }
        NaviModelBank naviModelBank = Navigation.getModelBank();
        naviModelBank.navDestPOIClassCatSlidingList.clear();
        naviModelBank.navDestPOIClassCatSlidingList.set(listRowArray, true, (long)n >= l, n);
    }

    public static void updatePOINameList(final LIValuelist liValuelist, final long n) {
        Navigation.getLogChannel().log(10000000, 263591, n);
        final NaviModelBank modelBank = Navigation.getModelBank();
        final LIValuelistelement[] list = liValuelist.getList();
        int n2;
        boolean b;
        if (POIContextManager.getInstance().getCurrentContext().getPOIInputType() == 5) {
            n2 = Math.min(list.length, 20);
            b = true;
        }
        else {
            n2 = list.length;
            b = (n2 >= n);
        }
        final ListRow[] array = new ListRow[n2];
        for (int i = 0; i < n2; ++i) {
            array[i] = new POINameListModuleRow(list[i], i);
        }
        modelBank.navDestPOIClassCatListSlidingList.clear();
        modelBank.navDestPOIClassCatListSlidingList.set(array, true, b, n2);
    }

    public static void updatePOINameUniqueList(LIValuelist lIValuelist, long l) {
        Navigation.getLogChannel().log(10000000, 263592, l);
        NaviModelBank naviModelBank = Navigation.getModelBank();
        LIValuelistelement[] lIValuelistelementArray = lIValuelist.getList();
        int n = lIValuelistelementArray.length;
        ListRow[] listRowArray = new ListRow[n];
        for (int i = 0; i < n; ++i) {
            listRowArray[i] = new POINameUniqueListModuleRow(lIValuelistelementArray[i], i);
        }
        naviModelBank.navDestPOIClassCatListUniqSlidingList.clear();
        naviModelBank.navDestPOIClassCatListUniqSlidingList.set(listRowArray, true, (long)n >= l, n);
    }

    public static void updatePhoneSpeller(String string, String string2, boolean bl, boolean bl2) {
        int n = bl2 ? 1 : 0;
        Navigation.getLogChannel().log(10000000, "POIModelManager#updatePhoneSpeller() - valid: %2, current: %3, full: %1, undo: %4", bl, (Object)string, (Object)string2, (long)n);
        Navigation.getModelBank().navDestPOITelListLabel.setText(string2);
        Util.updateSpeller(Navigation.getModelBank().navDestEditPOITelMatchspeller, string, string2, null, bl, bl2);
    }

    public static void updateTelUniqueList(LIValuelist lIValuelist, long l) {
        Navigation.getLogChannel().log(10000000, 263594, l);
        NaviModelBank naviModelBank = Navigation.getModelBank();
        LIValuelistelement[] lIValuelistelementArray = lIValuelist.getList();
        int n = lIValuelistelementArray.length;
        ListRow[] listRowArray = new ListRow[n];
        for (int i = 0; i < n; ++i) {
            LIValuelistelement lIValuelistelement = lIValuelistelementArray[i];
            listRowArray[i] = new TelUniqueListRow(lIValuelistelement, i);
        }
        naviModelBank.navDestPOITelUniqueSlidingList.clear();
        naviModelBank.navDestPOITelUniqueSlidingList.set(listRowArray, true, (long)n >= l, n);
    }

    public static void updateTelList(LIValuelist lIValuelist, long l) {
        Navigation.getLogChannel().log(10000000, 263595, l);
        NaviModelBank naviModelBank = Navigation.getModelBank();
        LIValuelistelement[] lIValuelistelementArray = lIValuelist.getList();
        int n = lIValuelistelementArray.length;
        ListRow[] listRowArray = new ListRow[n];
        for (int i = 0; i < n; ++i) {
            LIValuelistelement lIValuelistelement = lIValuelistelementArray[i];
            listRowArray[i] = new TelListRow(lIValuelistelement, i);
        }
        naviModelBank.navDestPOITelSlidingList.clear();
        naviModelBank.navDestPOITelSlidingList.set(listRowArray, true, (long)n >= l, n);
    }

    public static void updateAvailableSearchModes(int n) {
        Location location;
        location = POIContextManager.getInstance().getLastDestination();
        boolean bl = location.isNavigable();
        Route route = RouteManager.getInstance().getRoute(0);
        int n2;
        Navigation.getLogChannel().log(10000000, 263596, (Object)LocationFormatter.formatLocationShort(location), (Object)RouteUtil.formatRouteShort(route));
        Navigation.getModelBank().navDestPOIAreaCountryNotAvailableChoice.setValue(Util.isEmpty(location.getCountry()) ? 0 : 1);
        switch (n) {
            case 40012: 
            case 40013: 
            case 40107: 
            case 40567: {
                n2 = bl ? 1 : 0;
                break;
            }
            case 40063: 
            case 40064: {
                int n3 = POIModelManager.updateRouteDefs(location, route);
                n2 = n3 > 1 ? 2 : 1;
                break;
            }
            default: {
                Navigation.getLogChannel().log(10000000, 263597, (long)n);
                n2 = 0;
            }
        }
        Navigation.getModelBank().navDestPOIAreaDestinationTypeChoice.setValue(n2);
    }

    private static int updateRouteDefs(Location location, Route route) {
        boolean bl;
        bl = location.isNavigable();
        NaviModelBank naviModelBank = Navigation.getModelBank();
        ListCell[] listCellArray;
        naviModelBank.navDestPOIAreaDefList.beginTransaction();
        naviModelBank.navDestPOIAreaDefList.clear();
        int n = RouteUtil.getRouteLength(route);
        RouteDestination[] routeDestinationArray = route.getRoutelist();
        for (int i = n - 1; i >= 0; --i) {
            Location location2 = routeDestinationArray[i].getRouteLocation();
            if (bl && location.getLongitude() == location2.getLongitude() && location.getLatitude() == location2.getLatitude()) {
                bl = false;
            }
            if ((listCellArray = POIModelManager.constructStopoverRow(location2)) != null) {
                naviModelBank.navDestPOIAreaDefList.addRow(listCellArray);
            }
        }
        if (bl && (listCellArray = POIModelManager.constructStopoverRow(location)) != null) {
            naviModelBank.navDestPOIAreaDefList.addRow(listCellArray);
        }
        naviModelBank.navDestPOIAreaDefList.endTransaction();
        return naviModelBank.navDestPOIAreaDefList.getLength();
    }

    private static ListCell[] constructStopoverRow(Location location) {
        ListCell[] listCellArray = null;
        if (location != null && location.isNavigable()) {
            Title title = new Title(location, true);
            IconCell iconCell = null;
            TextListCell textListCell = new TextListCell(title.getDefaultTitle());
            IntegerListCell integerListCell = null;
            ObjectListCell objectListCell = new ObjectListCell(location);
            if (title.hasIcon()) {
                int n = Util.resolvePOIIconRessourceID(title.getIconIndex(), title.getSubIndex());
                iconCell = new IconCell(n);
                integerListCell = new IntegerListCell(1);
            } else {
                integerListCell = new IntegerListCell(0);
            }
            listCellArray = new ListCell[]{iconCell, textListCell, integerListCell, objectListCell};
        }
        return listCellArray;
    }

    public static void updateCities(ArrayList arrayList) {
        Navigation.getLogChannel().log(10000000, 263598, (Object)arrayList);
        NaviModelBank naviModelBank = Navigation.getModelBank();
        naviModelBank.navDestPOISelCityList.beginTransaction();
        int n = arrayList == null ? 0 : arrayList.size();
        naviModelBank.navDestPOISelCityList.clear();
        for (int i = 0; i < n && i < 4; ++i) {
            Location location = (Location)arrayList.get(i);
            String string = LocationFormatter.formatCityTitle(location);
            naviModelBank.navDestPOISelCityList.addRow(new ListCell[]{new TextListCell(string), new ObjectListCell(location)});
        }
        naviModelBank.navDestPOISelCityList.endTransaction();
    }

    public static void updateClassName(String string) {
        Navigation.getLogChannel().log(10000000, 263599, (Object)string);
        NaviModelBank naviModelBank = Navigation.getModelBank();
        naviModelBank.navDestPOIClassClassNameLabel.setText(string);
    }

    public static void updateCategoryNameAndIcon(String string, int n, int n2) {
        Navigation.getLogChannel().log(10000000, 263600, (Object)string, (long)n);
        NaviModelBank naviModelBank = Navigation.getModelBank();
        naviModelBank.navPOICategoryIconChoice.setValue(n);
        naviModelBank.navDestPOIClassCategoryNameLabel.setText(string);
        naviModelBank.navDestPOIClassCategorySubtitleChoice.setValue(n2);
    }

    public static void updateTOPCategoryNameAndIcon(int n, int n2) {
        Navigation.getLogChannel().log(10000000, "POIModelManager#updateTOPCategoryNameAndIcon( %1, %2 )", (long)n, (long)n2);
        NaviModelBank naviModelBank = Navigation.getModelBank();
        naviModelBank.navMemPOIFoundSubtitleChoice.setValue(n);
        naviModelBank.navMemPOICategoryIconChoice.setValue(n2);
    }

    public static void updatePetrolStationCategoryNameAndIcon(LIValuelistelement lIValuelistelement) {
        Navigation.getLogChannel().log(10000000, 263602, (Object)lIValuelistelement);
        NaviModelBank naviModelBank = Navigation.getModelBank();
        int n = Util.resolvePOIIconRessourceID(lIValuelistelement.getIconIndex(), lIValuelistelement.getSubIconIndex());
        naviModelBank.navMemPetrolPOICategoryIconChoice.setValue(n);
        naviModelBank.navMemPetrolPOICategoryNameLabel.setText(Util.unrollRotatingEntry(lIValuelistelement.data));
    }

    public static void updateParentChildCategory(String string) {
        Navigation.getLogChannel().log(10000000, 263603, (Object)string);
        NaviModelBank naviModelBank = Navigation.getModelBank();
        naviModelBank.navDestPOIParentChildCategoryNameLabel.setText(string);
    }

    public static void updateSelectedPOIDetails(POIContext pOIContext) {
        boolean bl = pOIContext.isParentChildInputActive();
        Location location = pOIContext.getSelectedPOILocation();
        Navigation.getLogChannel().log(10000000, 263604, bl, (Object)LocationFormatter.formatLocationShort(location));
        NaviModelBank naviModelBank = Navigation.getModelBank();
        if (location != null) {
            String string = LocationFormatter.formatPOIName(location);
            String string2 = LocationFormatter.formatCityZipTextfield(location);
            String string3 = LocationFormatter.formatStreetHousenumber(location);
            String string4 = LocationFormatter.formatPhonenumber(location);
            int n = LocationFormatter.getIconRessourceID(location);
            String string5 = location.getURLAddress();
            int n2 = pOIContext.hasChildren() ? 1 : 0;
            int n3 = !Util.isEmpty(string5) ? 1 : 0;
            switch (pOIContext.getContextID()) {
                case 0: {
                    if (bl) {
                        naviModelBank.navDestPOIParentChildCategoryIconChoice.setValue(n);
                        naviModelBank.navDestPOIDetailsParentChildPOINameLabel.setText(string);
                        POIModelManager.fillPOIDetailsList(naviModelBank.navDestPOIDetailsParentChildDataList, string2, string3);
                        naviModelBank.navDestPOIDetailsParentChildPOITelLabel.setText(string4);
                        naviModelBank.navDestPOIDetailsParentChildTravelguideAvailableChoice.setValue(n3);
                        break;
                    }
                    naviModelBank.navPOICategoryIconChoice.setValue(n);
                    naviModelBank.navDestPOIDetailsPOINameLabel.setText(string);
                    POIModelManager.fillPOIDetailsList(naviModelBank.navDestPOIDetailsDataList, string2, string3);
                    naviModelBank.navDestPOIDetailsPOITelLabel.setText(string4);
                    naviModelBank.navDestPOIDetailsTravelguideAvailableChoice.setValue(n3);
                    naviModelBank.navDestPOIDetailsParentChildAvailableChoice.setValue(n2);
                    break;
                }
                case 1: {
                    naviModelBank.navMemPetrolPOICategoryIconChoice.setValue(n);
                    naviModelBank.navMemPetrolStationDetailsPOINameLabel.setText(string);
                    POIModelManager.fillPOIDetailsList(naviModelBank.navMemPetrolStationDetailsPOIDataList, string2, string3);
                    naviModelBank.navMemPetrolStationDetailsPOITelLabel.setText(string4);
                    naviModelBank.navMemPetrolStationDetailsTravelguideAvailableChoice.setValue(n3);
                    break;
                }
                default:
            }
        } else {
            Navigation.getLogChannel().log(10000, 263605);
        }
    }

    private static void fillPOIDetailsList(ListModelApp listModelApp, String string, String string2) {
        listModelApp.beginTransaction();
        listModelApp.clear();
        if (Util.isHURegion(1)) {
            if (!Util.isEmpty(string2)) {
                listModelApp.addRow(new TextListCell(string2));
            }
            listModelApp.addRow(new TextListCell(string));
        } else {
            listModelApp.addRow(new TextListCell(string));
            listModelApp.addRow(new TextListCell(string2));
        }
        listModelApp.endTransaction();
    }

    public static void updatePOIFilter(boolean bl, Location location) {
        Navigation.getLogChannel().log(10000000, 263606, bl, (Object)LocationFormatter.formatLocationShort(location));
        Navigation.getModelBank().navEditPOIChoice.setValue(bl ? 1 : 0);
        Navigation.getModelBank().navDestPOIDetailsPOINameLabel.setText(LocationFormatter.formatPOIName(location));
    }

    public static void updateSelCitySpeller(String string, String string2, boolean bl, String string3, boolean bl2) {
        Navigation.getLogChannel().log(10000000, "POIModelManager#updateCitySpeller() - valid: %2, current: %3, full: %1", bl, (Object)string, (Object)string2);
        Util.updateSpeller(Navigation.getModelBank().navDestPOISelCitySpellerMatchspeller, string, string2, string3, bl, bl2);
    }

    public static void updateAmbiguousCityName(String string) {
        Navigation.getLogChannel().log(10000000, 263608, (Object)string);
        NaviModelBank naviModelBank = Navigation.getModelBank();
        naviModelBank.navDestPOISelAmbCityCitynameLabel.setText(string);
    }

    public static void updateAmbiguousCityList(LIValuelist lIValuelist, long l) {
        Navigation.getLogChannel().log(10000000, 263609, l);
        NaviModelBank naviModelBank = Navigation.getModelBank();
        LIValuelistelement[] lIValuelistelementArray = lIValuelist.getList();
        int n = lIValuelistelementArray.length;
        ListRow[] listRowArray = new ListRow[n];
        for (int i = 0; i < n; ++i) {
            listRowArray[i] = new AmbiguousSelCityRow(lIValuelistelementArray[i], i);
        }
        naviModelBank.navDestPOISelAmbCitySlidingList.clear();
        naviModelBank.navDestPOISelAmbCitySlidingList.set(listRowArray, true, (long)n >= l, n);
    }

    public static void updateNameInputSpeller(String string, String string2, boolean bl, boolean bl2) {
        Navigation.getLogChannel().log(10000000, "POIModelManager#updateNameInputSpeller() - valid: %2, unique: %3, full: %1", bl, (Object)string, (Object)string2);
        Util.updateSpeller(Navigation.getModelBank().navDestPOIClassNameinputSpellerMatchspeller, string, string2, null, bl, bl2);
    }

    public static void updateClassNameInputList(LIValuelist lIValuelist, long l) {
        Navigation.getLogChannel().log(10000000, 263611, l);
        NaviModelBank naviModelBank = Navigation.getModelBank();
        LIValuelistelement[] lIValuelistelementArray = lIValuelist.getList();
        int n = lIValuelistelementArray.length;
        ListRow[] listRowArray = new ListRow[n];
        for (int i = 0; i < n; ++i) {
            listRowArray[i] = new POINameSearchModuleRow(lIValuelistelementArray[i], i);
        }
        naviModelBank.navDestPOIClassNameinputListSlidingList.clear();
        naviModelBank.navDestPOIClassNameinputListSlidingList.set(listRowArray, true, (long)n >= l, n);
    }

    public static void updateSpellerPreviewList(ListModelApp listModelApp, LIValuelist lIValuelist, MatchspellerModelApp matchspellerModelApp, int n, int n2) {
        Navigation.getLogChannel().log(10000000, 263612);
        matchspellerModelApp.setMatchCount(n, n2);
        listModelApp.beginTransaction();
        listModelApp.clear();
        if (n2 != 0) {
            LIValuelistelement[] lIValuelistelementArray = lIValuelist.getList();
            int n3 = lIValuelistelementArray.length;
            for (int i = 0; i < n3 && i < 4; ++i) {
                listModelApp.addRow(new ListCell[]{new TextListCell(Util.beautifyRotatingListEntry(lIValuelistelementArray[i].data))});
            }
        }
        listModelApp.endTransaction();
    }

    public static void updateClassNameInputListUniqList(LIValuelist lIValuelist, long l) {
        Navigation.getLogChannel().log(10000000, 263613, l);
        NaviModelBank naviModelBank = Navigation.getModelBank();
        LIValuelistelement[] lIValuelistelementArray = lIValuelist.getList();
        int n = lIValuelistelementArray.length;
        ListRow[] listRowArray = new ListRow[n];
        for (int i = 0; i < n; ++i) {
            listRowArray[i] = new POINameUniqueSearchModuleRow(lIValuelistelementArray[i], i);
        }
        naviModelBank.navDestPOIClassNameinputListUniqSlidingList.clear();
        naviModelBank.navDestPOIClassNameinputListUniqSlidingList.set(listRowArray, true, (long)n >= l, n);
    }

    public static void updateParentChildCategoryList(LIValuelist lIValuelist, long l) {
        Navigation.getLogChannel().log(10000000, 263614, l);
        LIValuelistelement[] lIValuelistelementArray = lIValuelist.getList();
        int n = lIValuelistelementArray.length;
        ListRow[] listRowArray = new ListRow[n];
        for (int i = 0; i < n; ++i) {
            listRowArray[i] = new ParentChildCategoryRow(lIValuelistelementArray[i], i);
        }
        NaviModelBank naviModelBank = Navigation.getModelBank();
        naviModelBank.navDestPOIParentChildSlidingList.clear();
        naviModelBank.navDestPOIParentChildSlidingList.set(listRowArray, true, (long)n >= l, n);
    }

    public static void updateParentChildPOINameList(LIValuelist lIValuelist, long l) {
        Navigation.getLogChannel().log(10000000, 263615, l);
        LIValuelistelement[] lIValuelistelementArray = lIValuelist.getList();
        int n = lIValuelistelementArray.length;
        ListRow[] listRowArray = new ListRow[n];
        for (int i = 0; i < n; ++i) {
            listRowArray[i] = new ParentChildNameRow(lIValuelistelementArray[i], i);
        }
        NaviModelBank naviModelBank = Navigation.getModelBank();
        naviModelBank.navDestPOIParentChildFoundAlphaSlidingList.clear();
        naviModelBank.navDestPOIParentChildFoundAlphaSlidingList.set(listRowArray, true, (long)n >= l, n);
    }

    public static void updateTopPOISelPOIFoundChoice(long l) {
        Navigation.getLogChannel().log(10000000, 263616, l);
        int n = l > 0L ? 1 : 0;
        NaviModelBank naviModelBank = Navigation.getModelBank();
        naviModelBank.navMemTopPOISelPOIFoundChoice.setValue(n);
    }

    public static void updateTopPOICategoryList(LIValuelist lIValuelist, long l) {
        LIValuelistelement[] lIValuelistelementArray;
        Navigation.getLogChannel().log(10000000, 263617, l);
        lIValuelistelementArray = lIValuelist.getList();
        providedTOPCategoryList.clear();
        for (int i = 0; i < sortedNextCategoryList.length; ++i) {
            int n = sortedNextCategoryList[i];
            LIValuelistelement lIValuelistelement = POIModelManager.findItem(lIValuelistelementArray, n);
            if (lIValuelistelement != null) {
                providedTOPCategoryList.add(lIValuelistelement);
                continue;
            }
            Navigation.getLogChannel().log(100000, 263618, (long)n);
        }
        if (providedTOPCategoryList.size() != sortedNextCategoryList.length) {
            Navigation.getLogChannel().log(100000, 263619, (long)providedTOPCategoryList.size());
        }
        ListRow[] listRowArray = new ListRow[providedTOPCategoryList.size()];
        for (int n = 0; n < listRowArray.length; ++n) {
            LIValuelistelement lIValuelistelement = (LIValuelistelement)providedTOPCategoryList.get(n);
            listRowArray[n] = new TOPCategoryRow(lIValuelistelement, n);
        }
        NaviModelBank naviModelBank = Navigation.getModelBank();
        naviModelBank.navMemTopPOISelSlidingList.clear();
        naviModelBank.navMemTopPOISelSlidingList.set(listRowArray, true, true, listRowArray.length);
    }

    private static LIValuelistelement findItem(LIValuelistelement[] lIValuelistelementArray, int n) {
        LIValuelistelement lIValuelistelement = null;
        if (lIValuelistelementArray != null) {
            for (int i = 0; lIValuelistelement == null && i < lIValuelistelementArray.length; ++i) {
                if (lIValuelistelementArray[i].criteriaNumber == n) {
                    lIValuelistelement = lIValuelistelementArray[i];
                }
            }
        }
        return lIValuelistelement;
    }

    public static void updateTopPOINameList(LIValuelist lIValuelist, long l) {
        Navigation.getLogChannel().log(10000000, 263620, l);
        LIValuelistelement[] lIValuelistelementArray = lIValuelist.getList();
        int n = Math.min(lIValuelistelementArray.length, 10);
        ListRow[] listRowArray = new ListRow[n];
        for (int i = 0; i < n; ++i) {
            listRowArray[i] = new TOPPOINameRow(lIValuelistelementArray[i], i);
        }
        NaviModelBank naviModelBank = Navigation.getModelBank();
        naviModelBank.navMemPOIFoundSlidingList.clear();
        naviModelBank.navMemPOIFoundSlidingList.set(listRowArray, true, true, n);
    }

    public static void updatePetrolStationLists(ListCell[][] listCellArray, ListCell[][] listCellArray2) {
        NaviModelBank naviModelBank;
        int n;
        ListCell[] listCellArray3;
        Navigation.getLogChannel().log(10000000, 263621);
        naviModelBank = Navigation.getModelBank();
        naviModelBank.navMemPetrolStationFoundAlongRouteList.beginTransaction();
        naviModelBank.navMemPetrolStationFoundAlongRouteList.clear();
        if (listCellArray != null) {
            for (n = 0; n < listCellArray.length; ++n) {
                listCellArray3 = listCellArray[n];
                naviModelBank.navMemPetrolStationFoundAlongRouteList.addRow(listCellArray3);
            }
        }
        naviModelBank.navMemPetrolStationFoundAlongRouteList.addHint(8);
        naviModelBank.navMemPetrolStationFoundAlongRouteList.endTransaction();
        naviModelBank.navMemPetrolStationFoundVicinityList.beginTransaction();
        naviModelBank.navMemPetrolStationFoundVicinityList.clear();
        if (listCellArray2 != null) {
            for (n = 0; n < listCellArray2.length; ++n) {
                listCellArray3 = listCellArray2[n];
                naviModelBank.navMemPetrolStationFoundVicinityList.addRow(listCellArray3);
            }
        }
        naviModelBank.navMemPetrolStationFoundVicinityList.addHint(8);
        naviModelBank.navMemPetrolStationFoundVicinityList.endTransaction();
    }

    public static void updateRRDDistances(SlidingListModelApp slidingListModelApp, ListRow[] listRowArray, int n, int[] nArray) {
        Navigation.getLogChannel().log(10000000, 263622);
        if (n != 3) {
            block4: for (int i = 0; i < listRowArray.length && i < nArray.length; ++i) {
                switch (n) {
                    case 0: 
                    POINameRow pOINameRow;
                    case 1: {
                        pOINameRow = (POINameRow)listRowArray[i];
                        DistanceUtil.updateRRDfor(pOINameRow, nArray[i]);
                        continue block4;
                    }
                    case 2: {
                        TOPPOINameRow tOPPOINameRow = (TOPPOINameRow)listRowArray[i];
                        DistanceUtil.updateRRDfor(tOPPOINameRow, nArray[i]);
                        continue block4;
                    }
                    default: {
                        Navigation.getLogChannel().log(10000, "POIModelManager#updateDistances() - unknwon listType: %1", (long)n);
                    }
                }
            }
            slidingListModelApp.addHint(8);
            slidingListModelApp.updateRows(listRowArray);
        } else {
            Navigation.getLogChannel().log(100000, 263623);
        }
    }

    public static void setPOIClassListCount(int n) {
        NaviModelBank naviModelBank = Navigation.getModelBank();
        naviModelBank.navPoiClassCountChoice.setValue(n);
    }

    public static int getPOIClassListCount() {
        NaviModelBank naviModelBank = Navigation.getModelBank();
        return naviModelBank.navPoiClassCountChoice.getValue();
    }

    public static void setPOICategoryListCount(int n) {
        NaviModelBank naviModelBank = Navigation.getModelBank();
        naviModelBank.navPoiCatCountChoice.setValue(n);
    }

    public static int getPOICategoryListCount() {
        NaviModelBank naviModelBank = Navigation.getModelBank();
        return naviModelBank.navPoiCatCountChoice.getValue();
    }

    public static void setPOINameListCount(int n) {
        NaviModelBank naviModelBank = Navigation.getModelBank();
        naviModelBank.navPoiNameCountChoice.setValue(n);
    }

    public static int getPOINameListCount() {
        NaviModelBank naviModelBank = Navigation.getModelBank();
        return naviModelBank.navPoiNameCountChoice.getValue();
    }

    public static void setPOIParentChildCategoryListCount(int n) {
        NaviModelBank naviModelBank = Navigation.getModelBank();
        naviModelBank.navPoiParentChildCategoryCountChoice.setValue(n);
    }

    public static int getPOIParentChildCategoryListCount() {
        NaviModelBank naviModelBank = Navigation.getModelBank();
        return naviModelBank.navPoiParentChildCategoryCountChoice.getValue();
    }

    public static void setPOIParentChildNameListCount(int n) {
        NaviModelBank naviModelBank = Navigation.getModelBank();
        naviModelBank.navDestPOIParentChildFoundAlphaSearchCountChoice.setValue(n);
    }

    public static int getPOIParentChildNameListCount() {
        NaviModelBank naviModelBank = Navigation.getModelBank();
        return naviModelBank.navDestPOIParentChildFoundAlphaSearchCountChoice.getValue();
    }
}

