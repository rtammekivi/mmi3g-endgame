/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.hmi.model;

import de.audi.atip.hmi.model.AbstractListModelListener;
import de.audi.atip.hmi.model.AbstractModel;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.ListRow;
import de.audi.atip.hmi.model.ListRowComparator;
import de.audi.atip.hmi.modelaccess.SlidingListModelGUI;
import java.util.ArrayList;
import java.util.List;

abstract class AbstractListModel
extends AbstractModel
implements SlidingListModelGUI {
    static final int UNDEFINED = -1;
    List list;
    private final int visibleRows;
    int listCursor = -1;
    int focusOffset;
    boolean containsEndOfList = true;
    boolean containsStartOfList = true;
    AbstractListModelListener listener = AbstractModel.DUMMY_LISTENER;
    private int maxColumns = -1;
    private int focusedCursorPosition;
    private boolean jumpingToStartOfListSupported;
    private boolean jumpingToEndOfListSupported;
    private int firstScreenOffset;
    private boolean fastScrollingActive;

    AbstractListModel(int n, List list, int n2) {
        super(n, 0);
        this.list = list;
        this.visibleRows = n2;
    }

    AbstractListModel(int n, int n2, List list, int n3) {
        super(n, n2);
        this.list = list;
        this.visibleRows = n3;
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public String dumpContent() {
        StringBuffer stringBuffer = new StringBuffer(1000);
        stringBuffer.append(super.dumpContent());
        synchronized (this.mutex) {
            if (this.list == null) {
                stringBuffer.append("\nlist: null");
            } else {
                int n = this.list.size();
                stringBuffer.append("\nlist.size(): ");
                stringBuffer.append(n);
                for (int i = 0; i < n; ++i) {
                    stringBuffer.append("\nlist[");
                    stringBuffer.append(i);
                    stringBuffer.append("]: ");
                    stringBuffer.append(this.list.get(i));
                }
            }
            stringBuffer.append("\nvisibleRows: ");
            stringBuffer.append(this.visibleRows);
            stringBuffer.append("\nlistCursor: ");
            stringBuffer.append(this.listCursor);
            stringBuffer.append("\nfocusOffset: ");
            stringBuffer.append(this.focusOffset);
            stringBuffer.append("\nmaxColumns: ");
            stringBuffer.append(this.maxColumns);
            stringBuffer.append("\nfocusedCursorPosition: ");
            stringBuffer.append(this.focusedCursorPosition);
            stringBuffer.append("\njumpingToStartOfListSupported: ");
            stringBuffer.append(this.jumpingToStartOfListSupported);
            stringBuffer.append("\njumpingToEndOfListSupported: ");
            stringBuffer.append(this.jumpingToEndOfListSupported);
        }
        return stringBuffer.toString();
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public ListRow getVisibleRow(int n) {
        synchronized (this.mutex) {
            return this.get(this.listCursor + n);
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    ListRow get(int n) {
        synchronized (this.mutex) {
            if (n >= 0 && n < this.list.size()) {
                return (ListRow)this.list.get(n);
            }
        }
        return null;
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    int getListIndex(ListRow listRow) {
        int n;
        boolean bl;
        if (listRow == null) {
            throw new IllegalArgumentException("Parameter 'ListRow' is null!");
        }
        synchronized (this.mutex) {
            if (listRow.index < 0 || listRow.index >= this.list.size() || !listRow.equals(this.list.get(listRow.index))) {
                n = this.list.indexOf(listRow);
                bl = true;
            } else {
                bl = false;
                n = listRow.index;
            }
        }
        if (bl) {
            AbstractModel.LC.log(1000000, 1966169);
        }
        return n;
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    boolean isVisible(int n) {
        synchronized (this.mutex) {
            return n >= this.listCursor && n < this.listCursor + this.getVisibleRowsCount();
        }
    }

    public int getVisibleRowsCount() {
        if (this.visibleRows <= 0) {
            AbstractModel.LC.log(100000, 1966170, (long)this.visibleRows, (long)this.id);
        }
        return this.visibleRows;
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    List getVisibleRows() {
        try {
            synchronized (super.mutex) {
                return this.list.subList(this.listCursor, this.listCursor + this.getVisibleRowsCount());
            }
        }
        catch (final Exception ex) {
            return null;
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    ListRow getFocusedRow() {
        synchronized (this.mutex) {
            return this.get(this.listCursor + this.focusedCursorPosition - this.focusOffset);
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    void clear() {
        synchronized (this.mutex) {
            this.containsEndOfList = this.containsStartOfList = true;
            this.listCursor = -1;
            this.focusedCursorPosition = 0;
            this.list.clear();
            this.stateChanged();
        }
    }

    public void jumpToStartOfListSupported(boolean bl) {
        AbstractModel.LC.log(10000000, 1966171, bl, (long)this.id);
        this.jumpingToStartOfListSupported = bl;
    }

    public void jumpToEndOfListSupported(boolean bl) {
        AbstractModel.LC.log(10000000, 1966172, bl, (long)this.id);
        this.jumpingToEndOfListSupported = bl;
    }

    public void setMaxColumns(int n) {
        this.maxColumns = n;
    }

    public void enableFastScrolling(boolean bl) {
        this.fastScrollingActive = bl;
    }

    public boolean isFastScrollingEnabled() {
        return this.fastScrollingActive;
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public boolean setFocusedCursorPosition(ListRow listRow, int n) {
        int n2;
        AbstractModel.LC.log(10000000, 1966173, (Object)listRow, (long)n, (long)this.id);
        boolean bl = false;
        if (listRow == null) {
            AbstractModel.LC.log(10000, 1966174, (Object)listRow, (long)n, (long)this.id);
            return false;
        }
        if (n < 0 || n >= this.getVisibleRowsCount()) {
            AbstractModel.LC.log(10000, "(%3) AbstractListModel.setFocusedCursorPosition( %1, %2 ): Given cursor position is out of range! cursorPos:" + n + ", visibleRowsCount:" + this.getVisibleRowsCount(), (Object)listRow, (long)n, (long)this.id);
            return false;
        }
        synchronized (this.mutex) {
            n2 = this.list.indexOf(listRow);
            if (n2 != -1) {
                this.focusedCursorPosition = n;
                this.listCursor = n2 - n;
                if (this.listCursor < 0) {
                    this.focusedCursorPosition = n + this.listCursor;
                    this.listCursor = 0;
                }
                if (this.containsStartOfList && n2 < this.getVisibleRowsCount() - this.firstScreenOffset) {
                    this.focusedCursorPosition += this.firstScreenOffset + this.listCursor;
                    this.listCursor = 0;
                    bl = true;
                }
            } else {
                AbstractModel.LC.log(10000, 1966175, (Object)listRow, (long)n, (long)this.id);
                return false;
            }
        }
        if (bl) {
            AbstractModel.LC.log(10000000, 1966176, (long)this.id, (long)this.focusedCursorPosition);
        }
        if (n2 != -1) {
            this.fireModelUpdateEvent(12, n);
        }
        return true;
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public boolean contains(ListRow listRow) {
        boolean bl = false;
        if (listRow != null) {
            synchronized (this.mutex) {
                for (int i = 0, n = this.list.size(); i < n; ++i) {
                    if (listRow.equals(this.list.get(i))) {
                        bl = true;
                        break;
                    }
                }
            }
        }
        AbstractModel.LC.log(10000000, "(%2) AbstractListModel.contains( %1 ) = " + bl, (Object)listRow, (long)this.id);
        return bl;
    }

    public ListRow getFirstRow() {
        return this.get(0);
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public ListRow getLastRow() {
        synchronized (this.mutex) {
            return this.get(this.list.size() - 1);
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public ListRow getNextRow(ListRow listRow) {
        synchronized (this.mutex) {
            int n = this.getListIndex(listRow);
            if (n == -1) {
                return null;
            }
            int n2 = n + 1;
            if (n2 >= this.list.size()) {
                return null;
            }
            return this.get(n2);
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public ListRow getPreviousRow(ListRow listRow) {
        synchronized (this.mutex) {
            int n = this.getListIndex(listRow);
            if (n == -1) {
                return null;
            }
            int n2 = n - 1;
            if (n2 < 0) {
                return null;
            }
            return this.get(n2);
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public ListRow getRow(ListRowComparator listRowComparator) {
        synchronized (this.mutex) {
            for (int i = 0, n = this.list.size(); i < n; ++i) {
                ListRow listRow = (ListRow)this.list.get(i);
                if (listRowComparator.equals(listRow)) {
                    return listRow;
                }
            }
        }
        return null;
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public ListRow[] getRows(final ListRowComparator listRowComparator) {
        final ArrayList list;
        synchronized (super.mutex) {
            final int size = this.list.size();
            list = new ArrayList(size);
            for (int i = 0; i < size; ++i) {
                final ListRow listRow = (ListRow)this.list.get(i);
                if (listRowComparator.equals(listRow)) {
                    list.add(listRow);
                }
            }
        }
        return (ListRow[])(Object)list.toArray(new ListRow[list.size()]);
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    protected void copy(AbstractModel abstractModel) {
        try {
            synchronized (this.mutex) {
                AbstractListModel abstractListModel = (AbstractListModel)abstractModel;
                this.setStatus(abstractListModel.getStatus());
                this.listCursor = abstractListModel.listCursor;
                this.focusOffset = abstractListModel.focusOffset;
                this.containsEndOfList = abstractListModel.containsEndOfList;
                this.containsStartOfList = abstractListModel.containsStartOfList;
                this.maxColumns = abstractListModel.maxColumns;
                this.focusedCursorPosition = abstractListModel.focusedCursorPosition;
                this.jumpingToStartOfListSupported = abstractListModel.jumpingToStartOfListSupported;
                this.jumpingToEndOfListSupported = abstractListModel.jumpingToEndOfListSupported;
                this.firstScreenOffset = abstractListModel.firstScreenOffset;
                this.fastScrollingActive = abstractListModel.fastScrollingActive;
                this.setChangeState(abstractListModel.getChangeState());
            }
        }
        catch (Exception exception) {
            AbstractModel.LC.log(10000, 1966177, (Object)abstractModel, (long)this.id, (Throwable)exception);
        }
    }

    public int getModelType() {
        return 10;
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public boolean isEmpty() {
        boolean bl;
        synchronized (this.mutex) {
            bl = this.list.size() == 0;
        }
        AbstractModel.LC.log(10000000, 1966178, bl, (long)this.id);
        return bl;
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public ListCell getCell(int n, int n2) {
        ListRow listRow;
        synchronized (this.mutex) {
            int n3 = this.listCursor + n;
            listRow = this.get(n3);
        }
        if (listRow != null) {
            return listRow.getCell(n2);
        }
        return null;
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public Class getColumnType(int n) {
        synchronized (this.mutex) {
            int n2 = 0;
            int n3 = this.list.size();
            if (n2 < n3) {
                try {
                    return this.get(n2).getColumnType(n);
                }
                catch (Exception exception) {
                    AbstractModel.LC.log(10000, 1966179, (long)n, (long)this.id);
                    return null;
                }
            }
        }
        return null;
    }

    public int getLength() {
        return this.getVisibleRowsCount();
    }

    public int getMaxColumns() {
        return this.maxColumns;
    }

    public int getMaxRows() {
        return this.getVisibleRowsCount();
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public boolean getRow(int n, ListCell[] listCellArray) {
        try {
            ListCell[] listCellArray2;
            synchronized (this.mutex) {
                int n2 = this.listCursor + n;
                listCellArray2 = this.get(n2).getCells();
            }
            System.arraycopy((Object)listCellArray2, 0, (Object)listCellArray, 0, listCellArray2.length);
            return true;
        }
        catch (Exception exception) {
            return false;
        }
    }

    public abstract int getSelected();

    public void setFocusOffset(int n) {
        AbstractModel.LC.log(10000000, 1966180, (long)n, (long)this.id);
        this.focusOffset = n;
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void itemFocused(int n, int n2) {
        AbstractModel.LC.log(10000000, 1966181, (long)n, (long)this.id);
        synchronized (this.mutex) {
            this.focusedCursorPosition = n + this.focusOffset;
        }
    }

    public abstract void itemSelected(int var1, int var2);

    public void itemReleased(int n, int n2) {
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public int getFocusedCursorPosition() {
        AbstractModel.LC.log(10000000, 1966182, (long)this.focusedCursorPosition, (long)this.id);
        synchronized (this.mutex) {
            return this.focusedCursorPosition;
        }
    }

    public int getRowsAvailable(int n) throws IllegalArgumentException {
        synchronized (this.mutex) {
            if (this.listCursor == -1) {
                return 0;
            }
            switch (n) {
                case 1: {
                    return this.getAvailableRowsInNextContext();
                }
                case -1: {
                    return this.getAvailableRowsInPreviousContext();
                }
                case 0: {
                    return this.getAvailableRowsInCurrentContext();
                }
            }
            throw new IllegalArgumentException("(" + this.id + ") AbstractListModel.getRowsAvailable( " + n + ") Unknown context!");
        }
    }

    public boolean isCursorPositionReset() {
        return false;
    }

    public abstract boolean isEndOfList(int var1);

    public boolean isJumpingToEndOfListSupported() {
        AbstractModel.LC.log(10000000, 1966183, this.jumpingToEndOfListSupported, (long)this.id);
        return this.jumpingToEndOfListSupported;
    }

    public boolean isJumpingToStartOfListSupported() {
        AbstractModel.LC.log(10000000, 1966184, this.jumpingToStartOfListSupported, (long)this.id);
        return this.jumpingToStartOfListSupported;
    }

    public void jumpToEndOfList() {
        if (!this.jumpingToEndOfListSupported) {
            AbstractModel.LC.log(10000000, 1966185, (long)this.id);
            this.setStatus(1);
            return;
        }
        AbstractModel.LC.log(10000000, 1966186, (long)this.id);
        try {
            this.listener.rebuildListFromEnd(this.id);
        }
        catch (Exception exception) {
            this.handleListenerException(exception);
        }
    }

    public void jumpToStartOfList() {
        if (!this.jumpingToStartOfListSupported) {
            AbstractModel.LC.log(10000000, 1966187, (long)this.id);
            this.setStatus(1);
            return;
        }
        AbstractModel.LC.log(10000000, 1966188, (long)this.id);
        try {
            this.listener.rebuildListFromStart(this.id);
        }
        catch (Exception exception) {
            this.handleListenerException(exception);
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void moveContext(int n) {
        AbstractModel.LC.log(10000000, 1966189, (long)n, (long)this.id);
        synchronized (this.mutex) {
            this.listCursor += n;
        }
    }

    public void setVisibleRows(int n) {
        AbstractModel.LC.log(1000000, 1966190, (long)n, (long)this.id);
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void setFirstScreenOffset(int n) {
        AbstractModel.LC.log(10000000, 1966191, (long)n, (long)this.id);
        synchronized (this.mutex) {
            this.firstScreenOffset = n;
        }
    }

    public void scrollingActive(boolean bl) {
        try {
            this.listener.scrollingActive(this.id, bl);
        }
        catch (Exception exception) {
            this.handleListenerException(exception);
        }
    }

    public void fastScrolling(byte by) {
        ListRow listRow = this.getFocusedRow();
        AbstractModel.LC.log(10000000, 1966192, (Object)listRow, (long)by, (long)this.id);
        try {
            this.listener.fastScrolling(this.id, by, listRow);
        }
        catch (Exception exception) {
            this.handleListenerException(exception);
        }
    }

    private int getAvailableRowsInPreviousContext() {
        int visibleRowsCount;
        final int n = this.listCursor - this.getVisibleRowsCount();
        if (n < 0) {
            visibleRowsCount = this.getVisibleRowsCount() + n;
        }
        else {
            visibleRowsCount = this.getVisibleRowsCount();
        }
        AbstractModel.LC.log(10000000, 1966193, visibleRowsCount, super.id);
        return visibleRowsCount;
    }

    private int getAvailableRowsInNextContext() {
        int visibleRowsCount;
        int visibleRowsCount2 = (this.listCursor + (2 * getVisibleRowsCount())) - 1;
        if (visibleRowsCount2 >= this.list.size()) {
            int size = ((this.list.size() + getVisibleRowsCount()) - visibleRowsCount2) - 1;
            visibleRowsCount = size > 0 ? size : 0;
        } else {
            visibleRowsCount = getVisibleRowsCount();
        }
        AbstractModel.LC.log(10000000, 1966194, visibleRowsCount, this.id);
        return visibleRowsCount;
    }

    private int getAvailableRowsInCurrentContext() {
        int visibleRowsCount;
        final int n = this.listCursor + this.getVisibleRowsCount() - 1;
        if (n > this.list.size()) {
            visibleRowsCount = this.list.size() + this.getVisibleRowsCount() - n - 1;
        }
        else if (n == this.list.size()) {
            visibleRowsCount = n - this.listCursor;
        }
        else {
            visibleRowsCount = this.getVisibleRowsCount();
        }
        AbstractModel.LC.log(10000000, 1966195, visibleRowsCount, super.id);
        return visibleRowsCount;
    }
}

