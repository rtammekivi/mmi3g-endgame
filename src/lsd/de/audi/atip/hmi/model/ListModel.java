/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.hmi.model;

import de.audi.atip.hmi.model.AbstractModel;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.ListListener;
import de.audi.atip.hmi.modelaccess.ListModelApp;
import de.audi.atip.hmi.modelaccess.ListModelGUI;
import java.util.ArrayList;
import java.util.Comparator;

public class ListModel
extends AbstractModel
implements ListModelApp,
ListModelGUI {
    private ArrayList[] stripe;
    private Class[] type;
    private int length;
    private int maxRows;
    private int overallCols;
    private int selected = -1;
    private ListListener listListener = AbstractModel.DUMMY_LISTENER;
    private ListCell[] fullRowCells1;
    private ListCell[] fullRowCells2;
    private final ListCell[] singleRowCells = new ListCell[1];

    public ListModel(int n) {
        super(n, 0);
        this.init();
    }

    public ListModel(int n, int n2) {
        super(n, n2);
        this.init();
    }

    private void init() {
        this.setMaxColumns(1);
        this.setMaxRows(10);
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public String dumpContent() {
        final StringBuffer sb = new StringBuffer(1000);
        sb.append(super.dumpContent());
        synchronized (super.mutex) {
            sb.append("\nlength: ");
            sb.append(this.length);
            sb.append("\nmaxRows: ");
            sb.append(this.maxRows);
            sb.append("\noverallCols: ");
            sb.append(this.overallCols);
            sb.append("\nselected: ");
            sb.append(this.selected);
            sb.append("\nListListener: ");
            sb.append(this.listListener);
            for (int i = 0; i < this.length; ++i) {
                sb.append("\n[");
                sb.append(i);
                sb.append("]: ");
                for (int j = 0; j < this.overallCols; ++j) {
                    final ListCell cell = this.getCell(i, j);
                    sb.append(" [");
                    sb.append(cell);
                    sb.append("]");
                }
            }
        }
        return sb.toString();
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    protected void copy(AbstractModel abstractModel) {
        try {
            synchronized (this.mutex) {
                ListModel listModel = (ListModel)abstractModel;
                this.selected = listModel.selected;
                this.stripe = (ArrayList[])(Object)listModel.stripe.clone();
                for (int i = 0; i < listModel.stripe.length; ++i) {
                    this.stripe[i] = (ArrayList)listModel.stripe[i].clone();
                }
                this.type = (Class[])(Object)listModel.type.clone();
                this.overallCols = listModel.overallCols;
                this.maxRows = listModel.maxRows;
                this.length = listModel.length;
                this.listListener = listModel.listListener;
                this.fullRowCells1 = (ListCell[])(Object)listModel.fullRowCells1.clone();
                this.fullRowCells2 = (ListCell[])(Object)listModel.fullRowCells2.clone();
                this.setChangeState(listModel.getChangeState());
            }
        }
        catch (Exception exception) {
            AbstractModel.LC.log(10000, 1966121, (Object)abstractModel, (long)this.id, (Throwable)exception);
        }
    }

    public int getModelType() {
        return 4;
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public boolean isEmpty() {
        synchronized (this.mutex) {
            return this.length == 0;
        }
    }

    public Class getColumnType(int n) {
        return this.type[n];
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public int getLength() {
        synchronized (this.mutex) {
            return this.length;
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public ListCell getCell(int n, int n2) {
        try {
            synchronized (this.mutex) {
                return (ListCell)this.stripe[n2].get(n);
            }
        }
        catch (Exception exception) {
            AbstractModel.LC.log(10000, 1966122, (long)this.id, (long)n, (long)n2, (Throwable)exception);
            return null;
        }
    }

    public int getMaxColumns() {
        return this.overallCols;
    }

    public int getMaxRows() {
        return this.maxRows;
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public boolean getRow(int n, ListCell[] listCellArray) {
        synchronized (this.mutex) {
            int n2;
            if (n < 0 || n >= this.length) {
                return false;
            }
            for (n2 = 0; n2 < this.overallCols && n2 < listCellArray.length; ++n2) {
                listCellArray[n2] = (ListCell)this.stripe[n2].get(n);
            }
            for (n2 = this.overallCols; n2 < listCellArray.length; ++n2) {
                listCellArray[n2] = null;
            }
        }
        return true;
    }

    public int getSelected() {
        return this.selected;
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void setCell(int n, int n2, ListCell listCell) {
        synchronized (this.mutex) {
            this.stripe[n2].set(n, listCell);
            this.checkColumnType(n2, listCell);
            this.stateChanged();
        }
        this.fireModelUpdateEvent(10, n, n2);
    }

    public void setListListener(ListListener listListener) {
        if (listListener != null) {
            this.listListener = listListener;
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void setMaxColumns(int n) {
        synchronized (this.mutex) {
            this.overallCols = n;
            this.fullRowCells1 = new ListCell[this.overallCols];
            this.fullRowCells2 = new ListCell[this.overallCols];
            this.stripe = new ArrayList[this.overallCols];
            this.type = new Class[this.overallCols];
            for (int i = 0; i < this.overallCols; ++i) {
                this.stripe[i] = new ArrayList(this.maxRows);
                this.type[i] = null;
            }
            this.length = 0;
            this.stateChanged();
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void setMaxRows(int n) {
        synchronized (this.mutex) {
            for (int i = 0; i < this.overallCols; ++i) {
                this.stripe[i].ensureCapacity(n);
            }
            this.maxRows = n;
            this.stateChanged();
        }
        this.fireModelUpdateEvent(5, n);
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void setRow(int n, ListCell listCell) {
        synchronized (this.mutex) {
            this.singleRowCells[0] = listCell;
            this.setRow(n, this.singleRowCells);
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void setRow(int n, ListCell[] listCellArray) {
        synchronized (this.mutex) {
            for (int i = 0; i < this.overallCols; ++i) {
                if (i < listCellArray.length) {
                    this.stripe[i].set(n, listCellArray[i]);
                    this.checkColumnType(i, listCellArray[i]);
                    continue;
                }
                this.stripe[i].set(n, null);
            }
            this.stateChanged();
        }
        this.fireModelUpdateEvent(8, n);
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void setSelected(int n) {
        AbstractModel.LC.log(10000000, "(%1) ListModel.setSelected(%2)", (long)this.id, (long)n);
        synchronized (this.mutex) {
            this.selected = n;
            this.stateChanged();
        }
        this.fireModelUpdateEvent(1, n);
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void addRow(ListCell listCell) {
        synchronized (this.mutex) {
            this.singleRowCells[0] = listCell;
            this.addRow(this.singleRowCells);
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void addRow(ListCell[] listCellArray) {
        int n = this.length;
        synchronized (this.mutex) {
            if (listCellArray.length > this.overallCols) {
                throw new IllegalArgumentException("Max. number of columns is " + this.overallCols + "!");
            }
            for (int i = 0; i < this.overallCols; ++i) {
                if (i < listCellArray.length) {
                    this.stripe[i].add(listCellArray[i]);
                    this.checkColumnType(i, listCellArray[i]);
                    continue;
                }
                this.stripe[i].add(null);
            }
            ++this.length;
            this.stateChanged();
        }
        this.fireModelUpdateEvent(7, n);
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void clear() {
        synchronized (this.mutex) {
            for (int i = 0; i < this.overallCols; ++i) {
                this.stripe[i].clear();
                this.type[i] = null;
            }
            this.length = 0;
            this.stateChanged();
        }
        this.fireModelUpdateEvent(6);
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void insertRow(int n, ListCell listCell) {
        synchronized (this.mutex) {
            this.singleRowCells[0] = listCell;
            this.insertRow(n, this.singleRowCells);
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void insertRow(int n, ListCell[] listCellArray) {
        synchronized (this.mutex) {
            for (int i = 0; i < this.overallCols; ++i) {
                if (i < listCellArray.length) {
                    this.stripe[i].add(n, listCellArray[i]);
                    this.checkColumnType(i, listCellArray[i]);
                    continue;
                }
                this.stripe[i].add(n, null);
            }
            ++this.length;
            this.stateChanged();
        }
        this.fireModelUpdateEvent(7, n);
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void insertRow(ListCell[] listCellArray, Comparator comparator) {
        synchronized (this.mutex) {
            int n = 0;
            int n2 = this.length;
            int n3 = 0;
            do {
                n3 = Math.round((n + n2) / 2);
                ListCell[] listCellArray2 = new ListCell[listCellArray.length];
                boolean bl = this.getRow(n3, listCellArray2);
                if (!bl) {
                    break;
                }
                int n4 = comparator.compare(listCellArray, listCellArray2);
                if (n4 < 0) {
                    n2 = n3 - 1;
                } else if (n4 > 0) {
                    n = n3 + 1;
                } else {
                    return;
                }
            } while (n <= n2);
            this.insertRow(n, listCellArray);
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void removeRow(int n) {
        synchronized (this.mutex) {
            for (int i = 0; i < this.overallCols; ++i) {
                this.stripe[i].remove(n);
            }
            --this.length;
            this.stateChanged();
        }
        this.fireModelUpdateEvent(9, n);
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void swapRows(int i, int i2) {
        synchronized (this.mutex) {
            for (int i3 = 0; i3 < this.overallCols; i3++) {
                ArrayList arrayList = this.stripe[i3];
                this.fullRowCells2[i3] = (ListCell) arrayList.get(i);
                this.fullRowCells1[i3] = (ListCell) arrayList.get(i2);
                arrayList.set(i, this.fullRowCells1[i3]);
                arrayList.set(i2, this.fullRowCells2[i3]);
            }
            stateChanged();
        }
        fireModelUpdateEvent(8, i);
        fireModelUpdateEvent(8, i2);
    }

    public void itemFocused(int n, int n2) {
        if (n >= -1 && n < this.getLength()) {
            try {
                this.listListener.itemFocused(this.id, n, n2);
            }
            catch (Exception exception) {
                this.handleListenerException(exception);
            }
        }
    }

    public void itemSelected(int n, int n2) {
        if (n >= 0 && n < this.getLength()) {
            try {
                this.listListener.itemSelected(this.id, n, n2);
            }
            catch (Exception exception) {
                this.handleListenerException(exception);
            }
        }
    }

    public void itemReleased(int n, int n2) {
        if (n >= 0 && n < this.getLength()) {
            try {
                this.listListener.itemReleased(this.id, n, n2);
            }
            catch (Exception exception) {
                this.handleListenerException(exception);
            }
        }
    }

    private void checkColumnType(int n, ListCell listCell) {
        if (listCell == null) {
            return;
        }
        Class clazz = listCell.getClass();
        if (this.type[n] == clazz) {
            return;
        }
        if (this.type[n] == null) {
            this.type[n] = clazz;
        } else {
            if (this.type[n].isAssignableFrom(clazz)) {
                return;
            }
            if (clazz.isAssignableFrom(this.type[n])) {
                this.type[n] = clazz;
            } else {
                throw new Error("assertion failed: cells in one column must be of the same class or be assignable; found=" + clazz + ", current=" + this.type[n]);
            }
        }
    }
}

