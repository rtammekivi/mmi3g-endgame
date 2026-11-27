/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.swdl.app;

import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.ListListener;
import de.audi.atip.hmi.modelaccess.ListModelApp;
import de.audi.tghu.swdl.app.SwdlApp;
import de.audi.tghu.swdl.app.SwdlItem;

public abstract class SWDLListHandler
implements ListListener {
    private ListModelApp list = null;
    private int listId = 0;
    private int nrCol = 0;
    private int linesPerEntry;
    private SwdlItem base = null;

    public SWDLListHandler(ListModelApp listModelApp, int n, int n2, int n3) {
        this.listId = n;
        this.setList(listModelApp);
        this.setNrCol(n2);
        this.setBase(null);
        this.setLinesPerEntry(n3);
    }

    public SWDLListHandler(ListModelApp listModelApp, int n, int n2) {
        this(listModelApp, n, n2, 1);
    }

    final int getListId() {
        return this.listId;
    }

    final SwdlItem getBase() {
        return this.base;
    }

    void setBase(SwdlItem swdlItem) {
        this.base = swdlItem;
    }

    final ListModelApp getList() {
        return this.list;
    }

    private void setList(ListModelApp listModelApp) {
        if (this.getList() != null) {
            this.getList().setListListener(null);
        }
        this.list = listModelApp;
        if (listModelApp != null) {
            this.getList().setListListener(this);
            this.getList().setMaxColumns(this.getNrCol());
        }
    }

    final void reset() {
        this.adjustListLength(0);
        this.getList().setMaxColumns(0);
        this.getList().setMaxColumns(this.getNrCol());
    }

    final int getNrCol() {
        return this.nrCol;
    }

    private void setNrCol(int n) {
        this.nrCol = n;
        if (this.getList() != null) {
            this.getList().setMaxColumns(n);
        }
    }

    final int getLinesPerEntry() {
        return this.linesPerEntry;
    }

    private void setLinesPerEntry(int n) {
        this.linesPerEntry = n;
    }

    SwdlItem[] getEntries() {
        SwdlItem swdlItem = this.getBase();
        if (swdlItem != null) {
            return swdlItem.getChildren();
        }
        return null;
    }

    SwdlItem getEntry(int n) {
        try {
            return this.getEntries()[n];
        }
        catch (NullPointerException nullPointerException) {
            return null;
        }
        catch (ArrayIndexOutOfBoundsException arrayIndexOutOfBoundsException) {
            return null;
        }
    }

    void setEntries(SwdlItem[] swdlItemArray) {
        SwdlItem swdlItem = this.getBase();
        if (swdlItem != null) {
            swdlItem.setChildren(swdlItemArray);
        }
    }

    public abstract ListCell[] getNewRow();

    public void itemFocused(int n, int n2, int n3) {
        if (this.getListId() != n) {
            SwdlApp.logDSI.log(100000, 0x110211, (long)n, (long)this.getListId());
        }
    }

    public void itemReleased(int n, int n2, int n3) {
        if (this.getListId() != n) {
            SwdlApp.logDSI.log(100000, 0x110212, (long)n, (long)this.getListId());
        }
    }

    public void itemSelected(int n, int n2, int n3) {
        if (this.getListId() == n) {
            SwdlItem swdlItem = this.getEntry(n2 / this.getLinesPerEntry());
            if (swdlItem != null) {
                swdlItem.select(n2 / this.getLinesPerEntry());
            }
            this.getList().fireEvent(0);
        } else {
            SwdlApp.logDSI.log(100000, 1114483, (long)n, (long)this.getListId());
        }
    }

    void logList(String string, String[] stringArray) {
        SwdlApp.logDSI.log(10000000, 0x110171, (Object)string);
        if (SwdlApp.logDSI.getCurrentLogThreshold() == 100000000) {
            for (int i = 0; i < stringArray.length; ++i) {
                SwdlApp.logDSI.log(100000000, 1114482, (Object)string, (Object)stringArray[i]);
            }
        }
    }

    void adjustListLength(final int n) {
        int i = this.getList().getLength();
        if (this.getList().getMaxRows() < n * this.getLinesPerEntry()) {
            this.getList().setMaxRows(n * this.getLinesPerEntry() + 1);
        }
        while (i < n * this.getLinesPerEntry()) {
            ++i;
            this.getList().addRow(this.getNewRow());
        }
        while (i > n * this.getLinesPerEntry()) {
            --i;
            this.getList().removeRow(i);
        }
    }

    public void updateList() {
        if (this.getBase() != null) {
            ListCell[] listCellArray = new ListCell[this.getNrCol()];
            SwdlItem[] swdlItemArray = this.getEntries();
            if (swdlItemArray != null) {
                for (int i = 0; i < swdlItemArray.length; ++i) {
                    for (int j = 0; j < this.linesPerEntry; ++j) {
                        this.getList().getRow(this.linesPerEntry * i + j, listCellArray);
                        swdlItemArray[i].toListRow(listCellArray, j);
                        this.getList().setRow(this.linesPerEntry * i + j, listCellArray);
                    }
                }
            }
        }
    }
}

