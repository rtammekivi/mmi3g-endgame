/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.hmi.model;

import de.audi.atip.hmi.model.AbstractModelBank;
import de.audi.atip.hmi.model.BufferedFolderListModel;
import de.audi.atip.hmi.model.BufferedListModel;
import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.modelaccess.FolderListContentModelApp;
import de.audi.atip.log.LogChannel;
import java.util.Comparator;

public class BufferedFolderListContentModel
extends BufferedListModel
implements FolderListContentModelApp {
    public static final int INDEX_ROW_ID = 0;
    public static final int INDEX_FOLDER_ID = 1;
    public static final int INDEX_IS_FOLDER = 2;
    public static final int INDEX_LD_OPEN = 3;
    public static final int INDEX_LD_CLOSED = 4;
    private int indexRS = 5;
    private BufferedFolderListModel[] viewModels = new BufferedFolderListModel[4];
    private LogChannel lc = AbstractModelBank.getModelLogChannel();
    protected final Object mutex = this;

    public BufferedFolderListContentModel(int n) {
        super(n);
    }

    public BufferedFolderListContentModel(int n, int n2) {
        super(n, n2);
    }

    public void abortTransaction() throws IllegalStateException {
        super.abortTransaction();
    }

    public void addRow(ListCell listCell) {
        this.lc.log(100000, 1966118);
    }

    public void addRow(ListCell[] listCellArray) {
        super.addRow(listCellArray);
        if (this.isTransactionRunning()) {
            return;
        }
        for (int i = 0; i < this.viewModels.length; ++i) {
            if (this.viewModels[i] == null) continue;
            if (this.isFolder(listCellArray)) {
                if (this.viewModels[i].isOpen(this.getFolderId(listCellArray))) {
                    listCellArray[2] = new IntegerListCell(1);
                    listCellArray[this.indexRS] = listCellArray[3];
                } else {
                    listCellArray[2] = new IntegerListCell(2);
                    listCellArray[this.indexRS] = listCellArray[4];
                }
            } else if (!this.viewModels[i].isOpen(this.getFolderId(listCellArray)) || this.viewModels[i] == null) continue;
            this.viewModels[i].addRow(listCellArray);
        }
    }

    public void beginTransaction() throws IllegalStateException {
        super.beginTransaction();
    }

    public void endTransaction() throws IllegalStateException {
        super.endTransaction();
        for (int i = 0; i < this.viewModels.length; ++i) {
            if (this.viewModels[i] == null) {
                continue;
            }
            if (this.viewModels[i] == null) {
                continue;
            }
            this.viewModels[i].contentChanged();
        }
    }

    public void insertRow(int n, ListCell listCell) {
        this.lc.log(100000, 1966118);
    }

    public void insertRow(int n, ListCell[] listCellArray) {
        super.insertRow(n, listCellArray);
        if (this.isTransactionRunning()) {
            return;
        }
        for (int i = 0; i < this.viewModels.length; ++i) {
            if (this.viewModels[i] == null) continue;
            if (this.isFolder(listCellArray)) {
                this.setRecordSets(n, this.viewModels[i], true, listCellArray);
                this.viewModels[i].insertRow(n, listCellArray);
                continue;
            }
            if (this.viewModels[i] == null) {
                continue;
            }
            if (this.viewModels[i].isOpen(this.getFolderId(listCellArray))) {
                this.viewModels[i].insertRow(n, listCellArray);
            }
        }
    }

    public void insertRow(final ListCell[] array, final Comparator comparator) {
        super.insertRow(array, comparator);
        if (this.isTransactionRunning()) {
            return;
        }
        for (int i = 0; i < this.viewModels.length; ++i) {
            if (this.viewModels[i] == null) {
                continue;
            }
            if (this.viewModels[i] == null) {
                continue;
            }
            if (this.viewModels[i].isOpen(this.getFolderId(array))) {
                this.viewModels[i].insertRow(array, comparator);
            }
        }
    }

    public void removeRow(final int n) {
        super.removeRow(n);
        if (this.isTransactionRunning()) {
            return;
        }
        for (int i = 0; i < this.viewModels.length; ++i) {
            if (this.viewModels[i] == null) {
                continue;
            }
            if (this.viewModels[i] == null) {
                continue;
            }
            if (this.viewModels[i].isVisible(n)) {
                this.viewModels[i].removeRow(n);
            }
        }
    }

    public synchronized void setCell(int n, int n2, ListCell listCell) {
        super.setCell(n, n2, listCell);
        if (this.isTransactionRunning()) {
            return;
        }
        int n3 = this.getRowIdByIndex(n);
        for (int i = 0; i < this.viewModels.length; ++i) {
            if (this.viewModels[i] == null) {
                continue;
            }
            if (this.viewModels[i].isVisible(n3)) {
                n = this.viewModels[i].getIndexByRowId(n3);
                this.viewModels[i].setCell(n, n2, listCell);
            }
        }
    }

    public void setMaxColumns(int n) {
        super.setMaxColumns(n);
        for (int i = 0; i < this.viewModels.length; ++i) {
            if (this.viewModels[i] == null) continue;
            this.viewModels[i].setMaxColumns(n);
        }
    }

    public void setMaxRows(int n) {
        super.setMaxRows(n);
        for (int i = 0; i < this.viewModels.length; ++i) {
            if (this.viewModels[i] == null) continue;
            this.viewModels[i].setMaxRows(n);
        }
    }

    public void setRow(final int n, final ListCell[] array) {
        super.setRow(n, array);
        if (this.isTransactionRunning()) {
            return;
        }
        final int rowId = this.getRowId(array);
        final boolean folder = this.isFolder(array);
        for (int i = 0; i < this.viewModels.length; ++i) {
            if (this.viewModels[i] == null) {
                continue;
            }
            if (!this.viewModels[i].isVisible(rowId)) {
                continue;
            }
            this.setRecordSets(rowId, this.viewModels[i], folder, array);
            this.viewModels[i].setRow(rowId, array);
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void addHint(final int n) {
        super.addHint(n);
        if (this.isTransactionRunning()) {
            return;
        }
        synchronized (this.mutex) {
            for (int i = 0; i < this.viewModels.length; ++i) {
                if (this.viewModels[i] == null) {
                    continue;
                }
                this.viewModels[i].addHint(n);
            }
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void setSelected(final int selected) {
        super.setSelected(selected);
        if (this.isTransactionRunning()) {
            return;
        }
        synchronized (this.mutex) {
            final int indexToRowId = this.indexToRowId(selected);
            for (int i = 0; i < this.viewModels.length; ++i) {
                if (this.viewModels[i] == null) {
                    continue;
                }
                this.viewModels[i].setSelected(indexToRowId);
            }
        }
    }

    public void swapRows(int n, int n2) {
        this.lc.log(100000, 1966119);
    }

    void requestContent(BufferedFolderListModel bufferedFolderListModel) {
        bufferedFolderListModel.contentChanged();
    }

    synchronized int getFolderIdByIndex(int n) {
        if (n < 0) {
            return n;
        }
        return ((IntegerListCell)this.getCell(n, 1)).getValue();
    }

    void registerView(BufferedFolderListModel bufferedFolderListModel) {
        for (int i = 0; i < this.viewModels.length; ++i) {
            if (this.viewModels[i] == null) {
                this.viewModels[i] = bufferedFolderListModel;
                return;
            }
        }
        this.lc.log(10000, 1966120);
    }

    public int getRowIdByIndex(int n) {
        if (n >= this.getLength() || n < 0) {
            return -1;
        }
        return ((IntegerListCell)this.getCell(n, 0)).getValue();
    }

    private int getRowId(ListCell[] listCellArray) {
        return ((IntegerListCell)listCellArray[0]).getValue();
    }

    private int getFolderId(ListCell[] listCellArray) {
        return ((IntegerListCell)listCellArray[1]).getValue();
    }

    private int indexToRowId(int n) {
        return ((IntegerListCell)this.getCell(n, 0)).getValue();
    }

    private boolean isFolder(ListCell[] listCellArray) {
        int n = ((IntegerListCell)listCellArray[2]).getValue();
        if (n == 1) {
            return true;
        }
        return false;
    }

    public synchronized ListCell getCellByRowId(int n, int n2) {
        return this.getCell(this.rowIdToIndex(n), n2);
    }

    private int rowIdToIndex(int n) {
        int n2 = this.getLength();
        for (int i = 0; i < n2; ++i) {
            try {
                IntegerListCell integerListCell = (IntegerListCell)this.getCell(i, 0);
                if (n == integerListCell.getValue()) {
                    return i;
                }
            }
            catch (ClassCastException classCastException) {
                classCastException.printStackTrace();
                return -1;
            }
        }
        return -1;
    }

    private void setRecordSets(final int n, final BufferedFolderListModel bufferedFolderListModel, final boolean b, final ListCell[] array) {
        if (b) {
            if (bufferedFolderListModel.isOpen(this.getFolderId(array))) {
                array[this.indexRS] = this.getCell(n, 3);
            }
            else {
                array[this.indexRS] = this.getCell(n, 4);
            }
        }
        else {
            array[this.indexRS] = this.getCell(n, 3);
        }
    }

    public synchronized int getFolderIndex(int n) {
        int n2 = this.getLength();
        for (int i = 0; i < n2; ++i) {
            try {
                IntegerListCell integerListCell = (IntegerListCell)this.getCell(i, 1);
                if (n == integerListCell.getValue()) {
                    return i;
                }
            }
            catch (ClassCastException classCastException) {
                classCastException.printStackTrace();
                return -1;
            }
        }
        return -1;
    }

    public void setStatus(int n) {
        super.setStatus(n);
        if (this.isTransactionRunning()) {
            return;
        }
        for (int i = 0; i < this.viewModels.length; ++i) {
            if (this.viewModels[i] == null) continue;
            this.viewModels[i].setStatus(n);
        }
    }

    public synchronized void setRecordSetColumn(int n) {
        if (n > 4) {
            this.indexRS = n;
            for (int i = 0; i < this.viewModels.length; ++i) {
                if (this.viewModels[i] == null) continue;
                this.viewModels[i].setStatus(n);
            }
        } else {
            throw new IllegalArgumentException("Index for RecordSet column must be bigger than 4 !");
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void removeHint(final int n) {
        super.removeHint(n);
        if (this.isTransactionRunning()) {
            return;
        }
        synchronized (this.mutex) {
            for (int i = 0; i < this.viewModels.length; ++i) {
                if (this.viewModels[i] == null) {
                    continue;
                }
                this.viewModels[i].removeHint(n);
            }
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void resetHints() {
        super.resetHints();
        if (this.isTransactionRunning()) {
            return;
        }
        synchronized (this.mutex) {
            for (int i = 0; i < this.viewModels.length; ++i) {
                if (this.viewModels[i] == null) {
                    continue;
                }
                this.viewModels[i].resetHints();
            }
        }
    }
}

