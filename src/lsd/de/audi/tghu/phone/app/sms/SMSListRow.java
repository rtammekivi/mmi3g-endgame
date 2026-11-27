/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.phone.app.sms;

import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.ListRow;
import de.audi.atip.hmi.model.LongListCell;
import de.audi.atip.hmi.model.TextListCell;

public class SMSListRow
extends ListRow {
    private static final int NORMAL_SMS = 0;
    private static final int STATUS_REPORT_SMS = 1;

    public SMSListRow() {
        super(new ListCell[7]);
    }

    public SMSListRow(int n, String string, long l, int n2, short s, String string2) {
        super(new ListCell[]{new IntegerListCell(n), new TextListCell(string), new IntegerListCell(SMSListRow.getListLineDescription(n2)), new LongListCell(l), new IntegerListCell(n2), new IntegerListCell(s), new TextListCell(string2)});
    }

    private static int getListLineDescription(int n) {
        if (n == 5) {
            return 1;
        }
        return 0;
    }

    public int getIcon() {
        return ((IntegerListCell)this.getCell(0)).getValue();
    }

    public String getName() {
        return ((TextListCell)this.getCell(1)).getText();
    }

    public long getID() {
        return ((LongListCell)this.getCell(3)).getValue();
    }

    public int getType() {
        return ((IntegerListCell)this.getCell(4)).getValue();
    }

    public int getReference() {
        return ((IntegerListCell)this.getCell(5)).getValue();
    }

    public String getNumber() {
        return ((TextListCell)this.getCell(6)).getText();
    }

    public boolean equals(Object object) {
        try {
            SMSListRow sMSListRow = (SMSListRow)object;
            return this.getName().equals(sMSListRow.getName()) && this.getNumber().equals(sMSListRow.getNumber());
        }
        catch (Exception exception) {
            exception.printStackTrace();
            return false;
        }
    }

    public String toString() {
        return "icon: " + this.getIcon() + "; name: " + this.getName() + "; ID " + this.getID() + "; type: " + this.getType() + "; reference: " + this.getReference() + "; number: " + this.getNumber();
    }
}

