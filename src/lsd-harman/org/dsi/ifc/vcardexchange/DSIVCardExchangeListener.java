/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.vcardexchange;

import org.dsi.ifc.addressbook.ADBDataSet;
import org.dsi.ifc.base.DSIListener;

public interface DSIVCardExchangeListener
extends DSIListener {
    public void updateSdCardLeftInserted(int var1, int var2);

    public void updateSdCardRightInserted(int var1, int var2);

    public void updateUsbStickInserted(int var1, int var2);

    public void updateScanProgress(long var1, int var3);

    public void updateImportProgress(long var1, int var3);

    public void updateObjectPushInProgress(boolean var1, int var2);

    public void updateExportProgress(long var1, int var3);

    public void updateViewSize(int var1, int var2);

    public void viewResult(int var1, ADBDataSet[] var2);

    public void invalidData(int var1);

    public void spellerResult(int var1, ADBDataSet[] var2, long var3, String var5, String var6, boolean var7);

    public void importVCardResult(int var1, long var2, long var4, int var6);

    public void exportVCardResult(int var1, long var2, long var4, int var6);

    public void setSortOrderResult(int var1);
}

