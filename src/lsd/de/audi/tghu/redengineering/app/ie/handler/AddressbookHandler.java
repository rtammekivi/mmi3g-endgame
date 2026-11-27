/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.redengineering.app.ie.handler;

import de.audi.atip.log.LogChannel;
import de.audi.tghu.redengineering.app.ie.IEClient;
import de.audi.tghu.redengineering.app.ie.handler.AbstractClient;
import de.audi.tghu.redengineering.app.ie.tasks.IETask;
import org.dsi.ifc.addressbook.ADBDataSet;
import org.dsi.ifc.addressbook.ADBEntry;
import org.dsi.ifc.addressbook.ADBResolvedNumber;
import org.dsi.ifc.addressbook.DSIAddressbook;
import org.dsi.ifc.addressbook.DSIAddressbookListener;
import org.dsi.ifc.global.DSIGlobal;

public class AddressbookHandler
extends AbstractClient
implements DSIAddressbookListener {
    private DSIAddressbook dsiAddressbook;

    public AddressbookHandler(LogChannel logChannel) {
        super(logChannel, IEClient.IE_FILE_ADDRESSBOOK);
    }

    public String toString() {
        return "AddressbookHandler";
    }

    public int getID() {
        return 0;
    }

    public void registerDSI(DSIGlobal dSIGlobal) {
        this.dsiAddressbook = (DSIAddressbook)dSIGlobal;
    }

    public void unregisterDSI() {
        this.dsiAddressbook = null;
    }

    public void startExport(IETask iETask) {
        this.lc.log(10000000, 1114235, (Object)this.file);
        this.setTask(iETask);
        try {
            this.dsiAddressbook.createBackupFile(this.file);
            this.setDSIState(1);
        }
        catch (NullPointerException nullPointerException) {
            this.lc.log(10000, 1114236);
            iETask.updateClientResult(this, "<failed>", false);
        }
        catch (Exception exception) {
            this.lc.log(10000, 1114237, (Object)this.file, (Throwable)exception);
            iETask.updateClientResult(this, "<failed>", false);
        }
    }

    public void startImport(IETask iETask) {
        this.lc.log(10000000, 1114238, (Object)this.file);
        this.setTask(iETask);
        try {
            this.dsiAddressbook.importBackupFile(this.file);
            this.setDSIState(1);
        }
        catch (NullPointerException nullPointerException) {
            this.lc.log(10000, 1114236);
            iETask.updateClientResult(this, "<failed>", false);
        }
        catch (Exception exception) {
            this.lc.log(10000, 1114239, (Object)this.file, (Throwable)exception);
            iETask.updateClientResult(this, "<failed>", false);
        }
    }

    public void createBackupFileResult(String string, boolean bl) {
        this.lc.log(10000000, 0x110080, bl, (Object)string);
        this.setDSIState(0);
        try {
            this.getTask().updateClientResult(this, this.file, bl);
        }
        catch (NullPointerException nullPointerException) {
            this.lc.log(10000, 0x110081);
        }
    }

    public void importBackupFileResult(String string, boolean bl) {
        this.lc.log(10000000, 1114242, bl, (Object)string);
        this.setDSIState(0);
        try {
            this.getTask().updateClientResult(this, this.file, bl);
        }
        catch (NullPointerException nullPointerException) {
            this.lc.log(10000, 1114243);
        }
    }

    public void deleteAllResult(int n) {
    }

    public void getEntireEntriesOfListResult(ADBEntry[] aDBEntryArray) {
    }

    public void getListOfEntryIDsResult(long[] lArray) {
    }

    public void updateAdbState(int n, int n2) {
    }

    public void updateNewTopDestinationEntryAvailable(boolean bl, int n) {
    }

    public void deleteCustomerDataResult(int n) {
    }

    public void deleteEntryResult(int n) {
    }

    public void deleteVoiceTagsResult(int n) {
    }

    public void getAllVoiceTagsResult(int n, long[] lArray) {
    }

    public void getEntriesOfListResult(int n, ADBDataSet[] aDBDataSetArray) {
    }

    public void getEntryResult(int n, ADBEntry aDBEntry) {
    }

    public void insertEntryResult(int n, ADBEntry aDBEntry) {
    }

    public void invalidData(int n) {
    }

    public void lockTEFResult(int n) {
    }

    public void resetToFactorySettingsResult(int n) {
    }

    public void resolvePhoneNumbersResult(ADBResolvedNumber[] aDBResolvedNumberArray, int n) {
    }

    public void setSortOrderResult(int n) {
    }

    public void spellerResult(int n, ADBDataSet[] aDBDataSetArray, long l, String string, String string2, boolean bl) {
    }

    public void spellerResult2nd(int n, ADBDataSet[] aDBDataSetArray, long l, String string, String string2, boolean bl) {
    }

    public void updateEntryResult(int n, ADBEntry aDBEntry) {
    }

    public void updateNewEntryAvailable(boolean bl, int n) {
    }

    public void updateViewSize(int n, int n2) {
    }

    public void updateViewSize2nd(int n, int n2) {
    }

    public void viewResult(int n, ADBDataSet[] aDBDataSetArray) {
    }

    public void viewResult2nd(int n, ADBDataSet[] aDBDataSetArray) {
    }

    public void deleteAllOppResult(int n) {
    }

    public void updateSortOrder(int n, int n2) {
    }
}

