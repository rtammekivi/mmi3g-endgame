/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.settings.app.bluetooth;

import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.ListRow;

public class ProfileRow
extends ListRow {
    public ProfileRow(int n, int n2, int n3, int n4) {
        super(new ListCell[]{new IntegerListCell(n), new IntegerListCell(n2), new IntegerListCell(n3), new IntegerListCell(n4), new IntegerListCell(1)});
    }

    public ProfileRow() {
        super(new ListCell[5]);
    }

    public boolean isEnabled() {
        IntegerListCell integerListCell = (IntegerListCell)this.getCell(4);
        if (integerListCell.getValue() == 1) {
            return true;
        }
        return false;
    }

    public int getProfile() {
        IntegerListCell integerListCell = (IntegerListCell)this.getCell(3);
        return integerListCell.getValue();
    }

    public int getConnectionState() {
        IntegerListCell integerListCell = (IntegerListCell)this.getCell(2);
        return integerListCell.getValue();
    }

    public void setEnabled(boolean bl) {
        IntegerListCell integerListCell = (IntegerListCell)this.getCell(4);
        if (bl) {
            integerListCell.setValue(1);
        } else {
            integerListCell.setValue(0);
        }
    }

    public boolean equals(Object object) {
        try {
            ProfileRow profileRow = (ProfileRow)object;
            int n = this.getProfile();
            int n2 = profileRow.getProfile();
            return n == n2;
        }
        catch (Exception exception) {
            return false;
        }
    }
}

