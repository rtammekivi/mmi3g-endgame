/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.slidinglist;

import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.ListRow;
import de.audi.tghu.navi.app.slidinglist.SlidingListRowBuilder;

public abstract class NavigationSlidingListRow
extends ListRow {
    public static final IntegerListCell TRUE_LIST_CELL = new IntegerListCell(0, 1);
    public static final IntegerListCell FALSE_LIST_CELL = new IntegerListCell(1, 1);
    private int offset;

    public NavigationSlidingListRow(ListCell[] listCellArray, int n) {
        super(listCellArray);
        this.offset = n;
    }

    public int getOffset() {
        return this.offset;
    }

    public abstract String getAnchor();

    public abstract SlidingListRowBuilder getBuilder();
}

