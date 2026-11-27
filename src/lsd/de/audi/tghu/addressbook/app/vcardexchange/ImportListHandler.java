/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.addressbook.app.vcardexchange;

import de.audi.atip.hmi.model.ListRow;
import de.audi.atip.hmi.modelaccess.SlidingListModelApp;
import de.audi.atip.log.LogChannel;
import de.audi.tghu.addressbook.app.AddressBookModelBank;
import de.audi.tghu.addressbook.app.common.ADBListDSIGateway;
import de.audi.tghu.addressbook.app.vcardexchange.ImportListRow;
import de.audi.tghu.addressbook.app.vcardexchange.SelectableListHandler;
import org.dsi.ifc.addressbook.ADBDataSet;

public class ImportListHandler
extends SelectableListHandler {
    public ImportListHandler(SlidingListModelApp slidingListModelApp, ADBListDSIGateway aDBListDSIGateway, LogChannel logChannel, AddressBookModelBank addressBookModelBank) {
        super(slidingListModelApp, aDBListDSIGateway, logChannel, addressBookModelBank);
    }

    protected ListRow createListRow(ADBDataSet aDBDataSet) {
        return new ImportListRow(aDBDataSet, this.listModePositive == this.selectedEntries.contains(new Long(aDBDataSet.entryID)));
    }
}

