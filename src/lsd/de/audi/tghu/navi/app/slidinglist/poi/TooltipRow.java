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
import de.audi.tghu.navi.app.slidinglist.poi.DistanceDifferentiationRow;
import de.audi.tghu.navi.app.slidinglist.poi.TooltipDataProvider;
import de.audi.tghu.navi.app.util.Util;

public class TooltipRow
extends ListRow
implements DistanceDifferentiationRow {
    protected static final int COLUMN_ICON = 0;
    protected static final int COLUMN_POI_NAME = 1;
    protected static final int COLUMN_DIRECTION = 2;
    protected static final int COLUMN_FORMATTED_DISTANCE = 3;
    protected static final int COLUMN_LLD = 4;
    public static final int LLD_IMAGETEXT = 0;
    public static final int LLD_DISTANCE = 1;
    public static final int LLD_DIRECTIONDISTANCE = 2;
    public static final int LLD_TEXT = 3;
    protected boolean flagRRD;
    protected int longitude;
    protected int latitude;
    protected int distance;

    public TooltipRow(TooltipDataProvider tooltipDataProvider, int n) {
        ListCell[] listCellArray = null;
        IntegerListCell integerListCell = new IntegerListCell(n);
        this.flagRRD = tooltipDataProvider.isMarkedAsRRD();
        this.longitude = tooltipDataProvider.getLongitude();
        this.latitude = tooltipDataProvider.getLatitude();
        this.distance = tooltipDataProvider.getDistance();
        int n2;
        switch (n) {
            case 0:
                n2 = tooltipDataProvider.getIcon();
                String string = tooltipDataProvider.getPOIName();
                IconCell iconCell = new IconCell(n2);
                TextListCell textListCell = new TextListCell(string);
                listCellArray = new ListCell[]{iconCell, textListCell, null, null, integerListCell};
                break;
            case 1:
                TextListCell textListCell2 = new TextListCell(Util.formatDistance(this.distance, 1));
                listCellArray = new ListCell[]{null, null, null, textListCell2, integerListCell};
                break;
            case 2:
                textListCell2 = new TextListCell(Util.formatDistance(this.distance, 1));
                int n3 = tooltipDataProvider.getDirection();
                if (this.flagRRD) {
                    n3 += 8;
                }
                IntegerListCell integerListCell2 = new IntegerListCell(n3);
                listCellArray = new ListCell[]{null, null, integerListCell2, textListCell2, integerListCell};
                break;
            case 3:
                string = tooltipDataProvider.getPOIName();
                textListCell = new TextListCell(string);
                listCellArray = new ListCell[]{null, textListCell, null, null, integerListCell};
                break;
            default: {
                Navigation.getLogChannel().log(100000, 263943, (Object)integerListCell);
            }
        }
        this.setCells(listCellArray);
    }

    public boolean equals(Object object) {
        boolean bl = false;
        if (object instanceof TooltipRow) {
            TooltipRow tooltipRow = (TooltipRow)object;
            bl = this.latitude == tooltipRow.latitude && this.longitude == tooltipRow.longitude;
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

    public int getLatitude() {
        return this.latitude;
    }

    public int getLongitude() {
        return this.longitude;
    }

    public static int getMaxColumns() {
        return 5;
    }
}

