/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.slidinglist;

import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.ListRow;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.tghu.navi.app.slidinglist.AddressPartListRow;
import de.audi.tghu.navi.app.slidinglist.LastDestinationRowBuilder;
import de.audi.tghu.navi.app.slidinglist.NavigationSlidingListRow;
import de.audi.tghu.navi.app.util.LocationFormatter;
import org.dsi.ifc.navigation.LIValuelistelement;
import org.dsi.ifc.navigation.Location;

public class LastCityListRow
extends AddressPartListRow {
    private static final int LLD_LASTCITY = 2;
    private Location lastCity = null;
    private static final LastDestinationRowBuilder lastDestinationRowBuilder = new LastCityRowBuilder();

    public LastCityListRow(Location location) {
        super(-1);
        this.lastCity = location;
        this.setCells(LastCityListRow.buildRow(this.lastCity));
    }

    public Location getLastCity() {
        return this.lastCity;
    }

    public static ListCell[] buildRow(Location location) {
        String string = LocationFormatter.formatCityTitle(location);
        return new ListCell[]{new TextListCell(string), NavigationSlidingListRow.TRUE_LIST_CELL, new IntegerListCell(2), new TextListCell(string)};
    }

    public static final LastDestinationRowBuilder getLastDestinationRowBuilder() {
        return lastDestinationRowBuilder;
    }

    private static final class LastCityRowBuilder
    implements LastDestinationRowBuilder {
        private LastCityRowBuilder() {
        }

        public ListCell[] buildPreviewListRow(LIValuelistelement lIValuelistelement, int n) {
            return AddressPartListRow.buildRow(lIValuelistelement.getData(), lIValuelistelement.isValidDestination(), lIValuelistelement.isToRefine());
        }

        public ListCell[] buildPreviewListRow(Location location) {
            return LastCityListRow.buildRow(location);
        }

        public ListRow buildListRow(LIValuelistelement lIValuelistelement, int n) {
            return new AddressPartListRow(lIValuelistelement.getData(), lIValuelistelement.isValidDestination(), lIValuelistelement.isToRefine(), n);
        }

        public ListRow buildListRow(Location location) {
            return new LastCityListRow(location);
        }
    }
}

