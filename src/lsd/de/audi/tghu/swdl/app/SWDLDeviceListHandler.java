/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.swdl.app;

import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.atip.hmi.modelaccess.ListModelApp;
import de.audi.tghu.swdl.app.DeviceInfoManager;
import de.audi.tghu.swdl.app.SWDLListHandler;
import de.audi.tghu.swdl.app.SwdlDevice;
import de.audi.tghu.swdl.app.SwdlItem;

public class SWDLDeviceListHandler
extends SWDLListHandler {
    private DeviceInfoManager deviceInfoManager = null;

    public SWDLDeviceListHandler(DeviceInfoManager deviceInfoManager, ListModelApp listModelApp) {
        super(listModelApp, listModelApp.getID(), 3);
        this.deviceInfoManager = deviceInfoManager;
    }

    final DeviceInfoManager getDeviceInfoManager() {
        return this.deviceInfoManager;
    }

    public ListCell[] getNewRow() {
        ListCell[] listCellArray = new ListCell[3];
        listCellArray[0] = new TextListCell("");
        listCellArray[1] = new TextListCell("");
        listCellArray[2] = new IntegerListCell(-1, 99);
        return listCellArray;
    }

    public void updateList(final String[] array, final int[] array2) {
        this.logList("Device", array);
        this.adjustListLength(array.length);
        final ListCell[] array3 = new ListCell[3];
        final SwdlDevice[] entries = new SwdlDevice[array.length];
        for (int i = 0; i < array.length; ++i) {
            entries[i] = new SwdlDevice(this.getDeviceInfoManager(), this.getBase(), i, array[i], array2[i]);
            this.getList().getRow(i, array3);
            entries[i].toListRow(array3);
            this.getList().setRow(i, array3);
        }
        this.setEntries(entries);
    }
}

