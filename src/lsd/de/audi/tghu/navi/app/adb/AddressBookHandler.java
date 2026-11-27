// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.navi.app.adb;

import org.dsi.ifc.addressbook.ADBResolvedNumber;
import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.LongListCell;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.atip.hmi.model.ListCell;
import org.dsi.ifc.addressbook.ADBDataSet;
import de.audi.tghu.navi.app.command.GetDetailsForLDCommand;
import de.audi.tghu.navi.app.command.LIGetLocationDescriptionTransformCommand;
import org.dsi.ifc.navigation.Route;
import de.audi.tghu.navi.app.command.DSIResponseContainer;
import de.audi.tghu.navi.app.util.RouteUtil;
import de.audi.tghu.navi.app.li.AddressInputScreenHelper;
import de.audi.tghu.navi.app.util.LocationFormatter;
import de.audi.tghu.addressbook.app.common.ADBUtils;
import de.audi.tghu.navi.app.HMIListenerManager;
import de.audi.tghu.navi.app.command.sds.SDSLoadingDestinationCommand;
import de.audi.tghu.navi.app.RouteManager;
import de.audi.tghu.navi.app.li.AddressInputManager;
import de.audi.tghu.navi.app.command.Command;
import de.audi.tghu.navi.app.command.LISetCurrentLDCommand;
import de.audi.tghu.navi.app.command.CommandList;
import de.audi.tghu.navi.app.util.Util;
import de.audi.tghu.addressbook.app.common.ADBListDSIGateway;
import de.audi.tghu.addressbook.app.common.ADBListHandler;
import de.audi.tghu.navi.app.Navigation;
import de.audi.atip.base.Framework;
import de.audi.tghu.navi.app.map.MapInterface;
import org.dsi.ifc.navigation.Location;
import de.audi.atip.interapp.ADBHMIAppService;
import org.dsi.ifc.addressbook.ADBEntry;
import de.audi.tghu.navi.app.NaviModelBank;
import org.dsi.ifc.addressbook.DSIAddressbookListener;
import de.audi.tghu.addressbook.app.common.AbstractAddressBookHandler;
import de.audi.tghu.navi.app.adb.AddressBookFavoritesAvailableListener;
import de.audi.tghu.navi.app.adb.AddressBookHandlerModelListener;
import de.audi.tghu.navi.app.adb.AddressBookHandlerModelUpdater;

public class AddressBookHandler extends AbstractAddressBookHandler implements DSIAddressbookListener
{
    public static final String NAVI_ADB_LOGCHANNEL_NAME = "App.Navi.ADB";
    public static final int DEFAULT_ADDRESS_PROVIDER = 0;
    public static final int POI_ADDRESS_PROVIDER = 1;
    public static final int CURRENT_POSITION_ADDRESS_PROVIDER = 2;
    public static final int CURRENT_MAP_POSITION_ADDRESS_PROVIDER = 3;
    private static AddressBookHandler instance;
    protected NaviModelBank modelBank;
    private AddressBookHandlerModelUpdater modelUpdater;
    private ADBEntry currentEntry;
    public static final int MODE_LOAD = 1;
    public static final int MODE_SAVE = 2;
    public static final int MODE_TOPDESTS = 3;
    private int mode;
    private ADBHMIAppService adbHMIAppService;
    private int addressProvider;
    private Location selectedPOILocation;
    private boolean editInAddressBookAfterInsertOrUpdate;
    private static final int TOP_DEST_BLOCK_SIZE = 10;
    private long[] topDestIdList;
    private ADBEntry[] topDestEntries;
    private int topDestOffset;
    private boolean topDestRequestActive;
    private boolean mapActive;
    private MapInterface mapInterface;
    private int selectedNavDest;
    private boolean getTopDestEntriesOnDSIAvailable;
    private boolean getTopDestEntriesForNDFOnDSIAvailable;
    private boolean favoriteAvailableRequested;
    private AddressBookFavoritesAvailableListener favoritesAvailableListener;
    
    private AddressBookHandler() {
        super(Framework.getLogChannelFactory().getLogChannel("App.Navi.ADB"));
        this.mode = 3;
        this.addressProvider = 0;
        this.editInAddressBookAfterInsertOrUpdate = false;
        this.topDestRequestActive = false;
        this.mapActive = false;
        this.selectedNavDest = -1;
        this.getTopDestEntriesOnDSIAvailable = false;
        this.getTopDestEntriesForNDFOnDSIAvailable = false;
        this.favoriteAvailableRequested = false;
        this.favoritesAvailableListener = null;
        this.modelBank = Navigation.getModelBank();
        this.setModels(this.modelBank.navMemAdrStoreNewEntryEnabledChoice, this.modelBank.navMemAdrWaitSyncEntryChoice, this.modelBank.navMemAdrWaitSyncListChoice, this.modelBank.navMemAdrSearchMatchspeller, this.modelBank.navMemAdrSearchPreviewList);
        super.adbListHandler = new ADBListHandler(this.modelBank.navMemAdrSlidingList, this, super.log);
        new AddressBookHandlerModelListener(super.log, this);
        this.modelUpdater = new AddressBookHandlerModelUpdater(this.modelBank, this);
    }
    
    public static AddressBookHandler getInstance() {
        if (AddressBookHandler.instance == null) {
            AddressBookHandler.instance = new AddressBookHandler();
        }
        return AddressBookHandler.instance;
    }
    
    public void setListEmpty(final boolean b) {
        this.modelBank.navMemAdrSearchEnabledChoice.setValue(b ? 0 : 1);
    }
    
    public ADBEntry getCurrentEntry() {
        return this.currentEntry;
    }
    
    public void setMode(final int mode) {
        this.mode = mode;
    }
    
    public int getMode() {
        return this.mode;
    }
    
    public void setADBHMIService(final ADBHMIAppService adbHMIAppService) {
        super.log.log(10000000, 262426, adbHMIAppService);
        this.adbHMIAppService = adbHMIAppService;
    }
    
    public void setEditInAddressBookAfterInsertOrUpdate() {
        this.editInAddressBookAfterInsertOrUpdate = true;
    }
    
    public void requestFavoritesAvailable() {
        if (this.isDSIAdrReady()) {
            this.favoriteAvailableRequested = true;
            this.setMode(3);
            this.triggerStartView(3);
        }
    }
    
    public void registerFavoritesAvailableListener(final AddressBookFavoritesAvailableListener favoritesAvailableListener) {
        this.favoritesAvailableListener = favoritesAvailableListener;
    }
    
    public void unregisterFavoritesAvailableListener(final AddressBookFavoritesAvailableListener addressBookFavoritesAvailableListener) {
        if (this.favoritesAvailableListener == addressBookFavoritesAvailableListener) {
            this.favoritesAvailableListener = null;
        }
    }
    
    private MapInterface getMapInterface() {
        if (this.mapInterface == null) {
            this.mapInterface = MapInterface.GetInstance();
        }
        return this.mapInterface;
    }
    
    public void setSelectedNavDest(final int selectedNavDest) {
        this.selectedNavDest = selectedNavDest;
    }
    
    public int getSelectedNavDest() {
        return this.selectedNavDest;
    }
    
    public void setLocation(final Location location, final String s) {
        synchronized (this) {
            super.log.log(10000000, 262427);
            Util.setDescriptionOnLocation(location, s);
            CommandList list = null;
            list = new CommandList(0);
            list.add(new LISetCurrentLDCommand(location));
            list.add(AddressInputManager.getInstance().acceptCurrentInput(RouteManager.getInstance().createAddressInputHandler(true)));
            list.add(new SDSLoadingDestinationCommand(false));
            list.execute("AddressBookHandler#setLocation");
        }
    }
    
    public void adbAlternativeRouteGet() {
        this.log.log(10000000, 262428);
        CommandList commandList = HMIListenerManager.getInstance().getGuidanceListener().buildStartGuidanceCommandList();
        commandList.execute("AddressBookHandler.adbAlternativeRouteGet()");
        Framework.getHMIService().fireSMEvent(0, 1028);
    }
    
    public void routeCalculationFinished() {
        super.log.log(10000000, 262429);
        this.adbHMIAppService.routeCalculationFinished();
    }
    
    public void createEntry() {
        this.currentEntry = ADBUtils.createNewADBEntry();
        final Location locationToBeStored = this.getLocationToBeStored();
        if (locationToBeStored != null && locationToBeStored.getType() == 32768 && locationToBeStored.getPoiName() != null) {
            this.currentEntry.getPersonalData().lastName = LocationFormatter.formatPOIName(locationToBeStored);
            if (!Util.isEmpty(locationToBeStored.getPhonenumber())) {
                this.currentEntry.getPhoneData()[0].number = LocationFormatter.formatPhonenumber(locationToBeStored);
                this.currentEntry.getPhoneData()[0].type = 2L;
            }
        }
        this.modelUpdater.updateEntryModels(this.currentEntry);
        this.modelBank.navMemAdrFormCategorieChoice.setValue(0);
        this.modelBank.navMemAdrFormVIDChoice.setValue(0);
    }
    
    public void triggerGetAddressEntry(final long n) {
        this.modelBank.navEditWaitSyncChoice.setStatus(0);
        super.triggerGetAddressEntry(n);
    }
    
    public void triggerCreateOrUpdateEntry(final ADBEntry adbEntry, final boolean b) {
        super.triggerCreateOrUpdateEntry(adbEntry, b);
        Navigation.getInstance().getSdsHandler().adbChanged();
    }
    
    public void setEntryData() {
        this.currentEntry.personalData.lastName = this.modelBank.navMemAdrFormNameTextfield.getText1();
        this.currentEntry.personalData.firstName = this.modelBank.navMemAdrFormForenameTextfield.getText1();
        final Location locationToBeStored = this.getLocationToBeStored();
        if (locationToBeStored != null) {
            final int value = this.modelBank.navMemAdrFormCategorieChoice.getValue();
            this.currentEntry.navigationData[value].naviLocation = locationToBeStored;
            this.currentEntry.navigationData[value].naviType = value;
            this.currentEntry.navigationData[value].topDestination = (this.modelBank.navMemAdrFormVIDChoice.getValue() == 1);
        }
    }
    
    private Location getLocationToBeStored() {
        Location location = null;
        switch (this.addressProvider) {
            case 0: {
                if (!AddressInputScreenHelper.getInstance().isSingleDestinationMode()) {
                    final Route currentRoute = RouteManager.getInstance().getCurrentRoute();
                    final int routeLength = RouteUtil.getRouteLength(currentRoute);
                    int currentlyFocusedRouteposition = HMIListenerManager.getInstance().getAddressInputRouteListener().getCurrentlyFocusedRouteposition();
                    if (routeLength > 0) {
                        if (currentlyFocusedRouteposition == -1) {
                            currentlyFocusedRouteposition = routeLength - 1;
                        }
                        location = currentRoute.getDestinationAtPosition(currentlyFocusedRouteposition).getRouteLocation();
                    }
                }
                else {
                    location = DSIResponseContainer.getInstance().getLiCurrentLD();
                }
                break;
            }
            case 1: {
                location = this.selectedPOILocation;
                break;
            }
            case 2: {
                location = DSIResponseContainer.getInstance().getDetailedLocation();
                break;
            }
            case 3: {
                location = this.getMapInterface().getTransformedCrosshairLocation();
                break;
            }
            default: {
                super.log.log(10000, 262430, this.addressProvider);
                break;
            }
        }
        return location;
    }
    
    public void openEntryInADBApp(final long n) {
        if (this.adbHMIAppService == null) {
            super.log.log(10000, 262431);
            return;
        }
        this.adbHMIAppService.openEntryForEditing(n);
    }
    
    public void setAddressProvider(final int addressProvider) {
        this.addressProvider = addressProvider;
    }
    
    public int getAddressProvider() {
        return this.addressProvider;
    }
    
    public void setSelectedPOILocation(final Location selectedPOILocation) {
        this.selectedPOILocation = selectedPOILocation;
    }
    
    public Location getSelectedPOILocation() {
        return this.selectedPOILocation;
    }
    
    public void triggerResolveCurrentPos() {
        final CommandList list = new CommandList();
        list.add(new LIGetLocationDescriptionTransformCommand(DSIResponseContainer.getInstance().getSoPosPosition()));
        list.add(new Command("handleTransformedLocation") {
            public void execute() {
                final Location transformedLocation = DSIResponseContainer.getInstance().getTransformedLocation();
                final CommandList list = new CommandList();
                list.add(new GetDetailsForLDCommand(transformedLocation));
                this.getCommandList().commandFinishedWithPostSequence(list);
            }
        });
        list.execute("AddressBookHandler#triggerResolveCurrentPos");
    }
    
    public void triggerSetCurrentPos() {
        final CommandList list = new CommandList();
        list.add(new LIGetLocationDescriptionTransformCommand(DSIResponseContainer.getInstance().getSoPosPosition()));
        list.add(new LISetCurrentLDCommand() {
            public void execute() {
                super.setLocation(DSIResponseContainer.getInstance().getTransformedLocation());
                super.execute();
            }
        });
        list.add(AddressInputManager.getInstance().acceptCurrentInput(RouteManager.getInstance().createAddressInputHandler(true)));
        list.execute("AddressBookHandler#triggerSetCurrentPos");
    }
    
    public void triggerGetListOfTopDestEntryIDs() {
        super.log.log(10000000, 262432);
        synchronized (this) {
            if (this.topDestRequestActive) {
                super.log.log(10000000, 262433);
                return;
            }
            this.topDestRequestActive = true;
        }
        try {
            this.getDSIAdr().getListOfEntryIDs(3);
        }
        catch (final Exception ex) {
            this.handleDSIException(ex, "AddressBookHandler#triggerGetListOfTopDestEntryIDs(): error requesting ids of top dest entries.");
        }
    }
    
    public void triggerStartView2nd() {
        try {
            this.getDSIAdr().startView2nd(2, 1L);
        }
        catch (final Exception ex) {
            this.handleDSIException(ex, "AddressBookApplication#triggerStartView2nd(): error starting 2nd view.");
        }
    }
    
    public void mapActive(final boolean mapActive) {
        if (!this.mapActive && mapActive) {
            if (super.dsiAdr != null && super.dsiAdrReady) {
                this.triggerGetListOfTopDestEntryIDs();
            }
            else {
                this.getTopDestEntriesOnDSIAvailable = true;
            }
        }
        this.mapActive = mapActive;
    }
    
    private void getEntireTopDestEntries() {
        super.log.log(10000000, 262434, this.topDestOffset);
        final int n = this.topDestIdList.length - this.topDestOffset;
        final int n2 = (n > 10) ? 10 : n;
        if (n2 == 0) {
            this.getEntireEntriesOfListResult(new ADBEntry[0]);
            return;
        }
        final long[] array = new long[n2];
        for (int i = this.topDestOffset; i < this.topDestOffset + n2; ++i) {
            array[i - this.topDestOffset] = this.topDestIdList[i];
        }
        try {
            this.getDSIAdr().getEntireEntriesOfList(array);
        }
        catch (final Exception ex) {
            this.handleDSIException(ex, "AddressBookHandler#getEntireTopDestEntries(): error fetching top dest entries.");
        }
    }
    
    public void fetchTopDestListForNDF() {
        if (this.isDSIAdrReady()) {
            this.setMode(3);
            this.triggerStartView(3);
        }
        else {
            this.getTopDestEntriesForNDFOnDSIAvailable = true;
        }
    }
    
    public void updateAdbState(final int n, final int n2) {
        super.updateAdbState(n, n2);
        if (n == 1 && n2 == 1) {
            this.modelBank.adbAvailableChoice.setValue(1);
            this.triggerStartView2nd();
            if (this.getTopDestEntriesOnDSIAvailable) {
                this.triggerGetListOfTopDestEntryIDs();
                this.getTopDestEntriesOnDSIAvailable = false;
            }
            if (this.getTopDestEntriesForNDFOnDSIAvailable) {
                this.fetchTopDestListForNDF();
                this.getTopDestEntriesForNDFOnDSIAvailable = false;
            }
        }
    }
    
    public void getEntryResult(final int n, final ADBEntry currentEntry) {
        super.log.log(10000000, 262435, currentEntry, n);
        if (n == 0) {
            ADBUtils.checkAndFixADBEntry(currentEntry, super.log);
            this.currentEntry = currentEntry;
            this.modelUpdater.updateEntryModels(currentEntry);
            this.modelBank.navMemAdrFormAdrEditButton.setStatus(0);
            this.modelBank.navMemAdrWaitSyncEntryChoice.setStatus(1);
            this.matchspellerWaitForDSIResponses(-1);
        }
        else {
            super.log.log(10000, 262436);
        }
    }
    
    public void insertEntryResult(final int n, final ADBEntry currentEntry) {
        super.log.log(10000000, 262437, currentEntry, n);
        if (n == 0) {
            ADBUtils.checkAndFixADBEntry(currentEntry, super.log);
            this.currentEntry = currentEntry;
            this.modelUpdater.updateEntryModels(currentEntry);
            this.modelBank.navMemAdrWaitSyncEntryChoice.setStatus(1);
            if (this.editInAddressBookAfterInsertOrUpdate) {
                this.editInAddressBookAfterInsertOrUpdate = false;
                this.openEntryInADBApp(currentEntry.entryID);
                this.modelBank.navMemAdrFormAdrEditButton.fireEvent(0);
            }
        }
    }
    
    public void updateEntryResult(final int n, final ADBEntry currentEntry) {
        super.log.log(10000000, 262438, currentEntry, n);
        if (n == 0) {
            ADBUtils.checkAndFixADBEntry(currentEntry, super.log);
            this.currentEntry = currentEntry;
            this.modelUpdater.updateEntryModels(currentEntry);
            this.modelBank.navMemAdrWaitSyncEntryChoice.setStatus(1);
            if (this.editInAddressBookAfterInsertOrUpdate) {
                this.editInAddressBookAfterInsertOrUpdate = false;
                this.openEntryInADBApp(currentEntry.entryID);
                this.modelBank.navMemAdrFormAdrEditButton.fireEvent(0);
            }
        }
    }
    
    public void viewResult(final int n, final ADBDataSet[] array) {
        if (this.getMode() != 3) {
            super.viewResult(n, array);
        }
        else {
            super.log.log(10000000, 262439, array, array.length);
            synchronized (this) {
                if (super.viewWindowRequestQueue.isEmpty()) {
                    super.log.log(100000, 262440);
                }
                else {
                    super.viewWindowRequestQueue.removeFirst();
                    if (this.favoriteAvailableRequested == true) {
                        if (this.favoritesAvailableListener != null) {
                            this.favoritesAvailableListener.favoritesAvailableResult(array.length > 0);
                        }
                        this.favoriteAvailableRequested = false;
                    }
                    this.modelBank.navDestMainFormTopxList.beginTransaction();
                    this.modelBank.navDestMainFormTopxList.clear();
                    this.modelBank.navDestMainFormTopxList.setMaxRows(array.length);
                    int n2 = 0;
                    for (int i = 0; i < array.length; ++i) {
                        this.modelBank.navDestMainFormTopxList.addRow(new ListCell[] { new TextListCell(array[i].generalDescription), new LongListCell(array[i].entryID) });
                        if (array[i].topDestination == 3) {
                            ++n2;
                        }
                    }
                    this.modelBank.navDestMainFormTopxList.endTransaction();
                    this.modelBank.navSDSTopXList.beginTransaction();
                    this.modelBank.navSDSTopXList.clear();
                    this.modelBank.navSDSTopXList.setMaxRows(array.length + n2);
                    final String string = " " + Framework.getHMIService().getText(47013);
                    final String string2 = " " + Framework.getHMIService().getText(47014);
                    for (int j = 0; j < array.length; ++j) {
                        if (array[j].topDestination == 3) {
                            this.modelBank.navSDSTopXList.addRow(new ListCell[] { new TextListCell(array[j].generalDescription + string), new LongListCell(array[j].entryID), new IntegerListCell(2) });
                            this.modelBank.navSDSTopXList.addRow(new ListCell[] { new TextListCell(array[j].generalDescription + string2), new LongListCell(array[j].entryID), new IntegerListCell(1) });
                        }
                        else {
                            this.modelBank.navSDSTopXList.addRow(new ListCell[] { new TextListCell(array[j].generalDescription), new LongListCell(array[j].entryID), new IntegerListCell(array[j].topDestination) });
                        }
                    }
                    this.modelBank.navSDSTopXList.endTransaction();
                }
            }
            super.waitSyncListChoice.setStatus(1);
            this.handleViewWindowRequestQueue();
        }
    }
    
    public void invalidData(int n) {
        this.log.log(10000000, 262441, (long)n);
        if (!this.isViewStarted()) {
            this.log.log(10000000, 262442);
            return;
        }
        int n2 = this.getLastEntryFocused() == 0L ? 4 : 3;
        this.triggerViewWindow(this.getLastEntryFocused(), n2);
        if (this.mapActive) {
            this.triggerGetListOfTopDestEntryIDs();
        }
    }
    
    public void updateViewSize2nd(final int n, final int n2) {
        super.log.log(10000000, 262443, n, n2);
        if (n2 == 1) {
            this.modelBank.navMemMainAddressesAvailableChoice.setValue((n > 0) ? 1 : 0);
        }
    }
    
    public void getListOfEntryIDsResult(final long[] topDestIdList) {
        super.log.log(10000000, 262444, topDestIdList.length);
        this.topDestIdList = topDestIdList;
        this.topDestEntries = new ADBEntry[topDestIdList.length];
        this.topDestOffset = 0;
        this.getEntireTopDestEntries();
    }
    
    public void getEntireEntriesOfListResult(final ADBEntry[] array) {
        for (int i = this.topDestOffset; i < array.length + this.topDestOffset; ++i) {
            this.topDestEntries[i] = array[i - this.topDestOffset];
        }
        if (this.topDestOffset + array.length == this.topDestIdList.length) {
            super.log.log(10000000, 262445, this.topDestEntries.length);
            this.getMapInterface().setTopDestination(this.topDestEntries);
            this.topDestRequestActive = false;
        }
        else {
            this.topDestOffset = this.topDestOffset + array.length;
            this.getEntireTopDestEntries();
        }
    }
    
    public void updateNewTopDestinationEntryAvailable(final boolean value, final int n) {
        if (n == 1) {
            this.modelBank.navNewTopDestEntryAvailableChoice.setValue(value ? 1 : 0);
        }
    }
    
    public void importBackupFileResult(final String s, final boolean b) {
    }
    
    public void createBackupFileResult(final String s, final boolean b) {
    }
    
    public void asyncException(final int n, final String s, final int n2) {
        super.log.log(10000, 262446, s, n, n2);
    }
    
    public void resolvePhoneNumbersResult(final ADBResolvedNumber[] array, final int n) {
    }
    
    public void deleteEntryResult(final int n) {
    }
    
    public void deleteAllResult(final int n) {
    }
    
    public void getEntriesOfListResult(final int n, final ADBDataSet[] array) {
    }
    
    public void getAllVoiceTagsResult(final int n, final long[] array) {
    }
    
    public void deleteVoiceTagsResult(final int n) {
    }
    
    public void setSortOrderResult(final int n) {
    }
    
    public void updateViewSize(final int n, final int n2) {
    }
    
    public void lockTEFResult(final int n) {
    }
    
    public void spellerResult2nd(final int n, final ADBDataSet[] array, final long n2, final String s, final String s2, final boolean b) {
    }
    
    public void viewResult2nd(final int n, final ADBDataSet[] array) {
    }
    
    public void deleteCustomerDataResult(final int n) {
    }
    
    public void resetToFactorySettingsResult(final int n) {
    }
    
    public void deleteAllOppResult(final int n) {
    }
    
    public void updateSortOrder(final int n, final int n2) {
    }
}
