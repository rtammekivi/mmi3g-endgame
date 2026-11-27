/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.addressbook.app.vcardexchange;

import de.audi.atip.hmi.model.ListRow;
import de.audi.atip.hmi.modelaccess.SlidingListModelApp;
import de.audi.atip.log.LogChannel;
import de.audi.tghu.addressbook.app.AddressBookModelBank;
import de.audi.tghu.addressbook.app.common.ADBListDSIGateway;
import de.audi.tghu.addressbook.app.vcardexchange.ExportListRow;
import de.audi.tghu.addressbook.app.vcardexchange.SelectableListHandler;
import org.dsi.ifc.addressbook.ADBDataSet;

public class ExportListHandler
extends SelectableListHandler {
    public ExportListHandler(SlidingListModelApp slidingListModelApp, ADBListDSIGateway aDBListDSIGateway, LogChannel logChannel, AddressBookModelBank addressBookModelBank) {
        super(slidingListModelApp, aDBListDSIGateway, logChannel, addressBookModelBank);
        slidingListModelApp.setMaxColumns(4);
    }

    protected ListRow createListRow(ADBDataSet aDBDataSet) {
        return new ExportListRow(aDBDataSet, this.listModePositive == this.selectedEntries.contains(new Long(aDBDataSet.entryID)));
    }
}

