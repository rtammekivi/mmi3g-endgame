/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.slidinglist.poi;

import de.audi.atip.hmi.model.IconCell;
import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.ListRow;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.slidinglist.poi.TooltipDataProvider;
import de.audi.tghu.navi.app.util.Util;
import org.dsi.ifc.navigation.LIValuelistelement;
import org.dsi.ifc.navigation.PosPosition;

public class PetrolStationRow
extends ListRow
implements TooltipDataProvider {
    private static final int COLUMN_ICON = 0;
    private static final int COLUMN_POI_NAME = 1;
    private static final int COLUMN_DIRECTION = 2;
    private static final int COLUMN_FORMATTED_DISTANCE = 3;
    private static final int COLUMN_SELECTION_INPUT = 4;
    private static final int COLUMN_FLAG_RRD = 5;
    private static final int COLUMN_LONGITUDE = 6;
    private static final int COLUMN_LATITUDE = 7;
    private static final int COLUMN_DISTANCE = 8;

    public PetrolStationRow(LIValuelistelement lIValuelistelement) {
        int n = Util.getVehicleHeading();
        PosPosition posPosition = Util.getVehiclePosition();
        int n2 = Util.resolvePOIIconRessourceID(lIValuelistelement.getIconIndex(), lIValuelistelement.getSubIconIndex());
        IconCell iconCell = new IconCell(n2);
        TextListCell textListCell = new TextListCell(Util.beautifyRotatingListEntry(lIValuelistelement.data));
        int n3 = Util.computeAbsoluteDirection(posPosition, lIValuelistelement.longitude, lIValuelistelement.latitude);
        IntegerListCell integerListCell = new IntegerListCell(Util.convertRotatingDirection(n3, n));
        int n4 = Util.computeAirDistance(posPosition.longitude, posPosition.latitude, lIValuelistelement.longitude, lIValuelistelement.latitude);
        TextListCell textListCell2 = new TextListCell(Util.formatDistance(n4, 1));
        IntegerListCell integerListCell2 = new IntegerListCell(n4);
        TextListCell textListCell3 = new TextListCell(lIValuelistelement.getDataForSetInput());
        IntegerListCell integerListCell3 = new IntegerListCell(0);
        IntegerListCell integerListCell4 = new IntegerListCell(lIValuelistelement.longitude);
        IntegerListCell integerListCell5 = new IntegerListCell(lIValuelistelement.latitude);
        this.cells = new ListCell[]{iconCell, textListCell, integerListCell, textListCell2, textListCell3, integerListCell3, integerListCell4, integerListCell5, integerListCell2};
    }

    public PetrolStationRow() {
        this.cells = null;
    }

    public PetrolStationRow(ListCell[] listCellArray) {
        this.setCells(listCellArray);
    }

    public boolean equals(Object object) {
        boolean bl = false;
        if (object instanceof PetrolStationRow) {
            bl = this == object;
        }
        return bl;
    }

    public void setCells(ListCell[] listCellArray) {
        if (listCellArray != null && listCellArray.length == PetrolStationRow.getMaxColumns()) {
            this.cells = listCellArray;
        } else {
            Navigation.getLogChannel().log(10000, 263944, (Object)listCellArray);
        }
    }

    public int getIcon() {
        IconCell iconCell = (IconCell)this.getCell(0);
        return iconCell.getResourceId();
    }

    public String getPOIName() {
        TextListCell textListCell = (TextListCell)this.getCell(1);
        return textListCell.getText();
    }

    public int getDistance() {
        IntegerListCell integerListCell = (IntegerListCell)this.getCell(8);
        return integerListCell.getValue();
    }

    private void setDistance(int n) {
        IntegerListCell integerListCell = (IntegerListCell)this.getCell(8);
        integerListCell.setValue(n);
    }

    public void setAirDistance(int n) {
        this.setDistance(n);
        this.reformatDistance();
        if (this.isMarkedAsRRD()) {
            int n2 = this.getDirection();
            this.setFlagRRD(false);
            this.setDirection(n2);
        }
    }

    public void setRRDDistance(int n) {
        this.setDistance(n);
        this.reformatDistance();
        if (!this.isMarkedAsRRD()) {
            int n2 = this.getDirection();
            this.setFlagRRD(true);
            this.setDirection(n2);
        }
    }

    public void reformatDistance() {
        int n = this.getDistance();
        TextListCell textListCell = (TextListCell)this.getCell(3);
        textListCell.setText(Util.formatDistance(n, 1));
    }

    public boolean isMarkedAsRRD() {
        IntegerListCell integerListCell = (IntegerListCell)this.getCell(5);
        int n = integerListCell.getValue();
        return n != 0;
    }

    public void setFlagRRD(boolean bl) {
        IntegerListCell integerListCell = (IntegerListCell)this.getCell(5);
        integerListCell.setValue(bl ? 1 : 0);
    }

    public int getLatitude() {
        IntegerListCell integerListCell = (IntegerListCell)this.getCell(7);
        return integerListCell.getValue();
    }

    public int getLongitude() {
        IntegerListCell integerListCell = (IntegerListCell)this.getCell(6);
        return integerListCell.getValue();
    }

    public int getDirection() {
        IntegerListCell integerListCell = (IntegerListCell)this.getCell(2);
        int n = integerListCell.getValue();
        if (this.isMarkedAsRRD()) {
            n -= 8;
        }
        return n;
    }

    public void setDirection(int n) {
        IntegerListCell integerListCell = (IntegerListCell)this.getCell(2);
        if (this.isMarkedAsRRD()) {
            n += 8;
        }
        integerListCell.setValue(n);
    }

    public boolean isToRefine() {
        return false;
    }

    public String getSelectionInput() {
        TextListCell textListCell = (TextListCell)this.getCell(4);
        return textListCell.getText();
    }

    public static int getMaxColumns() {
        return 9;
    }
}

