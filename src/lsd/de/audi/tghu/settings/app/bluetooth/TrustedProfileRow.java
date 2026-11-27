/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.settings.app.bluetooth;

import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.ListRow;
import de.audi.tghu.settings.app.bluetooth.BluetoothHelper;

public class TrustedProfileRow
extends ListRow {
    public TrustedProfileRow(int n, int n2, int n3, int n4) {
        super(new ListCell[]{new IntegerListCell(n), new IntegerListCell(n2), new IntegerListCell(n3), new IntegerListCell(BluetoothHelper.getIconForProfile(n4)), new IntegerListCell(1), new IntegerListCell(n4)});
    }

    public TrustedProfileRow() {
        super(new ListCell[6]);
    }

    public boolean isEnabled() {
        IntegerListCell integerListCell = (IntegerListCell)this.getCell(4);
        if (integerListCell.getValue() == 1) {
            return true;
        }
        return false;
    }

    public void setEnabled(boolean bl) {
        IntegerListCell integerListCell = (IntegerListCell)this.getCell(4);
        if (bl) {
            integerListCell.setValue(1);
        } else {
            integerListCell.setValue(0);
        }
    }

    public int getProfile() {
        IntegerListCell integerListCell = (IntegerListCell)this.getCell(5);
        return integerListCell.getValue();
    }

    public int getConnectionState() {
        IntegerListCell integerListCell = (IntegerListCell)this.getCell(2);
        return integerListCell.getValue();
    }

    public void setConnectionState(int n) {
        IntegerListCell integerListCell = (IntegerListCell)this.getCell(2);
        integerListCell.setValue(n);
    }

    public int getConnectedDisconnected() {
        IntegerListCell integerListCell = (IntegerListCell)this.getCell(1);
        return integerListCell.getValue();
    }

    public void setConnectedDisconnected(int n) {
        IntegerListCell integerListCell = (IntegerListCell)this.getCell(1);
        integerListCell.setValue(n);
    }

    public boolean equals(Object object) {
        try {
            TrustedProfileRow trustedProfileRow = (TrustedProfileRow)object;
            int n = this.getProfile();
            int n2 = trustedProfileRow.getProfile();
            return n == n2;
        }
        catch (Exception exception) {
            return false;
        }
    }
}

