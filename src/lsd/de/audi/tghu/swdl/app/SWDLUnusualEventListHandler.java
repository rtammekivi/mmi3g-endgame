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
import de.audi.tghu.swdl.app.SwdlItem;
import de.audi.tghu.swdl.app.SwdlUnusualEvent;

public class SWDLUnusualEventListHandler
extends SWDLListHandler {
    private LoggingManager loggingManager = null;

    public SWDLUnusualEventListHandler(LoggingManager loggingManager, ListModelApp listModelApp) {
        super(listModelApp, listModelApp.getID(), 3);
        this.loggingManager = loggingManager;
    }

    final LoggingManager getLoggingManager() {
        return this.loggingManager;
    }

    public ListCell[] getNewRow() {
        ListCell[] listCellArray = new ListCell[3];
        listCellArray[0] = new TextListCell("");
        listCellArray[1] = new TextListCell("");
        listCellArray[2] = new IntegerListCell(-1, 99);
        return listCellArray;
    }

    public void updateList(String[] stringArray, String[] stringArray2) {
        this.logList("UnusualEvent", stringArray);
        this.adjustListLength(stringArray.length);
        if (this.getBase() != null) {
            SwdlItem[] swdlItemArray = new SwdlUnusualEvent[stringArray.length];
            for (int i = 0; i < stringArray.length; ++i) {
                swdlItemArray[i] = new SwdlUnusualEvent(this.getLoggingManager(), this.getBase(), i, stringArray[i], stringArray2[i]);
            }
            this.setEntries(swdlItemArray);
            this.updateList();
        }
    }
}

