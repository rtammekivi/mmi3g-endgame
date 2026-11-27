/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.addressbook.app.common;

import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.ListRow;
import de.audi.atip.hmi.model.LongListCell;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.tghu.addressbook.app.common.ADBUtils;
import de.audi.tghu.addressbook.app.common.UniqueListRow;
import org.dsi.ifc.addressbook.ADBDataSet;

public class AddressBookListRow
extends ListRow
implements UniqueListRow {
    private AddressBookListRow(int n, String string, long l, int n2, int n3, int n4) {
        super(new ListCell[]{new IntegerListCell(n), new TextListCell(string), new LongListCell(l), new IntegerListCell(n2), new IntegerListCell(n3), new IntegerListCell(n4)});
    }

    public AddressBookListRow(ADBDataSet aDBDataSet) {
        this(ADBUtils.getEntryTypeChoiceModelValue((int)aDBDataSet.entryType), aDBDataSet.getGeneralDescription(), aDBDataSet.getEntryID(), aDBDataSet.getEntryPosition(), aDBDataSet.phoneCount, aDBDataSet.navigable);
    }

    public long getAdbEntryUID() {
        return ((LongListCell)this.getCell(2)).getValue();
    }

    public int getEntryPositionInList() {
        return ((IntegerListCell)this.getCell(3)).getValue();
    }

    public int getPhoneNumberCount() {
        return ((IntegerListCell)this.getCell(4)).getValue();
    }

    public int getNavigable() {
        return ((IntegerListCell)this.getCell(5)).getValue();
    }

    public boolean equals(Object object) {
        try {
            return ((AddressBookListRow)object).getAdbEntryUID() == this.getAdbEntryUID();
        }
        catch (Exception exception) {
            return false;
        }
    }
}

