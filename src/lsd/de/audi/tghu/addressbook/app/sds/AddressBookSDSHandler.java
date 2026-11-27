/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.addressbook.app.sds;

import de.audi.atip.log.LogChannel;
import de.audi.atip.sds.SDSApplication;
import de.audi.atip.sds.SDSService;
import org.dsi.ifc.addressbook.ADBDataSet;
import org.dsi.ifc.addressbook.ADBEntry;

public interface AddressBookSDSHandler
extends SDSApplication {
    public void showADBPickList(ADBDataSet[] var1);

    public void sdsAlternativeRouteGetResult();

    public void sdsCreateVEResult(boolean var1);

    public void sdsEntryResult(ADBEntry var1, boolean var2);

    public void sdsTEFileResult();

    public void sdsVEListGetResult(boolean var1, long[] var2);

    public void sdsVEDeleteResult(boolean var1);

    public boolean isSDSActive();

    public boolean isSDSListLineSetActive();

    public void setSDSService(SDSService var1);

    public void unsetSDSService();

    public void setLogChannel(LogChannel var1);

    public void adbChanged();

    public void veDelete(long var1);

    public void veReadout(long var1, long var3);

    public void itemSelected(int var1, int var2, int var3);
}

