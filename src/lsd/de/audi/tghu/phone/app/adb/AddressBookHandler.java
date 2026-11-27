/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.phone.app.adb;

import de.audi.atip.interapp.ADBHMIAppService;
import de.audi.atip.sds.GCFList;
import de.audi.tghu.addressbook.app.common.ADBListDSIGateway;
import de.audi.tghu.addressbook.app.common.ADBListHandler;
import de.audi.tghu.addressbook.app.common.ADBUtils;
import de.audi.tghu.addressbook.app.common.AbstractAddressBookHandler;
import de.audi.tghu.addressbook.app.common.AddressBookListRow;
import de.audi.tghu.phone.app.ModelAccess;
import de.audi.tghu.phone.app.PhoneActivator;
import de.audi.tghu.phone.app.PhoneApplication;
import de.audi.tghu.phone.app.PhoneModelBank;
import de.audi.tghu.phone.app.adb.AddressBookHandlerModelListener;
import de.audi.tghu.phone.app.adb.AddressBookHandlerModelUpdater;
import de.audi.tghu.phone.app.sds.PhoneSDSProxy;
import org.dsi.ifc.addressbook.ADBDataSet;
import org.dsi.ifc.addressbook.ADBEntry;
import org.dsi.ifc.addressbook.ADBResolvedNumber;
import org.dsi.ifc.addressbook.DSIAddressbookListener;

public class AddressBookHandler
extends AbstractAddressBookHandler
implements DSIAddressbookListener,
ADBListDSIGateway {
    private static AddressBookHandler instance;
    private PhoneModelBank modelBank;
    private ADBEntry currentEntry;
    private int currentPhoneNumberIndex;
    public static final int MODE_LOAD = 1;
    public static final int MODE_SAVE = 2;
    public static final int MODE_LOAD_MAILBOX_NUMBER = 3;
    public static final int MODE_LOAD_SEND_SMS_NUMBER = 4;
    public static final int MODE_LOAD_SMS_SERVICE_CENTER_NUMBER = 5;
    private int mode;
    private AddressBookHandlerModelUpdater modelUpdater;
    private ADBHMIAppService adbHMIService;
    private boolean editInAddressBookAfterInsertOrUpdate = false;
    private boolean dialOnGetEntryResult = false;

    private AddressBookHandler(PhoneActivator phoneActivator) {
        super(phoneActivator.getADB());
        this.modelBank = ModelAccess.getModels();
        this.setModels(this.modelBank.telMemAdrNewEntryAvailableChoice, this.modelBank.telMemAdrWaitSyncEntryChoice, this.modelBank.telMemAdrWaitSyncListChoice, this.modelBank.telMemAdrSearchMatchspeller, this.modelBank.telMemAdrSearchPreviewList);
        this.adbListHandler = new ADBListHandler(this.modelBank.telMemAdrListSlidingList, this, this.log);
        this.adbListHandler.setSoftkeyModels(this.modelBank.adbGreyOutDialSkChoice, null);
        new AddressBookHandlerModelListener(this.log, this);
        this.modelUpdater = new AddressBookHandlerModelUpdater(this.modelBank, this.log);
        this.modelUpdater.updateCallListStatus(new boolean[4]);
    }

    public static AddressBookHandler getInstance(PhoneActivator phoneActivator) {
        if (instance == null) {
            instance = new AddressBookHandler(phoneActivator);
        }
        return instance;
    }

    public static AddressBookHandler getInstance() {
        return instance;
    }

    public void setListEmpty(boolean bl) {
        this.modelBank.telMemAdrListEmptyChoice.setStatus(bl ? 0 : 1);
        this.modelBank.telMemAdrListEmptyChoice.setValue(bl ? 1 : 0);
    }

    public ADBEntry getCurrentEntry() {
        return this.currentEntry;
    }

    public void setCurrentPhoneNumberIndex(int n) {
        this.currentPhoneNumberIndex = n;
    }

    public int getCurrentPhoneNumberIndex() {
        return this.currentPhoneNumberIndex;
    }

    public void setMode(int n) {
        this.mode = n;
    }

    public int getMode() {
        return this.mode;
    }

    public void setADBHMIService(ADBHMIAppService aDBHMIAppService) {
        this.adbHMIService = aDBHMIAppService;
        if (this.adbHMIService != null) {
            this.log.log(10000000, 198086);
        } else {
            this.log.log(10000000, 198087);
        }
    }

    public AddressBookHandlerModelUpdater getModelUpdater() {
        return this.modelUpdater;
    }

    public int getFirstFreeNumberIndex() {
        int n = -1;
        for (int i = 0; i < 5; ++i) {
            if (ADBUtils.isEmpty(this.currentEntry.phoneData[i].number)) {
                n = i;
                break;
            }
        }
        return n;
    }

    public void setEditInAddressBookAfterInsertOrUpdate() {
        this.editInAddressBookAfterInsertOrUpdate = true;
    }

    public void dialOnGetEntryResult() {
        this.dialOnGetEntryResult = true;
    }

    public void triggerResolvePhoneNumbers(String[] stringArray) {
        this.log.log(10000000, 198088, (Object)GCFList.arrayToString(stringArray, false));
        try {
            this.getDSIAdr().resolvePhoneNumbers(stringArray);
        }
        catch (Exception exception) {
            this.handleDSIException(exception, "AddressBookHandler#triggerResolvePhoneNumbers(): Exception resolving phone numbers.");
        }
    }

    public void createEntry() {
        this.currentEntry = ADBUtils.createNewADBEntry();
        this.modelUpdater.updateEntryModels(this.currentEntry);
    }

    public void triggerCreateOrUpdateEntry(ADBEntry aDBEntry, boolean bl) {
        super.triggerCreateOrUpdateEntry(aDBEntry, bl);
        PhoneSDSProxy.getInstance().getSDSHandler().adbChanged();
    }

    public void openEntryInADBApp(long l) {
        if (this.adbHMIService == null) {
            this.log.log(10000, 198089);
            return;
        }
        this.adbHMIService.openEntryForEditing(l);
    }

    public void updateCallListStatus() {
        boolean[] zArr = null;
        if (this.modelBank.privateModeChoice.getValue() == 0) {
            zArr = new boolean[]{false, false, false, false};
        } else {
            zArr = new boolean[4];
            zArr[0] = this.modelBank.callsLastDialedList.getLength() > 0;
            zArr[1] = this.modelBank.callsMissedList.getLength() > 0;
            zArr[2] = this.modelBank.callsReceivedList.getLength() > 0;
            zArr[3] = this.modelBank.smsInboxList.getLength() > 0;
        }
        if (this.adbHMIService == null) {
            this.log.log(10000, 198090);
            return;
        }
        this.adbHMIService.updateCallListStatus(zArr);
        this.modelUpdater.updateCallListStatus(zArr);
    }

    public void updateAdbState(int n, int n2) {
        super.updateAdbState(n, n2);
        if (n == 1 && n2 == 1) {
            this.modelBank.adrReadyChoice.setValue(1);
        }
    }

    public void resolvePhoneNumbersResult(ADBResolvedNumber[] aDBResolvedNumberArray, int n) {
        this.log.log(10000000, 198091, (Object)GCFList.arrayToString(aDBResolvedNumberArray, false));
    }

    public void getEntryResult(int n, ADBEntry aDBEntry) {
        this.log.log(10000000, 198092, (Object)aDBEntry, (long)n);
        if (n == 0) {
            ADBUtils.checkAndFixADBEntry(aDBEntry, this.log);
            this.currentEntry = aDBEntry;
            this.currentPhoneNumberIndex = 4;
            this.modelUpdater.updateEntryModels(this.currentEntry);
            this.modelBank.telMemAdrWaitSyncEntryChoice.setStatus(1);
            this.matchspellerWaitForDSIResponses(-1);
            if (this.dialOnGetEntryResult) {
                if (this.modelBank.telMemAdrNumTelNumberList.getLength() == 1) {
                    ModelAccess.setSelectedNumberModel(this.currentEntry.phoneData[0].number);
                    PhoneApplication.getInstance().getDialingHandler().dialSelectedNumber();
                } else {
                    this.modelBank.telMemAdrListDialOptionsButton.fireEvent(0);
                }
                this.dialOnGetEntryResult = false;
            }
        } else {
            this.log.log(10000, 198093);
        }
    }

    public void insertEntryResult(int n, ADBEntry aDBEntry) {
        this.log.log(10000000, 198094, (Object)aDBEntry, (long)n);
        if (n == 0) {
            ADBUtils.checkAndFixADBEntry(aDBEntry, this.log);
            this.currentEntry = aDBEntry;
            this.modelUpdater.updateEntryModels(this.currentEntry);
            this.modelUpdater.updateNumEditModels(this.currentEntry.phoneData[this.currentPhoneNumberIndex], this.currentEntry.preferedNumber == this.currentPhoneNumberIndex);
            this.adbListHandler.itemFocused(0, new AddressBookListRow(new ADBDataSet(aDBEntry.entryID, 0, aDBEntry.entryType, aDBEntry.generalDescription, aDBEntry.voiceTagID, 0, 0, 0)), 0, 0);
            if (this.editInAddressBookAfterInsertOrUpdate) {
                this.editInAddressBookAfterInsertOrUpdate = false;
                this.openEntryInADBApp(aDBEntry.entryID);
                this.modelBank.adrEditAbookButton.fireEvent(0);
            }
            this.modelBank.telMemAdrWaitSyncEntryChoice.setStatus(1);
        }
    }

    public void updateEntryResult(int n, ADBEntry aDBEntry) {
        this.log.log(10000000, 198095, (Object)aDBEntry, (long)n);
        if (n == 0) {
            ADBUtils.checkAndFixADBEntry(aDBEntry, this.log);
            this.currentEntry = aDBEntry;
            this.modelUpdater.updateEntryModels(this.currentEntry);
            this.modelUpdater.updateNumEditModels(this.currentEntry.phoneData[this.currentPhoneNumberIndex], this.currentEntry.preferedNumber == this.currentPhoneNumberIndex);
            if (this.editInAddressBookAfterInsertOrUpdate) {
                this.editInAddressBookAfterInsertOrUpdate = false;
                this.openEntryInADBApp(aDBEntry.entryID);
                this.modelBank.adrEditAbookButton.fireEvent(0);
            }
            this.modelBank.telMemAdrWaitSyncEntryChoice.setStatus(1);
        }
    }

    public void invalidData(int n) {
        this.log.log(10000000, 198096, (long)n);
        if (!this.isViewStarted()) {
            this.log.log(10000000, 198097);
            return;
        }
        if (n == 2) {
            this.modelBank.telMemAdrDownloadFinishedExternalChoice.setValue(this.modelBank.telMemAdrDownloadFinishedExternalChoice.getValue() == 0 ? 1 : 0);
            this.setLastEntryFocused(0L);
        }
        int n2 = this.getLastEntryFocused() == 0L ? 4 : 3;
        this.triggerViewWindow(this.getLastEntryFocused(), n2);
    }

    public void asyncException(int n, String string, int n2) {
        this.log.log(10000, 198098, (Object)string, (long)n, (long)n2);
    }

    public void deleteEntryResult(int n) {
        this.log.log(10000000, 198099, (long)n);
    }

    public void deleteAllResult(int n) {
        this.log.log(10000000, 198100, (long)n);
    }

    public void setSortOrderResult(int n) {
    }

    public void updateViewSize(int n, int n2) {
    }

    public void updateViewSize2nd(int n, int n2) {
    }

    public void getAllVoiceTagsResult(int n, long[] lArray) {
        this.log.log(10000000, 198101, (Object)lArray);
    }

    public void deleteVoiceTagsResult(int n) {
    }

    public void lockTEFResult(int n) {
    }

    public void getEntriesOfListResult(int n, ADBDataSet[] aDBDataSetArray) {
        this.log.log(10000000, 198102, (Object)aDBDataSetArray);
    }

    public void spellerResult2nd(int n, ADBDataSet[] aDBDataSetArray, long l, String string, String string2, boolean bl) {
    }

    public void viewResult2nd(int n, ADBDataSet[] aDBDataSetArray) {
    }

    public void deleteCustomerDataResult(int n) {
    }

    public void resetToFactorySettingsResult(int n) {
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
    }

    public void deleteAllOppResult(int n) {
    }

    public void updateSortOrder(int n, int n2) {
    }
}

