/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.swdl.app;

import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.tghu.swdl.app.LoggingManager;
import de.audi.tghu.swdl.app.SwdlItem;

public class SwdlUnusualEvent
extends SwdlItem {
    private LoggingManager loggingManager;
    String unusualEvent;

    public SwdlUnusualEvent(LoggingManager loggingManager, SwdlItem swdlItem, int n, String string, String string2) {
        super(swdlItem, n, string);
        this.loggingManager = loggingManager;
        this.unusualEvent = string2;
    }

    LoggingManager getLoggingManager() {
        return this.loggingManager;
    }

    public ListCell[] toListRow(ListCell[] listCellArray, int n) {
        super.toListRow(listCellArray, n);
        ((TextListCell)listCellArray[1]).setText(this.unusualEvent);
        return listCellArray;
    }

    public void select(int n) {
        this.getLoggingManager().selectUnusualEvent(n);
    }

    public String toString() {
        return "SwdlUnusualEvent( " + this.getId() + ", " + this.getName() + " )";
    }
}

