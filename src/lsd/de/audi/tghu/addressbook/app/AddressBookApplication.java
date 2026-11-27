/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.addressbook.app;

import de.audi.atip.hmi.model.HMIModel;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.atip.hmi.modelaccess.ListModelApp;
import de.audi.atip.interapp.ADBHMIAppService;
import de.audi.atip.msg.MessageDistributor;
import de.audi.atip.msg.MessageListener;
import de.audi.atip.power.PowerEventListener;
import de.audi.atip.statemachine.ap.AdrActionProxy;
import de.audi.atip.sysapp.SysConst;
import de.audi.tghu.addressbook.app.AddressBookActivator;
import de.audi.tghu.addressbook.app.AddressBookModelBank;
import de.audi.tghu.addressbook.app.AddressBookModelUpdater;
import de.audi.tghu.addressbook.app.AddressBookViewListener;
import de.audi.tghu.addressbook.app.NaviGateway;
import de.audi.tghu.addressbook.app.PhoneGateway;
import de.audi.tghu.addressbook.app.ProfileModelUpdater;
import de.audi.tghu.addressbook.app.SetupViewListener;
import de.audi.tghu.addressbook.app.common.ADBListDSIGateway;
import de.audi.tghu.addressbook.app.common.ADBListHandler;
import de.audi.tghu.addressbook.app.common.ADBNavAsiaService;
import de.audi.tghu.addressbook.app.common.ADBNaviService;
import de.audi.tghu.addressbook.app.common.ADBUtils;
import de.audi.tghu.addressbook.app.common.AbstractAddressBookHandler;
import de.audi.tghu.addressbook.app.common.AddressBookListRow;
import de.audi.tghu.addressbook.app.sds.AddressBookSDSProxy;
import de.audi.tghu.addressbook.app.vcardexchange.VCardExchanger;
import org.dsi.ifc.addressbook.ADBAddressData;
import org.dsi.ifc.addressbook.ADBDataSet;
import org.dsi.ifc.addressbook.ADBEntry;
import org.dsi.ifc.addressbook.ADBPhoneData;
import org.dsi.ifc.addressbook.ADBResolvedNumber;
import org.dsi.ifc.addressbook.DSIAddressbookListener;
import org.dsi.ifc.navigation.Location;

public class AddressBookApplication
extends AbstractAddressBookHandler
implements DSIAddressbookListener,
AdrActionProxy,
ADBListDSIGateway,
ADBHMIAppService,
ADBNaviService.LocationInputHandler,
PowerEventListener,
MessageListener {
    public static final int MODULE_ID = 7;
    private static AddressBookApplication instanceRef;
    private AddressBookModelBank modelBank;
    private AddressBookModelUpdater modelUpdater;
    private ADBEntry currentEntry;
    private PhoneGateway phoneGateway = PhoneGateway.getInstance();
    private NaviGateway naviGateway;
    private int initializationState = 0;
    private int currentlyEditedAddress;
    private int currentlyEditedPhoneNumber;
    private int currentlyEditedNavTarget;
    private VCardExchanger vCardExchanger;
    private int invalidDatasToIgnore = 0;
    private boolean dialOnGetEntryResult = false;
    private boolean locationInputDirty = false;
    private Location lastLocation = null;
    private boolean unsavedChanges;
    public static final int SETUP_SDS_MODE_PLAY = 0;
    public static final int SETUP_SDS_MODE_DELETE = 1;
    private int setupSDSMode = 0;
    public static final int MAX_VOICE_TAGS = 50;
    private int newSortOrder = 0;
    private boolean ignoreNextAdrEditTelDetailLeft;
    private int adrState;
    private boolean newTopDestEntryAvailable = false;
    private ADBNavAsiaService navAsiaService;
    private boolean isAsiaVariant;
    private boolean skNavAsiaNavOnGetEntryResult = false;

    private AddressBookApplication() {
        super(AddressBookActivator.getLog());
        instanceRef = this;
        this.modelBank = new AddressBookModelBank();
        this.modelUpdater = AddressBookModelUpdater.getInstance();
        this.setModels(this.modelBank.adrMainNewEntryAvailableChoice, this.modelBank.adrWaitSyncEntryChoice, this.modelBank.adrWaitSyncListChoice, this.modelBank.adrSpellerMatchspeller, this.modelBank.adrSpellerPreviewList);
        if (SysConst.getSysConst(24) == 1 || SysConst.getSysConst(23) == 1) {
            this.modelBank.adrAvailableChoice.setValue(1);
        } else {
            this.modelBank.adrAvailableChoice.setValue(0);
        }
        this.modelBank.adrInitializedChoice.setStatus(0);
        new AddressBookViewListener(this.log);
        new SetupViewListener();
        this.adbListHandler = new ADBListHandler(this.modelBank.adrMainSlidingList, this, this.log);
        this.adbListHandler.setSoftkeyModels(this.modelBank.adrCurrentEntryTelephoneNumberAvailableChoice, this.modelBank.adrCurrentEntryNavDestinationAvailableChoice);
        this.modelBank.adrDeveloperModeChoice.setValue(0);
        this.naviGateway = new NaviGateway(this.log);
        this.modelUpdater.updateCallListStatus(new boolean[4]);
        this.isAsiaVariant = SysConst.getSysConst(52) == 8 || SysConst.getSysConst(52) == 7;
    }

    public static AddressBookApplication getInstance() {
        if (instanceRef == null) {
            return new AddressBookApplication();
        }
        return instanceRef;
    }

    public AddressBookModelBank getModelBank() {
        return this.modelBank;
    }

    public ADBEntry getCurrentEntry() {
        return this.currentEntry;
    }

    public void clearCurrentEntry() {
        this.currentEntry = null;
    }

    public boolean isFullyInitialized() {
        return this.modelBank.adrInitializedChoice.getValue() == 1;
    }

    public void addInitState(int n) {
        if (this.isFullyInitialized()) {
            return;
        }
        this.initializationState |= n;
        if (this.initializationState == 15) {
            this.triggerStartView();
            this.triggerStartView2nd(4);
            return;
        }
        if (this.initializationState == 31) {
            ProfileModelUpdater.getInstance().updateHomeProfileModels();
            ProfileModelUpdater.getInstance().updateActiveProfileModels();
            this.modelBank.adrInitializedChoice.setValue(1);
            this.modelBank.adrInitializedChoice.setStatus(1);
            AddressBookSDSProxy.getInstance().getSDSHandler().adbChanged();
            return;
        }
    }

    public void setListEmpty(boolean bl) {
        this.modelBank.adrMainListEmptyChoice.setValue(bl ? 1 : 0);
    }

    public void setCurrentlyEditedAddress(int n) {
        this.currentlyEditedAddress = n;
    }

    public int getCurrentlyEditedAddressType() {
        return this.currentlyEditedAddress;
    }

    public ADBAddressData getCurrentlyEditedAddress() {
        return this.currentEntry.addressData[this.currentlyEditedAddress];
    }

    public void setCurrentlyEditedPhoneNumber(int n) {
        this.currentlyEditedPhoneNumber = n;
    }

    public int getCurrentlyEditedPhoneNumberIndex() {
        return this.currentlyEditedPhoneNumber;
    }

    public ADBPhoneData getCurrentlyEditedPhoneNumber() {
        return this.currentEntry.phoneData[this.currentlyEditedPhoneNumber];
    }

    public void setCurrentlyEditedNavTarget(int n) {
        this.currentlyEditedNavTarget = n;
    }

    public int getCurrentlyEditedNavTarget() {
        return this.currentlyEditedNavTarget;
    }

    public NaviGateway getNaviGateway() {
        return this.naviGateway;
    }

    public void setVCardExchanger(VCardExchanger vCardExchanger) {
        this.vCardExchanger = vCardExchanger;
    }

    public void dialOnGetEntryResult() {
        this.dialOnGetEntryResult = true;
    }

    public void setLocationInputDirty(boolean bl, Location location) {
        this.locationInputDirty = bl;
        this.lastLocation = location;
    }

    public void addUnsavedChange() {
        this.unsavedChanges = true;
    }

    public void setSetupSDSMode(int n) {
        this.setupSDSMode = n;
    }

    public int getAdrState() {
        return this.adrState;
    }

    public boolean isNewTopDestEntryAvailable() {
        return this.newTopDestEntryAvailable;
    }

    public void setNavAsiaService(ADBNavAsiaService aDBNavAsiaService) {
        this.log.log(10000000, 458757, (Object)aDBNavAsiaService);
        this.navAsiaService = aDBNavAsiaService;
    }

    public boolean isAsiaVariant() {
        return this.isAsiaVariant;
    }

    public void setSkNavAsiaNavOnGetEntryResult() {
        this.skNavAsiaNavOnGetEntryResult = true;
    }

    public void triggerStartView() {
        this.triggerStartView(0);
    }

    public void triggerDeleteEntry() {
        this.modelBank.adrWaitSyncListChoice.setStatus(0);
        long l = this.currentEntry.voiceTagID;
        try {
            this.getDSIAdr().deleteEntry(this.currentEntry.entryID);
        }
        catch (Exception exception) {
            this.handleDSIException(exception, "AddressBookApplication#triggerDeleteEntry(): Exception deleting entry.");
        }
        if (l != -1L) {
            AddressBookSDSProxy.getInstance().getSDSHandler().veDelete(l);
        }
    }

    public void createEntry() {
        this.currentEntry = ADBUtils.createNewADBEntry();
        this.modelUpdater.updateAddressEntry(this.currentEntry);
        this.modelBank.adrDetailFormSubtitleChoice.setValue(1);
    }

    public void jumpToMainList() {
        this.log.log(10000000, 458758);
        this.modelBank.adrProfileChangedChoice.setValue(this.modelBank.adrProfileChangedChoice.getValue() == 0 ? 1 : 0);
    }

    public void triggerCreateOrUpdateEntry(boolean bl) {
        ++this.invalidDatasToIgnore;
        this.triggerCreateOrUpdateEntry(this.currentEntry, bl);
    }

    public void triggerDeleteAll() {
        try {
            this.getDSIAdr().deleteAll();
        }
        catch (Exception exception) {
            this.handleDSIException(exception, "AddressBookApplication#triggerDeleteAll(): Exception deleting all entries.");
        }
    }

    public void triggerGetEntriesOfList(long[] lArray) {
        this.log.log(10000000, 458759, (Object)lArray);
        try {
            this.getDSIAdr().getEntriesOfList(lArray);
        }
        catch (Exception exception) {
            this.handleDSIException(exception, "AddressBookApplication#triggerGetEntriesOfList(): error getting entries.");
        }
    }

    public void triggerLockTEF(boolean bl) {
        try {
            this.getDSIAdr().lockTEF(bl);
        }
        catch (Exception exception) {
            this.handleDSIException(exception, "AddressBookApplication#triggerLockTEF(): Exception setting TEF lock.");
        }
    }

    public void triggerDeleteVoiceTags(long[] lArray) {
        this.log.log(10000000, 458760, (Object)lArray, (long)lArray.length);
        try {
            this.getDSIAdr().deleteVoiceTags(lArray);
        }
        catch (Exception exception) {
            this.handleDSIException(exception, "AddressBookApplication#triggerDeleteVoiceTags(): Exception deleting voice tags.");
        }
    }

    public void triggerGetAllVoiceTags() {
        this.log.log(10000000, 458761);
        try {
            this.getDSIAdr().getAllVoiceTags();
        }
        catch (Exception exception) {
            this.handleDSIException(exception, "AddressBookApplication#triggerGetAllVoiceTags(): Exception getting all voice tags.");
        }
    }

    public void triggerStartView2nd(int n) {
        this.log.log(10000000, 458762, (long)n);
        try {
            this.modelBank.adrSetupSDSPlayList.setStatus(0);
            this.modelBank.adrSetupSDSDeleteSingleList.setStatus(0);
            this.getDSIAdr().startView2nd(n, 50L);
        }
        catch (Exception exception) {
            this.handleDSIException(exception, "AddressBookApplication#triggerStartView2nd(): Exception starting 2nd view.");
        }
    }

    private void saveTopFlagChanges() {
        if (this.currentEntry.navigationData[this.currentlyEditedNavTarget].topDestination != (this.modelBank.adrEditNavMainAsTopDestinationChoice.getValue() == 1)) {
            this.currentEntry.navigationData[this.currentlyEditedNavTarget].topDestination = this.modelBank.adrEditNavMainAsTopDestinationChoice.getValue() == 1;
            this.triggerCreateOrUpdateEntry(false);
        }
        this.unsavedChanges = false;
    }

    private void savePhoneNumberChanges() {
        String string = this.modelBank.adrEditFormTelDetailNumberTextfield.getText1();
        long l = ADBUtils.setPhoneTypeFromModelType(this.currentEntry.phoneData[this.currentlyEditedPhoneNumber].type, this.modelBank.adrEditFormTelDetailNumberTypeChoice.getValue(), this.log);
        l = ADBUtils.setPhoneTypeFromModelCategory(l, this.modelBank.adrEditFormTelDetailNumberCategoryChoice.getValue(), this.log);
        boolean bl = this.modelBank.adrEditFormTelDetailDefaultNumberChoice.getValue() == 1;
        ADBPhoneData aDBPhoneData = this.currentEntry.phoneData[this.currentlyEditedPhoneNumber];
        if (!aDBPhoneData.number.equals(string) || aDBPhoneData.type != l || bl && this.currentEntry.preferedNumber != this.currentlyEditedPhoneNumber || !bl && this.currentEntry.preferedNumber == this.currentlyEditedPhoneNumber) {
            this.currentEntry.phoneData[this.currentlyEditedPhoneNumber].number = string;
            this.currentEntry.phoneData[this.currentlyEditedPhoneNumber].type = l;
            if (bl && this.currentEntry.preferedNumber != this.currentlyEditedPhoneNumber) {
                this.currentEntry.preferedNumber = this.currentlyEditedPhoneNumber;
                this.currentlyEditedPhoneNumber = 0;
            } else if (!bl && this.currentEntry.preferedNumber == this.currentlyEditedPhoneNumber) {
                this.currentEntry.preferedNumber = -1;
            }
            this.modelBank.adrEditFormTelMainTelNumberList.setSelected(this.currentlyEditedPhoneNumber);
            this.modelBank.adrWaitSyncEntryChoice.setStatus(0);
            this.triggerCreateOrUpdateEntry(false);
        }
        this.unsavedChanges = false;
    }

    public void triggerDeleteCustomerData() {
        this.log.log(10000000, 458763);
        try {
            this.getDSIAdr().deleteCustomerData();
        }
        catch (Exception exception) {
            this.handleDSIException(exception, "AddressBookApplication#triggerDeleteCustomerData(): Exception deleting addressbook data.");
        }
    }

    public void triggerSetSortOrder(int n) {
        this.log.log(10000000, 458764, (long)n);
        this.newSortOrder = n;
        try {
            this.getDSIAdr().setSortOrder(n);
        }
        catch (Exception exception) {
            this.handleDSIException(exception, "AddressBookApplication#triggerSetSortOrder(): Exception trying to set sort order.");
        }
    }

    public void triggerSetLanguage(String string) {
        this.log.log(10000000, 458765, (Object)string);
        try {
            this.getDSIAdr().setLanguage(string);
        }
        catch (Exception exception) {
            this.handleDSIException(exception, "AddressBookApplication#triggerSetLanguage(): Exception trying to set the language.");
        }
    }

    public void updateAdbState(int n, int n2) {
        super.updateAdbState(n, n2);
        if (this.dsiAdrReady) {
            this.addInitState(1);
        }
    }

    public void viewResult(int n, ADBDataSet[] aDBDataSetArray) {
        super.viewResult(n, aDBDataSetArray);
        this.addInitState(16);
    }

    public void getEntryResult(int n, ADBEntry aDBEntry) {
        this.log.log(10000000, 458766, (Object)aDBEntry, (long)n);
        if (n == 0) {
            if (this.isAsiaVariant && this.skNavAsiaNavOnGetEntryResult) {
                if (this.navAsiaService != null) {
                    this.navAsiaService.adbNavigateTo(aDBEntry);
                    this.skNavAsiaNavOnGetEntryResult = false;
                } else {
                    this.log.log(10000, 458767);
                }
            } else {
                ADBUtils.checkAndFixADBEntry(aDBEntry, this.log);
                this.currentEntry = aDBEntry;
                this.modelUpdater.updateAddressEntry(aDBEntry);
                this.modelBank.adrDetailFormSubtitleChoice.setValue(ADBUtils.isEmpty(aDBEntry.personalData.lastName) ? 2 : 0);
                this.modelBank.adrWaitSyncEntryChoice.setStatus(1);
                this.matchspellerWaitForDSIResponses(-1);
                if (this.dialOnGetEntryResult) {
                    if (this.modelBank.adrDetailMainTelNumberList.getLength() == 1) {
                        String string = ((TextListCell)this.modelBank.adrDetailMainTelNumberList.getCell(0, 1)).getText();
                        if (!ADBUtils.isEmpty(string) && this.phoneGateway.phoneReady()) {
                            this.phoneGateway.dialNumber(this.getCurrentEntry().generalDescription, string, true);
                            this.modelBank.adrSKSECallButton.fireEvent(0);
                        }
                    } else {
                        this.modelBank.adrMainSlidingList.fireEvent(0);
                    }
                }
            }
        } else {
            this.log.log(10000, 458768);
        }
        this.dialOnGetEntryResult = false;
        AddressBookSDSProxy.getInstance().getSDSHandler().sdsEntryResult(this.currentEntry, n == 0);
    }

    public void deleteEntryResult(int n) {
        this.log.log(10000000, 458769, (long)n, this.currentEntry.entryID);
    }

    public void updateEntryResult(int n, ADBEntry aDBEntry) {
        this.log.log(10000000, 458770, (long)n, aDBEntry.entryID);
        if (n == 0) {
            ADBUtils.checkAndFixADBEntry(aDBEntry, this.log);
            this.currentEntry = aDBEntry;
            this.modelUpdater.updateAddressEntry(this.currentEntry);
            this.modelBank.adrDetailFormSubtitleChoice.setValue(ADBUtils.isEmpty(aDBEntry.personalData.lastName) ? 2 : 0);
            this.invalidData(0);
        } else {
            this.log.log(10000, 458771, this.currentEntry.entryID);
        }
        this.modelBank.adrWaitSyncEntryChoice.setStatus(1);
        AddressBookSDSProxy.getInstance().getSDSHandler().sdsCreateVEResult(n == 0);
    }

    public void insertEntryResult(int n, ADBEntry aDBEntry) {
        this.log.log(10000000, 458772, (long)n, aDBEntry.entryID);
        if (n == 0) {
            ADBUtils.checkAndFixADBEntry(aDBEntry, this.log);
            this.currentEntry = aDBEntry;
            this.adbListHandler.itemFocused(0, new AddressBookListRow(new ADBDataSet(aDBEntry.entryID, 0, aDBEntry.entryType, aDBEntry.generalDescription, aDBEntry.voiceTagID, 0, 0, 0)), 0, 0);
            this.modelUpdater.updateAddressEntry(this.currentEntry, false);
            this.modelBank.adrDetailFormSubtitleChoice.setValue(ADBUtils.isEmpty(aDBEntry.personalData.lastName) ? 2 : 0);
            this.invalidData(0);
        } else {
            this.log.log(10000, 458773);
        }
        this.modelBank.adrWaitSyncEntryChoice.setStatus(1);
        AddressBookSDSProxy.getInstance().getSDSHandler().sdsCreateVEResult(n == 0);
    }

    public void deleteAllResult(int n) {
        this.log.log(10000000, 458774, (long)n);
        if (n == 0) {
            this.jumpToMainList();
        } else {
            this.log.log(10000, 458775);
        }
    }

    public void invalidData(int n) {
        this.log.log(10000000, 458776, (long)n);
        if (this.invalidDatasToIgnore > 0) {
            this.log.log(10000000, 458777, (long)this.invalidDatasToIgnore);
            --this.invalidDatasToIgnore;
            return;
        }
        if (n == 1) {
            this.log.log(10000000, 458778);
        } else if (n == 4) {
            this.triggerStartView();
        } else if (n == 3) {
            this.triggerStartView();
            if (this.currentEntry == null || this.currentEntry.entryType != 0L) {
                this.jumpToMainList();
            }
        } else if (n == 2) {
            if (this.getAdrState() == 1) {
                this.modelBank.adrDownloadFinishedExternalChoice.setValue(this.modelBank.adrDownloadFinishedExternalChoice.getValue() == 0 ? 1 : 0);
            }
            this.triggerStartView();
            this.modelBank.adrImportPhoneProgressLabel.setStatus(1);
        } else {
            long l = this.getLastEntryFocused();
            int n2 = 4;
            if (l != 0L) {
                n2 = 3;
            }
            this.triggerViewWindow(l, n2);
        }
        AddressBookSDSProxy.getInstance().getSDSHandler().adbChanged();
        this.modelBank.adrSetupSDSDeleteSingleListEmptyChoice.setValue(this.modelBank.adrSetupSDSDeleteSingleListEmptyChoice.getValue() == 0 ? 1 : 0);
    }

    public void resolvePhoneNumbersResult(ADBResolvedNumber[] aDBResolvedNumberArray, int n) {
    }

    public void getAllVoiceTagsResult(int n, long[] lArray) {
        this.log.log(10000000, 458779, (Object)lArray, (long)n, (long)lArray.length);
        AddressBookSDSProxy.getInstance().getSDSHandler().sdsVEListGetResult(true, lArray);
    }

    public void deleteVoiceTagsResult(int n) {
        this.log.log(10000000, 458780, (long)n);
        AddressBookSDSProxy.getInstance().getSDSHandler().sdsVEDeleteResult(n == 0);
    }

    public void lockTEFResult(int n) {
        this.log.log(10000000, 458781, (long)n);
        if (n == 0) {
            AddressBookSDSProxy.getInstance().getSDSHandler().sdsTEFileResult();
        }
    }

    public void getEntriesOfListResult(int n, ADBDataSet[] aDBDataSetArray) {
        this.log.log(10000000, 458782, (Object)aDBDataSetArray, (long)aDBDataSetArray.length, (long)n);
        AddressBookSDSProxy.getInstance().getSDSHandler().showADBPickList(aDBDataSetArray);
    }

    public void viewResult2nd(int n, ADBDataSet[] aDBDataSetArray) {
        this.log.log(10000000, 458783, (long)n, (long)aDBDataSetArray.length);
        ListModelApp listModelApp = this.setupSDSMode == 0 ? this.modelBank.adrSetupSDSPlayList : this.modelBank.adrSetupSDSDeleteSingleList;
        this.modelUpdater.updateVoiceTagList(listModelApp, aDBDataSetArray);
        if (aDBDataSetArray.length == 0) {
            this.modelBank.adrSetupSDSDeleteSingleListEmptyChoice.setValue(this.modelBank.adrSetupSDSDeleteSingleListEmptyChoice.getValue() == 0 ? 1 : 0);
        }
        this.modelBank.adrSetupSDSPlayList.setStatus(1);
        this.modelBank.adrSetupSDSDeleteSingleList.setStatus(1);
    }

    public void updateViewSize2nd(int n, int n2) {
        this.log.log(10000000, 458784, (long)n, (long)n2);
        if (n2 == 1) {
            this.modelBank.adrSetupMainSDSEntriesAvailableChoice.setValue(n == 0 ? 0 : 1);
        }
    }

    public void spellerResult2nd(int n, ADBDataSet[] aDBDataSetArray, long l, String string, String string2, boolean bl) {
    }

    public void deleteCustomerDataResult(int n) {
    }

    public void resetToFactorySettingsResult(int n) {
        this.log.log(10000000, 458785, (long)n);
    }

    public void setSortOrderResult(int n) {
        this.log.log(10000000, 458786, (long)n);
        if (n == 0) {
            int n2 = this.newSortOrder == 0 ? 0 : 1;
            this.modelBank.adrSetupMainSortSequenceChoice.setValue(n2);
        }
    }

    public void updateViewSize(int n, int n2) {
    }

    public void importBackupFileResult(String string, boolean bl) {
    }

    public void createBackupFileResult(String string, boolean bl) {
    }

    public void getEntireEntriesOfListResult(ADBEntry[] aDBEntryArray) {
    }

    public void getListOfEntryIDsResult(long[] lArray) {
    }

    public void updateNewTopDestinationEntryAvailable(boolean bl, int n) {
        if (n == 1) {
            this.newTopDestEntryAvailable = bl;
        }
    }

    public void asyncException(int n, String string, int n2) {
        this.log.log(10000, 458787, (Object)string, (long)n, (long)n2);
    }

    public void adrNavStartGuidance() {
        if (ADBUtils.isEmptyLocation(this.getCurrentEntry().navigationData[0].naviLocation)) {
            this.naviGateway.navigateTo(this.getCurrentEntry().navigationData[1].naviLocation, this.getCurrentEntry().generalDescription);
        } else {
            this.naviGateway.navigateTo(this.getCurrentEntry().navigationData[0].naviLocation, this.getCurrentEntry().generalDescription);
        }
    }

    public void adrEditNavEntered() {
        this.log.log(10000000, 458788, this.locationInputDirty);
        if (this.locationInputDirty) {
            this.naviGateway.registerHandler(this, this.lastLocation);
        }
    }

    public void adrEditNavMainLeft() {
        this.saveTopFlagChanges();
    }

    public void adrEditTelDetailLeft() {
        if (!this.ignoreNextAdrEditTelDetailLeft) {
            this.savePhoneNumberChanges();
        } else {
            this.ignoreNextAdrEditTelDetailLeft = false;
            this.log.log(10000000, 458789);
        }
    }

    public void adrEditTelDetailLeftWithHKReturn() {
        this.log.log(10000000, 458790);
        this.ignoreNextAdrEditTelDetailLeft = true;
        this.savePhoneNumberChanges();
    }

    public void adrSetupMainEntered() {
    }

    public void adrState(int n) {
        this.adrState = n;
    }

    public void hkNamePressedInAdrMainScreen() {
        this.triggerViewWindow(0L, 4);
    }

    public void adrEditFormScreenLeft() {
        this.modelBank.adrDetailMainEntryIsLocalChoice.setValue(this.currentEntry.entryType == 0L ? 1 : 0);
    }

    public void adrDetailMainScreenLeft() {
        this.modelBank.adrDetailMainCursorPosChoice.setValue(-1);
    }

    public void btDeviceConnected(String string, String string2) {
        this.log.log(10000000, 458791, (Object)string, (Object)string2);
        this.vCardExchanger.btDeviceConnected(string, string2);
    }

    public void openEntryForEditing(long l) {
        this.log.log(10000000, 458792, l);
        this.triggerGetAddressEntry(l);
    }

    public void updateCallListStatus(boolean[] blArray) {
        this.modelUpdater.updateCallListStatus(blArray);
    }

    public void updateLocation(Location location) {
        this.log.log(10000000, 458793, (Object)location);
        this.lastLocation = location;
        if (location.isNavigable()) {
            this.currentEntry.navigationData[this.currentlyEditedNavTarget].naviLocation = location;
            this.currentEntry.navigationData[this.currentlyEditedNavTarget].naviType = this.currentlyEditedNavTarget;
            this.triggerCreateOrUpdateEntry(false);
        } else {
            this.log.log(10000000, 458794);
        }
    }

    public void sessionClosed() {
        this.log.log(10000000, 458795);
        this.locationInputDirty = true;
    }

    public void processPowerEvent(int n) {
        this.log.log(10000000, 458796, (long)n);
        if (n == 3) {
            this.log.log(10000000, 458797);
            if (this.unsavedChanges) {
                this.saveTopFlagChanges();
                this.savePhoneNumberChanges();
            } else {
                this.log.log(10000000, 458798);
            }
        }
    }

    public void processMessage(int n) {
        if (n == 33) {
            this.log.log(10000000, 458799, (long)n);
            this.triggerDeleteCustomerData();
        } else if (n == 36) {
            this.log.log(10000000, 458799, (long)n);
            this.triggerDeleteAll();
        }
    }

    public void addMessageDistributor(MessageDistributor messageDistributor) {
    }

    public HMIModel getModel(int n) {
        return this.modelBank.getModel(n);
    }

    public void routeCalculationFinished() {
        AddressBookSDSProxy.getInstance().getSDSHandler().sdsAlternativeRouteGetResult();
    }

    public void deleteAllOppResult(int n) {
    }

    public void updateSortOrder(int n, int n2) {
    }
}

