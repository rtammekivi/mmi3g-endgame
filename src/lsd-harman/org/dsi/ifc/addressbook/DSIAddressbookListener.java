/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.addressbook;

import org.dsi.ifc.addressbook.ADBDataSet;
import org.dsi.ifc.addressbook.ADBEntry;
import org.dsi.ifc.addressbook.ADBResolvedNumber;
import org.dsi.ifc.base.DSIListener;

public interface DSIAddressbookListener
extends DSIListener {
    public void updateNewEntryAvailable(boolean var1, int var2);

    public void updateViewSize(int var1, int var2);

    public void updateViewSize2nd(int var1, int var2);

    public void updateNewTopDestinationEntryAvailable(boolean var1, int var2);

    public void updateAdbState(int var1, int var2);

    public void insertEntryResult(int var1, ADBEntry var2);

    public void getEntryResult(int var1, ADBEntry var2);

    public void updateEntryResult(int var1, ADBEntry var2);

    public void deleteEntryResult(int var1);

    public void deleteAllResult(int var1);

    public void viewResult(int var1, ADBDataSet[] var2);

    public void invalidData(int var1);

    public void spellerResult(int var1, ADBDataSet[] var2, long var3, String var5, String var6, boolean var7);

    public void getAllVoiceTagsResult(int var1, long[] var2);

    public void deleteVoiceTagsResult(int var1);

    public void lockTEFResult(int var1);

    public void getEntriesOfListResult(int var1, ADBDataSet[] var2);

    public void resolvePhoneNumbersResult(ADBResolvedNumber[] var1, int var2);

    public void viewResult2nd(int var1, ADBDataSet[] var2);

    public void spellerResult2nd(int var1, ADBDataSet[] var2, long var3, String var5, String var6, boolean var7);

    public void deleteCustomerDataResult(int var1);

    public void resetToFactorySettingsResult(int var1);

    public void setSortOrderResult(int var1);

    public void createBackupFileResult(String var1, boolean var2);

    public void importBackupFileResult(String var1, boolean var2);

    public void getListOfEntryIDsResult(long[] var1);

    public void getEntireEntriesOfListResult(ADBEntry[] var1);

    public void deleteAllOppResult(int var1);
}

