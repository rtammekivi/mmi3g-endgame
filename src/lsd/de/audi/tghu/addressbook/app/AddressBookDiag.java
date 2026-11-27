/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.addressbook.app;

import de.audi.atip.diag.sw.SwDiagnosisGateway;
import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.ListRow;
import de.audi.atip.hmi.model.LongListCell;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.atip.hmi.modelaccess.SlidingListModelApp;
import de.audi.atip.sds.SDSCallContainer;
import de.audi.tghu.addressbook.app.AddressBookApplication;
import de.audi.tghu.addressbook.app.ProfileManager;
import de.audi.tghu.addressbook.app.common.UniqueListRow;
import de.audi.tghu.addressbook.app.sds.AddressBookSDSHandler;
import de.audi.tghu.addressbook.app.sds.AddressBookSDSProxy;
import org.dsi.ifc.addressbook.ADBEntry;
import org.dsi.ifc.addressbook.ADBPhoneData;

public class AddressBookDiag
implements SwDiagnosisGateway {
    private static AddressBookDiag instanceRef;
    private AddressBookApplication appAdr;
    private static final String COMMAND_DL_FINISHED = "DownloadFinished";
    private static final String COMMAND_FILL_SLIDINGLIST = "Fill SlidingListModel (length) (default: 20)";
    private static final String COMMAND_ENABLE_DEVEL_MODE = "Enable developer mode";
    private static final String COMMAND_HOME_PROFILE_CHANGE = "Change home profile";
    private static final String COMMAND_NUMBER_BY_ID_OPEN = "Adb_NumberByIDOpen";
    private static String[] commands;

    private AddressBookDiag() {
        instanceRef = this;
        this.appAdr = AddressBookApplication.getInstance();
    }

    public static AddressBookDiag getInstance() {
        if (instanceRef == null) {
            return new AddressBookDiag();
        }
        return instanceRef;
    }

    public String[] getKeys() {
        String[] stringArray = new String[]{"ModelBank", "AddressBookDSIImplReady"};
        return stringArray;
    }

    public String getName() {
        return "AppAddressBook";
    }

    public Object getValue(String string) {
        if (string.equals("ModelBank")) {
            return this.appAdr.getModelBank();
        }
        if (string.equals("AddressBookDSIImplReady")) {
            return new Boolean(this.appAdr.isDSIAdrReady());
        }
        return null;
    }

    public int getId() {
        return 7;
    }

    public String[] getCommands() {
        return commands;
    }

    public int processCommand(String string, Object object) {
        if (COMMAND_DL_FINISHED.equals(string)) {
            AddressBookApplication.getInstance().invalidData(2);
            return 0;
        }
        if (COMMAND_FILL_SLIDINGLIST.equals(string)) {
            return this.processCommandFillSlidinglist(object);
        }
        if (COMMAND_ENABLE_DEVEL_MODE.equals(string)) {
            this.appAdr.getModelBank().adrDeveloperModeChoice.setValue(1);
            return 0;
        }
        if (COMMAND_HOME_PROFILE_CHANGE.equals(string)) {
            ProfileManager.getInstance().updateHomeProfile(0L, 1);
            ProfileManager.getInstance().updateActiveProfile(0L, 1);
            return 0;
        }
        if (COMMAND_NUMBER_BY_ID_OPEN.equals(string)) {
            this.processCommandNumberByIDOpen();
        }
        return -10;
    }

    private void processCommandNumberByIDOpen() {
        AddressBookSDSHandler addressBookSDSHandler = AddressBookSDSProxy.getInstance().getSDSHandler();
        long l = 1234L;
        String string = "adb_entry_id='" + l + "' adb_category_phone=ADB_CATEGORY_PHONE_FIX adb_category_location=ADB_CATEGORY_LOC_PRIVATE";
        addressBookSDSHandler.processCommand(SDSCallContainer.ADB_NUMBERBYIDOPEN.id, "100", string);
        ADBPhoneData[] aDBPhoneDataArray = new ADBPhoneData[]{new ADBPhoneData(1L, "555-1111", 2050L), new ADBPhoneData(2L, "555-2222", 2052L), new ADBPhoneData(3L, "555-3333", 2052L), new ADBPhoneData(4L, "555-4444", 68L)};
        ADBEntry aDBEntry = new ADBEntry(l, 0L, "Eichhorn, Felix", 0, 0, null, aDBPhoneDataArray, null, null, null);
        addressBookSDSHandler.sdsEntryResult(aDBEntry, true);
    }

    private int processCommandFillSlidinglist(Object object) {
        try {
            int n;
            try {
                n = Integer.parseInt(((String)object).trim());
            }
            catch (Exception exception) {
                n = 20;
            }
            ListRow[] listRowArray = new ListRow[n];
            for (int i = 0; i < listRowArray.length; ++i) {
                listRowArray[i] = new TestListRow(i);
            }
            SlidingListModelApp slidingListModelApp = this.appAdr.getModelBank().adrMainSlidingList;
            slidingListModelApp.set(listRowArray, true, true, listRowArray.length << 1);
            return 0;
        }
        catch (Exception exception) {
            this.appAdr.getLog().log(1000, 458753, object);
            return 1;
        }
    }

    static {
        commands = new String[]{COMMAND_DL_FINISHED, COMMAND_FILL_SLIDINGLIST, COMMAND_ENABLE_DEVEL_MODE, COMMAND_HOME_PROFILE_CHANGE, COMMAND_NUMBER_BY_ID_OPEN};
    }

    private static class TestListRow
    extends ListRow
    implements UniqueListRow {
        private final int id;

        public TestListRow(int n) {
            super(new ListCell[]{new IntegerListCell(0), new TextListCell("" + n), new LongListCell(n)});
            this.id = n;
        }

        public long getAdbEntryUID() {
            return this.id;
        }

        public boolean equals(Object object) {
            try {
                return (long)this.id == ((UniqueListRow)object).getAdbEntryUID();
            }
            catch (Exception exception) {
                return false;
            }
        }
    }
}

