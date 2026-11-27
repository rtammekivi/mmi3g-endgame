/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.slidinglist.poi;

import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.ListRow;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.tghu.navi.app.slidinglist.NavigationSlidingListRow;
import de.audi.tghu.navi.app.slidinglist.SlidingListRowBuilder;
import de.audi.tghu.navi.app.util.Util;
import org.dsi.ifc.navigation.LIValuelistelement;

public class ParentChildNameRow
extends NavigationSlidingListRow {
    private static final int COLUMN_POI_NAME = 0;
    private static final int COLUMN_SELECTION_INPUT = 1;
    private static final ParentChildNameRowBuilder parentChildNameRowBuilder = new ParentChildNameRowBuilder();

    public ParentChildNameRow(LIValuelistelement lIValuelistelement, int n) {
        super(null, n);
        ListCell[] listCellArray = new ListCell[]{new TextListCell(Util.beautifyRotatingListEntry(lIValuelistelement.data)), new TextListCell(lIValuelistelement.getDataForSetInput())};
        this.setCells(listCellArray);
    }

    public boolean equals(Object object) {
        boolean bl = false;
        if (object instanceof ParentChildNameRow) {
            int n = ((ParentChildNameRow)object).getOffset();
            bl = this.getOffset() == n;
        }
        return bl;
    }

    public String getPOIName() {
        TextListCell textListCell = (TextListCell)this.getCell(0);
        return textListCell.getText();
    }

    public String getSelectionInput() {
        TextListCell textListCell = (TextListCell)this.getCell(1);
        return textListCell.getText();
    }

    public boolean isToRefine() {
        return false;
    }

    public static int getMaxColumns() {
        return 2;
    }

    public String getAnchor() {
        return this.getSelectionInput();
    }

    public SlidingListRowBuilder getBuilder() {
        return parentChildNameRowBuilder;
    }

    private static final class ParentChildNameRowBuilder
    implements SlidingListRowBuilder {
        private ParentChildNameRowBuilder() {
        }

        public ListRow buildListRow(LIValuelistelement lIValuelistelement, int n) {
            return new ParentChildNameRow(lIValuelistelement, n);
        }
    }
}

