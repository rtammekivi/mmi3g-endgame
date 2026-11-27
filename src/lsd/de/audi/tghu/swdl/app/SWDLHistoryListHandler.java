/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.swdl.app;

import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.atip.hmi.modelaccess.ListModelApp;
import de.audi.tghu.swdl.app.LoggingManager;
import de.audi.tghu.swdl.app.SWDLListHandler;
import de.audi.tghu.swdl.app.SwdlHistory;
import de.audi.tghu.swdl.app.SwdlItem;

public class SWDLHistoryListHandler
extends SWDLListHandler {
    private LoggingManager loggingManager = null;

    public SWDLHistoryListHandler(LoggingManager loggingManager, ListModelApp listModelApp) {
        super(listModelApp, listModelApp.getID(), 4, 2);
        this.loggingManager = loggingManager;
    }

    final LoggingManager getLoggingManager() {
        return this.loggingManager;
    }

    public ListCell[] getNewRow() {
        ListCell[] listCellArray = new ListCell[this.getNrCol()];
        listCellArray[0] = new TextListCell("");
        listCellArray[1] = new TextListCell("");
        listCellArray[2] = new IntegerListCell(-1, 99);
        listCellArray[3] = new IntegerListCell(-1, 99);
        return listCellArray;
    }

    public void updateList(String[] stringArray, int[] nArray) {
        this.logList("History", stringArray);
        this.adjustListLength(stringArray.length);
        if (this.getBase() != null) {
            SwdlItem[] swdlItemArray = new SwdlHistory[stringArray.length];
            for (int i = 0; i < stringArray.length; ++i) {
                String string = stringArray[i];
                if (string == null || string.length() == 0) {
                    swdlItemArray[i] = new SwdlHistory(this.getLoggingManager(), this.getBase(), i, "?", "?", nArray[i]);
                    continue;
                }
                if (string.length() > 17) {
                    String string2 = stringArray[i].substring(17);
                    String string3 = stringArray[i].substring(0, 16);
                    swdlItemArray[i] = new SwdlHistory(this.getLoggingManager(), this.getBase(), i, string2, string3, nArray[i]);
                    continue;
                }
                swdlItemArray[i] = new SwdlHistory(this.getLoggingManager(), this.getBase(), i, string, "?", nArray[i]);
            }
            this.setEntries(swdlItemArray);
            this.updateList();
        }
    }
}

