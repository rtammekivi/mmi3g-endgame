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

public class AmbiguousSelCityRow
extends NavigationSlidingListRow {
    private static final int COLUMN_CITY_NAME = 0;
    private static final int COLUMN_SELECTION_INPUT = 1;
    private static final AmbiguousSelCityRowBuilder ambiguousSelCityRowBuilder = new AmbiguousSelCityRowBuilder();

    public AmbiguousSelCityRow(LIValuelistelement lIValuelistelement, int n) {
        super(null, n);
        ListCell[] listCellArray = new ListCell[]{new TextListCell(Util.beautifyRotatingListEntry(lIValuelistelement.data)), new TextListCell(lIValuelistelement.getDataForSetInput())};
        this.setCells(listCellArray);
    }

    public boolean equals(Object object) {
        boolean bl = false;
        if (object instanceof AmbiguousSelCityRow) {
            int n = ((AmbiguousSelCityRow)object).getOffset();
            bl = this.getOffset() == n;
        }
        return bl;
    }

    public String getCityName() {
        TextListCell textListCell = (TextListCell)this.getCell(0);
        return textListCell.getText();
    }

    public String getSelectionInput() {
        TextListCell textListCell = (TextListCell)this.getCell(1);
        return textListCell.getText();
    }

    public static int getMaxColumns() {
        return 2;
    }

    public String getAnchor() {
        return this.getSelectionInput();
    }

    public SlidingListRowBuilder getBuilder() {
        return ambiguousSelCityRowBuilder;
    }

    private static final class AmbiguousSelCityRowBuilder
    implements SlidingListRowBuilder {
        private AmbiguousSelCityRowBuilder() {
        }

        public ListRow buildListRow(LIValuelistelement lIValuelistelement, int n) {
            return new AmbiguousSelCityRow(lIValuelistelement, n);
        }
    }
}

