/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.swdl.app;

import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.atip.hmi.modelaccess.ListModelApp;
import de.audi.tghu.swdl.app.SWDLListHandler;
import de.audi.tghu.swdl.app.SelectionManager;
import de.audi.tghu.swdl.app.SwdlItem;
import de.audi.tghu.swdl.app.SwdlRelease;

public class SWDLReleaseListHandler
extends SWDLListHandler {
    private SelectionManager selectionManager = null;

    public SWDLReleaseListHandler(SelectionManager selectionManager, ListModelApp listModelApp) {
        super(listModelApp, listModelApp.getID(), 2);
        this.selectionManager = selectionManager;
    }

    final SelectionManager getSelectionlManager() {
        return this.selectionManager;
    }

    public ListCell[] getNewRow() {
        ListCell[] listCellArray = new ListCell[2];
        listCellArray[0] = new TextListCell("");
        listCellArray[1] = new IntegerListCell(-1, 99);
        return listCellArray;
    }

    public void updateList(String[] stringArray) {
        if (stringArray == null || stringArray.length == 0) {
            return;
        }
        this.logList("Release", stringArray);
        this.adjustListLength(stringArray.length);
        ListCell[] listCellArray = new ListCell[2];
        SwdlItem[] swdlItemArray = new SwdlRelease[stringArray.length];
        for (int i = 0; i < stringArray.length; ++i) {
            swdlItemArray[i] = new SwdlRelease(this.getSelectionlManager(), this.getBase(), i, stringArray[i]);
            this.getList().getRow(i, listCellArray);
            swdlItemArray[i].toListRow(listCellArray);
            this.getList().setRow(i, listCellArray);
        }
        this.setEntries(swdlItemArray);
    }
}

