/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.hmi.model;

import de.audi.atip.hmi.model.AbstractListModel;
import de.audi.atip.hmi.model.AbstractModel;
import de.audi.atip.hmi.model.ListRow;
import de.audi.atip.hmi.model.SlidingListModelListener;
import de.audi.atip.hmi.modelaccess.SlidingListModelApp;
import de.audi.atip.hmi.modelaccess.SlidingListModelGUI;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.LinkedList;
import java.util.List;
import java.util.Collection;

public class SlidingListModel
extends AbstractListModel
implements SlidingListModelApp,
SlidingListModelGUI {
    private boolean hmiWaitsForNextData;
    private boolean hmiWaitsForPreviousData;
    private boolean waitingForDataAtEnd;
    private boolean waitingForDataAtStart;
    private int minBufferSize;
    private int minOffset;
    private int missingAtEnd;
    private int missingAtStart;
    private int visibleIndex = -1;
    private boolean resetCursorPos;

    public SlidingListModel(int n) {
        super(n, 0, new LinkedList(), 5);
        this.init(5);
    }

    public SlidingListModel(int n, int n2) {
        super(n, 0, new LinkedList(), n2);
        this.init(n2);
    }

    public SlidingListModel(int n, int n2, int n3) {
        super(n, n2, new LinkedList(), n3);
        this.init(n3);
    }

    private void init(int n) {
        this.minOffset = 2 * n;
        this.setBufferSize(5 * n);
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public String dumpContent() {
        StringBuffer stringBuffer = new StringBuffer(1000);
        synchronized (this.mutex) {
            stringBuffer.append(super.dumpContent());
            stringBuffer.append("\ncontainsEndOfList: ");
            stringBuffer.append(this.containsEndOfList);
            stringBuffer.append("\ncontainsStartOfList: ");
            stringBuffer.append(this.containsStartOfList);
            stringBuffer.append("\nhmiWaitsForNextData: ");
            stringBuffer.append(this.hmiWaitsForNextData);
            stringBuffer.append("\nhmiWaitsForPreviousData: ");
            stringBuffer.append(this.hmiWaitsForPreviousData);
            stringBuffer.append("\nwaitingForDataAtEnd: ");
            stringBuffer.append(this.waitingForDataAtEnd);
            stringBuffer.append("\nwaitingForDataAtStart: ");
            stringBuffer.append(this.waitingForDataAtStart);
            stringBuffer.append("\nminBufferSize: ");
            stringBuffer.append(this.minBufferSize);
            stringBuffer.append("\nminOffset: ");
            stringBuffer.append(this.minOffset);
            stringBuffer.append("\nmissingAtEnd: ");
            stringBuffer.append(this.missingAtEnd);
            stringBuffer.append("\nmissingAtStart: ");
            stringBuffer.append(this.missingAtStart);
            stringBuffer.append("\nvisibleIndex: ");
            stringBuffer.append(this.visibleIndex);
            stringBuffer.append("\nresetCursorPos: ");
            stringBuffer.append(this.resetCursorPos);
            stringBuffer.append("\nSlidingListModelListener: ");
            stringBuffer.append(this.listener);
        }
        return stringBuffer.toString();
    }

    public void setListListener(SlidingListModelListener slidingListModelListener) {
        if (slidingListModelListener != null) {
            this.listener = slidingListModelListener;
        }
    }

    protected void copy(AbstractModel abstractModel) throws UnsupportedOperationException {
        throw new UnsupportedOperationException("SlidingListModel is not buffered!");
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void appendAtEnd(final ListRow[] array, final boolean containsEndOfList) {
        if (array == null) {
            AbstractModel.LC.log(10000, 1966128, super.id);
            return;
        }
        AbstractModel.LC.log(10000000, 1966129, new Boolean(containsEndOfList), array.length, super.id);
        synchronized (super.mutex) {
            if (this.missingAtEnd == 0) {
                AbstractModel.LC.log(100000, 1966130, super.id);
                return;
            }
            this.missingAtEnd -= array.length;
            if (this.missingAtEnd < 0 || containsEndOfList) {
                this.missingAtEnd = 0;
            }
            super.list.addAll(Arrays.asList(array));
            super.containsEndOfList = containsEndOfList;
            this.trimAtStart();
            this.hmiWaitsForNextData = false;
            this.waitingForDataAtEnd = false;
            this.stateChanged();
        }
        this.fireModelUpdateEvent(12);
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void appendAtStart(final ListRow[] array, final boolean containsStartOfList) {
        if (array == null) {
            AbstractModel.LC.log(10000, 1966131, super.id);
            return;
        }
        AbstractModel.LC.log(10000000, 1966132, new Boolean(containsStartOfList), array.length, super.id);
        synchronized (super.mutex) {
            if (this.missingAtStart == 0) {
                AbstractModel.LC.log(100000, 1966133, super.id);
                return;
            }
            this.missingAtStart -= array.length;
            if (this.missingAtStart < 0 || containsStartOfList) {
                this.missingAtStart = 0;
            }
            super.list.addAll(0, Arrays.asList(array));
            super.containsStartOfList = containsStartOfList;
            super.listCursor += array.length;
            this.trimAtEnd();
            this.hmiWaitsForPreviousData = false;
            this.waitingForDataAtStart = false;
            this.stateChanged();
        }
        this.fireModelUpdateEvent(12);
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void clear() {
        AbstractModel.LC.log(10000000, 1966134, (long)this.id);
        synchronized (this.mutex) {
            this.visibleIndex = -1;
            this.missingAtEnd = this.missingAtStart = 0;
            this.waitingForDataAtEnd = this.waitingForDataAtStart = false;
            super.clear();
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void remove(ListRow listRow) {
        boolean bl;
        AbstractModel.LC.log(10000000, 1966135, (Object)listRow, (long)this.id);
        synchronized (this.mutex) {
            int n = this.list.indexOf(listRow);
            if (n < 0) {
                AbstractModel.LC.log(10000000, 1966136, (Object)listRow, (long)this.id);
                return;
            }
            this.list.remove(n);
            if (n > this.listCursor + this.getVisibleRowsCount()) {
                bl = false;
            } else if (n < this.listCursor) {
                --this.listCursor;
                bl = false;
            } else {
                bl = true;
            }
            this.stateChanged();
        }
        if (bl) {
            this.fireModelUpdateEvent(12);
        }
    }

    public void set(ListRow[] listRowArray, boolean bl, boolean bl2, int n, byte by) {
        int n2;
        AbstractModel.LC.log(10000000, "(%1) SlidingListModel.set( %2, " + bl + ", " + bl2 + ", %3, " + by + " )", (long)this.id, (long)listRowArray.length, (long)n);
        this.fill(listRowArray, bl, bl2, n);
        if (by == 1 && (n2 = listRowArray.length - this.getVisibleRowsCount()) > 0) {
            this.moveContext(n2);
        }
        this.fillFinished(bl);
    }

    public void set(ListRow[] listRowArray, boolean bl, boolean bl2, int n) throws IllegalStateException {
        AbstractModel.LC.log(10000000, "(%1) SlidingListModel.set( %2, " + bl + ", " + bl2 + ", %3 )", (long)this.id, (long)listRowArray.length, (long)n);
        this.fill(listRowArray, bl, bl2, n);
        this.fillFinished(bl);
        this.requestRowsAtStart();
        this.requestRowsAtEnd();
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void updateRows(ListRow[] listRowArray) {
        boolean bl = false;
        List arrayList = new ArrayList(Arrays.asList(listRowArray));
        synchronized (this.mutex) {
            block3: for (int i = 0, n = this.list.size(); i < n; ++i) {
                ListRow listRow = (ListRow)this.list.get(i);
                if (arrayList.size() == 0) break;
                for (int j = 0, n2 = arrayList.size(); j < n2; ++j) {
                    ListRow listRow2 = (ListRow)arrayList.get(j);
                    if (listRow.equals(listRow2)) {
                        this.list.set(i, listRow2);
                        arrayList.remove(j);
                        if (i >= this.listCursor && i < this.listCursor + this.getVisibleRowsCount()) {
                            bl = true;
                        }
                        this.stateChanged();
                        continue block3;
                    }
                }
            }
        }
        if (bl) {
            this.fireModelUpdateEvent(12);
        }
    }

    public void resetCursorPosition(boolean bl) {
        this.resetCursorPos = bl;
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public int getSelected() {
        synchronized (this.mutex) {
            return this.visibleIndex;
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
            n3 = this.focusOffset + n;
            listRow = this.getFocusedRow();
        }
        AbstractModel.LC.log(10000000, 1966137, (Object)listRow, (long)n, (long)this.id);
        try {
            this.listener.itemFocused(this.id, listRow, n3, n2);
        }
        catch (Exception exception) {
            this.handleListenerException(exception);
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void itemSelected(final int visibleIndex, final int n) {
        ListRow value;
        synchronized (super.mutex) {
            this.visibleIndex = visibleIndex;
            if (visibleIndex == -1) {
                value = null;
            }
            else {
                value = this.get(super.listCursor + visibleIndex);
            }
        }
        AbstractModel.LC.log(10000000, 1966138, value, visibleIndex, super.id);
        if (value != null) {
            try {
                super.listener.itemSelected(super.id, value, n);
            }
            catch (final Exception ex) {
                this.handleListenerException(ex);
            }
        }
    }

    public boolean isEndOfList(int n) {
        synchronized (this.mutex) {
            if (!this.containsStartOfList && !this.containsEndOfList) {
                AbstractModel.LC.log(10000000, 1966139, (long)n, (long)this.id);
                return false;
            }
            int n2 = this.getRowsAvailable(n);
            switch (n) {
                case -1: {
                    return this.isPreviousContextEndOfList(n2);
                }
                case 0: {
                    return this.isCurrentContextEndOfList(n2);
                }
                case 1: {
                    return this.isNextContextEndOfList(n2);
                }
            }
            throw new IllegalArgumentException("(" + this.id + ") SlidingListModel.isEndOfList( " + n + " ) Unknown context!");
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void moveContext(int n) throws IllegalArgumentException {
        synchronized (this.mutex) {
            if (this.listCursor + n < 0) {
                throw new IllegalArgumentException("Moving context by " + n + " not allowed!");
            }
            if (this.listCursor + n > this.list.size()) {
                throw new IllegalArgumentException("Moving context by " + n + " not allowed!");
            }
            super.moveContext(n);
            this.visibleIndex = 0;
            int n2 = this.getRowsAvailable(1);
            if (!this.containsEndOfList && n2 < this.getVisibleRowsCount()) {
                this.hmiWaitsForNextData = true;
            }
            int n3 = this.getRowsAvailable(-1);
            if (!this.containsStartOfList && n3 < this.getVisibleRowsCount()) {
                this.hmiWaitsForPreviousData = true;
            }
        }
        this.requestRowsAtStart();
        this.requestRowsAtEnd();
    }

    public boolean isCursorPositionReset() {
        if (this.resetCursorPos) {
            this.resetCursorPos = false;
            return true;
        }
        return false;
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    private void fill(final ListRow[] array, final boolean containsStartOfList, final boolean containsEndOfList, final int bufferSize) {
        synchronized (super.mutex) {
            this.clear();
            this.setBufferSize(bufferSize);
            super.list.addAll(Arrays.asList(array));
            super.containsStartOfList = containsStartOfList;
            super.containsEndOfList = containsEndOfList;
            super.listCursor = 0;
            this.visibleIndex = 0;
            this.stateChanged();
        }
    }

    private void fillFinished(boolean bl) {
        int n = bl ? 15 : 12;
        this.fireModelUpdateEvent(n);
        this.setStatus(1);
    }

    private boolean isNextContextEndOfList(int n) {
        boolean bl = false;
        if (this.containsEndOfList) {
            if (n < this.getVisibleRowsCount()) {
                bl = true;
            } else if (this.listCursor + 2 * this.getVisibleRowsCount() - 1 == this.list.size() - 1) {
                bl = true;
            }
        }
        AbstractModel.LC.log(10000000, 1966140, bl, (long)this.id);
        return bl;
    }

    private boolean isPreviousContextEndOfList(int n) {
        boolean bl = false;
        if (this.containsStartOfList) {
            if (n < this.getVisibleRowsCount()) {
                bl = true;
            } else if (this.listCursor - this.getVisibleRowsCount() == 0) {
                bl = true;
            }
        }
        AbstractModel.LC.log(10000000, 1966141, bl, (long)this.id);
        return bl;
    }

    private boolean isCurrentContextEndOfList(int n) {
        boolean bl = false;
        if (n < this.getVisibleRowsCount()) {
            bl = true;
        } else if (this.containsStartOfList && this.listCursor == 0) {
            bl = true;
        } else if (this.containsEndOfList && this.listCursor + this.getVisibleRowsCount() - 1 == this.list.size() - 1) {
            bl = true;
        }
        AbstractModel.LC.log(10000000, 1966142, bl, (long)this.id);
        return bl;
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    private void requestRowsAtEnd() {
        int n;
        ListRow listRow;
        synchronized (this.mutex) {
            if (this.waitingForDataAtEnd) {
                return;
            }
            if (this.list.size() == 0) {
                return;
            }
            if (this.containsEndOfList) {
                return;
            }
            if (this.missingAtEnd > 0) {
                return;
            }
            int n2 = this.list.size() - this.listCursor;
            if (n2 >= this.minOffset) {
                return;
            }
            this.missingAtEnd = this.minOffset - n2;
            this.waitingForDataAtEnd = true;
            n = this.missingAtEnd;
            listRow = this.getLastRow();
        }
        try {
            ((SlidingListModelListener)this.listener).requestRowsAfter(this.id, listRow, n);
        }
        catch (Exception exception) {
            this.handleListenerException(exception);
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    private void requestRowsAtStart() {
        int n;
        ListRow listRow;
        synchronized (this.mutex) {
            if (this.waitingForDataAtStart) {
                return;
            }
            if (this.list.size() == 0) {
                return;
            }
            if (this.containsStartOfList) {
                return;
            }
            if (this.listCursor >= this.minOffset) {
                return;
            }
            this.missingAtStart = this.minOffset - this.listCursor;
            this.waitingForDataAtStart = true;
            n = this.missingAtStart;
            listRow = this.getFirstRow();
        }
        try {
            ((SlidingListModelListener)this.listener).requestRowsBefore(this.id, listRow, n);
        }
        catch (Exception exception) {
            this.handleListenerException(exception);
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void setBufferSize(int n) {
        synchronized (this.mutex) {
            if (n > this.list.size()) {
                this.minBufferSize = n;
            }
        }
    }

    private void trimAtStart() {
        if (this.list.size() < 2 * this.minBufferSize) {
            return;
        }
        if (this.missingAtStart > 0) {
            return;
        }
        int n = this.listCursor - this.minOffset;
        if (n <= 0) {
            return;
        }
        for (int i = 0; i < n; ++i) {
            this.list.remove(0);
        }
        this.listCursor -= n;
        this.containsStartOfList = false;
    }

    private void trimAtEnd() {
        if (super.list.size() < 2 * this.minBufferSize) {
            return;
        }
        if (this.missingAtEnd > 0) {
            return;
        }
        final int n = super.listCursor + this.getVisibleRowsCount() + this.minOffset;
        if (n >= super.list.size()) {
            return;
        }
        for (int n2 = super.list.size() - n, i = 0; i < n2; ++i) {
            super.list.remove(super.list.size() - 1);
        }
        super.containsEndOfList = false;
    }
}

