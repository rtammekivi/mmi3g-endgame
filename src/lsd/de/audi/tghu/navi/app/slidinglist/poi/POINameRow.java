// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.navi.app.slidinglist.poi;

import org.dsi.ifc.navigation.Location;
import org.dsi.ifc.navigation.PosPosition;
import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.tghu.navi.app.poi.POIContextManager;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.atip.hmi.model.IconCell;
import de.audi.tghu.navi.app.util.Util;
import de.audi.atip.hmi.model.ListCell;
import org.dsi.ifc.navigation.LIValuelistelement;
import de.audi.tghu.navi.app.slidinglist.NavigationSlidingListRow;
import de.audi.tghu.navi.app.slidinglist.poi.TooltipDataProvider;

public abstract class POINameRow extends NavigationSlidingListRow implements TooltipDataProvider
{
    protected static final int COLUMN_ICON = 0;
    protected static final int COLUMN_POI_NAME = 1;
    protected static final int COLUMN_DIRECTION = 2;
    protected static final int COLUMN_FORMATTED_DISTANCE = 3;
    protected static final int COLUMN_LLD = 4;
    protected static final int COLUMN_SELECTION_INPUT = 5;
    protected boolean flagRRD;
    protected int longitude;
    protected int latitude;
    protected int distance;
    protected boolean childrenAvailable;
    
    public POINameRow(final LIValuelistelement liValuelistelement, final int n) {
        super(null, n);
        this.flagRRD = false;
        this.longitude = liValuelistelement.longitude;
        this.latitude = liValuelistelement.latitude;
        this.childrenAvailable = (liValuelistelement.isToRefine() && liValuelistelement.isValidDestination());
        final int vehicleHeading = Util.getVehicleHeading();
        final PosPosition vehiclePosition = Util.getVehiclePosition();
        IconCell iconCell;
        boolean b;
        if (liValuelistelement.getIconIndex() > 0) {
            final int resolvePOIIconRessourceID = Util.resolvePOIIconRessourceID(liValuelistelement.getIconIndex(), liValuelistelement.getSubIconIndex());
            iconCell = new IconCell(resolvePOIIconRessourceID);
            b = false;
        }
        else {
            iconCell = new IconCell(-1);
            b = true;
        }
        final TextListCell textListCell = new TextListCell(Util.beautifyRotatingListEntry(liValuelistelement.data));
        ListCell listCell;
        ListCell listCell2;
        final int poiInputType = POIContextManager.getInstance().getCurrentContext().getPOIInputType();
        switch (poiInputType) {
            case 5:
            case 6:
                final int computeAbsoluteDirection = Util.computeAbsoluteDirection(vehiclePosition, liValuelistelement.longitude, liValuelistelement.latitude);
                listCell = new IntegerListCell(Util.convertRotatingDirection(computeAbsoluteDirection, vehicleHeading));
                this.distance = Util.computeAirDistance(vehiclePosition.longitude, vehiclePosition.latitude, liValuelistelement.longitude, liValuelistelement.latitude);
                listCell2 = new TextListCell(Util.formatDistance(this.distance, 1));
                break;
            case 4: {
                listCell = null;
                final Location poiContext = POIContextManager.getInstance().getCurrentContext().getPOIContext();
                this.distance = Util.computeAirDistance(poiContext.getLongitude(), poiContext.getLatitude(), liValuelistelement.longitude, liValuelistelement.latitude);
                listCell2 = new TextListCell(Util.formatDistance(this.distance, 1));
                break;
            }
            default: {
                listCell = null;
                listCell2 = null;
                break;
            }
        }
        int lldType = this.getLLDType();
        if (liValuelistelement.isValidDestination()) {
            if (b) {
                lldType += this.getNoIconOffset();
            }
        }
        else {
            lldType += this.getSubmenuOffset();
        }
        final IntegerListCell lldCell = new IntegerListCell(lldType);
        final TextListCell inputCell = new TextListCell(liValuelistelement.getDataForSetInput());
        final ListCell[] cells = { iconCell, textListCell, listCell, listCell2, lldCell, inputCell };
        this.setCells(cells);
    }
    
    public boolean equals(final Object o) {
        boolean b = false;
        if (o instanceof POINameRow) {
            final int offset = ((POINameRow)o).getOffset();
            b = (this.getOffset() == offset);
        }
        return b;
    }
    
    public abstract int getLLDType();
    
    public abstract int getSubmenuOffset();
    
    public abstract int getNoIconOffset();
    
    public String getPOIName() {
        TextListCell textListCell = (TextListCell)this.getCell(1);
        return textListCell.getText();
    }
    
    public int getIcon() {
        IconCell iconCell = (IconCell)this.getCell(0);
        return iconCell.getResourceId();
    }
    
    public int getDistance() {
        return this.distance;
    }
    
    public void setRRDDistance(final int distance) {
        this.distance = distance;
        this.reformatDistance();
        if (!this.flagRRD) {
            final int direction = this.getDirection();
            this.flagRRD = true;
            this.setDirection(direction);
        }
    }
    
    public void setAirDistance(final int distance) {
        this.distance = distance;
        this.reformatDistance();
        if (this.flagRRD) {
            final int direction = this.getDirection();
            this.flagRRD = false;
            this.setDirection(direction);
        }
    }
    
    public void reformatDistance() {
        TextListCell textListCell1;
        (textListCell1 = (TextListCell)this.getCell(3)).setText(Util.formatDistance(this.distance, 1));
    }
    
    public int getDirection() {
        IntegerListCell integerListCell = (IntegerListCell)this.getCell(2);
        int n = integerListCell.getValue();
        if (this.flagRRD) {
            n -= 8;
        }
        return n;
    }
    
    public void setDirection(int value) {
        final IntegerListCell integerListCell = (IntegerListCell)this.getCell(2);
        if (this.flagRRD) {
            value += 8;
        }
        integerListCell.setValue(value);
    }
    
    public boolean isMarkedAsRRD() {
        return this.flagRRD;
    }
    
    public int getLatitude() {
        return this.latitude;
    }
    
    public int getLongitude() {
        return this.longitude;
    }
    
    public abstract boolean isToRefine();
    
    public boolean areChildrenAvailable() {
        return this.childrenAvailable;
    }
    
    public String getSelectionInput() {
        TextListCell textListCell = (TextListCell)this.getCell(5);
        return textListCell.getText();
    }
    
    public static int getMaxColumns() {
        return 6;
    }
    
    public String getAnchor() {
        return this.getSelectionInput();
    }
}
