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
import de.audi.tghu.swdl.app.SwdlLanguage;

public class SWDLLanguageListHandler
extends SWDLListHandler {
    private DeviceInfoManager deviceInfoManager = null;

    public SWDLLanguageListHandler(DeviceInfoManager deviceInfoManager, ListModelApp listModelApp) {
        super(listModelApp, listModelApp.getID(), 3);
        this.deviceInfoManager = deviceInfoManager;
    }

    final DeviceInfoManager getDeviceInoflManager() {
        return this.deviceInfoManager;
    }

    public ListCell[] getNewRow() {
        ListCell[] listCellArray = new ListCell[this.getNrCol()];
        listCellArray[0] = new TextListCell("");
        listCellArray[1] = new IntegerListCell(-1, 99);
        listCellArray[2] = new IntegerListCell(-1, 99);
        return listCellArray;
    }

    SwdlItem[] getEntries() {
        SwdlDevice swdlDevice = (SwdlDevice)this.getBase();
        if (swdlDevice != null) {
            return swdlDevice.getLanguages();
        }
        return null;
    }

    void setEntries(SwdlItem[] swdlItemArray) {
        SwdlDevice swdlDevice = (SwdlDevice)this.getBase();
        if (swdlDevice != null) {
            swdlDevice.setLanguages((SwdlLanguage[])(Object)swdlItemArray);
        }
    }

    public void updateList(String[] stringArray) {
        this.logList("Language", stringArray);
        this.adjustListLength(stringArray.length);
        if (this.getBase() != null) {
            SwdlItem[] swdlItemArray = new SwdlLanguage[stringArray.length];
            for (int i = 0; i < stringArray.length; ++i) {
                swdlItemArray[i] = new SwdlLanguage(this.getDeviceInoflManager(), this.getBase(), i, stringArray[i]);
            }
            this.setEntries(swdlItemArray);
            this.updateList();
        }
    }
}

