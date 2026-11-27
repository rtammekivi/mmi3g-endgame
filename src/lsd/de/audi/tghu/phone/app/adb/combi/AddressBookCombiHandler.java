/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.phone.app.adb.combi;

import de.audi.atip.base.Framework;
import de.audi.atip.hmi.model.MatchspellerModel;
import de.audi.tghu.addressbook.app.common.ADBListHandler;
import de.audi.tghu.addressbook.app.common.ADBUtils;
import de.audi.tghu.addressbook.app.common.AbstractAddressBookHandler;
import de.audi.tghu.phone.app.ModelAccess;
import de.audi.tghu.phone.app.PhoneApplication;
import de.audi.tghu.phone.app.PhoneModelBank;
import de.audi.tghu.phone.app.adb.combi.AddressBookCombiModelListener;
import org.dsi.ifc.addressbook.ADBDataSet;
import org.dsi.ifc.addressbook.ADBEntry;
import org.dsi.ifc.addressbook.ADBResolvedNumber;
import org.dsi.ifc.addressbook.DSIAddressbookListener;

public class AddressBookCombiHandler
extends AbstractAddressBookHandler
implements DSIAddressbookListener {
    private static AddressBookCombiHandler instance;
    private PhoneModelBank modelBank = ModelAccess.getModels();
    public static final int COMBI_SM_ID = 1;

    private AddressBookCombiHandler() {
        super(Framework.getLogChannelFactory().getLogChannel("App.AddressBook.Combi"));
        this.setModels(null, this.modelBank.combiAdrWaitSyncEntryChoice, this.modelBank.combiAdrWaitSyncListChoice, new MatchspellerModel(4711), null);
        this.adbListHandler = new ADBListHandler(this.modelBank.combiTelMemAdrSlidingList, this, this.log);
        this.adbListHandler.setStateMachineId(1);
        new AddressBookCombiModelListener(this.log, this);
    }

    public static AddressBookCombiHandler getInstance() {
        if (instance == null) {
            instance = new AddressBookCombiHandler();
        }
        return instance;
    }

    public void setListEmpty(boolean bl) {
        this.modelBank.combiAbookListEmptyChoice.setValue(bl ? 1 : 0);
    }

    public void invalidData(int n) {
        this.log.log(10000000, 198109, (long)n);
        if (!this.isViewStarted()) {
            this.log.log(10000000, 198110);
            return;
        }
        int n2 = this.getLastEntryFocused() == 0L ? 4 : 3;
        this.triggerViewWindow(this.getLastEntryFocused(), n2);
    }

    public void asyncException(int n, String string, int n2) {
        this.log.log(10000, 198098, (Object)string, (long)n, (long)n2);
    }

    public void getEntryResult(int n, ADBEntry aDBEntry) {
        this.log.log(10000000, 198111, (Object)aDBEntry, (long)n);
        if (n == 0) {
            ADBUtils.checkAndFixADBEntry(aDBEntry, this.log);
            this.modelBank.combiSelectedEntryNameLabel.setText(aDBEntry.generalDescription);
            ADBUtils.fillTelNumberList(aDBEntry, this.modelBank.combiAbookEntryTelNumberList);
            if (!ADBUtils.isEmpty(aDBEntry.phoneData[0].number) && ADBUtils.isEmpty(aDBEntry.phoneData[1].number)) {
                PhoneApplication.getInstance().getDialingHandler().handleSelectedCombiNumber(aDBEntry.phoneData[0].number);
            }
            this.modelBank.combiAdrWaitSyncEntryChoice.setStatus(1);
        } else {
            this.log.log(10000, 198112);
        }
    }

    public void updateViewSize(int n, int n2) {
        this.log.log(10000000, 198113, (long)n, (long)n2);
        if (n2 == 1) {
            this.adbListHandler.updateViewSize(n);
        }
    }

    public void deleteAllResult(int n) {
    }

    public void deleteEntryResult(int n) {
    }

    public void deleteVoiceTagsResult(int n) {
    }

    public void getAllVoiceTagsResult(int n, long[] lArray) {
    }

    public void getEntriesOfListResult(int n, ADBDataSet[] aDBDataSetArray) {
    }

    public void insertEntryResult(int n, ADBEntry aDBEntry) {
    }

    public void lockTEFResult(int n) {
    }

    public void resolvePhoneNumbersResult(ADBResolvedNumber[] aDBResolvedNumberArray, int n) {
    }

    public void spellerResult2nd(int n, ADBDataSet[] aDBDataSetArray, long l, String string, String string2, boolean bl) {
    }

    public void updateEntryResult(int n, ADBEntry aDBEntry) {
    }

    public void viewResult2nd(int n, ADBDataSet[] aDBDataSetArray) {
    }

    public void setSortOrderResult(int n) {
    }

    public void updateViewSize2nd(int n, int n2) {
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

