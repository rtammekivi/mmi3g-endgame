// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.navi.app.sds;

import de.audi.tghu.navi.app.Navigation;
import org.dsi.ifc.navigation.PosPosition;
import de.audi.tghu.navi.app.poi.POIContext;
import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.atip.hmi.model.IconCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.tghu.navi.app.util.Util;
import de.audi.tghu.navi.app.poi.POIContextManager;
import de.audi.tghu.navi.app.slidinglist.poi.DistanceDifferentiationRow;
import de.audi.atip.hmi.model.ListRow;
import de.audi.tghu.navi.app.sds.POIPLFEntry;

public class SDSPOINameRow extends ListRow implements DistanceDifferentiationRow
{
    private static final int LLD_NAME = 0;
    private static final int LLD_ICON_NAME = 1;
    private static final int LLD_ICON_NAME_DIST = 2;
    private static final int LLD_ICON_NAME_DIR_DIST = 3;
    private static final int COLUMN_ICON = 0;
    private static final int COLUMN_POI_NAME = 1;
    private static final int COLUMN_DIRECTION = 2;
    private static final int COLUMN_FORMATTED_DISTANCE = 3;
    private static final int COLUMN_LLD = 4;
    private static final int COLUMN_FLAG_RRD = 5;
    private static final int COLUMN_LONGITUDE = 6;
    private static final int COLUMN_LATITUDE = 7;
    private static final int COLUMN_DISTANCE = 8;
    
    public SDSPOINameRow(final POIPLFEntry poiplfEntry, final int n) {
        final POIContext currentContext = POIContextManager.getInstance().getCurrentContext();
        int resolvePOIIconRessourceID = -1;
        int convertRotatingDirection = 0;
        int n2 = 0;
        int n3;
        if (n == -1) {
            n3 = 0;
        }
        else {
            final int n4 = (n != 0) ? n : poiplfEntry.getIconIndex();
            resolvePOIIconRessourceID = Util.resolvePOIIconRessourceID(n4, poiplfEntry.getIconSubindex());
            if (!poiplfEntry.hasValidCoordinates()) {
                n3 = 1;
            }
            else {
                final int poiInputType = currentContext.getPOIInputType();
                switch (poiInputType) {
                    case 5:
                    case 6:
                    case 9: {
                        final int vehicleHeading = Util.getVehicleHeading();
                        final PosPosition vehiclePosition = Util.getVehiclePosition();
                        final int computeAbsoluteDirection = Util.computeAbsoluteDirection(vehiclePosition, poiplfEntry.getLongitude(), poiplfEntry.getLatitude());
                        convertRotatingDirection = Util.convertRotatingDirection(computeAbsoluteDirection, vehicleHeading);
                        n2 = Util.computeAirDistance(vehiclePosition.longitude, vehiclePosition.latitude, poiplfEntry.getLongitude(), poiplfEntry.getLatitude());
                        n3 = 3;
                        break;
                    }
                    case 4: {
                        n2 = poiplfEntry.getDistance();
                        n3 = 2;
                        break;
                    }
                    case 3:
                    case 7: {
                        n3 = 1;
                        break;
                    }
                    default: {
                        n3 = 1;
                        break;
                    }
                }
            }
        }
        final IconCell cell0 = new IconCell(resolvePOIIconRessourceID);
        final TextListCell cell1 = new TextListCell(poiplfEntry.getOrtho());
        final IntegerListCell cell2 = new IntegerListCell(convertRotatingDirection);
        final TextListCell cell3 = new TextListCell(Util.formatDistance(n2, 1));
        final IntegerListCell cell4 = new IntegerListCell(n3);
        final IntegerListCell cell5 = new IntegerListCell(0);
        final IntegerListCell cell6 = new IntegerListCell(poiplfEntry.getLongitude());
        final IntegerListCell cell7 = new IntegerListCell(poiplfEntry.getLatitude());
        final IntegerListCell cell8 = new IntegerListCell(n2);
        super.cells = new ListCell[] { cell0, cell1, cell2, cell3, cell4, cell5, cell6, cell7, cell8 };
    }
    
    public SDSPOINameRow() {
        super.cells = null;
    }
    
    public SDSPOINameRow(final ListCell[] cells) {
        this.setCells(cells);
    }
    
    public boolean equals(final Object o) {
        boolean b = false;
        if (o instanceof SDSPOINameRow) {
            b = (this == o);
        }
        return b;
    }
    
    public void setCells(final ListCell[] cells) {
        if (cells != null && cells.length == getMaxColumns()) {
            super.cells = cells;
        }
        else {
            Navigation.getLogChannel().log(10000, 263917, cells);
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
    
    private void setDistance(final int value) {
        IntegerListCell integerListCell3;
        (integerListCell3 = (IntegerListCell)this.getCell(8)).setValue(value);
    }
    
    public void setAirDistance(final int distance) {
        this.setDistance(distance);
        this.reformatDistance();
        if (this.isMarkedAsRRD()) {
            final int direction = this.getDirection();
            this.setFlagRRD(false);
            this.setDirection(direction);
        }
    }
    
    public void setRRDDistance(final int distance) {
        this.setDistance(distance);
        this.reformatDistance();
        if (!this.isMarkedAsRRD()) {
            final int direction = this.getDirection();
            this.setFlagRRD(true);
            this.setDirection(direction);
        }
    }
    
    public void reformatDistance() {
        final int distance = this.getDistance();
        TextListCell textListCell;
        (textListCell = (TextListCell)this.getCell(3)).setText(Util.formatDistance(distance, 1));
    }
    
    public boolean isMarkedAsRRD() {
        IntegerListCell integerListCell = (IntegerListCell)this.getCell(5);
        int n = integerListCell.getValue();
        return n != 0;
    }
    
    public void setFlagRRD(final boolean value) {
        IntegerListCell integerListCell2;
        (integerListCell2 = (IntegerListCell)this.getCell(5)).setValue(value ? 1 : 0);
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
    
    public void setDirection(final int n) {
        final IntegerListCell integerListCell = (IntegerListCell)this.getCell(2);
        int value = n;
        if (this.isMarkedAsRRD()) {
            value += 8;
        }
        integerListCell.setValue(value);
    }
    
    public int getLLD() {
        IntegerListCell integerListCell = (IntegerListCell)this.getCell(4);
        return integerListCell.getValue();
    }
    
    public void setLLD(final int value) {
        IntegerListCell integerListCell1;
        (integerListCell1 = (IntegerListCell)this.getCell(4)).setValue(value);
    }
    
    public boolean isToRefine() {
        return false;
    }
    
    public boolean hasValidCoordinates() {
        return this.getLLD() == 3;
    }
    
    public static int getMaxColumns() {
        return 9;
    }
}
