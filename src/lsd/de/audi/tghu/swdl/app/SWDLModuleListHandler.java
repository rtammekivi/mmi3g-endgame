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
import de.audi.tghu.swdl.app.SwdlItem;
import de.audi.tghu.swdl.app.SwdlModule;

public class SWDLModuleListHandler
extends SWDLListHandler {
    private DeviceInfoManager deviceInfoManager = null;

    public SWDLModuleListHandler(DeviceInfoManager deviceInfoManager, ListModelApp listModelApp) {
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

    public void updateList(final String[] array, final int[] array2, final short[] array3) {
        this.logList("Module", array);
        this.adjustListLength(array.length);
        if (this.getBase() != null) {
            final ListCell[] array4 = new ListCell[3];
            final SwdlModule[] entries = new SwdlModule[array.length];
            for (int i = 0; i < array.length; ++i) {
                entries[i] = new SwdlModule(this.getDeviceInfoManager(), this.getBase(), i, array[i], array2[i], array3[i]);
                this.getList().getRow(i, array4);
                entries[i].toListRow(array4);
                this.getList().setRow(i, array4);
            }
            this.setEntries(entries);
        }
    }
}

