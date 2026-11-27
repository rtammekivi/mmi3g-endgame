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
import de.audi.tghu.swdl.app.SwdlItem;
import de.audi.tghu.swdl.app.SwdlMedium;

public class SWDLMediumListHandler
extends SWDLListHandler {
    private SelectionManager selectionManager = null;
    private boolean isSourceMediumList = true;

    public SWDLMediumListHandler(SelectionManager selectionManager, ListModelApp listModelApp, boolean bl) {
        super(listModelApp, listModelApp.getID(), 2);
        this.selectionManager = selectionManager;
        this.isSourceMediumList = bl;
    }

    final SelectionManager getSelectionManager() {
        return this.selectionManager;
    }

    public ListCell[] getNewRow() {
        ListCell[] listCellArray = new ListCell[2];
        listCellArray[0] = new TextListCell("");
        listCellArray[1] = new IntegerListCell(-1, 99);
        return listCellArray;
    }

    public void updateList(int[] nArray) {
        if (nArray == null || nArray.length == 0) {
            return;
        }
        SwdlApp.logDSI.log(10000000, 1114643);
        if (SwdlApp.logDSI.getCurrentLogThreshold() == 100000000) {
            for (int i = 0; i < nArray.length; ++i) {
                SwdlApp.logDSI.log(100000000, 1114644, (long)i, (long)nArray[i]);
            }
        }
        this.adjustListLength(nArray.length);
        ListCell[] listCellArray = new ListCell[2];
        SwdlItem[] swdlItemArray = new SwdlMedium[nArray.length];
        for (int i = 0; i < nArray.length; ++i) {
            swdlItemArray[i] = new SwdlMedium(this.getSelectionManager(), this.getBase(), nArray[i], this.isSourceMediumList);
            this.getList().getRow(i, listCellArray);
            swdlItemArray[i].toListRow(listCellArray);
            this.getList().setRow(i, listCellArray);
        }
        this.setEntries(swdlItemArray);
    }
}

