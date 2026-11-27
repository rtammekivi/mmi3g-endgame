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
import de.audi.tghu.navi.app.util.Util;
import org.dsi.ifc.navigation.LIValuelistelement;

public class POINameUniqueSearchModuleRow
extends NavigationSlidingListRow {
    protected static final int COLUMN_ICON = 0;
    protected static final int COLUMN_POI_NAME = 1;
    protected static final int COLUMN_LLD = 2;
    protected static final int COLUMN_SELECTION_INPUT = 3;
    protected static final int LLD_ICON_TEXT = 0;
    protected static final int LLD_TEXT = 1;
    private static final POINameUniqueRowBuilder poiNameUniqueRowBuilder = new POINameUniqueRowBuilder();
    protected boolean childrenAvailable;

    public POINameUniqueSearchModuleRow(LIValuelistelement lIValuelistelement, int n) {
        super(null, n);
        this.childrenAvailable = lIValuelistelement.isToRefine() && lIValuelistelement.isValidDestination();
        IconCell iconCell = null;
        IntegerListCell integerListCell = null;
        if (lIValuelistelement.getIconIndex() > 0) {
            int n2 = Util.resolvePOIIconRessourceID(lIValuelistelement.getIconIndex(), lIValuelistelement.getSubIconIndex());
            iconCell = new IconCell(n2);
            integerListCell = new IntegerListCell(0);
        } else {
            iconCell = new IconCell(-1);
            integerListCell = new IntegerListCell(1);
        }
        StringBuffer stringBuffer = new StringBuffer();
        if (!Util.isEmpty(lIValuelistelement.getTown())) {
            stringBuffer.append(lIValuelistelement.getTown());
        }
        if (!Util.isEmpty(lIValuelistelement.getStreet())) {
            if (stringBuffer.length() > 0) {
                stringBuffer.append(", ");
            }
            stringBuffer.append(lIValuelistelement.getStreet());
        }
        String string = stringBuffer.length() > 0 ? stringBuffer.toString() : lIValuelistelement.data;
        TextListCell textListCell = new TextListCell(Util.beautifyRotatingListEntry(string));
        TextListCell textListCell2 = new TextListCell(lIValuelistelement.getDataForSetInput());
        ListCell[] listCellArray = new ListCell[]{iconCell, textListCell, integerListCell, textListCell2};
        this.setCells(listCellArray);
    }

    public boolean equals(Object object) {
        boolean bl = false;
        if (object instanceof POINameUniqueSearchModuleRow) {
            int n = ((POINameUniqueSearchModuleRow)object).getOffset();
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

    public String getSelectionInput() {
        TextListCell textListCell = (TextListCell)this.getCell(3);
        return textListCell.getText();
    }

    public boolean areChildrenAvailable() {
        return this.childrenAvailable;
    }

    public static int getMaxColumns() {
        return 4;
    }

    public String getAnchor() {
        return this.getSelectionInput();
    }

    public SlidingListRowBuilder getBuilder() {
        return poiNameUniqueRowBuilder;
    }

    private static final class POINameUniqueRowBuilder
    implements SlidingListRowBuilder {
        private POINameUniqueRowBuilder() {
        }

        public ListRow buildListRow(LIValuelistelement lIValuelistelement, int n) {
            return new POINameUniqueSearchModuleRow(lIValuelistelement, n);
        }
    }
}

