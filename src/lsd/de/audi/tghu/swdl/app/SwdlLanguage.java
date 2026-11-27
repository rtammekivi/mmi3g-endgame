/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.swdl.app;

import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.tghu.swdl.app.DeviceInfoManager;
import de.audi.tghu.swdl.app.SwdlDevice;
import de.audi.tghu.swdl.app.SwdlItem;

public class SwdlLanguage
extends SwdlItem {
    private static final int CHECKED = 1;
    private static final int UNCHECKED = 0;
    private DeviceInfoManager deviceInfoManager;

    public SwdlLanguage(DeviceInfoManager deviceInfoManager, SwdlItem swdlItem, int n, String string) {
        super(swdlItem, n, string);
        this.deviceInfoManager = deviceInfoManager;
    }

    int getSelectedId() {
        return ((SwdlDevice)this.getParent()).getSelectedLanguageId();
    }

    DeviceInfoManager getDeviceInfoManager() {
        return this.deviceInfoManager;
    }

    public void select(int n) {
        this.getDeviceInfoManager().doSelectLanguage(n);
    }

    public ListCell[] toListRow(ListCell[] listCellArray, int n) {
        super.toListRow(listCellArray, n);
        ((IntegerListCell)listCellArray[1]).setValue(this.getSelectedId() == this.getId() ? 1 : 0);
        return listCellArray;
    }

    public String toString() {
        return "SwdlLanguage( " + this.getId() + ", " + this.getName() + " )";
    }
}

