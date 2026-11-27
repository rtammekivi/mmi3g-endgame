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
import de.audi.tghu.swdl.app.SwdlApp;

public class SWDLIncompDevListHandler
extends SWDLListHandler {
    private SelectionManager selectionManager = null;

    public SWDLIncompDevListHandler(SelectionManager selectionManager, ListModelApp listModelApp) {
        super(listModelApp, listModelApp.getID(), 3);
        this.selectionManager = selectionManager;
    }

    final SelectionManager getProgressManager() {
        return this.selectionManager;
    }

    public ListCell[] getNewRow() {
        ListCell[] listCellArray = new ListCell[3];
        listCellArray[0] = new TextListCell("");
        listCellArray[1] = new TextListCell("");
        listCellArray[2] = new IntegerListCell(-1, 99);
        return listCellArray;
    }

    public void updateList(String[] stringArray, String[] stringArray2) {
        if (stringArray == null || stringArray2 == null || stringArray.length == 0) {
            return;
        }
        SwdlApp.logDSI.log(10000000, 0x1101FF);
        if (SwdlApp.logDSI.getCurrentLogThreshold() == 100000000) {
            for (int i = 0; i < stringArray.length; ++i) {
                SwdlApp.logDSI.log(100000000, 0x110200, (Object)stringArray[i], (Object)stringArray2[i]);
            }
        }
        this.adjustListLength(stringArray.length);
        ListCell[] listCellArray = new ListCell[3];
        for (int i = 0; i < stringArray.length; ++i) {
            this.getList().getRow(i, listCellArray);
            ((TextListCell)listCellArray[0]).setText(stringArray[i]);
            ((TextListCell)listCellArray[1]).setText(stringArray2[i]);
            ((IntegerListCell)listCellArray[2]).setValue(i);
            this.getList().setRow(i, listCellArray);
        }
    }
}

