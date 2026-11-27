/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.poi;

import de.audi.tghu.navi.app.CityHistory;
import de.audi.tghu.navi.app.NaviModelBank;
import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.command.CommandList;
import de.audi.tghu.navi.app.command.DSIResponseContainer;
import de.audi.tghu.navi.app.poi.POIModelManager;
import de.audi.tghu.navi.app.poi.POIWorkflowManager;
import de.audi.tghu.navi.app.poi.PetrolStationService;
import de.audi.tghu.navi.app.slidinglist.poi.CategoryListRow;
import de.audi.tghu.navi.app.slidinglist.poi.ClassListRow;
import de.audi.tghu.navi.app.slidinglist.poi.ParentChildCategoryRow;
import de.audi.tghu.navi.app.slidinglist.poi.SelCityRow;
import de.audi.tghu.navi.app.util.LastDestinationSpellerUtil;
import de.audi.tghu.navi.app.util.LocationFormatter;
import java.util.ArrayList;
import org.dsi.ifc.navigation.LIValuelist;
import org.dsi.ifc.navigation.LIValuelistelement;
import org.dsi.ifc.navigation.Location;

public class POIDataManager {
    public static final int NONE = -1;
    public static final int CITY_DATA = 0;
    public static final int CITY_REFINEMENT_DATA = 1;
    public static final int PHONE_DATA = 2;
    public static final int PHONE_REFINEMENT_DATA = 3;
    public static final int POINAME_DATA = 4;
    public static final int POINAME_REFINEMENT_DATA = 5;
    public static final int POICLASS_LIST_DATA = 6;
    public static final int POICATEGORY_LIST_DATA = 7;
    public static final int POINAME_LIST_DATA = 8;
    public static final int POIREFINEMENT_LIST_DATA = 9;
    public static final int PARENT_CHILD_CATEGORY_LIST_DATA = 10;
    public static final int PARENT_CHILD_NAME_LIST_DATA = 11;
    public static final int PARENT_CHILD_REFINEMENT_LIST_DATA = 12;
    public static final int TOP_POI_CATEGORY_LIST_DATA = 13;
    public static final int TOP_POI_NAME_LIST_DATA = 14;
    public static final int PETROLSTATION_ALONG_ROUTE_LIST = 15;
    public static final int PETROLSTATION_VICINITY_LIST = 16;
    private static POIDataManager dataManager;
    private NaviModelBank modelBank;
    private LIValuelistelement firstElementOfPOIByNameSpeller = null;
    private LIValuelistelement firstElementOfPhonenumberSpeller = null;
    private LIValuelistelement firstElementOfCitySpeller = null;

    private POIDataManager() {
        this.modelBank = Navigation.getModelBank();
    }

    public static POIDataManager getInstance() {
        if (dataManager == null) {
            dataManager = new POIDataManager();
        }
        return dataManager;
    }

    public CommandList handleValueList(int n, LIValuelist lIValuelist, long l) {
        CommandList commandList = null;
        LIValuelistelement[] lIValuelistelementArray = lIValuelist.getList();
        if (n == 6) {
            if (lIValuelistelementArray != null && lIValuelistelementArray.length == 1) {
                ClassListRow classListRow = new ClassListRow(lIValuelistelementArray[0], 0);
                Navigation.getLogChannel().log(1000000, 263464);
                POIModelManager.updateClassName(classListRow.getClassname());
                commandList = POIWorkflowManager.getInstance().preparePOISelection(classListRow.getSelectionInput(), 1, 7);
            }
        } else if (n == 7) {
            if (lIValuelistelementArray != null && lIValuelistelementArray.length == 1) {
                Navigation.getLogChannel().log(1000000, 263465);
                LIValuelistelement lIValuelistelement = lIValuelist.getList()[0];
                CategoryListRow categoryListRow = new CategoryListRow(lIValuelistelement, 0);
                POIModelManager.updateCategoryNameAndIcon(categoryListRow.getCategoryName(), categoryListRow.getIcon(), 0);
                commandList = POIWorkflowManager.getInstance().preparePOISelection(categoryListRow.getSelectionInput(), 2, 8);
            }
        } else if (n == 10) {
            if (lIValuelistelementArray != null && lIValuelistelementArray.length == 1) {
                Navigation.getLogChannel().log(1000000, 263466);
                LIValuelistelement lIValuelistelement = lIValuelist.getList()[0];
                ParentChildCategoryRow parentChildCategoryRow = new ParentChildCategoryRow(lIValuelistelement, 0);
                POIModelManager.updateParentChildCategory(parentChildCategoryRow.getCategoryName());
                commandList = POIWorkflowManager.getInstance().preparePOISelection(parentChildCategoryRow.getSelectionInput(), 2, 11);
            }
        } else {
            Navigation.getLogChannel().log(1000000, 263467, (long)n);
        }
        return commandList;
    }

    public void updateSpellerList(int n, LIValuelist lIValuelist, long l) {
        int n2 = -1;
        switch (n) {
            case -1: {
                break;
            }
            case 0: {
                String string = DSIResponseContainer.getInstance().getLispCurrentInput();
                ArrayList arrayList = this.getLastCityHistory(string);
                boolean bl = DSIResponseContainer.getInstance().isLispIsFullMatch();
                LastDestinationSpellerUtil.refreshMatchCount(this.modelBank.navDestPOISelCitySpellerMatchspeller);
                LastDestinationSpellerUtil.setPreviewList(this.modelBank.navDestPOISelCitySpellerPreviewList, arrayList, lIValuelist, l, SelCityRow.getLastDestinationRowBuilder(), string, bl);
                LastDestinationSpellerUtil.set(this.modelBank.navDestPOISelCityListSlidingList, arrayList, lIValuelist, l, SelCityRow.getLastDestinationRowBuilder(), bl);
                this.updateFirstElementOfCitySpeller(lIValuelist.list);
                break;
            }
            case 1: {
                POIModelManager.updateAmbiguousCityList(lIValuelist, l);
                break;
            }
            case 2: {
                n2 = this.getPreviewListVisibility();
                POIModelManager.updateSpellerPreviewList(this.modelBank.navDestEditPOITelPreviewList, lIValuelist, this.modelBank.navDestEditPOITelMatchspeller, (int)l, n2);
                POIModelManager.updateTelList(lIValuelist, l);
                this.updateFirstElementOfPhonenumberSpeller(lIValuelist.list);
                break;
            }
            case 3: {
                POIModelManager.updateTelUniqueList(lIValuelist, l);
                break;
            }
            case 4: {
                n2 = this.getPreviewListVisibility();
                POIModelManager.updateSpellerPreviewList(this.modelBank.navDestPOIClassNameinputSpellerPreviewList, lIValuelist, this.modelBank.navDestPOIClassNameinputSpellerMatchspeller, (int)l, n2);
                this.updateFirstElementOfPOIByNameSpeller(lIValuelist.list);
                this.modelBank.navDestPOIClassNameConditionChoice.setValue(l <= 20L ? 1 : 0);
                POIModelManager.updateClassNameInputList(lIValuelist, l);
                break;
            }
            case 5: {
                POIModelManager.updateClassNameInputListUniqList(lIValuelist, l);
                break;
            }
            case 6: {
                POIModelManager.setPOIClassListCount((int)l);
                if ((int)l <= 0) {
                    this.modelBank.navEditPOICategoryAvailableChoice.setValue(0);
                    break;
                }
                this.modelBank.navEditPOICategoryAvailableChoice.setValue(1);
                POIModelManager.updateClassList(lIValuelist, l);
                break;
            }
            case 7: {
                POIModelManager.setPOICategoryListCount((int)l);
                POIModelManager.updateCategoryList(lIValuelist, l);
                break;
            }
            case 8: {
                POIModelManager.setPOINameListCount((int)l);
                POIModelManager.updatePOINameList(lIValuelist, l);
                break;
            }
            case 9: {
                POIModelManager.updatePOINameUniqueList(lIValuelist, l);
                break;
            }
            case 10: {
                POIModelManager.setPOIParentChildCategoryListCount((int)l);
                POIModelManager.updateParentChildCategoryList(lIValuelist, l);
                break;
            }
            case 11: {
                POIModelManager.setPOIParentChildNameListCount((int)l);
                POIModelManager.updateParentChildPOINameList(lIValuelist, l);
                break;
            }
            case 12: {
                break;
            }
            case 13: {
                POIModelManager.updateTopPOICategoryList(lIValuelist, l);
                break;
            }
            case 14: {
                POIModelManager.updateTopPOINameList(lIValuelist, l);
                POIModelManager.updateTopPOISelPOIFoundChoice(l);
                break;
            }
            case 15: {
                PetrolStationService.getInstance().setAlongRouteList(lIValuelist.getList());
                break;
            }
            case 16: {
                PetrolStationService.getInstance().setVicinityList(lIValuelist.getList());
                break;
            }
            default: {
                Navigation.getLogChannel().log(10000, 263468, (long)n);
            }
        }
    }

    private int getPreviewListVisibility() {
        int n = DSIResponseContainer.getInstance().getLispCurrentInput().length() > 0 ? 1 : 0;
        return n;
    }

    public void updateSpellerData(int n, String string, String string2, boolean bl, boolean bl2) {
        switch (n) {
            case -1: {
                break;
            }
            case 0: {
                ArrayList arrayList = this.getLastCityHistory(string2);
                String string3 = null;
                if (arrayList != null && arrayList.size() > 0) {
                    string3 = LocationFormatter.formatCityTitle((Location)arrayList.get(0));
                }
                POIModelManager.updateSelCitySpeller(string, string2, bl, string3, bl2);
                break;
            }
            case 1: {
                break;
            }
            case 2: {
                POIModelManager.updatePhoneSpeller(string, string2, bl, bl2);
                break;
            }
            case 3: {
                break;
            }
            case 4: {
                POIModelManager.updateNameInputSpeller(string, string2, bl, bl2);
                break;
            }
            case 5: {
                break;
            }
            case 6: {
                break;
            }
            case 7: {
                break;
            }
            case 8: {
                break;
            }
            case 9: {
                break;
            }
            case 10: {
                break;
            }
            case 11: {
                break;
            }
            case 12: {
                break;
            }
            case 13: {
                break;
            }
            case 14: {
                break;
            }
            case 15: {
                break;
            }
            case 16: {
                break;
            }
            default: {
                Navigation.getLogChannel().log(10000, 263469, (long)n);
            }
        }
    }

    public LIValuelistelement getFirstElementOfCitySpeller() {
        return this.firstElementOfCitySpeller;
    }

    public LIValuelistelement getFirstElementOfPhonenumberSpeller() {
        return this.firstElementOfPhonenumberSpeller;
    }

    public LIValuelistelement getFirstElementOfPOIByNameSpeller() {
        return this.firstElementOfPOIByNameSpeller;
    }

    private void updateFirstElementOfCitySpeller(LIValuelistelement[] lIValuelistelementArray) {
        if (lIValuelistelementArray.length > 0) {
            this.firstElementOfCitySpeller = lIValuelistelementArray[0];
        } else {
            this.firstElementOfCitySpeller = null;
        }
    }

    private void updateFirstElementOfPhonenumberSpeller(LIValuelistelement[] lIValuelistelementArray) {
        if (lIValuelistelementArray.length > 0) {
            this.firstElementOfPhonenumberSpeller = lIValuelistelementArray[0];
        } else {
            this.firstElementOfPhonenumberSpeller = null;
        }
    }

    private void updateFirstElementOfPOIByNameSpeller(LIValuelistelement[] lIValuelistelementArray) {
        if (lIValuelistelementArray.length > 0) {
            this.firstElementOfPOIByNameSpeller = lIValuelistelementArray[0];
        } else {
            this.firstElementOfPOIByNameSpeller = null;
        }
    }

    private ArrayList getLastCityHistory(String string) {
        return CityHistory.getInstance().getMatchingLastCities(string, DSIResponseContainer.getInstance().getLiCurrentLD().getCountryAbbreviation());
    }
}

