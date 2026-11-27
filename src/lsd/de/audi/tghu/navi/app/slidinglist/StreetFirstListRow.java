/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.slidinglist;

import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.ListRow;
import de.audi.atip.hmi.model.TextListCell;
import org.dsi.ifc.navigation.Location;

public class StreetFirstListRow
extends ListRow
implements Comparable {
    private static final int COLUMN_TOWN = 1;
    private Location location;
    private boolean lastDestination;

    public StreetFirstListRow(String string, Location location, boolean bl) {
        super(new ListCell[]{new IntegerListCell(0), new TextListCell(string)});
        this.location = location;
        this.lastDestination = bl;
    }

    public boolean isLastDestination() {
        return this.lastDestination;
    }

    public Location getLocation() {
        return this.location;
    }

    public String getTown() {
        return ((TextListCell)this.getCell(1)).getText();
    }

    public boolean equals(Object object) {
        if (!(object instanceof StreetFirstListRow)) {
            return false;
        }
        StreetFirstListRow streetFirstListRow = (StreetFirstListRow)object;
        return this.getTown().equals(streetFirstListRow.getTown()) && this.isLastDestination() == streetFirstListRow.isLastDestination();
    }

    public int compareTo(Object object) {
        if (!(object instanceof StreetFirstListRow)) {
            return -1;
        }
        StreetFirstListRow streetFirstListRow = (StreetFirstListRow)object;
        if (this.isLastDestination()) {
            if (streetFirstListRow.isLastDestination()) {
                return this.getTown().compareTo(streetFirstListRow.getTown());
            }
            return 1;
        }
        if (streetFirstListRow.isLastDestination()) {
            return -1;
        }
        return this.getTown().compareTo(streetFirstListRow.getTown());
    }

    public static int getMaxColumns() {
        return 2;
    }
}

