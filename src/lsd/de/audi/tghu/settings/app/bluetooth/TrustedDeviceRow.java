/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.settings.app.bluetooth;

import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.ListRow;
import de.audi.atip.hmi.model.TextListCell;

public class TrustedDeviceRow
extends ListRow {
    public TrustedDeviceRow() {
        super(new ListCell[6]);
    }

    public TrustedDeviceRow(int n, String string, int n2, int n3, String string2) {
        super(new ListCell[]{new IntegerListCell(n), new TextListCell(string), new IntegerListCell(n2), new IntegerListCell(n3), new TextListCell(string2), new IntegerListCell(1, 1)});
    }

    public String getDeviceAddress() {
        TextListCell textListCell = (TextListCell)this.getCell(4);
        return textListCell.getText();
    }

    public String getDeviceName() {
        TextListCell textListCell = (TextListCell)this.getCell(1);
        String string = textListCell.getText();
        if (string == null || string.equals("")) {
            return this.getDeviceAddress();
        }
        return string;
    }

    public boolean isEnabled() {
        IntegerListCell integerListCell = (IntegerListCell)this.getCell(5);
        if (integerListCell.getValue() == 1) {
            return true;
        }
        return false;
    }

    public void setEnabled(boolean bl) {
        IntegerListCell integerListCell = (IntegerListCell)this.getCell(5);
        if (bl) {
            integerListCell.setValue(1);
        } else {
            integerListCell.setValue(0);
        }
    }

    public void setConnected(int n) {
        IntegerListCell integerListCell = (IntegerListCell)this.getCell(2);
        integerListCell.setValue(n);
    }

    public boolean equals(Object object) {
        try {
            TrustedDeviceRow trustedDeviceRow = (TrustedDeviceRow)object;
            String string = this.getDeviceAddress();
            String string2 = trustedDeviceRow.getDeviceAddress();
            return string.equals(string2);
        }
        catch (Exception exception) {
            return false;
        }
    }
}

