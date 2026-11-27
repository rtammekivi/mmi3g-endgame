/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.info.app.tmc;

import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.ListRow;
import de.audi.atip.hmi.model.LongListCell;
import de.audi.atip.hmi.model.ObjectListCell;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.atip.interapp.icon.ExtRenderingInfo;
import de.audi.tghu.info.app.tmc.TMCCalculationHelper;
import de.audi.tghu.info.app.tmc.TMCConst;
import de.audi.tghu.info.app.tmc.TMCListRowBuilder;
import org.dsi.ifc.tmc.TmcMessageExt;

public class TMCDirectionRow
extends ListRow {
    public static final int FORMAT_CELL = 0;
    public static final int MSG_ID_CELL = 7;
    public static final int LOCATION_1_CELL = 2;
    public static final int LOCATION_2_CELL = 4;
    public static final int DISTANCE_CELL = 5;
    public static final int DIRECTION_CELL = 6;
    public static final int ROW_NUMBER_OF_CELLS = 9;
    public static final int MESSAGE_OBJECT_CELL = 8;
    private boolean isFirstMessageNotOnRoute;
    private ExtRenderingInfo renderingInfo;

    public TMCDirectionRow() {
        super(new ListCell[9]);
    }

    public TMCDirectionRow(long l, long l2, int n, int n2, ExtRenderingInfo extRenderingInfo, TmcMessageExt tmcMessageExt, boolean bl) {
        super(new ListCell[]{new IntegerListCell(TMCDirectionRow.getFormat(tmcMessageExt, extRenderingInfo, l2, n)), TMCListRowBuilder.getRoadIcon(tmcMessageExt, extRenderingInfo), new TextListCell(TMCListRowBuilder.getDirection(tmcMessageExt, extRenderingInfo)), new IntegerListCell(TMCListRowBuilder.getArrowIcon(tmcMessageExt)), new TextListCell(tmcMessageExt.getDirectionOfRoad2()), new TextListCell(TMCCalculationHelper.calculateDistance(TMCDirectionRow.getDistance(l2, n, tmcMessageExt))), new IntegerListCell(n2), new LongListCell(l), new ObjectListCell(tmcMessageExt)});
        this.isFirstMessageNotOnRoute = bl;
        this.renderingInfo = extRenderingInfo;
    }

    private static int getDistance(long l, int n, TmcMessageExt tmcMessageExt) {
        if (TMCConst.isNarVariant()) {
            if (tmcMessageExt.onRoute) {
                return (int)(l - tmcMessageExt.distanceToEvent);
            }
            return n;
        }
        return 0;
    }

    private static int getFormat(TmcMessageExt tmcMessageExt, ExtRenderingInfo extRenderingInfo, long l, int n) {
        if (TMCConst.isNarVariant()) {
            return TMCDirectionRow.getNarFormat(tmcMessageExt, extRenderingInfo, l, n);
        }
        return TMCDirectionRow.getDefaultFormat(tmcMessageExt, extRenderingInfo);
    }

    private static int getDefaultFormat(TmcMessageExt tmcMessageExt, ExtRenderingInfo extRenderingInfo) {
        int n;
        if (extRenderingInfo == null) {
            n = 0;
        } else {
            n = 2;
        }
        int n2;
        if (tmcMessageExt.directionOfRoad2 != null && !tmcMessageExt.directionOfRoad2.equals("")) {
            n2 = 1;
        } else {
            n2 = 0;
        }
        switch (n | n2) {
            case 0: {
                return 2;
            }
            case 1: {
                return 3;
            }
            case 2: {
                return 1;
            }
            case 3: {
                return 0;
            }
        }
        return 0;
    }

    private static int getNarFormat(TmcMessageExt tmcMessageExt, ExtRenderingInfo extRenderingInfo, long l, int n) {
        if (extRenderingInfo == null) {
            if (TMCCalculationHelper.calculateDistance(TMCDirectionRow.getDistance(l, n, tmcMessageExt)).equals("") || tmcMessageExt.isIsArea()) {
                return 9;
            }
            if (tmcMessageExt.isOnRoute()) {
                return 11;
            }
            return 7;
        }
        if (TMCCalculationHelper.calculateDistance(TMCDirectionRow.getDistance(l, n, tmcMessageExt)).equals("") || tmcMessageExt.isIsArea()) {
            return 8;
        }
        if (tmcMessageExt.isOnRoute()) {
            return 10;
        }
        return 6;
    }

    public boolean isFirstMessageNotOnRoute() {
        return this.isFirstMessageNotOnRoute;
    }

    public long getMsgID() {
        LongListCell longListCell = (LongListCell)this.getCell(7);
        if (longListCell == null) {
            return 0L;
        }
        return longListCell.getValue();
    }

    public String getLocation1() {
        TextListCell textListCell = (TextListCell)this.getCell(2);
        String string = textListCell.getText();
        if (string == null) {
            return "";
        }
        return string;
    }

    public String getLocation2() {
        TextListCell textListCell = (TextListCell)this.getCell(4);
        String string = textListCell.getText();
        if (string == null) {
            return "";
        }
        return string;
    }

    public String getDistance() {
        TextListCell textListCell = (TextListCell)this.getCell(5);
        String string = textListCell.getText();
        if (string == null) {
            return "";
        }
        return string;
    }

    public TmcMessageExt getMessageObject() {
        ObjectListCell objectListCell = (ObjectListCell)this.getCell(8);
        return (TmcMessageExt)objectListCell.value;
    }

    public void updateDistanceAndDirection(long l, int n, int n2) {
        IntegerListCell integerListCell = (IntegerListCell)this.getCell(0);
        integerListCell.setValue(TMCDirectionRow.getFormat(this.getMessageObject(), this.renderingInfo, l, n));
        TextListCell textListCell = (TextListCell)this.getCell(5);
        textListCell.setText("" + TMCCalculationHelper.calculateDistance(this.getDistance(l, n, this.getMessageObject())));
        IntegerListCell integerListCell2 = (IntegerListCell)this.getCell(6);
        integerListCell2.setValue(n2);
    }

    public boolean equals(Object object) {
        try {
            TMCDirectionRow tMCDirectionRow = (TMCDirectionRow)object;
            long l = ((LongListCell)this.getCell(7)).getValue();
            long l2 = ((LongListCell)tMCDirectionRow.getCell(7)).getValue();
            return l == l2;
        }
        catch (Exception exception) {
            return false;
        }
    }

    public String toString() {
        StringBuffer stringBuffer = new StringBuffer(100);
        stringBuffer.append("ID: ");
        stringBuffer.append(this.getMsgID());
        stringBuffer.append(", location1: ");
        stringBuffer.append(this.getLocation1());
        stringBuffer.append(", location2: ");
        stringBuffer.append(this.getLocation2());
        stringBuffer.append(", distance: ");
        stringBuffer.append(this.getDistance());
        return stringBuffer.toString();
    }
}

