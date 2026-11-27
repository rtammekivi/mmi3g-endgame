/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.slidinglist;

import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.ListRow;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.tghu.navi.app.slidinglist.NavigationSlidingListRow;
import de.audi.tghu.navi.app.slidinglist.SlidingListRowBuilder;
import de.audi.tghu.navi.app.util.Util;
import org.dsi.ifc.navigation.LIValuelistelement;

public class AddressPartListRow
extends NavigationSlidingListRow {
    public static final int COLUMN_BEAUTIFIED_TEXT = 0;
    public static final int COLUMN_IS_VALID_DEST = 1;
    public static final int COLUMN_IS_TO_REFINE = 2;
    public static final int COLUMN_TEXT = 3;
    private static final SlidingListRowBuilder addressSlidingListRowConstructor = new SlidingListRowBuilder(){

        public ListRow buildListRow(LIValuelistelement lIValuelistelement, int n) {
            return new AddressPartListRow(lIValuelistelement.getData(), lIValuelistelement.isValidDestination(), lIValuelistelement.isToRefine(), n);
        }
    };

    public AddressPartListRow(String string, boolean bl, boolean bl2, int n) {
        super(AddressPartListRow.buildRow(string, bl, bl2), n);
    }

    protected AddressPartListRow(int n) {
        super(null, n);
    }

    public static ListCell[] buildRow(String string, boolean bl, boolean bl2) {
        return new ListCell[]{new TextListCell(Util.beautifyRotatingListEntry(string)), bl ? NavigationSlidingListRow.TRUE_LIST_CELL : NavigationSlidingListRow.FALSE_LIST_CELL, bl2 ? NavigationSlidingListRow.TRUE_LIST_CELL : NavigationSlidingListRow.FALSE_LIST_CELL, new TextListCell(string)};
    }

    public static String getBeautifiedTextOfRow(ListCell[] listCellArray) {
        return ((TextListCell)listCellArray[0]).getText();
    }

    public static String getTextOfRow(ListCell[] listCellArray) {
        return ((TextListCell)listCellArray[3]).getText();
    }

    public static boolean isToRefineRow(ListCell[] listCellArray) {
        return listCellArray[2] == NavigationSlidingListRow.TRUE_LIST_CELL;
    }

    public static boolean isValidDestinationRow(ListCell[] listCellArray) {
        return listCellArray[1] == NavigationSlidingListRow.TRUE_LIST_CELL;
    }

    public String getBeautifiedText() {
        return AddressPartListRow.getBeautifiedTextOfRow(this.getCells());
    }

    public String getText() {
        return AddressPartListRow.getTextOfRow(this.getCells());
    }

    public boolean isToRefine() {
        return AddressPartListRow.isToRefineRow(this.getCells());
    }

    public boolean isValidDestination() {
        return AddressPartListRow.isValidDestinationRow(this.getCells());
    }

    public boolean equals(Object object) {
        return this.getCell(3).equals(((AddressPartListRow)object).getCell(3));
    }

    public SlidingListRowBuilder getBuilder() {
        return addressSlidingListRowConstructor;
    }

    public String getAnchor() {
        return this.getText();
    }
}

