/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.slidinglist.poi;

import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.ListRow;
import de.audi.atip.hmi.model.ObjectListCell;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.slidinglist.poi.TooltipDataProvider;
import de.audi.tghu.navi.app.util.Util;
import org.dsi.ifc.google.GooglePOIValuelistElement;
import org.dsi.ifc.navigation.PosPosition;

public class GoogleListRow
extends ListRow
implements TooltipDataProvider {
    private static final int COLUMN_NAME = 0;
    private static final int COLUMN_DIRECTION = 1;
    private static final int COLUMN_FORMATTED_DISTANCE = 2;
    private static final int COLUMN_DISTANCE = 4;
    private static final int COLUMN_ENTRY = 5;
    private static final int LLD_DIRECTION_DISTANCE = 2;

    public GoogleListRow(GooglePOIValuelistElement googlePOIValuelistElement) {
        int n = Util.getVehicleHeading();
        PosPosition posPosition = Util.getVehiclePosition();
        int n2 = Util.computeAbsoluteDirection(posPosition, googlePOIValuelistElement.longitude, googlePOIValuelistElement.latitude);
        int n3 = Util.convertRotatingDirection(n2, n);
        int n4 = Util.computeAirDistance(posPosition.longitude, posPosition.latitude, googlePOIValuelistElement.longitude, googlePOIValuelistElement.latitude);
        int n5 = 2;
        ListCell[] listCellArray = new ListCell[]{new TextListCell(googlePOIValuelistElement.name), new IntegerListCell(n3), new TextListCell(Util.formatDistance(n4, 1)), new IntegerListCell(n5), new IntegerListCell(n4), new ObjectListCell(googlePOIValuelistElement)};
        this.setCells(listCellArray);
    }

    public GoogleListRow(ListCell[] listCellArray) {
        this.setCells(this.cells);
    }

    public GoogleListRow() {
        this.cells = null;
    }

    public boolean equals(Object object) {
        boolean bl = false;
        if (object instanceof GoogleListRow) {
            bl = this == object;
        }
        return bl;
    }

    public void setCells(ListCell[] listCellArray) {
        if (listCellArray != null && listCellArray.length == GoogleListRow.getMaxColumns()) {
            this.cells = listCellArray;
        } else {
            Navigation.getLogChannel().log(10000, 263945, (Object)listCellArray);
        }
    }

    public String getPOIName() {
        TextListCell textListCell = (TextListCell)this.getCell(0);
        return textListCell.getText();
    }

    public GooglePOIValuelistElement getEntry() {
        ObjectListCell objectListCell = (ObjectListCell)this.getCell(5);
        return (GooglePOIValuelistElement)objectListCell.getValue();
    }

    public static int getMaxColumns() {
        return 6;
    }

    public int getDirection() {
        IntegerListCell integerListCell = (IntegerListCell)this.getCell(1);
        int n = integerListCell.getValue();
        if (this.isMarkedAsRRD()) {
            n -= 8;
        }
        return n;
    }

    public int getDistance() {
        IntegerListCell integerListCell = (IntegerListCell)this.getCell(4);
        return integerListCell.getValue();
    }

    public int getLatitude() {
        return this.getEntry().latitude;
    }

    public int getLongitude() {
        return this.getEntry().longitude;
    }

    public boolean isMarkedAsRRD() {
        return false;
    }

    public void setAirDistance(int n) {
        this.setDistance(n);
        this.reformatDistance();
    }

    private void setDistance(int n) {
        IntegerListCell integerListCell = (IntegerListCell)this.getCell(4);
        integerListCell.setValue(n);
    }

    public void reformatDistance() {
        int n = this.getDistance();
        TextListCell textListCell = (TextListCell)this.getCell(2);
        textListCell.setText(Util.formatDistance(n, 1));
    }

    public void setDirection(int n) {
        IntegerListCell integerListCell = (IntegerListCell)this.getCell(1);
        if (this.isMarkedAsRRD()) {
            n += 8;
        }
        integerListCell.setValue(n);
    }

    public void setRRDDistance(int n) {
        this.setAirDistance(n);
    }

    public int getIcon() {
        return -1;
    }

    public boolean isToRefine() {
        return false;
    }
}

