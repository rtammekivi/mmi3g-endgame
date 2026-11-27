/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.poi;

import de.audi.atip.hmi.model.ButtonListener;
import de.audi.atip.hmi.model.ListListener;
import de.audi.atip.hmi.model.ListRow;
import de.audi.atip.hmi.model.ObjectListCell;
import de.audi.atip.hmi.model.SlidingListModelListener;
import de.audi.atip.hmi.modelaccess.SlidingListModelApp;
import de.audi.atip.log.LogChannel;
import de.audi.tghu.navi.app.CityHistory;
import de.audi.tghu.navi.app.NaviModelBank;
import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.NavigationBrowser;
import de.audi.tghu.navi.app.PhoneGateway;
import de.audi.tghu.navi.app.RouteManager;
import de.audi.tghu.navi.app.adb.AddressBookHandler;
import de.audi.tghu.navi.app.command.CommandList;
import de.audi.tghu.navi.app.command.DSIResponseContainer;
import de.audi.tghu.navi.app.command.LISPRequestValueList;
import de.audi.tghu.navi.app.poi.POIContext;
import de.audi.tghu.navi.app.poi.POIContextManager;
import de.audi.tghu.navi.app.poi.POIModelManager;
import de.audi.tghu.navi.app.poi.POITooltipHandler;
import de.audi.tghu.navi.app.poi.POIWorkflowManager;
import de.audi.tghu.navi.app.poi.PhoneUtil;
import de.audi.tghu.navi.app.slidinglist.poi.CategoryListRow;
import de.audi.tghu.navi.app.slidinglist.poi.ClassListRow;
import de.audi.tghu.navi.app.slidinglist.poi.POINameRow;
import de.audi.tghu.navi.app.slidinglist.poi.POINameUniqueListModuleRow;
import de.audi.tghu.navi.app.slidinglist.poi.ParentChildCategoryRow;
import de.audi.tghu.navi.app.slidinglist.poi.ParentChildNameRow;
import de.audi.tghu.navi.app.slidinglist.poi.TOPCategoryRow;
import de.audi.tghu.navi.app.slidinglist.poi.TOPPOINameRow;
import de.audi.tghu.navi.app.util.FunctionCounter;
import de.audi.tghu.navi.app.util.Util;
import java.util.ArrayList;
import org.dsi.ifc.navigation.Location;

public final class POIInputListener
implements ButtonListener,
ListListener,
SlidingListModelListener {
    private POIWorkflowManager workflowManager;
    private POIContextManager contextManager;
    private static LogChannel logChannel;
    private NaviModelBank modelBank;

    public POIInputListener() {
        logChannel = Navigation.getLogChannel();
        this.modelBank = Navigation.getModelBank();
        this.workflowManager = POIWorkflowManager.getInstance();
        POIModelManager.initResources();
        this.setListeners();
        this.contextManager = POIContextManager.getInstance();
        POITooltipHandler.getInstance();
        logChannel.log(10000000, 263513);
    }

    private final void setListeners() {
        this.modelBank.poiTextfield.setButtonListener(this);
        this.modelBank.navDestMainFormPOIChoiceButton.setButtonListener(this);
        this.modelBank.navAddDestFormPoiTextfield.setButtonListener(this);
        this.modelBank.navAddDestFormPOIChoiceButton.setButtonListener(this);
        this.modelBank.adrEditNavDestFormPOIChoiceButton.setButtonListener(this);
        this.modelBank.adrEditNavDestFormPOITextfield.setButtonListener(this);
        this.modelBank.navDestPOIAreaTopPOIsButton.setButtonListener(this);
        this.modelBank.navDestPOIAreaSearchButton.setButtonListener(this);
        this.modelBank.navDestPOIAreaLocationButton.setButtonListener(this);
        this.modelBank.navDestPOIAreaDestinationButton.setButtonListener(this);
        this.modelBank.navDestPOIAreaDestinationZzButton.setButtonListener(this);
        this.modelBank.navDestPOIAreaRouteButton.setButtonListener(this);
        this.modelBank.navDestPOIAreaCitiesButton.setButtonListener(this);
        this.modelBank.navDestPOIAreaNationalButton.setButtonListener(this);
        this.modelBank.navDestPOIAreaTelephoneButton.setButtonListener(this);
        this.modelBank.navDestPOIAreaDefList.setListListener(this);
        this.modelBank.navDestPOIClassSlidingList.setListListener(this);
        this.modelBank.navDestPOIClassSearchButton.setButtonListener(this);
        this.modelBank.navDestPOIClassCatSlidingList.setListListener(this);
        this.modelBank.navDestPOIClassCatSearchButton.setButtonListener(this);
        this.modelBank.navDestPOIClassCatAllEntriesButton.setButtonListener(this);
        this.modelBank.navDestPOIClassCatListSlidingList.setListListener(this);
        this.modelBank.navDestPOIClassCatListSearchButton.setButtonListener(this);
        this.modelBank.navDestPOIClassCatListUniqSlidingList.setListListener(this);
        this.modelBank.navDestPOISelCitySearchButton.setButtonListener(this);
        this.modelBank.navDestPOISelCityList.setListListener(this);
        this.modelBank.navDestPOIDetailsPOIAsDestinationButton.setButtonListener(this);
        this.modelBank.navDestPOIDetailsCallNumberButton.setButtonListener(this);
        this.modelBank.navDestPOIDetailsSaveInAdrButton.setButtonListener(this);
        this.modelBank.navDestPOIDetailsParentChildButton.setButtonListener(this);
        this.modelBank.navDestPOIDetailsInformationButton.setButtonListener(this);
        this.modelBank.navDestPOIFilter1SelectPOIButton.setButtonListener(this);
        this.modelBank.navDestPOIParentChildSearchNameButton.setButtonListener(this);
        this.modelBank.navDestPOIParentChildSlidingList.setListListener(this);
        this.modelBank.navDestPOIParentChildFoundAlphaSearchnameButton.setButtonListener(this);
        this.modelBank.navDestPOIParentChildFoundAlphaSlidingList.setListListener(this);
        this.modelBank.navCityFollowupPOIButton.setButtonListener(this);
        this.modelBank.navMemTopPOISelSlidingList.setListListener(this);
        this.modelBank.navMemPOIFoundSlidingList.setListListener(this);
    }

    private ArrayList getLastCitiesOfCurrentCountry() {
        Location location = DSIResponseContainer.getInstance().getLiCurrentLD();
        ArrayList arrayList = CityHistory.getInstance().getAllMatchingLastCities(location.getCountryAbbreviation(), false);
        return arrayList;
    }

    public void keyPressed(int n) {
    }

    public void keyReleased(int n) {
    }

    public void keyTyped(int n) {
        logChannel.log(10000000, 263514, (long)n);
        Location location = null;
        Location location2 = null;
        CommandList commandList = null;
        POIContext pOIContext = this.contextManager.getCurrentContext();
        switch (n) {
            case 40012: 
            case 40013: 
            case 40063: 
            case 40064: 
            case 40107: 
            case 40567: {
                this.contextManager.setLastDestination(DSIResponseContainer.getInstance().getLiCurrentLD());
                POIModelManager.updateAvailableSearchModes(n);
                commandList = this.workflowManager.prepareParentChildAvailableCheck();
                if (commandList != null) {
                    commandList.execute("POIInputListener#keyTyped(NDF_POI)");
                }
                Navigation.fireModelEvent(n);
                break;
            }
            case 40122: {
                commandList = this.workflowManager.preparePOISearchAtVehiclePosition(9, 32777, 13, false, 4);
                if (commandList == null) {
                    logChannel.log(1000000, 263515);
                } else {
                    commandList.execute("POIInputListener#keyTyped(TOP_POI)");
                }
                Navigation.fireModelEvent(40122);
                break;
            }
            case 40120: {
                FunctionCounter.getInstance().incCounter(31);
                location = this.contextManager.getLastDestination();
                Util.resetMatchspeller(this.modelBank.navDestPOIClassNameinputSpellerMatchspeller, this.modelBank.navDestPOIClassNameinputSpellerPreviewList, location);
                if (location != null && location.getCountry() != null && location.getCountry().length() > 0) {
                    Location location3 = Location.createAndReturnCountryLocation(location.getCountry());
                    commandList = this.workflowManager.preparePOISpeller(1, location3, false, 32771, 4, 4);
                } else {
                    logChannel.log(10000, 263516);
                    commandList = null;
                }
                if (commandList == null) {
                    logChannel.log(100000, 263517);
                    break;
                }
                commandList.execute("POIInputListener#keyTyped(SEARCH)");
                Navigation.fireModelEvent(40120);
                break;
            }
            case 40117: {
                FunctionCounter.getInstance().incCounter(32);
                commandList = this.workflowManager.preparePOISearchAtVehiclePosition(6, 32769, 6, false, 4);
                if (commandList == null) {
                    logChannel.log(1000000, 263517);
                } else {
                    commandList.execute("POIInputListener#keyTyped(LOCATION)");
                }
                Navigation.fireModelEvent(40117);
                break;
            }
            case 40114: {
                FunctionCounter.getInstance().incCounter(37);
                location = RouteManager.getInstance().getCurrentRoute().getDestinationAtPosition(0).getRouteLocation();
                commandList = this.workflowManager.preparePOISpeller(4, location, true, 32769, 6, 4);
                if (commandList == null) {
                    logChannel.log(1000000, 263518);
                    break;
                }
                commandList.execute("POIInputListener#keyTyped(DESTINATION)");
                Navigation.fireModelEvent(n);
                break;
            }
            case 40115: {
                FunctionCounter.getInstance().incCounter(37);
                Navigation.fireModelEvent(n);
                break;
            }
            case 40119: {
                FunctionCounter.getInstance().incCounter(33);
                commandList = this.workflowManager.preparePOIAlongRouteSpeller(32769, 6, 4);
                if (commandList == null) {
                    logChannel.log(1000000, 263519);
                    break;
                }
                commandList.execute("POIInputListener#keyTyped(ROUTE)");
                Navigation.fireModelEvent(n);
                break;
            }
            case 40112:
                FunctionCounter.getInstance().incCounter(35);
                ArrayList arrayList = this.getLastCitiesOfCurrentCountry();
                POIModelManager.updateCities(arrayList);
                Navigation.fireModelEvent(40112);
                break;
            case 40118: {
                FunctionCounter.getInstance().incCounter(34);
                location = this.contextManager.getLastDestination();
                if (location != null && location.getCountry() != null && location.getCountry().length() > 0) {
                    Location location4 = Location.createAndReturnCountryLocation(location.getCountry());
                    commandList = this.workflowManager.preparePOISpeller(7, location4, false, 32769, 6, 4);
                } else {
                    logChannel.log(10000, 263516);
                    commandList = null;
                }
                if (commandList == null) {
                    logChannel.log(1000000, 263518);
                    break;
                }
                commandList.execute("POIInputListener#keyTyped(NATIONAL)");
                Navigation.fireModelEvent(n);
                break;
            }
            case 40121: {
                FunctionCounter.getInstance().incCounter(36);
                location = this.contextManager.getLastDestination();
                Util.resetMatchspeller(this.modelBank.navDestEditPOITelMatchspeller, this.modelBank.navDestEditPOITelPreviewList, location);
                if (location != null && location.getCountry() != null && location.getCountry().length() > 0) {
                    Location location5 = Location.createAndReturnCountryLocation(location.getCountry());
                    commandList = this.workflowManager.preparePOISpeller(0, location5, false, 32776, 2, 4);
                } else {
                    logChannel.log(10000, 263516);
                    commandList = null;
                }
                if (commandList == null) {
                    logChannel.log(1000000, 263518);
                    break;
                }
                commandList.execute("POIInputListener#keyTyped(PHONE)");
                Navigation.fireModelEvent(n);
                break;
            }
            case 40143: {
                Util.resetMatchspeller(this.modelBank.navDestPOIClassNameinputSpellerMatchspeller, this.modelBank.navDestPOIClassNameinputSpellerPreviewList, pOIContext.getCountryAbbreviation());
                if (pOIContext.getPOIInputType() == 5) {
                    commandList = this.workflowManager.preparePOIAlongRouteSpeller(32771, 4, -1);
                } else {
                    location = pOIContext.getPOIContext();
                    commandList = this.workflowManager.preparePOISpeller(location, 32771, 4, -1);
                }
                if (commandList == null) {
                    logChannel.log(1000000, 263520);
                } else {
                    commandList.execute("POIInputListener#keyTyped(CLASS_SEARCH)");
                }
                Navigation.fireModelEvent(40143);
                break;
            }
            case 40132: {
                Util.resetMatchspeller(this.modelBank.navDestPOIClassNameinputSpellerMatchspeller, this.modelBank.navDestPOIClassNameinputSpellerPreviewList, pOIContext.getCountryAbbreviation());
                commandList = this.workflowManager.preparePOIByNameSearch();
                if (commandList == null) {
                    logChannel.log(1000000, 263520);
                    break;
                }
                commandList.execute("POIInputListener#keyTyped(CAT_SEARCH)");
                Navigation.fireModelEvent(40132);
                break;
            }
            case 40130: {
                Util.resetMatchspeller(this.modelBank.navDestPOIClassNameinputSpellerMatchspeller, this.modelBank.navDestPOIClassNameinputSpellerPreviewList, pOIContext.getCountryAbbreviation());
                commandList = this.workflowManager.preparePOIByNameSearch();
                if (commandList == null) {
                    logChannel.log(1000000, 263520);
                    break;
                }
                commandList.execute("POIInputListener#keyTyped(NAME_SEARCH)");
                Navigation.fireModelEvent(40130);
                break;
            }
            case 40127: {
                POIModelManager.updateCategoryNameAndIcon(null, 0, 1);
                commandList = this.workflowManager.prepareAllEntriesSearch();
                if (commandList == null) {
                    logChannel.log(1000000, 263521);
                    break;
                }
                commandList.execute("POIInputListener#keyTyped(ALL_ENTRIES)");
                Navigation.fireModelEvent(40127);
                break;
            }
            case 40206: {
                location = this.contextManager.getLastDestination();
                Util.resetMatchspeller(this.modelBank.navDestPOISelCitySpellerMatchspeller, this.modelBank.navDestPOISelCitySpellerPreviewList, location);
                commandList = this.workflowManager.prepareNonPOISpeller(2, 0, 4);
                if (commandList == null) {
                    logChannel.log(1000000, 263522);
                    break;
                }
                commandList.execute("POIInputListener#keyTyped(CITY_SEARCH)");
                Navigation.fireModelEvent(n);
                break;
            }
            case 40164: {
                location2 = pOIContext.getSelectedPOILocation();
                commandList = this.workflowManager.setLocationAsCurrentLD(location2);
                commandList.execute("POIInputListener#keyTyped(POI_AS_DEST)");
                Navigation.fireModelEvent(40164);
                break;
            }
            case 40178: {
                location = this.contextManager.getLastDestination();
                commandList = this.workflowManager.preparePOISpeller(2, location, false, 32774, 10, 5);
                if (commandList == null) {
                    logChannel.log(1000000, 263518);
                    break;
                }
                commandList.execute("POIInputListener#keyTyped(POI_FILTER)");
                Navigation.fireModelEvent(n);
                break;
            }
            case 40076: {
                commandList = this.workflowManager.preparePOIAfterCitySearch();
                if (commandList == null) {
                    logChannel.log(1000000, 263523);
                    break;
                }
                commandList.execute("POIInputListener#keyTyped(CITY_FOLLOWUP_POI)");
                Navigation.fireModelEvent(n);
                break;
            }
            case 40162:
                location2 = pOIContext.getSelectedPOILocation();
                String string = location2.getURLAddress();
                boolean bl = NavigationBrowser.getInstance().loadURL(string);
                if (bl) {
                    Navigation.fireModelEvent(n);
                    break;
                }
                Navigation.getLogChannel().log(10000, 263524, (Object)string);
                break;
            case 40160:
                FunctionCounter.getInstance().incCounter(40);
                String string3 = this.modelBank.navDestPOIDetailsPOINameLabel.getText();
                String string4 = this.modelBank.navDestPOIDetailsPOITelLabel.getText();
                if (string4 != null && string4.length() > 0 && PhoneGateway.getInstance().phoneReady()) {
                    string4 = PhoneUtil.makePhonenumberDialable(string4);
                    logChannel.log(1000000, 263525, (Object)string3, (Object)string4);
                    PhoneGateway.getInstance().dialNumber(string3, string4, false);
                    Navigation.fireModelEvent(n);
                    break;
                }
                logChannel.log(1000000, 263526, PhoneGateway.getInstance().phoneReady(), (Object)string4);
                break;
            case 40175: {
                AddressBookHandler addressBookHandler = AddressBookHandler.getInstance();
                addressBookHandler.setSelectedPOILocation((Location)pOIContext.getSelectedPOILocation().clone());
                addressBookHandler.setAddressProvider(1);
                addressBookHandler.setMode(2);
                addressBookHandler.triggerStartView(0);
                Navigation.fireModelEvent(n);
                break;
            }
            case 40167: {
                location = pOIContext.getSelectedPOILocation();
                commandList = new CommandList();
                commandList.add(this.workflowManager.preparePOISpeller(location, 32774, 10, 5));
                commandList.execute("POIInputListener#keyTyped(PARENT_CHILD)");
                Navigation.fireModelEvent(40167);
                break;
            }
            case 40201: {
                Util.resetMatchspeller(this.modelBank.navDestPOIClassNameinputSpellerMatchspeller, this.modelBank.navDestPOIClassNameinputSpellerPreviewList, pOIContext.getCountryAbbreviation());
                location = pOIContext.getPOIContext();
                commandList = this.workflowManager.preparePOISpeller(location, 32775, 4, -1);
                if (commandList == null) {
                    logChannel.log(1000000, 263520);
                } else {
                    commandList.execute("POIInputListener#keyTyped(PC_CAT_SEARCH)");
                }
                Navigation.fireModelEvent(40201);
                break;
            }
            case 40200: {
                Util.resetMatchspeller(this.modelBank.navDestPOIClassNameinputSpellerMatchspeller, this.modelBank.navDestPOIClassNameinputSpellerPreviewList, pOIContext.getCountryAbbreviation());
                commandList = this.workflowManager.preparePOIByNameSearch();
                if (commandList == null) {
                    logChannel.log(1000000, 263520);
                    break;
                }
                commandList.execute("POIInputListener#keyTyped(PC_NAME_SEARCH)");
                Navigation.fireModelEvent(40200);
                break;
            }
            default: {
                logChannel.log(100000, 263527, (long)n);
            }
        }
    }

    public void itemFocused(int n, int n2, int n3) {
    }

    public void itemReleased(int n, int n2, int n3) {
    }

    public void itemSelected(int n, int n2, int n3) {
        logChannel.log(10000000, 263528, (long)n, (long)n2);
        CommandList commandList;
        Location location;
        switch (n) {
            case 40113:
                ObjectListCell objectListCell = (ObjectListCell)this.modelBank.navDestPOIAreaDefList.getCell(n2, 3);
                location = (Location)objectListCell.getValue();
                commandList = this.workflowManager.preparePOISpeller(4, location, true, 32769, 6, 4);
                if (commandList == null) {
                    Navigation.getLogChannel().log(10000, 263529);
                    break;
                }
                commandList.execute("POIInputListener#itemSelected(AREA_DEF)");
                Navigation.fireModelEvent(n);
                break;
            case 40204:
                ObjectListCell objectListCell2 = (ObjectListCell)this.modelBank.navDestPOISelCityList.getCell(n2, 1);
                location = (Location)objectListCell2.getValue();
                commandList = this.workflowManager.preparePOISpeller(3, location, false, 32769, 6, 4);
                if (commandList == null) {
                    Navigation.getLogChannel().log(10000, 263529);
                    break;
                }
                commandList.execute("POIInputListener#itemSelected(SEL_CITY)");
                Navigation.fireModelEvent(n);
                break;
            default: {
                logChannel.log(100000, 263530, (long)n);
            }
        }
    }

    public void itemFocused(int n, ListRow listRow, int n2, int n3) {
    }

    public void itemSelected(int n, ListRow listRow, int n2) {
        logChannel.log(10000000, 263531, (Object)listRow, (long)n);
        POIContext pOIContext = this.contextManager.getCurrentContext();
        String string;
        int n3;
        CommandList commandList;
        boolean bl2;
        boolean bl;
        switch (n) {
            case 40125:
                ClassListRow classListRow = (ClassListRow)listRow;
                string = classListRow.getSelectionInput();
                POIModelManager.updateClassName(classListRow.getClassname());
                commandList = this.workflowManager.preparePOISelection(string, 1, 7);
                commandList.execute("POIInputListener#itemSelected(CLASS_LIST)");
                Navigation.fireModelEvent(40125);
                break;
            case 40126:
                CategoryListRow categoryListRow = (CategoryListRow)listRow;
                string = categoryListRow.getSelectionInput();
                String string2 = categoryListRow.getCategoryName();
                n3 = categoryListRow.getIcon();
                POIModelManager.updateCategoryNameAndIcon(string2, n3, 0);
                commandList = this.workflowManager.preparePOISelection(string, 2, 8);
                commandList.execute("POIInputListener#itemSelected(CAT_LIST)");
                Navigation.fireModelEvent(40126);
                break;
            case 40129:
                POINameRow pOINameRow = (POINameRow)listRow;
                string = pOINameRow.getSelectionInput();
                bl = pOINameRow.areChildrenAvailable();
                pOIContext.setChildrenAvailable(bl);
                bl2 = pOINameRow.isToRefine();
                if (bl2) {
                    this.modelBank.navDestPOIClassSelAmbigChoice.setValue(1);
                    commandList = this.workflowManager.preparePOISelection(string, 3, 9);
                } else {
                    this.modelBank.navDestPOIClassSelAmbigChoice.setValue(0);
                    commandList = this.workflowManager.preparePOISelection(string, -1, -1);
                }
                commandList.execute("POIInputListener#itemSelected(NAME_LIST)");
                Navigation.fireModelEvent(40129);
                break;
            case 40131:
                POINameUniqueListModuleRow pOINameUniqueListModuleRow = (POINameUniqueListModuleRow)listRow;
                string = pOINameUniqueListModuleRow.getSelectionInput();
                bl = pOINameUniqueListModuleRow.areChildrenAvailable();
                pOIContext.setChildrenAvailable(bl);
                commandList = this.workflowManager.preparePOISelection(string, -1, -1);
                commandList.execute("POIInputListener#itemSelected(NAME_UNIQUE_LIST)");
                Navigation.fireModelEvent(40131);
                break;
            case 40193:
                ParentChildCategoryRow parentChildCategoryRow = (ParentChildCategoryRow)listRow;
                string = parentChildCategoryRow.getSelectionInput();
                string2 = parentChildCategoryRow.getCategoryName();
                POIModelManager.updateParentChildCategory(string2);
                commandList = this.workflowManager.preparePOISelection(string, 2, 11);
                commandList.execute("POIInputListener#itemSelected(PC_CAT_LIST)");
                Navigation.fireModelEvent(40193);
                break;
            case 40198:
                ParentChildNameRow parentChildNameRow = (ParentChildNameRow)listRow;
                string = parentChildNameRow.getSelectionInput();
                bl2 = parentChildNameRow.isToRefine();
                if (bl2) {
                    this.modelBank.navDestPOIParentChildCategoryPOIambiguousChoice.setValue(1);
                    commandList = this.workflowManager.preparePOISelection(string, 3, 12);
                } else {
                    this.modelBank.navDestPOIParentChildCategoryPOIambiguousChoice.setValue(0);
                    commandList = this.workflowManager.preparePOISelection(string, -1, -1);
                }
                commandList.execute("POIInputListener#itemSelected(PC_NAME_LIST)");
                Navigation.fireModelEvent(40198);
                break;
            case 40366:
                TOPCategoryRow tOPCategoryRow = (TOPCategoryRow)listRow;
                string = tOPCategoryRow.getSelectionInput();
                n3 = tOPCategoryRow.getIcon();
                int n5 = tOPCategoryRow.getCategoryNameIndex();
                POIModelManager.updateTOPCategoryNameAndIcon(n5, n3);
                commandList = this.workflowManager.preparePOISelection(string, 2, 14);
                commandList.execute("POIInputListener#itemSelected(TOP_CAT_LIST)");
                Navigation.fireModelEvent(40366);
                break;
            case 40348:
                TOPPOINameRow tOPPOINameRow = (TOPPOINameRow)listRow;
                string = tOPPOINameRow.getSelectionInput();
                bl = tOPPOINameRow.areChildrenAvailable();
                pOIContext.setChildrenAvailable(bl);
                commandList = this.workflowManager.preparePOISelection(string, -1, -1);
                commandList.execute("POIInputListener#itemSelected(TOP_NAME_LIST)");
                Navigation.fireModelEvent(40348);
                break;
            default: {
                logChannel.log(100000, 263532, (long)n);
            }
        }
    }

    public void requestRowsAfter(int n, ListRow listRow, int n2) {
        Navigation.getLogChannel().log(1000000, "POIInputListener#requestRowsAfter -  modelID: %2 | referenceRow: %1 | minCount: %3", (Object)listRow, (long)n, (long)n2);
        if (n == 40125) {
            ClassListRow classListRow = (ClassListRow)listRow;
            SlidingListModelApp slidingListModelApp = this.modelBank.navDestPOIClassSlidingList;
            CommandList commandList = new CommandList();
            commandList.add(new LISPRequestValueList(classListRow.getAnchor(), true, classListRow.getOffset(), slidingListModelApp, classListRow.getBuilder()));
            commandList.execute("POIInputListener#requestRowsAfter(CLASS_LIST)");
        } else if (n == 40126) {
            CategoryListRow categoryListRow = (CategoryListRow)listRow;
            SlidingListModelApp slidingListModelApp = this.modelBank.navDestPOIClassCatSlidingList;
            CommandList commandList = new CommandList();
            commandList.add(new LISPRequestValueList(categoryListRow.getAnchor(), true, categoryListRow.getOffset(), slidingListModelApp, categoryListRow.getBuilder()));
            commandList.execute("POIInputListener#requestRowsAfter(CAT_LIST)");
        } else if (n == 40129) {
            POINameRow pOINameRow = (POINameRow)listRow;
            SlidingListModelApp slidingListModelApp = this.modelBank.navDestPOIClassCatListSlidingList;
            CommandList commandList = new CommandList();
            commandList.add(new LISPRequestValueList(pOINameRow.getAnchor(), true, pOINameRow.getOffset(), slidingListModelApp, pOINameRow.getBuilder()));
            commandList.execute("POIInputListener#requestRowsAfter(NAME_LIST)");
        } else if (n == 40193) {
            ParentChildCategoryRow parentChildCategoryRow = (ParentChildCategoryRow)listRow;
            SlidingListModelApp slidingListModelApp = this.modelBank.navDestPOIParentChildSlidingList;
            CommandList commandList = new CommandList();
            commandList.add(new LISPRequestValueList(parentChildCategoryRow.getAnchor(), true, parentChildCategoryRow.getOffset(), slidingListModelApp, parentChildCategoryRow.getBuilder()));
            commandList.execute("POIInputListener#requestRowsAfter(PC_CAT_LIST)");
        } else if (n == 40198) {
            ParentChildNameRow parentChildNameRow = (ParentChildNameRow)listRow;
            SlidingListModelApp slidingListModelApp = this.modelBank.navDestPOIParentChildFoundAlphaSlidingList;
            CommandList commandList = new CommandList();
            commandList.add(new LISPRequestValueList(parentChildNameRow.getAnchor(), true, parentChildNameRow.getOffset(), slidingListModelApp, parentChildNameRow.getBuilder()));
            commandList.execute("POIInputListener#requestRowsAfter(PC_NAME_LIST)");
        } else if (n == 40131) {
            POINameUniqueListModuleRow pOINameUniqueListModuleRow = (POINameUniqueListModuleRow)listRow;
            SlidingListModelApp slidingListModelApp = this.modelBank.navDestPOIClassCatListUniqSlidingList;
            CommandList commandList = new CommandList();
            commandList.add(new LISPRequestValueList(pOINameUniqueListModuleRow.getAnchor(), true, pOINameUniqueListModuleRow.getOffset(), slidingListModelApp, pOINameUniqueListModuleRow.getBuilder()));
            commandList.execute("POIInputListener#requestRowsAfter(NAME_UNIQUE_LIST)");
        } else if (n == 40366) {
            TOPCategoryRow tOPCategoryRow = (TOPCategoryRow)listRow;
            SlidingListModelApp slidingListModelApp = this.modelBank.navMemTopPOISelSlidingList;
            CommandList commandList = new CommandList();
            commandList.add(new LISPRequestValueList(tOPCategoryRow.getAnchor(), true, tOPCategoryRow.getOffset(), slidingListModelApp, tOPCategoryRow.getBuilder()));
            commandList.execute("POIInputListener#requestRowsAfter(TOP_CAT_LIST)");
        } else if (n == 40348) {
            TOPPOINameRow tOPPOINameRow = (TOPPOINameRow)listRow;
            SlidingListModelApp slidingListModelApp = this.modelBank.navMemPOIFoundSlidingList;
            CommandList commandList = new CommandList();
            commandList.add(new LISPRequestValueList(tOPPOINameRow.getAnchor(), true, tOPPOINameRow.getOffset(), slidingListModelApp, tOPPOINameRow.getBuilder()));
            commandList.execute("POIInputListener#requestRowsAfter(TOP_NAME_LIST)");
        } else {
            Navigation.getLogChannel().log(10000000, "POIInputListener#requestRowsAfter - model not supported yet! (modelID: %1)", (long)n);
        }
    }

    public void requestRowsBefore(int n, ListRow listRow, int n2) {
        Navigation.getLogChannel().log(1000000, "POIInputListener#requestRowsBefore -  modelID: %2 | referenceRow: %1 | minCount: %3", (Object)listRow, (long)n, (long)n2);
        if (n == 40125) {
            ClassListRow classListRow = (ClassListRow)listRow;
            SlidingListModelApp slidingListModelApp = this.modelBank.navDestPOIClassSlidingList;
            CommandList commandList = new CommandList();
            commandList.add(new LISPRequestValueList(classListRow.getAnchor(), false, classListRow.getOffset(), slidingListModelApp, classListRow.getBuilder()));
            commandList.execute("POIInputListener#requestRowsBefore(CLASS_LIST)");
        } else if (n == 40126) {
            CategoryListRow categoryListRow = (CategoryListRow)listRow;
            SlidingListModelApp slidingListModelApp = this.modelBank.navDestPOIClassCatSlidingList;
            CommandList commandList = new CommandList();
            commandList.add(new LISPRequestValueList(categoryListRow.getAnchor(), false, categoryListRow.getOffset(), slidingListModelApp, categoryListRow.getBuilder()));
            commandList.execute("POIInputListener#requestRowsBefore(CAT_LIST)");
        } else if (n == 40129) {
            POINameRow pOINameRow = (POINameRow)listRow;
            SlidingListModelApp slidingListModelApp = this.modelBank.navDestPOIClassCatListSlidingList;
            CommandList commandList = new CommandList();
            commandList.add(new LISPRequestValueList(pOINameRow.getAnchor(), false, pOINameRow.getOffset(), slidingListModelApp, pOINameRow.getBuilder()));
            commandList.execute("POIInputListener#requestRowsBefore(NAME_LIST)");
        } else if (n == 40193) {
            ParentChildCategoryRow parentChildCategoryRow = (ParentChildCategoryRow)listRow;
            SlidingListModelApp slidingListModelApp = this.modelBank.navDestPOIParentChildSlidingList;
            CommandList commandList = new CommandList();
            commandList.add(new LISPRequestValueList(parentChildCategoryRow.getAnchor(), false, parentChildCategoryRow.getOffset(), slidingListModelApp, parentChildCategoryRow.getBuilder()));
            commandList.execute("POIInputListener#requestRowsBefore(PC_CAT_LIST)");
        } else if (n == 40198) {
            ParentChildNameRow parentChildNameRow = (ParentChildNameRow)listRow;
            SlidingListModelApp slidingListModelApp = this.modelBank.navDestPOIParentChildFoundAlphaSlidingList;
            CommandList commandList = new CommandList();
            commandList.add(new LISPRequestValueList(parentChildNameRow.getAnchor(), false, parentChildNameRow.getOffset(), slidingListModelApp, parentChildNameRow.getBuilder()));
            commandList.execute("POIInputListener#requestRowsBefore(PC_NAME_LIST)");
        } else if (n == 40131) {
            POINameUniqueListModuleRow pOINameUniqueListModuleRow = (POINameUniqueListModuleRow)listRow;
            SlidingListModelApp slidingListModelApp = this.modelBank.navDestPOIClassCatListUniqSlidingList;
            CommandList commandList = new CommandList();
            commandList.add(new LISPRequestValueList(pOINameUniqueListModuleRow.getAnchor(), false, pOINameUniqueListModuleRow.getOffset(), slidingListModelApp, pOINameUniqueListModuleRow.getBuilder()));
            commandList.execute("POIInputListener#requestRowsBefore(NAME_UNIQUE_LIST)");
        } else if (n == 40366) {
            TOPCategoryRow tOPCategoryRow = (TOPCategoryRow)listRow;
            SlidingListModelApp slidingListModelApp = this.modelBank.navMemTopPOISelSlidingList;
            CommandList commandList = new CommandList();
            commandList.add(new LISPRequestValueList(tOPCategoryRow.getAnchor(), false, tOPCategoryRow.getOffset(), slidingListModelApp, tOPCategoryRow.getBuilder()));
            commandList.execute("POIInputListener#requestRowsBefore(TOP_CAT_LIST)");
        } else if (n == 40348) {
            TOPPOINameRow tOPPOINameRow = (TOPPOINameRow)listRow;
            SlidingListModelApp slidingListModelApp = this.modelBank.navMemPOIFoundSlidingList;
            CommandList commandList = new CommandList();
            commandList.add(new LISPRequestValueList(tOPPOINameRow.getAnchor(), false, tOPPOINameRow.getOffset(), slidingListModelApp, tOPPOINameRow.getBuilder()));
            commandList.execute("POIInputListener#requestRowsBefore(TOP_NAME_LIST)");
        } else {
            Navigation.getLogChannel().log(10000000, "POIInputListener#requestRowsBefore - model not supported yet! (modelID: %1)", (long)n);
        }
    }

    public void rebuildListFromStart(int n) {
    }

    public void rebuildListFromEnd(int n) {
    }

    public void fastScrolling(int n, byte by, ListRow listRow) {
    }

    public void scrollingActive(int n, boolean bl) {
    }
}

