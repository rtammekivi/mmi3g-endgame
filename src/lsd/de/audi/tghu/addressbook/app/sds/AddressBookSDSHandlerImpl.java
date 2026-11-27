/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.addressbook.app.sds;

import de.audi.atip.hmi.HMIService;
import de.audi.atip.log.LogChannel;
import de.audi.atip.sds.GCFConst;
import de.audi.atip.sds.GCFContainer;
import de.audi.atip.sds.GCFList;
import de.audi.atip.sds.SDSCall;
import de.audi.atip.sds.SDSCallContainer;
import de.audi.atip.sds.SDSService;
import de.audi.tghu.addressbook.app.AddressBookApplication;
import de.audi.tghu.addressbook.app.AddressBookModelBank;
import de.audi.tghu.addressbook.app.NaviGateway;
import de.audi.tghu.addressbook.app.common.ADBUtils;
import de.audi.tghu.addressbook.app.sds.AddressBookPickListHandler;
import de.audi.tghu.addressbook.app.sds.AddressBookSDSHandler;
import java.util.ArrayList;
import org.dsi.ifc.addressbook.ADBDataSet;
import org.dsi.ifc.addressbook.ADBEntry;
import org.dsi.ifc.addressbook.ADBNavigationData;
import org.dsi.ifc.addressbook.ADBPhoneData;
import org.dsi.ifc.navigation.Location;

class AddressBookSDSHandlerImpl
implements AddressBookSDSHandler {
    private static final int VE_NONE = -2;
    private static final int VE_ALL = -1;
    private int[] commands;
    private LogChannel sds;
    private SDSService sdsService;
    private int sdsCallID;
    private String sdsCallNumber;
    private AddressBookApplication adbApp;
    private AddressBookModelBank adbModels;
    private HMIService hmi;
    private AddressBookPickListHandler pickListHandler;
    private int desiredLocID;
    private int desiredPhoneID;
    private long veID;
    private boolean veReadoutRequested;
    private long entryID;
    private String[] plfEntries;

    AddressBookSDSHandlerImpl(LogChannel logChannel, AddressBookApplication addressBookApplication, HMIService hMIService) {
        this.commands = new int[]{SDSCallContainer.ADB_ALTERNATIVEROUTEGET.id, SDSCallContainer.ADB_CREATEVE.id, SDSCallContainer.ADB_DESTBYIDOPEN.id, SDSCallContainer.ADB_DESTSET.id, SDSCallContainer.ADB_ENTRYBYIDOPEN.id, SDSCallContainer.ADB_ENTRYIDGET.id, SDSCallContainer.ADB_ENTRYNAVIGATE.id, SDSCallContainer.ADB_LISTSHOW.id, SDSCallContainer.ADB_NUMBERBYIDOPEN.id, SDSCallContainer.ADB_STATE.id, SDSCallContainer.SYSTEM_TEFILERELEASE.id, SDSCallContainer.SYSTEM_TEFILEREQUEST.id, SDSCallContainer.SYSTEM_LISTHIDE.id, SDSCallContainer.SYSTEM_LISTLINEDATAGET.id, SDSCallContainer.SYSTEM_VEDATAGET.id, SDSCallContainer.SYSTEM_VEDELETE.id, SDSCallContainer.SYSTEM_VELISTGET.id, SDSCallContainer.SYSTEM_VIDEOSET.id};
        this.sdsCallID = SDSCallContainer.NOT_FOUND.id;
        this.sdsCallNumber = "";
        this.desiredLocID = GCFContainer.ADB_CATEGORY_LOC_NONE.id;
        this.desiredPhoneID = GCFContainer.ADB_CATEGORY_PHONE_NONE.id;
        this.veID = -2L;
        this.veReadoutRequested = false;
        this.sds = logChannel;
        this.adbApp = addressBookApplication;
        this.adbModels = addressBookApplication.getModelBank();
        this.hmi = hMIService;
        this.pickListHandler = new AddressBookPickListHandler(this.sds, this, this.adbModels, hMIService);
    }

    public int[] getCommands() {
        return this.commands;
    }

    public boolean isPTTBlocked() {
        return false;
    }

    public String getStatus(int n) {
        return null;
    }

    public void processCommand(int n, String string, String string2) {
        this.sds.log(10000000, 458927, (Object)string2, (long)n);
        this.sdsCallID = n;
        this.sdsCallNumber = string;
        if (n == SDSCallContainer.ADB_ALTERNATIVEROUTEGET.id) {
            this.sds.log(10000000, 458928);
            this.processAlternativeRouteGet(string2);
        } else if (n == SDSCallContainer.ADB_CREATEVE.id) {
            this.sds.log(10000000, 458929);
            this.processCreateVE(string2);
        } else if (n == SDSCallContainer.ADB_DESTBYIDOPEN.id) {
            this.sds.log(10000000, 458930);
            this.processDestByIDOpen(string2);
        } else if (n == SDSCallContainer.ADB_DESTSET.id) {
            this.sds.log(10000000, 458931);
            this.processDestSet(string2);
        } else if (n == SDSCallContainer.ADB_ENTRYBYIDOPEN.id) {
            this.sds.log(10000000, 458932);
            this.processEntryByIDOpen(string2);
        } else if (n == SDSCallContainer.ADB_ENTRYIDGET.id) {
            this.sds.log(10000000, 458933);
            this.processEntryIDGet();
        } else if (n == SDSCallContainer.ADB_ENTRYNAVIGATE.id) {
            this.sds.log(10000000, 458934);
            this.processEntryNavigate(string2);
        } else if (n == SDSCallContainer.ADB_LISTSHOW.id) {
            this.sds.log(10000000, 458935);
            this.processListShow(string2);
        } else if (n == SDSCallContainer.ADB_NUMBERBYIDOPEN.id) {
            this.sds.log(10000000, 458936);
            this.processNumberByIDOpen(string2);
        } else if (n == SDSCallContainer.ADB_STATE.id) {
            this.sds.log(10000000, 458937);
            this.processState();
        } else if (n == SDSCallContainer.SYSTEM_LISTHIDE.id) {
            this.sds.log(10000000, 458938);
            this.processListHide();
        } else if (n == SDSCallContainer.SYSTEM_LISTLINEDATAGET.id) {
            this.sds.log(10000000, 458939);
            this.processListLineDataGet(string2);
        } else if (n == SDSCallContainer.SYSTEM_TEFILERELEASE.id) {
            this.sds.log(10000000, 458941);
            this.processTEFileRelease();
        } else if (n == SDSCallContainer.SYSTEM_TEFILEREQUEST.id) {
            this.sds.log(10000000, 458942);
            this.processTEFileRequest();
        } else if (n == SDSCallContainer.SYSTEM_VEDATAGET.id) {
            this.sds.log(10000000, 458943);
            this.processVEDataGet();
        } else if (n == SDSCallContainer.SYSTEM_VELISTGET.id) {
            this.sds.log(10000000, 458944);
            this.processVEListGet(string2);
        } else if (n == SDSCallContainer.SYSTEM_VEDELETE.id) {
            this.sds.log(10000000, 458945);
            this.processVEDelete(string2);
        } else if (n == SDSCallContainer.SYSTEM_VIDEOSET.id) {
            this.sds.log(10000000, 458946);
            this.processVideoSet(string2);
        } else {
            this.sds.log(10000, 458947, (long)n);
        }
    }

    public void sessionEnded() {
        this.sds.log(10000000, 458948);
        this.pickListHandler.removeCurrentADBPopup(true, this.sdsService);
    }

    public void pttTyped() {
        this.sds.log(10000000, 458949);
    }

    void sendResult(String string) {
        if (this.sdsCallID == SDSCallContainer.NOT_FOUND.id) {
            this.sds.log(10000000, 458950);
            return;
        }
        this.sds.log(10000000, 458951, (Object)SDSCall.getCall(this.sdsCallID), (Object)string);
        try {
            this.sdsService.sendResult(this.sdsCallID, this.sdsCallNumber, string);
        }
        catch (NullPointerException nullPointerException) {
            this.sds.log(10000, 458952);
        }
        this.sdsCallID = SDSCallContainer.NOT_FOUND.id;
        this.sdsCallNumber = "";
    }

    private void processAlternativeRouteGet(String string) {
        GCFConst gCFConst = GCFContainer.ADB_CATEGORY_LOCATION.getValue(string);
        this.desiredLocID = gCFConst.id;
        this.sds.log(10000000, 458953, (Object)gCFConst);
        this.adbApp.getNaviGateway().sdsAlternativeRouteGet();
    }

    private void processCreateVE(String string) {
        int n = GCFContainer.VE_ID.getInteger(string);
        ADBEntry aDBEntry = this.adbApp.getCurrentEntry();
        if (aDBEntry.entryType != 0L) {
            aDBEntry.entryID = 0L;
        }
        this.adbApp.getCurrentEntry().voiceTagID = n;
        this.adbApp.triggerCreateOrUpdateEntry(this.adbApp.getCurrentEntry(), true);
    }

    private void processDestByIDOpen(String string) {
        String string2 = GCFContainer.ADB_ENTRY_ID.getString(string);
        try {
            long l = Long.parseLong(string2);
            this.adbApp.triggerGetAddressEntry(l);
        }
        catch (NumberFormatException numberFormatException) {
            this.sds.log(10000, 458954);
            this.sdsService.sendResult(this.sdsCallID, this.sdsCallNumber, GCFContainer.SDS_ERROR.id);
            this.sdsCallID = SDSCallContainer.NOT_FOUND.id;
            return;
        }
        this.desiredLocID = GCFContainer.ADB_CATEGORY_LOCATION.getValue((String)string).id;
    }

    private void processDestSet(String string) {
        String string2 = GCFContainer.ADB_ENTRY_ID.getString(string);
        try {
            long l = Long.parseLong(string2);
            this.adbApp.triggerGetAddressEntry(l);
        }
        catch (NumberFormatException numberFormatException) {
            this.sds.log(10000, 458954);
            this.sdsService.sendResult(this.sdsCallID, this.sdsCallNumber, GCFContainer.SDS_ERROR.id);
            this.sdsCallID = SDSCallContainer.NOT_FOUND.id;
            return;
        }
        this.desiredLocID = GCFContainer.ADB_CATEGORY_LOCATION.getValue((String)string).id;
    }

    public void sdsEntryResult(ADBEntry aDBEntry, boolean bl) {
        if (this.sdsCallID == SDSCallContainer.NOT_FOUND.id) {
            this.sds.log(100000, 458955);
            return;
        }
        if (aDBEntry == null || !bl) {
            this.sds.log(10000, 458956);
            this.sdsService.sendResult(this.sdsCallID, this.sdsCallNumber, GCFContainer.SDS_ERROR.id);
            this.sdsCallID = SDSCallContainer.NOT_FOUND.id;
            return;
        }
        if (this.sdsCallID == SDSCallContainer.ADB_DESTBYIDOPEN.id) {
            this.sds.log(10000000, 458957);
            this.sdsDestByIDOpen(aDBEntry);
        } else if (this.sdsCallID == SDSCallContainer.ADB_DESTSET.id) {
            this.sds.log(10000000, 458958);
            this.sdsDestSet(aDBEntry);
        } else if (this.sdsCallID == SDSCallContainer.ADB_ENTRYBYIDOPEN.id) {
            this.sds.log(10000000, 458959);
            this.sdsEntryByIDOpen();
        } else if (this.sdsCallID == SDSCallContainer.ADB_ENTRYNAVIGATE.id) {
            this.sds.log(10000000, 458960);
            this.sdsEntryNavigate(aDBEntry);
        } else if (this.sdsCallID == SDSCallContainer.ADB_NUMBERBYIDOPEN.id) {
            this.sds.log(10000000, 458961);
            this.sdsNumberByIDOpen(aDBEntry);
        } else {
            this.sds.log(10000, 458962, (long)this.sdsCallID);
            this.sdsService.sendResult(this.sdsCallID, this.sdsCallNumber, GCFContainer.SDS_ERROR.id);
            this.sdsCallID = SDSCallContainer.NOT_FOUND.id;
        }
    }

    private void sdsDestByIDOpen(ADBEntry aDBEntry) {
        GCFConst gCFConst = GCFContainer.ADB_RESULT_OK;
        ADBNavigationData[] aDBNavigationDataArray = aDBEntry.getNavigationData();
        Location location2 = AddressBookSDSHandlerImpl.getAdbLocation(aDBNavigationDataArray, 1);
        Location location = AddressBookSDSHandlerImpl.getAdbLocation(aDBNavigationDataArray, 0);
        GCFConst gCFConst2 = this.getGCFLocationCategory(location2, location);
        if (gCFConst2 == null) {
            this.sds.log(100000, "sdsDestByIDOpen: No matching location found, NOT displaying poup!");
            gCFConst2 = GCFContainer.ADB_CATEGORY_LOC_NONE;
            gCFConst = GCFContainer.ADB_RESULT_DISABLED;
        } else {
            this.pickListHandler.showADRNavMainPopup();
            this.sdsService.addVideoContext(48);
        }
        this.pickListHandler.showADRNavMainPopup();
        this.sdsService.addVideoContext(0);
        this.sdsDestByIDOpenResult(gCFConst, gCFConst2);
    }

    private void sdsDestSet(ADBEntry aDBEntry) {
        GCFConst gCFConst = GCFContainer.ADB_RESULT_OK;
        ADBNavigationData[] aDBNavigationDataArray = aDBEntry.getNavigationData();
        NaviGateway naviGateway = this.adbApp.getNaviGateway();
        String string = aDBEntry.getGeneralDescription();
        if (this.desiredLocID == GCFContainer.ADB_CATEGORY_LOC_PRIVATE.id) {
            naviGateway.sdsSetAddressbookDestination(AddressBookSDSHandlerImpl.getAdbLocation(aDBNavigationDataArray, 1), string);
        } else if (this.desiredLocID == GCFContainer.ADB_CATEGORY_LOC_WORK.id) {
            naviGateway.sdsSetAddressbookDestination(AddressBookSDSHandlerImpl.getAdbLocation(aDBNavigationDataArray, 0), string);
        } else {
            gCFConst = GCFContainer.ADB_RESULT_DISABLED;
        }
        this.sdsDestSetResult(gCFConst);
    }

    private void sdsEntryByIDOpen() {
        this.pickListHandler.showADRDetail();
        this.sdsEntryByIDOpenResult(GCFContainer.ADB_RESULT_OK);
    }

    private void sdsEntryNavigate(ADBEntry aDBEntry) {
        GCFConst gCFConst = GCFContainer.DESTINATION_STATUS_NAVIGABLE;
        ADBNavigationData[] aDBNavigationDataArray = aDBEntry.getNavigationData();
        Location location = this.getEntryLocation(aDBNavigationDataArray);
        if (location == null) {
            gCFConst = GCFContainer.DESTINATION_STATUS_NOT_NAVIGABLE;
        } else {
            this.hmi.fireSMEvent(0, 70108);
            this.adbApp.getNaviGateway().sdsEntryNavigate();
        }
        this.sdsEntryNavigateResult(GCFContainer.ADB_RESULT_OK, gCFConst);
    }

    private Location getEntryLocation(ADBNavigationData[] aDBNavigationDataArray) {
        if (aDBNavigationDataArray == null) {
            this.sds.log(100000, 458963);
            return null;
        }
        if (this.desiredLocID == GCFContainer.ADB_CATEGORY_LOC_PRIVATE.id) {
            return AddressBookSDSHandlerImpl.getAdbLocation(aDBNavigationDataArray, 1);
        }
        if (this.desiredLocID == GCFContainer.ADB_CATEGORY_LOC_WORK.id) {
            return AddressBookSDSHandlerImpl.getAdbLocation(aDBNavigationDataArray, 0);
        }
        this.sds.log(100000, 458964, (long)this.desiredLocID);
        return null;
    }

    private void sdsNumberByIDOpen(final ADBEntry adbEntry) {
        final ADBPhoneData[] phoneData = adbEntry.getPhoneData();
        this.sds.log(10000000, 458965, GCFList.arrayToGCFListStr(phoneData));
        GCFConst gcfConst = GCFContainer.PHONE_NUMBER_AMBIGUOUS;
        final ArrayList matchingPhoneData = this.getMatchingPhoneData(phoneData);
        if (matchingPhoneData.isEmpty()) {
            this.sds.log(10000000, 458966);
            this.pickListHandler.showADRDetail();
            this.sdsNumberByIDOpenResult(GCFContainer.ADB_RESULT_DISABLED, gcfConst);
            return;
        }
        final int size = matchingPhoneData.size();
        final int[] array = new int[size];
        this.plfEntries = new String[size];
        for (int i = 0; i < size; ++i) {
            final ADBPhoneData adbPhoneData = (ADBPhoneData)matchingPhoneData.get(i);
            array[i] = ADBUtils.getIconTypeForPhoneNumber(adbPhoneData);
            this.plfEntries[i] = adbPhoneData.getNumber();
        }
        if (!this.pickListHandler.fillPickListModel(this.plfEntries, array, this.adbModels.adrTelMainList)) {
            this.sds.log(10000, 458967);
            this.sdsNumberByIDOpenResult(GCFContainer.ADB_RESULT_ERROR, gcfConst);
            return;
        }
        if (size == 1) {
            this.sds.log(10000000, 458968);
            gcfConst = GCFContainer.PHONE_NUMBER_NOT_AMBIGUOUS;
        }
        this.adbModels.adrDetailSubtitleLabel.setText(adbEntry.getGeneralDescription());
        this.pickListHandler.showADRTelMainPopup();
        this.sdsService.addVideoContext(36);
        this.sdsNumberByIDOpenResult(GCFContainer.ADB_RESULT_OK, gcfConst);
    }

    private ArrayList getMatchingPhoneData(ADBPhoneData[] aDBPhoneDataArray) {
        ArrayList arrayList = new ArrayList();
        if (aDBPhoneDataArray == null) {
            return arrayList;
        }
        int n = aDBPhoneDataArray.length;
        int n2 = AddressBookSDSHandlerImpl.getAdbPhoneIconType(this.desiredLocID, this.desiredPhoneID);
        this.sds.log(10000000, 458969, (long)n2);
        for (int i = 0; i < n; ++i) {
            ADBPhoneData aDBPhoneData = aDBPhoneDataArray[i];
            int n3 = ADBUtils.getIconTypeForPhoneNumber(aDBPhoneData);
            this.sds.log(10000000, 458970, (long)n3);
            String string;
            if (!(!AddressBookSDSHandlerImpl.matchIconTypes(n2, n3) || (string = aDBPhoneData.getNumber()) == null || string.equals(""))) {
                this.sds.log(10000000, 458971, (Object)string);
                arrayList.add(aDBPhoneData);
            }
        }
        return arrayList;
    }

    private static boolean matchIconTypes(int n, int n2) {
        switch (n) {
            case 11: {
                switch (n2) {
                    case 2: 
                    case 5: 
                    case 11: {
                        return true;
                    }
                }
                return false;
            }
            case 0: {
                switch (n2) {
                    case 0: 
                    case 1: 
                    case 2: {
                        return true;
                    }
                }
                return false;
            }
            case 3: {
                switch (n2) {
                    case 3: 
                    case 4: 
                    case 5: {
                        return true;
                    }
                }
                return false;
            }
            case 10: {
                switch (n2) {
                    case 1: 
                    case 4: 
                    case 10: {
                        return true;
                    }
                }
                return false;
            }
            case 1: 
            case 2: 
            case 4: 
            case 5: {
                return n2 == n;
            }
            case 9: {
                return true;
            }
        }
        System.err.println("AddressBookSDSHandler#matchIconTypes: Unhandled desiredType " + n + "!");
        return false;
    }

    private void processEntryByIDOpen(String string) {
        String string2 = GCFContainer.ADB_ENTRY_ID.getString(string);
        try {
            long l = Long.parseLong(string2);
            this.adbApp.triggerGetAddressEntry(l);
        }
        catch (NumberFormatException numberFormatException) {
            this.sds.log(10000, 458972);
            this.sdsService.sendResult(this.sdsCallID, this.sdsCallNumber, GCFContainer.SDS_ERROR.id);
            this.sdsCallID = SDSCallContainer.NOT_FOUND.id;
            return;
        }
    }

    private void processEntryIDGet() {
        GCFConst gCFConst = GCFContainer.ADB_RESULT_OK;
        long l = 0L;
        if (this.veReadoutRequested) {
            l = this.entryID;
            this.veReadoutRequested = false;
            this.sds.log(10000000, "processEntryIDGet: Using adbID %1 from veReadout!", l);
        } else {
            try {
                l = this.adbApp.getCurrentEntry().getEntryID();
            }
            catch (NullPointerException nullPointerException) {
                this.sds.log(10000, "processEntryIDGet: No ADB ID found!");
            }
            this.sds.log(10000000, "processEntryIDGet: Using adbID %1 from current entry!", l);
        }
        if (l == 0L) {
            gCFConst = GCFContainer.ADB_RESULT_ERROR;
        }
        this.sdsEntryIDGetResult(gCFConst, l);
    }

    private void processEntryNavigate(String string) {
        String string2 = GCFContainer.ADB_ENTRY_ID.getString(string);
        try {
            long l = Long.parseLong(string2);
            this.adbApp.triggerGetAddressEntry(l);
        }
        catch (NumberFormatException numberFormatException) {
            this.sds.log(10000, 458973);
            this.sdsService.sendResult(this.sdsCallID, this.sdsCallNumber, GCFContainer.SDS_ERROR.id);
            this.sdsCallID = SDSCallContainer.NOT_FOUND.id;
            return;
        }
        GCFConst gCFConst = GCFContainer.ADB_CATEGORY_LOCATION.getValue(string);
        this.desiredLocID = gCFConst.id;
        this.sds.log(10000000, 458974, (Object)gCFConst);
    }

    private void processListLineDataGet(String string) {
        int n = GCFContainer.LINE_NUMBER.getInteger(string);
        this.sds.log(10000000, 458975, (long)n);
        if (this.plfEntries != null && this.plfEntries.length == 1) {
            this.sds.log(10000000, 458976);
            this.sdsListLineDataGet(0);
            return;
        }
        this.hmi.fireSDSEvent(SDSCallContainer.SYSTEM_LISTLINEDATAGET.id, 5, n);
    }

    void sdsListLineDataGet(int n) {
        this.sds.log(10000000, 458977, (long)n);
        GCFConst gCFConst = GCFContainer.SYSTEM_LIST_RESULT_OK;
        String string = this.getPLFData(n);
        if (string == null) {
            string = "";
            gCFConst = GCFContainer.SYSTEM_LIST_RESULT_INVALID;
        }
        int n2 = n + 1;
        this.sds.log(10000000, 458978, (long)n2);
        this.sdsListLineDataGetResult(gCFConst, string, n2);
    }

    private void processListShow(String string) {
        String[] stringArray = GCFContainer.ADB_ENTRY_ID_LIST.getList(string);
        GCFConst gCFConst = GCFContainer.ADB_LIST_MODE.getValue(string);
        this.sds.log(10000000, 458980, (Object)gCFConst);
        long[] lArray = AddressBookSDSHandlerImpl.getAdbIDs(GCFList.removeQuotes(stringArray));
        this.sds.log(10000000, 458981, (Object)GCFList.longArrayToGCFList(lArray));
        if (lArray != null && lArray.length > 0) {
            this.adbApp.triggerGetEntriesOfList(lArray);
            return;
        }
    }

    private void processListHide() {
        this.sds.log(10000000, 458982);
        this.pickListHandler.removeCurrentADBPopup(false, this.sdsService);
        this.sdsListHideResult(GCFContainer.SYSTEM_LIST_RESULT_OK);
    }

    public void showADBPickList(ADBDataSet[] aDBDataSetArray) {
        this.sds.log(10000000, 458983, (Object)GCFList.arrayToString(aDBDataSetArray, true));
        if (aDBDataSetArray == null) {
            this.sds.log(10000, 458984);
            this.sdsListShowResult(GCFContainer.ADB_RESULT_ERROR);
            return;
        }
        int n = aDBDataSetArray.length;
        int[] nArray = new int[n];
        this.plfEntries = new String[n];
        for (int i = 0; i < n; ++i) {
            ADBDataSet aDBDataSet = aDBDataSetArray[i];
            nArray[i] = ADBUtils.getEntryTypeChoiceModelValue((int)aDBDataSet.getEntryType());
            this.plfEntries[i] = aDBDataSet.getGeneralDescription();
        }
        if (!this.pickListHandler.fillPickListModel(this.plfEntries, nArray, this.adbModels.adrSDSPopupList)) {
            this.sds.log(10000, 458985);
            this.sdsListShowResult(GCFContainer.ADB_RESULT_ERROR);
            return;
        }
        this.pickListHandler.showADRPopup();
        this.sdsService.addVideoContext(36);
        this.sdsListShowResult(GCFContainer.ADB_RESULT_OK);
    }

    private void processNumberByIDOpen(String string) {
        String string2 = GCFContainer.ADB_ENTRY_ID.getString(string);
        try {
            long l = Long.parseLong(string2);
            this.adbApp.triggerGetAddressEntry(l);
        }
        catch (NumberFormatException numberFormatException) {
            this.sds.log(10000, 458986);
            this.sdsNumberByIDOpenResult(GCFContainer.ADB_RESULT_ERROR, GCFContainer.PHONE_NUMBER_AMBIGUOUS);
            return;
        }
        this.desiredPhoneID = GCFContainer.ADB_CATEGORY_PHONE.getValue((String)string).id;
        this.desiredLocID = GCFContainer.ADB_CATEGORY_LOCATION.getValue((String)string).id;
    }

    private void processState() {
        GCFConst gCFConst = GCFContainer.ADB_RESULT_OK;
        if (!this.adbApp.isFullyInitialized()) {
            gCFConst = GCFContainer.ADB_RESULT_ERROR;
        } else if (this.adbApp.getModelBank().adrMainListEmptyChoice.getValue() == 1) {
            gCFConst = GCFContainer.ADB_RESULT_EMPTY;
        }
        this.sdsStateResult(gCFConst);
    }

    private void processTEFileRelease() {
        this.adbApp.triggerLockTEF(false);
    }

    private void processTEFileRequest() {
        this.adbApp.triggerLockTEF(true);
    }

    private void processVEDataGet() {
        GCFConst gCFConst = this.veID != -2L ? GCFContainer.SYSTEM_RESULT_OK : GCFContainer.SYSTEM_RESULT_ERROR;
        this.sdsVEDataGetResult(gCFConst);
    }

    private void processVEDelete(String string) {
        this.veID = GCFContainer.VE_ID.getInteger(string);
        this.sds.log(10000000, 458987, this.veID);
        if (this.veID != -1L) {
            this.sds.log(10000000, 458988, this.veID);
            this.adbApp.triggerDeleteVoiceTags(new long[]{this.veID});
            return;
        }
        this.sds.log(10000000, 458989);
        this.adbApp.triggerDeleteVoiceTags(new long[]{-2L});
    }

    private void processVEListGet(String string) {
        GCFConst gCFConst = GCFContainer.VE_CATEGORY.getValue(string);
        if (gCFConst != GCFContainer.VE_CATEGORY_ADDRESS) {
            this.sds.log(10000, 458990, (Object)gCFConst);
            this.sdsVEListGetResult(false, null);
            return;
        }
        this.adbApp.triggerGetAllVoiceTags();
    }

    private void processVideoSet(String string) {
        GCFConst gCFConst = GCFContainer.SYSTEM_RESULT_OK;
        int n = GCFContainer.SYSTEM_VIDEO_APPLICATION.getValue((String)string).id;
        if (n == GCFContainer.SYSTEM_VIDEO_ADDB_ADDRESS_LIST.id) {
            this.hmi.fireSMEvent(0, 1018);
            this.sds.log(10000000, 458991);
        } else {
            gCFConst = GCFContainer.SYSTEM_RESULT_ERROR;
            this.sds.log(10000, 458992, (long)n);
        }
        this.sdsVideoSetResult(gCFConst);
    }

    public void sdsAlternativeRouteGetResult() {
        GCFConst gCFConst = GCFContainer.ADB_RESULT_OK;
        GCFConst gCFConst2 = GCFContainer.DESTINATION_STATUS_NAVIGABLE;
        StringBuffer stringBuffer = new StringBuffer();
        GCFContainer.ADB_ROUTE_GET_RESULT.appendObject(stringBuffer, gCFConst);
        GCFContainer.NAVI_DESTINATION_STATUS.appendObject(stringBuffer, gCFConst2);
        this.sendResult(stringBuffer.toString());
    }

    public void sdsCreateVEResult(boolean bl) {
        if (this.sdsCallID != SDSCallContainer.ADB_CREATEVE.id) {
            this.sds.log(10000000, 458993);
            return;
        }
        GCFConst gCFConst = bl ? GCFContainer.ADB_RESULT_OK : GCFContainer.ADB_RESULT_ERROR;
        StringBuffer stringBuffer = new StringBuffer();
        GCFContainer.ADB_CREATE_VE_RESULT.appendObject(stringBuffer, gCFConst);
        this.sendResult(stringBuffer.toString());
    }

    private void sdsDestByIDOpenResult(GCFConst gCFConst, GCFConst gCFConst2) {
        StringBuffer stringBuffer = new StringBuffer();
        GCFContainer.ADB_DEST_BY_ID_OPEN_RESULT.appendObject(stringBuffer, gCFConst);
        GCFContainer.ADB_ACTUAL_DEST_CATEGORY.appendObject(stringBuffer, gCFConst2);
        this.sendResult(stringBuffer.toString());
    }

    private void sdsDestSetResult(GCFConst gCFConst) {
        StringBuffer stringBuffer = new StringBuffer();
        GCFContainer.ADB_DEST_SET_RESULT.appendObject(stringBuffer, gCFConst);
        this.sendResult(stringBuffer.toString());
    }

    private void sdsEntryByIDOpenResult(GCFConst gCFConst) {
        StringBuffer stringBuffer = new StringBuffer();
        GCFContainer.ADB_ENTRY_BY_ID_OPEN_RESULT.appendObject(stringBuffer, gCFConst);
        this.sendResult(stringBuffer.toString());
    }

    private void sdsEntryIDGetResult(GCFConst gCFConst, long l) {
        StringBuffer stringBuffer = new StringBuffer();
        GCFContainer.ADB_ENTRY_ID_GET_RESULT.appendObject(stringBuffer, gCFConst);
        GCFContainer.ADB_ENTRY_ID.appendObject(stringBuffer, "'" + l + "'");
        this.sendResult(stringBuffer.toString());
    }

    private void sdsEntryNavigateResult(GCFConst gCFConst, GCFConst gCFConst2) {
        StringBuffer stringBuffer = new StringBuffer();
        GCFContainer.ADB_ENTRY_NAVIGATE_RESULT.appendObject(stringBuffer, gCFConst);
        GCFContainer.NAVI_DESTINATION_STATUS.appendObject(stringBuffer, gCFConst2);
        this.sendResult(stringBuffer.toString());
    }

    private void sdsListHideResult(GCFConst gCFConst) {
        StringBuffer stringBuffer = new StringBuffer();
        GCFContainer.SYSTEM_LIST_HIDE_RESULT.appendObject(stringBuffer, gCFConst);
        this.sendResult(stringBuffer.toString());
    }

    private void sdsListLineDataGetResult(GCFConst gCFConst, String string, int n) {
        StringBuffer stringBuffer = new StringBuffer();
        GCFContainer.SYSTEM_LIST_LINE_DATA_GET_RESULT.appendObject(stringBuffer, gCFConst);
        GCFContainer.LINE_TEXT.appendString(stringBuffer, GCFConst.escapeString(string));
        GCFContainer.LINE_INDEX.appendObject(stringBuffer, new Integer(n));
        this.sendResult(stringBuffer.toString());
    }

    private void sdsListShowResult(GCFConst gCFConst) {
        StringBuffer stringBuffer = new StringBuffer();
        GCFContainer.ADB_LIST_SHOW_RESULT.appendObject(stringBuffer, gCFConst);
        this.sendResult(stringBuffer.toString());
    }

    private void sdsNumberByIDOpenResult(GCFConst gCFConst, GCFConst gCFConst2) {
        StringBuffer stringBuffer = new StringBuffer();
        GCFContainer.ADB_NUMBER_BY_ID_OPEN_RESULT.appendObject(stringBuffer, gCFConst);
        GCFContainer.ADB_NUMBER_STATUS.appendObject(stringBuffer, gCFConst2);
        this.sendResult(stringBuffer.toString());
    }

    private void sdsStateResult(GCFConst gCFConst) {
        StringBuffer stringBuffer = new StringBuffer();
        GCFContainer.ADB_STATE_RESULT.appendObject(stringBuffer, gCFConst);
        this.sendResult(stringBuffer.toString());
    }

    public void sdsTEFileResult() {
        if (this.sdsCallID != SDSCallContainer.SYSTEM_TEFILERELEASE.id && this.sdsCallID != SDSCallContainer.SYSTEM_TEFILEREQUEST.id) {
            this.sds.log(100000, 458994);
            return;
        }
        this.sdsService.sendResult(this.sdsCallID, this.sdsCallNumber, GCFContainer.SDS_OK.id);
        this.sdsCallID = SDSCallContainer.NOT_FOUND.id;
    }

    private void sdsVEDataGetResult(GCFConst gCFConst) {
        this.sds.log(10000000, 458995, this.veID);
        StringBuffer stringBuffer = new StringBuffer();
        GCFContainer.SYSTEM_VE_DATA_GET_RESULT.appendObject(stringBuffer, gCFConst);
        GCFContainer.VE_CATEGORY.appendObject(stringBuffer, GCFContainer.VE_CATEGORY_ADDRESS);
        GCFContainer.VE_ID.appendObject(stringBuffer, new Long(this.veID));
        this.veID = -2L;
        this.sendResult(stringBuffer.toString());
    }

    public void sdsVEDeleteResult(boolean bl) {
        if (this.sdsCallID != SDSCallContainer.SYSTEM_VEDELETE.id) {
            this.sds.log(10000000, 458996);
            this.adbChanged();
            return;
        }
        GCFConst gCFConst = bl ? GCFContainer.SYSTEM_RESULT_OK : GCFContainer.SYSTEM_RESULT_ERROR;
        StringBuffer stringBuffer = new StringBuffer();
        GCFContainer.SYSTEM_VE_DELETE_RESULT.appendObject(stringBuffer, gCFConst);
        this.veID = -2L;
        this.sendResult(stringBuffer.toString());
    }

    public void sdsVEListGetResult(boolean bl, long[] lArray) {
        GCFConst gCFConst = bl ? GCFContainer.SYSTEM_RESULT_OK : GCFContainer.SYSTEM_RESULT_ERROR;
        StringBuffer stringBuffer = new StringBuffer();
        GCFContainer.SYSTEM_VE_LIST_GET_RESULT.appendObject(stringBuffer, gCFConst);
        GCFContainer.VE_ID_LIST.appendObject(stringBuffer, GCFList.intArrayToGCFList(AddressBookSDSHandlerImpl.getGCFIDs(lArray)));
        this.sendResult(stringBuffer.toString());
    }

    private void sdsVideoSetResult(GCFConst gCFConst) {
        StringBuffer stringBuffer = new StringBuffer();
        GCFContainer.SYSTEM_VIDEO_SET_RESULT.appendObject(stringBuffer, gCFConst);
        this.sendResult(stringBuffer.toString());
    }

    private static long[] getAdbIDs(String[] stringArray) {
        if (stringArray == null) {
            return null;
        }
        int n = stringArray.length;
        long[] lArray = new long[n];
        for (int i = 0; i < n; ++i) {
            try {
                lArray[i] = Long.parseLong(stringArray[i]);
                continue;
            }
            catch (NumberFormatException numberFormatException) {
                System.err.println("AddressBookHandler#getAdbIDs: " + stringArray[i] + " is not a number!");
                return null;
            }
        }
        return lArray;
    }

    private static int getAdbPhoneIconType(int n, int n2) {
        if (n2 == GCFContainer.ADB_CATEGORY_PHONE_FIX.id) {
            if (n == GCFContainer.ADB_CATEGORY_LOC_PRIVATE.id) {
                return 1;
            }
            if (n == GCFContainer.ADB_CATEGORY_LOC_WORK.id) {
                return 2;
            }
            if (n == GCFContainer.ADB_CATEGORY_LOC_NONE.id) {
                return 0;
            }
            System.err.println("AddressBookSDSHandler#getAdbPhoneIconType: No location category specified!");
            return 0;
        }
        if (n2 == GCFContainer.ADB_CATEGORY_PHONE_MOBILE.id) {
            if (n == GCFContainer.ADB_CATEGORY_LOC_PRIVATE.id) {
                return 4;
            }
            if (n == GCFContainer.ADB_CATEGORY_LOC_WORK.id) {
                return 5;
            }
            if (n == GCFContainer.ADB_CATEGORY_LOC_NONE.id) {
                return 3;
            }
            System.err.println("AddressBookSDSHandler#getAdbPhoneIconType: No location category specified!");
            return 3;
        }
        if (n2 == GCFContainer.ADB_CATEGORY_PHONE_NONE.id) {
            if (n == GCFContainer.ADB_CATEGORY_LOC_PRIVATE.id) {
                return 10;
            }
            if (n == GCFContainer.ADB_CATEGORY_LOC_WORK.id) {
                return 11;
            }
            if (n == GCFContainer.ADB_CATEGORY_LOC_NONE.id) {
                return 9;
            }
            System.err.println("AddressBookSDSHandler#getAdbPhoneIconType: No location category specified!");
            return 9;
        }
        if (n == GCFContainer.ADB_CATEGORY_LOC_PRIVATE.id) {
            return 10;
        }
        if (n == GCFContainer.ADB_CATEGORY_LOC_WORK.id) {
            return 11;
        }
        if (n == GCFContainer.ADB_CATEGORY_LOC_NONE.id) {
            return 9;
        }
        System.err.println("AddressBookSDSHandler#getAdbPhoneIconType: No storage type specified!");
        return 9;
    }

    private static Location getAdbLocation(ADBNavigationData[] aDBNavigationDataArray, int n) {
        if (aDBNavigationDataArray == null) {
            return null;
        }
        int n2 = aDBNavigationDataArray.length;
        if (n2 < n) {
            return null;
        }
        ADBNavigationData aDBNavigationData = aDBNavigationDataArray[n];
        if (aDBNavigationData == null) {
            return null;
        }
        Location location = aDBNavigationData.getNaviLocation();
        if (ADBUtils.isEmptyLocation(location)) {
            return null;
        }
        return location;
    }

    private GCFConst getGCFLocationCategory(Location location, Location location2) {
        if (location == null && location2 == null) {
            this.sds.log(10000000, 458997);
            return null;
        }
        if (this.desiredLocID == GCFContainer.ADB_CATEGORY_LOC_NONE.id) {
            this.sds.log(10000000, 458998);
            if (location2 == null) {
                this.sds.log(10000000, 458999);
                return GCFContainer.ADB_CATEGORY_LOC_PRIVATE;
            }
            if (location == null) {
                this.sds.log(10000000, 459000);
                return GCFContainer.ADB_CATEGORY_LOC_WORK;
            }
            this.sds.log(10000000, 459001);
            return GCFContainer.ADB_CATEGORY_LOC_NONE;
        }
        if (this.desiredLocID == GCFContainer.ADB_CATEGORY_LOC_PRIVATE.id) {
            if (location != null) {
                this.sds.log(10000000, 459002);
                return GCFContainer.ADB_CATEGORY_LOC_PRIVATE;
            }
            this.sds.log(10000000, 459003);
            return GCFContainer.ADB_CATEGORY_LOC_WORK;
        }
        if (this.desiredLocID == GCFContainer.ADB_CATEGORY_LOC_WORK.id) {
            if (location2 != null) {
                this.sds.log(10000000, 459004);
                return GCFContainer.ADB_CATEGORY_LOC_WORK;
            }
            this.sds.log(10000000, 459005);
            return GCFContainer.ADB_CATEGORY_LOC_PRIVATE;
        }
        return null;
    }

    private static int[] getGCFIDs(long[] lArray) {
        if (lArray == null) {
            return null;
        }
        int n = lArray.length;
        int[] nArray = new int[n];
        for (int i = 0; i < n; ++i) {
            nArray[i] = (int)lArray[i];
        }
        return nArray;
    }

    String getPLFData(int n) {
        this.sds.log(10000000, 459007, (Object)this.plfEntries, (long)n);
        if (this.plfEntries == null) {
            this.sds.log(10000, 459008);
            return null;
        }
        int n2 = this.plfEntries.length;
        if (n < 0 || n >= n2) {
            this.sds.log(10000, 459009, (long)(n2 - 1));
            return null;
        }
        return this.plfEntries[n];
    }

    boolean isListLineDataRequired() {
        this.sds.log(10000000, 459010, (long)this.sdsCallID);
        return this.sdsCallID == SDSCallContainer.SYSTEM_LISTLINEDATAGET.id;
    }

    public boolean isSDSActive() {
        boolean bl = !this.sdsService.isSDSInactive();
        this.sds.log(10000000, 459011, (Object)(bl ? "" : "in"));
        return bl;
    }

    public boolean isSDSListLineSetActive() {
        int n = this.sdsService.getActiveCommandID();
        this.sds.log(10000000, 459012, (Object)SDSCall.getCall(n));
        return n == SDSCallContainer.SYSTEM_LISTLINESET.id;
    }

    public void itemSelected(int n, int n2, int n3) {
        this.sds.log(10000000, 459013, (long)n, (long)n2);
        this.pickListHandler.itemSelected(n, n2, n3);
    }

    public void adbChanged() {
        this.sds.log(10000000, 459014);
        try {
            this.sdsService.sendSDSEvent(GCFContainer.ADB_CHANGED.id);
        }
        catch (NullPointerException nullPointerException) {
            this.sds.log(10000, 459015);
        }
    }

    public void veDelete(long l) {
        this.sds.log(10000000, 459016, l);
        if (this.sdsCallID == SDSCallContainer.SYSTEM_VEDELETE.id) {
            this.sds.log(10000000, 459017);
            return;
        }
        this.veID = l;
        if (l == -1L) {
            this.sds.log(10000000, 459018);
        }
        this.sdsService.sendSDSEvent(GCFContainer.VE_DELETE.id, GCFContainer.VE_CATEGORY_ADDRESS.id);
    }

    public void veReadout(long l, long l2) {
        this.sds.log(10000000, 459019, l);
        this.veReadoutRequested = true;
        this.veID = l;
        this.entryID = l2;
        this.sdsService.sendSDSEvent(GCFContainer.VE_READOUT.id, GCFContainer.VE_CATEGORY_ADDRESS.id);
    }

    public void entrySelected() {
        this.sds.log(10000000, 459020);
        this.sdsService.sendSDSEvent(GCFContainer.SELECT.id);
    }

    public void setSDSService(SDSService sDSService) {
        if (sDSService != null) {
            this.sdsService = sDSService;
        }
    }

    public void unsetSDSService() {
        this.sdsService = null;
    }

    public void setLogChannel(LogChannel logChannel) {
        this.sds = logChannel;
    }

    private static void displayMatch(int n, int n2, int n3, int n4) {
        int n5 = AddressBookSDSHandlerImpl.getAdbPhoneIconType(n, n2);
        int n6 = n3 + n4;
        System.out.print("desiredType " + n5 + " and givenType " + n6 + " ");
        if ((n5 & n6) == n5) {
            System.out.println("match!");
        } else {
            System.out.println("do NOT match!");
        }
    }

    public static void main(String[] stringArray) {
        AddressBookSDSHandlerImpl.displayMatch(GCFContainer.ADB_CATEGORY_LOC_WORK.id, GCFContainer.ADB_CATEGORY_PHONE_NONE.id, 2, 64);
        AddressBookSDSHandlerImpl.displayMatch(GCFContainer.ADB_CATEGORY_LOC_WORK.id, GCFContainer.ADB_CATEGORY_PHONE_NONE.id, 2, 2048);
        AddressBookSDSHandlerImpl.displayMatch(GCFContainer.ADB_CATEGORY_LOC_WORK.id, GCFContainer.ADB_CATEGORY_PHONE_NONE.id, 2, 0);
        AddressBookSDSHandlerImpl.displayMatch(GCFContainer.ADB_CATEGORY_LOC_NONE.id, GCFContainer.ADB_CATEGORY_PHONE_MOBILE.id, 2, 64);
        AddressBookSDSHandlerImpl.displayMatch(GCFContainer.ADB_CATEGORY_LOC_NONE.id, GCFContainer.ADB_CATEGORY_PHONE_NONE.id, 2, 0);
        AddressBookSDSHandlerImpl.displayMatch(GCFContainer.ADB_CATEGORY_LOC_NONE.id, GCFContainer.ADB_CATEGORY_PHONE_NONE.id, 0, 0);
        AddressBookSDSHandlerImpl.displayMatch(GCFContainer.ADB_CATEGORY_LOC_WORK.id, GCFContainer.ADB_CATEGORY_PHONE_NONE.id, 0, 0);
        AddressBookSDSHandlerImpl.displayMatch(GCFContainer.ADB_CATEGORY_LOC_WORK.id, GCFContainer.ADB_CATEGORY_PHONE_FIX.id, 2, 0);
        AddressBookSDSHandlerImpl.displayMatch(GCFContainer.ADB_CATEGORY_LOC_WORK.id, GCFContainer.ADB_CATEGORY_PHONE_FIX.id, 0, 2048);
    }
}

