/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.hmi.model;

import de.audi.atip.hmi.model.AbstractListModel;
import de.audi.atip.hmi.model.AbstractModel;
import de.audi.atip.hmi.model.DynamicListModelListener;
import de.audi.atip.hmi.model.ListRow;
import de.audi.atip.hmi.modelaccess.DynamicListModelApp;
import de.audi.atip.hmi.modelaccess.SlidingListModelGUI;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;
import java.util.Collection;

public class DynamicListModel
extends AbstractListModel
implements DynamicListModelApp,
SlidingListModelGUI {
    private int lowerThreshold = -1;
    private int upperThreshold = -1;
    private int lastUpdatedIndex = -1;
    private int selectedListIndex = -1;
    private boolean runningOutOfDataCalled;

    DynamicListModel(int n) {
        super(n, new ArrayList(0), 5);
    }

    DynamicListModel(int n, int n2) {
        super(n, new ArrayList(0), n2);
    }

    DynamicListModel(int n, int n2, int n3) {
        super(n, n2, new ArrayList(0), n3);
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public String dumpContent() {
        StringBuffer stringBuffer = new StringBuffer(1000);
        synchronized (this.mutex) {
            stringBuffer.append(super.dumpContent());
            stringBuffer.append("\nlowerThreshold: ");
            stringBuffer.append(this.lowerThreshold);
            stringBuffer.append("\nupperThreshold: ");
            stringBuffer.append(this.upperThreshold);
            stringBuffer.append("\nlastUpdatedIndex: ");
            stringBuffer.append(this.lastUpdatedIndex);
            stringBuffer.append("\nselectedListIndex: ");
            stringBuffer.append(this.selectedListIndex);
            stringBuffer.append("\nrunningOutOfDataCalled: ");
            stringBuffer.append(this.runningOutOfDataCalled);
            stringBuffer.append("\nDynamicListModelListener: ");
            stringBuffer.append(this.listener);
        }
        return stringBuffer.toString();
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void clear() {
        AbstractModel.LC.log(10000000, 1966105, super.id);
        synchronized (super.mutex) {
            this.selectedListIndex = -1;
            this.lastUpdatedIndex = -1;
            this.runningOutOfDataCalled = false;
            super.clear();
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void fill(final ListRow[] array) {
        AbstractModel.LC.log(10000000, 1966106, super.id, array.length);
        synchronized (super.mutex) {
            this.clear();
            for (int i = 0; i < array.length; ++i) {
                array[i].index = i;
            }
            super.list.addAll(Arrays.asList(array));
            super.listCursor = 0;
            this.lastUpdatedIndex = 0;
            this.stateChanged();
        }
        this.fireModelUpdateEvent(12);
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void setThreshold(int n, int n2) {
        AbstractModel.LC.log(10000000, 1966107, (long)this.id, (long)n, (long)n2);
        synchronized (this.mutex) {
            this.lowerThreshold = n;
            this.upperThreshold = n2;
            this.containsStartOfList = this.lowerThreshold == -1;
            this.containsEndOfList = this.upperThreshold == -1;
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void setSelected(ListRow listRow) {
        AbstractModel.LC.log(10000000, 1966108, (Object)listRow, (long)this.id);
        int n = -1;
        synchronized (this.mutex) {
            if (listRow == null) {
                this.selectedListIndex = -1;
            } else {
                this.selectedListIndex = this.list.indexOf(listRow);
                if (this.isVisible(this.selectedListIndex)) {
                    n = this.selectedListIndex - this.listCursor;
                }
            }
        }
        this.fireModelUpdateEvent(1, n);
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public int getSelected() {
        int n;
        synchronized (super.mutex) {
            if (this.selectedListIndex == -1) {
                n = -1;
            }
            else if (this.isVisible(this.selectedListIndex)) {
                n = this.selectedListIndex - super.listCursor;
            }
            else {
                n = -1;
            }
        }
        AbstractModel.LC.log(10000000, 1966109, n, super.id);
        return n;
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public boolean updateRow(ListRow listRow) {
        boolean bl = false;
        int n = -1;
        synchronized (this.mutex) {
            ListRow listRow2 = this.get(this.lastUpdatedIndex);
            if (listRow2 != null && listRow2.equals(listRow)) {
                bl = true;
            } else {
                int n2 = this.list.indexOf(listRow);
                if (n2 != -1) {
                    this.lastUpdatedIndex = n2;
                    bl = true;
                }
            }
            if (bl) {
                this.list.set(this.lastUpdatedIndex, listRow);
                this.stateChanged();
                if (this.isVisible(this.lastUpdatedIndex)) {
                    n = this.lastUpdatedIndex - this.listCursor;
                }
            }
        }
        if (n != -1) {
            this.fireModelUpdateEvent(8, n);
        }
        return bl;
    }

    public boolean setFocusedCursorPosition(ListRow listRow, int n) {
        boolean bl = super.setFocusedCursorPosition(listRow, n);
        if (bl) {
            this.callRunningOutOfData(listRow, n);
        }
        return bl;
    }

    public void setListListener(DynamicListModelListener dynamicListModelListener) {
        if (dynamicListModelListener != null) {
            this.listener = dynamicListModelListener;
        }
    }

    public int getEndOfListState(int n) {
        throw new UnsupportedOperationException("DynamicListModel.getEndOfListState(int) not implemented!");
    }

    public boolean isEndOfList(int n) {
        synchronized (this.mutex) {
            switch (n) {
                case 1: {
                    return this.isNextContextEndOfList();
                }
                case -1: {
                    return this.isPreviousContextEndOfList();
                }
                case 0: {
                    return this.isCurrentContextEndOfList();
                }
            }
            throw new IllegalArgumentException("(" + this.id + ") DynamicListModel.isEndOfList( " + n + " ) Unknown context!");
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void itemFocused(int n, int n2) {
        ListRow listRow;
        int n3;
        synchronized (this.mutex) {
            super.itemFocused(n, n2);
            if (n == -1) {
                listRow = null;
            } else {
                int n4 = this.listCursor + n;
                listRow = this.get(n4);
            }
            n3 = this.getFocusedCursorPosition();
        }
        try {
            this.listener.itemFocused(this.id, listRow, n3, n2);
        }
        catch (Exception exception) {
            this.handleListenerException(exception);
        }
        this.callRunningOutOfData(listRow, n);
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void itemSelected(int n, int n2) {
        ListRow listRow;
        synchronized (this.mutex) {
            int n3 = this.listCursor + n;
            listRow = this.get(n3);
        }
        AbstractModel.LC.log(10000000, 0x1E001E, (Object)listRow, (long)this.id, (long)n);
        if (listRow != null) {
            try {
                this.listener.itemSelected(this.id, listRow, n2);
            }
            catch (Exception exception) {
                this.handleListenerException(exception);
            }
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void itemReleased(int n, int n2) {
        ListRow listRow;
        synchronized (this.mutex) {
            int n3 = this.listCursor + n;
            listRow = this.get(n3);
        }
        AbstractModel.LC.log(10000000, 1966111, (Object)listRow, (long)this.id, (long)n);
        if (listRow != null) {
            try {
                ((DynamicListModelListener)this.listener).itemReleased(this.id, listRow, n2);
            }
            catch (Exception exception) {
                this.handleListenerException(exception);
            }
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    protected void copy(AbstractModel abstractModel) {
        try {
            synchronized (this.mutex) {
                DynamicListModel dynamicListModel = (DynamicListModel)abstractModel;
                this.list = (List)((ArrayList)dynamicListModel.list).clone();
                this.lowerThreshold = dynamicListModel.lowerThreshold;
                this.upperThreshold = dynamicListModel.upperThreshold;
                this.lastUpdatedIndex = dynamicListModel.lastUpdatedIndex;
                this.selectedListIndex = dynamicListModel.selectedListIndex;
                this.runningOutOfDataCalled = dynamicListModel.runningOutOfDataCalled;
                super.copy(abstractModel);
            }
        }
        catch (Exception exception) {
            AbstractModel.LC.log(10000, 1966112, (Object)abstractModel, (long)this.id, (Throwable)exception);
        }
    }

    int getLowerThreshold() {
        return this.lowerThreshold;
    }

    int getUpperThreshold() {
        return this.upperThreshold;
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    private void callRunningOutOfData(ListRow listRow, int n) {
        int n2 = -1;
        synchronized (this.mutex) {
            int n3 = this.listCursor + n;
            AbstractModel.LC.log(10000000, 1966113, (long)this.listCursor, (long)n);
            if (!this.runningOutOfDataCalled && this.list.size() > 0) {
                if (this.upperThreshold >= 0 && n3 > this.upperThreshold) {
                    this.runningOutOfDataCalled = true;
                    n2 = 1;
                } else if (this.lowerThreshold >= 0 && n3 < this.lowerThreshold) {
                    this.runningOutOfDataCalled = true;
                    n2 = 0;
                }
            }
        }
        if (n2 != -1) {
            try {
                ((DynamicListModelListener)this.listener).runningOutOfData(this.id, listRow, n2);
            }
            catch (Exception exception) {
                this.handleListenerException(exception);
            }
        }
    }

    private boolean isCurrentContextEndOfList() {
        boolean b = false;
        boolean b2 = false;
        if (this.lowerThreshold == -1 || this.lowerThreshold < 0) {
            b = (super.listCursor <= 0);
        }
        if (this.upperThreshold == -1 || this.upperThreshold < 0) {
            b2 = (super.listCursor + this.getVisibleRowsCount() >= super.list.size());
        }
        final boolean b3 = b || b2;
        AbstractModel.LC.log(10000000, 1966114, b3, super.id);
        return b3;
    }

    private boolean isNextContextEndOfList() {
        boolean bl = false;
        if (this.upperThreshold == -1) {
            bl = this.listCursor + 2 * this.getVisibleRowsCount() >= this.list.size();
        }
        AbstractModel.LC.log(10000000, 1966115, bl, (long)this.id);
        return bl;
    }

    private boolean isPreviousContextEndOfList() {
        boolean bl = false;
        if (this.lowerThreshold == -1) {
            bl = this.listCursor - this.getVisibleRowsCount() <= 0;
        }
        AbstractModel.LC.log(10000000, 1966116, bl, (long)this.id);
        return bl;
    }
}

