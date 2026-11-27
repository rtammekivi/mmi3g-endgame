/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.slidinglist.poi;

import de.audi.atip.hmi.model.IconCell;
import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.ListRow;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.tghu.navi.app.slidinglist.NavigationSlidingListRow;
import de.audi.tghu.navi.app.slidinglist.SlidingListRowBuilder;
import de.audi.tghu.navi.app.slidinglist.poi.TooltipDataProvider;
import de.audi.tghu.navi.app.util.Util;
import org.dsi.ifc.navigation.LIValuelistelement;
import org.dsi.ifc.navigation.PosPosition;

public class TOPPOINameRow
extends NavigationSlidingListRow
implements TooltipDataProvider {
    private static final int COLUMN_ICON = 0;
    private static final int COLUMN_POI_NAME = 1;
    private static final int COLUMN_DIRECTION = 2;
    private static final int COLUMN_FORMATTED_DISTANCE = 3;
    private static final int COLUMN_SELECTION_INPUT = 4;
    private static final TOPPOINameRowBuilder parentChildNameRowBuilder = new TOPPOINameRowBuilder();
    protected boolean flagRRD = false;
    protected int longitude;
    protected int latitude;
    protected int distance;
    protected boolean childrenAvailable;

    public TOPPOINameRow(LIValuelistelement lIValuelistelement, int n) {
        super(null, n);
        this.longitude = lIValuelistelement.longitude;
        this.latitude = lIValuelistelement.latitude;
        this.childrenAvailable = lIValuelistelement.isToRefine() && lIValuelistelement.isValidDestination();
        int n2 = Util.getVehicleHeading();
        PosPosition posPosition = Util.getVehiclePosition();
        int n3 = Util.resolvePOIIconRessourceID(lIValuelistelement.getIconIndex(), lIValuelistelement.getSubIconIndex());
        IconCell iconCell = new IconCell(n3);
        TextListCell textListCell = new TextListCell(Util.beautifyRotatingListEntry(lIValuelistelement.data));
        int n4 = Util.computeAbsoluteDirection(posPosition, lIValuelistelement.longitude, lIValuelistelement.latitude);
        IntegerListCell integerListCell = new IntegerListCell(Util.convertRotatingDirection(n4, n2));
        this.distance = Util.computeAirDistance(posPosition.longitude, posPosition.latitude, lIValuelistelement.longitude, lIValuelistelement.latitude);
        TextListCell textListCell2 = new TextListCell(Util.formatDistance(this.distance, 1));
        TextListCell textListCell3 = new TextListCell(lIValuelistelement.getDataForSetInput());
        ListCell[] listCellArray = new ListCell[]{iconCell, textListCell, integerListCell, textListCell2, textListCell3};
        this.setCells(listCellArray);
    }

    public boolean equals(Object object) {
        boolean bl = false;
        if (object instanceof TOPPOINameRow) {
            int n = ((TOPPOINameRow)object).getOffset();
            bl = this.getOffset() == n;
        }
        return bl;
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
        return this.distance;
    }

    public void setAirDistance(int n) {
        this.distance = n;
        this.reformatDistance();
        if (this.flagRRD) {
            int n2 = this.getDirection();
            this.flagRRD = false;
            this.setDirection(n2);
        }
    }

    public void setRRDDistance(int n) {
        this.distance = n;
        this.reformatDistance();
        if (!this.flagRRD) {
            int n2 = this.getDirection();
            this.flagRRD = true;
            this.setDirection(n2);
        }
    }

    public void reformatDistance() {
        TextListCell textListCell = (TextListCell)this.getCell(3);
        textListCell.setText(Util.formatDistance(this.distance, 1));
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

    public int getDirection() {
        IntegerListCell integerListCell = (IntegerListCell)this.getCell(2);
        int n = integerListCell.getValue();
        if (this.flagRRD) {
            n -= 8;
        }
        return n;
    }

    public void setDirection(int n) {
        IntegerListCell integerListCell = (IntegerListCell)this.getCell(2);
        if (this.flagRRD) {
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

    public boolean areChildrenAvailable() {
        return this.childrenAvailable;
    }

    public static int getMaxColumns() {
        return 5;
    }

    public String getAnchor() {
        return this.getSelectionInput();
    }

    public SlidingListRowBuilder getBuilder() {
        return parentChildNameRowBuilder;
    }

    private static final class TOPPOINameRowBuilder
    implements SlidingListRowBuilder {
        private TOPPOINameRowBuilder() {
        }

        public ListRow buildListRow(LIValuelistelement lIValuelistelement, int n) {
            return new TOPPOINameRow(lIValuelistelement, n);
        }
    }
}

