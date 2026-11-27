/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.poi;

import de.audi.atip.base.Framework;
import de.audi.atip.hmi.event.ATIPEventListener;
import de.audi.atip.hmi.event.ATIPNotifyEvent;
import de.audi.tghu.fwhmi.EventQueue;
import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.RouteManager;
import de.audi.tghu.navi.app.command.BackupStateCommand;
import de.audi.tghu.navi.app.command.Command;
import de.audi.tghu.navi.app.command.CommandList;
import de.audi.tghu.navi.app.command.DSIResponseContainer;
import de.audi.tghu.navi.app.command.LIGetStateCommand;
import de.audi.tghu.navi.app.command.LIRestoreStateCommand;
import de.audi.tghu.navi.app.command.LISetCurrentLDCommand;
import de.audi.tghu.navi.app.command.poi.AssureRefinementAvailableCommand;
import de.audi.tghu.navi.app.command.poi.InitPOIContextCommand;
import de.audi.tghu.navi.app.command.poi.InitializePOIByNameSpellerCommand;
import de.audi.tghu.navi.app.command.poi.LispSetInputCommand;
import de.audi.tghu.navi.app.command.poi.POISetSortOrderCommand;
import de.audi.tghu.navi.app.command.poi.ParentChildAvailableCheckCommand;
import de.audi.tghu.navi.app.command.poi.PreparePOIByNameSpellerCommand;
import de.audi.tghu.navi.app.command.poi.RefinePOISelectionCommand;
import de.audi.tghu.navi.app.command.poi.SelectCriteriaNumberCommand;
import de.audi.tghu.navi.app.command.poi.StartNonPOISpellerCommand;
import de.audi.tghu.navi.app.command.poi.StartPOIInCountrySearchCommand;
import de.audi.tghu.navi.app.command.poi.StartPOISpellerCommand;
import de.audi.tghu.navi.app.command.poi.StartSpellerAlongRouteCommand;
import de.audi.tghu.navi.app.li.AddressInputManager;
import de.audi.tghu.navi.app.li.aih.AddressInputHandler;
import de.audi.tghu.navi.app.li.aih.PetrolStationAIH;
import de.audi.tghu.navi.app.li.sc.SpellerContext;
import de.audi.tghu.navi.app.li.sc.SpellerContextManager;
import de.audi.tghu.navi.app.poi.POIContext;
import de.audi.tghu.navi.app.poi.POIContextManager;
import de.audi.tghu.navi.app.poi.POIModelManager;
import de.audi.tghu.navi.app.poi.PetrolStationService;
import de.audi.tghu.navi.app.util.LocationFormatter;
import de.audi.tghu.navi.app.util.Util;
import org.dsi.ifc.navigation.LISpellerData;
import org.dsi.ifc.navigation.LIValuelistelement;
import org.dsi.ifc.navigation.Location;
import org.dsi.ifc.navigation.PosPosition;
import de.audi.atip.hmi.event.ATIPEvent;

public class POIWorkflowManager {
    public static final int REFINEMENTCRITERION_NONE = -1;
    public static final int REFINEMENTCRITERION_POI_CATEGORY = 1;
    public static final int REFINEMENTCRITERION_POI_NAME = 2;
    public static final int REFINEMENTCRITERION_POI_DISTANCE = 3;
    private static final Location DYNAMIC_VICINITY_LOCATION = new Location(0, 0);
    private static POIWorkflowManager workflowManager;

    private POIWorkflowManager() {
    }

    public static POIWorkflowManager getInstance() {
        if (workflowManager == null) {
            workflowManager = new POIWorkflowManager();
        }
        return workflowManager;
    }

    public CommandList preparePOIByNameSearch() {
        CommandList commandList = new CommandList();
        commandList.add(new PreparePOIByNameSpellerCommand());
        commandList.add(new POISetSortOrderCommand(0));
        commandList.add(new InitializePOIByNameSpellerCommand(4));
        return commandList;
    }

    public CommandList prepareAllEntriesSearch() {
        CommandList commandList = new CommandList();
        commandList.add(new PreparePOIByNameSpellerCommand());
        commandList.add(new POISetSortOrderCommand(2));
        commandList.add(new InitializePOIByNameSpellerCommand(8));
        return commandList;
    }

    public CommandList preparePOISpeller(int n, Location location, boolean bl, int n2, int n3, int n4) {
        String string = this.mapCountryAbbreviation(n, location);
        if (bl) {
            int n5 = location.getLongitude();
            int n6 = location.getLatitude();
            location = new Location(n5, n6);
        }
        CommandList commandList = new CommandList();
        commandList.add(new InitPOIContextCommand(n, string));
        commandList.add(this.preparePOISpeller(location, n2, n3, n4));
        return commandList;
    }

    public CommandList preparePOISpeller(Location location, int n, int n2, int n3) {
        Navigation.getLogChannel().log(1000000, 263488);
        AddressInputHandler addressInputHandler = RouteManager.getInstance().createAddressInputHandler(true);
        SpellerContext spellerContext = SpellerContextManager.getSpellerContext(n3);
        CommandList commandList = new CommandList();
        commandList.add(AddressInputManager.getInstance().startAddressInput(addressInputHandler, spellerContext));
        commandList.add(POISetSortOrderCommand.sortOrderBySelectionCriterion(n));
        commandList.add(new StartPOISpellerCommand(location, n, n2));
        return commandList;
    }

    public CommandList preparePOIAlongRouteSpeller(int n, int n2, int n3) {
        Navigation.getLogChannel().log(1000000, 263489);
        String string = this.mapCountryAbbreviation(5, DYNAMIC_VICINITY_LOCATION);
        AddressInputHandler addressInputHandler = RouteManager.getInstance().createAddressInputHandler(true);
        SpellerContext spellerContext = SpellerContextManager.getSpellerContext(n3);
        CommandList commandList = new CommandList();
        commandList.add(new InitPOIContextCommand(5, string));
        commandList.add(AddressInputManager.getInstance().startAddressInput(addressInputHandler, spellerContext));
        commandList.add(POISetSortOrderCommand.sortOrderBySelectionCriterion(n));
        commandList.add(new StartSpellerAlongRouteCommand(n, n2));
        return commandList;
    }

    public CommandList prepareNonPOISpeller(int n, int n2, int n3) {
        Navigation.getLogChannel().log(1000000, 263490);
        AddressInputHandler addressInputHandler = RouteManager.getInstance().createAddressInputHandler(true);
        SpellerContext spellerContext = SpellerContextManager.getSpellerContext(n3);
        CommandList commandList = new CommandList();
        commandList.add(AddressInputManager.getInstance().startAddressInput(addressInputHandler, spellerContext));
        commandList.add(new StartNonPOISpellerCommand(n, n2, true, true, true));
        return commandList;
    }

    public CommandList preparePOISearchAtVehiclePosition(int n, int n2, int n3, boolean bl, int n4) {
        Navigation.getLogChannel().log(1000000, 263491, bl);
        Location location = DYNAMIC_VICINITY_LOCATION;
        String string = this.mapCountryAbbreviation(n, location);
        boolean bl2 = n2 == 32777;
        AddressInputHandler addressInputHandler = RouteManager.getInstance().createAddressInputHandler(true, bl2);
        SpellerContext spellerContext = SpellerContextManager.getSpellerContext(n4);
        CommandList commandList = new CommandList();
        commandList.add(new InitPOIContextCommand(n, string));
        commandList.add(AddressInputManager.getInstance().startAddressInput(addressInputHandler, spellerContext));
        commandList.add(POISetSortOrderCommand.sortOrderBySelectionCriterion(n2));
        if (bl) {
            commandList.add(new StartPOIInCountrySearchCommand(location, n2, n3));
        } else {
            commandList.add(new StartPOISpellerCommand(location, n2, n3));
        }
        return commandList;
    }

    public CommandList preparePOISelection(String string, int n, int n2) {
        Navigation.getLogChannel().log(1000000, 263492);
        boolean bl = n != -1;
        POIContext pOIContext = POIContextManager.getInstance().getCurrentContext();
        CommandList commandList = new CommandList();
        commandList.add(new LIGetStateCommand(string));
        commandList.add(POISetSortOrderCommand.sortOrderByRefinementCriterion(n));
        commandList.add(LispSetInputCommand.constructPOISetInputCommand(string, bl));
        if (bl) {
            commandList.add(new RefinePOISelectionCommand(n, n2));
        }
        int n3;
        if (n == 1 && ((n3 = pOIContext.getPOIInputType()) == 6 || n3 == 4 || n3 == 5)) {
            commandList.add(new AssureRefinementAvailableCommand(2, Navigation.getModelBank().navDestPOIClassCatAllEntriesAvailableChoice));
        }
        return commandList;
    }

    public CommandList preparePOIAfterCitySearch() {
        Navigation.getLogChannel().log(1000000, 263493);
        Location location = DSIResponseContainer.getInstance().getLiCurrentLD();
        location.clearSelectionCriteria(3);
        POIContextManager.getInstance().setLastDestination(location);
        int n = 32769;
        int n2 = 6;
        return this.preparePOISpeller(8, location, false, 32769, 6, 4);
    }

    public CommandList preparePOIAfterSelCitySearch(Location location) {
        Navigation.getLogChannel().log(1000000, 263494);
        String string = this.mapCountryAbbreviation(3, location);
        int n = 32769;
        int n2 = 6;
        CommandList commandList = new CommandList();
        commandList.add(new InitPOIContextCommand(3, string));
        commandList.add(POISetSortOrderCommand.sortOrderBySelectionCriterion(32769));
        commandList.add(new StartPOISpellerCommand(location, 32769, 6));
        return commandList;
    }

    public CommandList setLocationAsCurrentLD(Location location) {
        Navigation.getLogChannel().log(1000000, 263495);
        POIContextManager.getInstance().closePOIInput();
        CommandList commandList = new CommandList();
        commandList.add(new LISetCurrentLDCommand(location));
        commandList.add(AddressInputManager.getInstance().stopAddressInput());
        return commandList;
    }

    public CommandList prepareNavigationReset(final ATIPEventListener eventListener) {
        Navigation.getLogChannel().log(1000000, 263496);
        CommandList commandList = new CommandList(1);
        commandList.add(AddressInputManager.getInstance().abortAddressInput(false));
        commandList.add(RouteManager.getInstance().switchCurrentRouteType(0, true));
        commandList.add(new Command("POIWorkflowManager.prepareNavigationReset"){

            public void execute() {
                Framework.getHMIService().fireSMEvent(0, 1005);
                EventQueue.getEventSink().postEvent(new ATIPNotifyEvent(eventListener, 10604));
                this.getCommandList().commandFinished();
            }
        });
        return commandList;
    }

    public CommandList preparePetrolStationSearch() {
        Navigation.getLogChannel().log(1000000, 263497);
        PetrolStationService.getInstance().reset();
        CommandList commandList = new CommandList();
        PetrolStationAIH petrolStationAIH = new PetrolStationAIH();
        SpellerContext spellerContext = SpellerContextManager.getSpellerContext(4);
        commandList.add(AddressInputManager.getInstance().startAddressInput(petrolStationAIH, spellerContext));
        commandList.add(new POISetSortOrderCommand(2));
        commandList.add(new BackupStateCommand(new BackupStateCommand.StateResultHandler(){

            public void handleStateResult(LISpellerData lISpellerData) {
                PetrolStationService.getInstance().setLastNonPopupState(lISpellerData);
            }
        }));
        if (DSIResponseContainer.getInstance().isRgActive()) {
            commandList.add(new StartSpellerAlongRouteCommand(32769, -1));
            commandList.add(new SelectCriteriaNumberCommand(41, null));
            commandList.add(new RefinePOISelectionCommand(1, -1));
            commandList.add(new SelectCriteriaNumberCommand(56, null));
            commandList.add(new RefinePOISelectionCommand(2, 15));
            commandList.add(new BackupStateCommand(new BackupStateCommand.StateResultHandler(){

                public void handleStateResult(LISpellerData lISpellerData) {
                    PetrolStationService.getInstance().setAlongRouteState(lISpellerData);
                }
            }));
        }
        commandList.add(new StartPOISpellerCommand(DYNAMIC_VICINITY_LOCATION, 32769, -1));
        commandList.add(new SelectCriteriaNumberCommand(41, null));
        commandList.add(new RefinePOISelectionCommand(1, -1));
        commandList.add(new SelectCriteriaNumberCommand(56, new SelectCriteriaNumberCommand.ValuelistelementHandler(){

            public void handleFoundValuelistelement(LIValuelistelement lIValuelistelement) {
                POIModelManager.updatePetrolStationCategoryNameAndIcon(lIValuelistelement);
            }
        }));
        commandList.add(new RefinePOISelectionCommand(2, 16));
        commandList.add(new BackupStateCommand(new BackupStateCommand.StateResultHandler(){

            public void handleStateResult(LISpellerData lISpellerData) {
                PetrolStationService.getInstance().setVicinityState(lISpellerData);
                PetrolStationService.getInstance().updatePetrolStationLists();
            }
        }));
        return commandList;
    }

    public CommandList preparePetrolStationSelection(LISpellerData lISpellerData, String string) {
        CommandList commandList = new CommandList();
        commandList.add(new LIRestoreStateCommand(lISpellerData, false));
        commandList.add(LispSetInputCommand.constructPOISetInputCommand(string, false));
        return commandList;
    }

    public CommandList prepareParentChildAvailableCheck() {
        CommandList commandList = null;
        Location location = POIContextManager.getInstance().getLastDestination();
        if (location != null && location.getType() == 32768) {
            commandList = new CommandList();
            ParentChildAvailableCheckCommand parentChildAvailableCheckCommand = new ParentChildAvailableCheckCommand(location);
            commandList.add(new BackupStateCommand(parentChildAvailableCheckCommand));
            commandList.add(parentChildAvailableCheckCommand);
        } else {
            POIModelManager.updatePOIFilter(false, location);
        }
        return commandList;
    }

    public Location getVehicleLocation() {
        final PosPosition soPosPosition = DSIResponseContainer.getInstance().getSoPosPosition();
        Location tor9;
        if (soPosPosition == null || (soPosPosition.latitude == 0 && soPosPosition.longitude == 0)) {
            Navigation.getLogChannel().log(10000, 263498);
            tor9 = Util.TOR9;
        }
        else {
            tor9 = new Location(soPosPosition.getLongitude(), soPosPosition.getLatitude());
        }
        return tor9;
    }

    private String mapCountryAbbreviation(int n, Location location) {
        String string = null;
        switch (n) {
            case 5: 
            case 6: 
            case 9: 
            case 10: {
                string = DSIResponseContainer.getInstance().getSoPosPositionCountryAbbreviation();
                break;
            }
            case 0: 
            case 1: 
            case 7: {
                string = LocationFormatter.formatCountryAbbreviation(POIContextManager.getInstance().getLastDestination());
                break;
            }
            default: {
                string = LocationFormatter.formatCountryAbbreviation(location);
            }
        }
        return string;
    }
}

