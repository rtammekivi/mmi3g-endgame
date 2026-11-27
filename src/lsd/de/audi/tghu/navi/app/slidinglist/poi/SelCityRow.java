/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.slidinglist.poi;

import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.ListRow;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.tghu.navi.app.slidinglist.LastDestinationRowBuilder;
import de.audi.tghu.navi.app.slidinglist.NavigationSlidingListRow;
import de.audi.tghu.navi.app.slidinglist.SlidingListRowBuilder;
import de.audi.tghu.navi.app.util.LocationFormatter;
import de.audi.tghu.navi.app.util.Util;
import org.dsi.ifc.navigation.LIValuelistelement;
import org.dsi.ifc.navigation.Location;

public class SelCityRow
extends NavigationSlidingListRow {
    private static final int LLD_DEFAULT = 0;
    private static final int LLD_SUBMENU = 1;
    private static final int LLD_LASTCITY = 2;
    private static final int COLUMN_CITY_NAME = 0;
    private static final int COLUMN_LLD = 1;
    private static final int COLUMN_SELECTION_INPUT = 2;
    private static final LastDestinationRowBuilder lastDestinationRowBuilder = new LastCityRowBuilder();
    private Location lastCity;

    public SelCityRow(Location location) {
        super(null, -1);
        int n = 2;
        this.lastCity = location;
        String string = LocationFormatter.formatCityTitle(location);
        this.setData(string, n, location.getTown());
    }

    public SelCityRow(LIValuelistelement lIValuelistelement, int n) {
        super(null, n);
        int n2 = lIValuelistelement.isToRefine() ? 1 : 0;
        this.lastCity = null;
        this.setData(Util.beautifyRotatingListEntry(lIValuelistelement.data), n2, lIValuelistelement.getDataForSetInput());
    }

    private void setData(String string, int n, String string2) {
        ListCell[] listCellArray = new ListCell[]{new TextListCell(string), new IntegerListCell(n), new TextListCell(string2)};
        this.setCells(listCellArray);
    }

    public boolean equals(Object object) {
        boolean bl = false;
        if (object instanceof SelCityRow) {
            int n = ((SelCityRow)object).getOffset();
            bl = this.getOffset() == n;
        }
        return bl;
    }

    public String getCityName() {
        TextListCell textListCell = (TextListCell)this.getCell(0);
        return textListCell.getText();
    }

    public boolean isToRefine() {
        IntegerListCell integerListCell = (IntegerListCell)this.getCell(1);
        return integerListCell.getValue() == 1;
    }

    public String getSelectionInput() {
        TextListCell textListCell = (TextListCell)this.getCell(2);
        return textListCell.getText();
    }

    public Location getLastCity() {
        return this.lastCity;
    }

    public static int getMaxColumns() {
        return 3;
    }

    public String getAnchor() {
        return this.getSelectionInput();
    }

    public SlidingListRowBuilder getBuilder() {
        return lastDestinationRowBuilder;
    }

    public static final LastDestinationRowBuilder getLastDestinationRowBuilder() {
        return lastDestinationRowBuilder;
    }

    private static final class LastCityRowBuilder
    implements LastDestinationRowBuilder {
        private final int LLD_PREVIEW_DEFAULT;
        private final int LLD_PREVIEW_LASTCITY;

        private LastCityRowBuilder() {
            this.LLD_PREVIEW_DEFAULT = 0;
            this.LLD_PREVIEW_LASTCITY = 1;
        }

        public ListCell[] buildPreviewListRow(LIValuelistelement lIValuelistelement, int n) {
            String string = Util.beautifyRotatingListEntry(lIValuelistelement.data);
            return new ListCell[]{new TextListCell(string), new IntegerListCell(0)};
        }

        public ListCell[] buildPreviewListRow(Location location) {
            String string = LocationFormatter.formatCityTitle(location);
            return new ListCell[]{new TextListCell(string), new IntegerListCell(1)};
        }

        public ListRow buildListRow(LIValuelistelement lIValuelistelement, int n) {
            return new SelCityRow(lIValuelistelement, n);
        }

        public ListRow buildListRow(Location location) {
            return new SelCityRow(location);
        }
    }
}

