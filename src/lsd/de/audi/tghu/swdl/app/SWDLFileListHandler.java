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
import de.audi.tghu.swdl.app.SwdlFile;
import de.audi.tghu.swdl.app.SwdlItem;

public class SWDLFileListHandler
extends SWDLListHandler {
    private DeviceInfoManager deviceInfoManager = null;

    public SWDLFileListHandler(DeviceInfoManager deviceInfoManager, ListModelApp listModelApp) {
        super((ListModelApp)listModelApp, (int)listModelApp.getID(), (int)4, (int)2);
        this.deviceInfoManager = deviceInfoManager;
    }

    final DeviceInfoManager getDeviceInfoManager() {
        return this.deviceInfoManager;
    }

    public ListCell[] getNewRow() {
        ListCell[] listCellArray = new ListCell[this.getNrCol()];
        listCellArray[0] = new TextListCell((String)"");
        listCellArray[1] = this.getDeviceInfoManager().isAccessSelection() || this.getDeviceInfoManager().isPreCondition() ? (ListCell)new IntegerListCell((int)-1, (int)99) : (ListCell)new TextListCell((String)"");
        listCellArray[2] = new IntegerListCell((int)-1, (int)99);
        listCellArray[3] = new IntegerListCell((int)-1, (int)99);
        return listCellArray;
    }

    private SwdlFile getSwdlFile(final int n) {
        if (this.getBase() != null) {
            return (SwdlFile)this.getBase().getChild(n);
        }
        return null;
    }

    public void updateList(final String[] array) {
        if (this.getBase() != null) {
            this.logList("File", array);
            this.adjustListLength(array.length);
            final SwdlFile[] entries = new SwdlFile[array.length];
            for (int i = 0; i < array.length; ++i) {
                entries[i] = new SwdlFile(this.getDeviceInfoManager(), this.getBase(), i, array[i]);
            }
            this.setEntries(entries);
            this.updateList();
        }
    }

    public void setVersions(final long[] array) {
        for (int i = 0; i < array.length; ++i) {
            final SwdlFile swdlFile = this.getSwdlFile(i);
            if (swdlFile != null) {
                swdlFile.setVersion(array[i]);
            }
        }
        this.updateList();
    }

    public void setTargetVersions(final long[] array) {
        for (int i = 0; i < array.length; ++i) {
            final SwdlFile swdlFile = this.getSwdlFile(i);
            if (swdlFile != null) {
                swdlFile.setTargetVersion(array[i]);
            }
        }
        this.updateList();
    }

    public void setAdditionalInfo(final int[] array) {
        for (int i = 0; i < array.length; ++i) {
            final SwdlFile swdlFile = this.getSwdlFile(i);
            if (swdlFile != null) {
                swdlFile.setAdditionalInfo(array[i]);
            }
        }
        this.updateList();
    }
}

