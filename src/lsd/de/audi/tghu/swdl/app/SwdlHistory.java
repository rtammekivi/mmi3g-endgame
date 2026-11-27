/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.swdl.app;

import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.tghu.swdl.app.LoggingManager;
import de.audi.tghu.swdl.app.SwdlItem;
import de.audi.tghu.swdl.app.Utilities;

public class SwdlHistory
extends SwdlItem {
    String date;
    int summary;
    int subUpdates;
    private LoggingManager loggingManager;

    public SwdlHistory(LoggingManager loggingManager, SwdlItem swdlItem, int n, String string, String string2, int n2) {
        super(swdlItem, n, string);
        this.loggingManager = loggingManager;
        this.setDate(string2);
        this.setSummary(n2);
        this.setSubUpdates(0);
    }

    LoggingManager getLoggingManager() {
        return this.loggingManager;
    }

    public int getSummary() {
        return this.summary;
    }

    public void setSummary(int n) {
        this.summary = n;
    }

    public int getSubUpdates() {
        return this.subUpdates;
    }

    public void setSubUpdates(int n) {
        this.subUpdates = n;
    }

    public String getDate() {
        return this.date;
    }

    public void setDate(String string) {
        this.date = string;
    }

    public void select(int n) {
        this.getLoggingManager().selectHistory(n);
    }

    public ListCell[] toListRow(ListCell[] listCellArray, int n) {
        switch (n) {
            case 0: {
                ((TextListCell)listCellArray[0]).setText(this.getDate());
                ((TextListCell)listCellArray[1]).setText(Utilities.getSummaryAmountAsText(this.getSummary()));
                ((IntegerListCell)listCellArray[2]).setValue(this.getId());
                ((IntegerListCell)listCellArray[3]).setValue(3);
                break;
            }
            case 1: {
                ((TextListCell)listCellArray[0]).setText(this.getName());
                ((IntegerListCell)listCellArray[2]).setValue(this.getId());
                ((IntegerListCell)listCellArray[3]).setValue(1);
                break;
            }
            default:
        }
        return listCellArray;
    }

    public String toString() {
        return "SwdlHistory " + this.getId() + ", " + this.getName() + " )";
    }
}

