/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.addressbook.app.vcardexchange;

import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.ListRow;
import de.audi.atip.hmi.model.LongListCell;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.tghu.addressbook.app.common.ADBUtils;
import de.audi.tghu.addressbook.app.common.UniqueListRow;
import de.audi.tghu.addressbook.app.vcardexchange.SelectableListRow;
import org.dsi.ifc.addressbook.ADBDataSet;

public class ExportListRow
extends ListRow
implements SelectableListRow,
UniqueListRow {
    private ExportListRow(int n, String string, long l, boolean bl) {
        super(new ListCell[]{new IntegerListCell(n), new TextListCell(string), new IntegerListCell(bl ? 1 : 0), new LongListCell(l)});
    }

    public ExportListRow(ADBDataSet aDBDataSet, boolean bl) {
        this(ADBUtils.getEntryTypeChoiceModelValue((int)aDBDataSet.entryType), aDBDataSet.getGeneralDescription(), aDBDataSet.getEntryID(), bl);
    }

    public void toggleChecked() {
        ((IntegerListCell)this.getCell(2)).setValue(((IntegerListCell)this.getCell(2)).getValue() == 1 ? 0 : 1);
    }

    public void setChecked(boolean bl) {
        ((IntegerListCell)this.getCell(2)).setValue(bl ? 1 : 0);
    }

    public long getAdbEntryUID() {
        return ((LongListCell)this.getCell(3)).getValue();
    }

    public boolean equals(Object object) {
        try {
            return ((ExportListRow)object).getAdbEntryUID() == this.getAdbEntryUID();
        }
        catch (Exception exception) {
            return false;
        }
    }
}

