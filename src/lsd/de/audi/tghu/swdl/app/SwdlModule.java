/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.swdl.app;

import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.tghu.swdl.app.DeviceInfoManager;
import de.audi.tghu.swdl.app.SwdlItem;
import de.audi.tghu.swdl.app.Utilities;

public class SwdlModule
extends SwdlItem {
    boolean isDataModule;
    boolean isNoExclusiveBoloUpdate;
    private DeviceInfoManager deviceInfoManager;
    int additionalInfo;
    short hwIndex;

    public SwdlModule(DeviceInfoManager deviceInfoManager, SwdlItem swdlItem, int n, String string, int n2, short s) {
        super(swdlItem, n, string);
        this.deviceInfoManager = deviceInfoManager;
        this.additionalInfo = n2;
        this.isDataModule = false;
        this.setIsNoExclusiveBoloUpdate(false);
        this.hwIndex = s;
    }

    DeviceInfoManager getDeviceInfoManager() {
        return this.deviceInfoManager;
    }

    public void select(int n) {
        this.getDeviceInfoManager().doSelectModule(n);
    }

    public void setIsDataModule(boolean bl) {
        this.isDataModule = bl;
    }

    public void setIsNoExclusiveBoloUpdate(boolean bl) {
        this.isNoExclusiveBoloUpdate = bl;
    }

    public ListCell[] toListRow(ListCell[] listCellArray) {
        ((TextListCell)listCellArray[0]).setText(this.getName() + " (" + this.hwIndex + ")");
        ((TextListCell)listCellArray[1]).setText(Utilities.additionalInfo2String(this.additionalInfo, this.getDeviceInfoManager()));
        ((IntegerListCell)listCellArray[listCellArray.length - 1]).setValue(this.getId());
        return listCellArray;
    }

    public String toString() {
        return "SwdlModule( " + this.getId() + ", " + this.getName() + " )";
    }
}

