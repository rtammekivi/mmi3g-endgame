/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.settings.app.bluetooth;

import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.ListRow;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.tghu.settings.app.bluetooth.IntegerArrayListCell;
import org.dsi.ifc.bluetooth.DiscoveredDevice;

public class DiscoveredDeviceRow
extends ListRow {
    public DiscoveredDeviceRow() {
        super(new ListCell[5]);
    }

    public DiscoveredDeviceRow(DiscoveredDevice discoveredDevice, int n) {
        super(new ListCell[]{new TextListCell(DiscoveredDeviceRow.getDeviceName(discoveredDevice)), new IntegerListCell(n, 1), new TextListCell(discoveredDevice.deviceAddress), new IntegerArrayListCell(discoveredDevice.ServiceList), new IntegerListCell(1, 1)});
    }

    private static String getDeviceName(DiscoveredDevice discoveredDevice) {
        if (discoveredDevice.deviceName == null || discoveredDevice.deviceName.equals("")) {
            return discoveredDevice.deviceAddress;
        }
        return discoveredDevice.deviceName;
    }

    public String getDeviceAddress() {
        TextListCell textListCell = (TextListCell)this.getCell(2);
        return textListCell.getText();
    }

    public String getDeviceName() {
        TextListCell textListCell = (TextListCell)this.getCell(0);
        String string = textListCell.getText();
        if (string == null || string.equals("")) {
            return this.getDeviceAddress();
        }
        return string;
    }

    public int[] getServiceList() {
        IntegerArrayListCell integerArrayListCell = (IntegerArrayListCell)this.getCell(3);
        return integerArrayListCell.getIntArray();
    }

    public void setServiceList(int[] nArray) {
        IntegerArrayListCell integerArrayListCell = (IntegerArrayListCell)this.getCell(3);
        integerArrayListCell.setIntArray(nArray);
    }

    public void setArrowId(int n) {
        IntegerListCell integerListCell = (IntegerListCell)this.getCell(1);
        integerListCell.setValue(n);
    }

    public void setEnabled(boolean bl) {
        IntegerListCell integerListCell = (IntegerListCell)this.getCell(4);
        if (bl) {
            integerListCell.setValue(1);
        } else {
            integerListCell.setValue(0);
        }
    }

    public boolean isEnabled() {
        IntegerListCell integerListCell = (IntegerListCell)this.getCell(4);
        if (integerListCell.getValue() == 1) {
            return true;
        }
        return false;
    }

    public boolean equals(Object object) {
        try {
            DiscoveredDeviceRow discoveredDeviceRow = (DiscoveredDeviceRow)object;
            String string = ((TextListCell)this.getCell(2)).getText();
            String string2 = ((TextListCell)discoveredDeviceRow.getCell(2)).getText();
            return string.equals(string2);
        }
        catch (Exception exception) {
            return false;
        }
    }
}

