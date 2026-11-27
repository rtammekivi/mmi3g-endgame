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

public class TelListRow
extends NavigationSlidingListRow {
    private static final int COLUMN_ICON = 0;
    private static final int COLUMN_TEL_NUMBER = 1;
    private static final int COLUMN_LLD = 2;
    private static final int LLD_ICONTEXT = 0;
    private static final int LLD_SUBMENU = 1;
    private static final int LLD_TEXT = 2;
    private static final TelListRowBuilder telListRowBuilder = new TelListRowBuilder();
    protected boolean childrenAvailable;

    public TelListRow(LIValuelistelement lIValuelistelement, int n) {
        super(null, n);
        IconCell iconCell;
        IntegerListCell integerListCell;
        this.childrenAvailable = lIValuelistelement.isToRefine() && lIValuelistelement.isValidDestination();
        if (lIValuelistelement.isValidDestination()) {
            if (lIValuelistelement.getIconIndex() > 0) {
                int n2 = Util.resolvePOIIconRessourceID(lIValuelistelement.getIconIndex(), lIValuelistelement.getSubIconIndex());
                iconCell = new IconCell(n2);
                integerListCell = new IntegerListCell(0);
            } else {
                iconCell = new IconCell(-1);
                integerListCell = new IntegerListCell(2);
            }
        } else {
            iconCell = new IconCell(-1);
            integerListCell = new IntegerListCell(1);
        }
        TextListCell textListCell = new TextListCell(Util.beautifyRotatingListEntry(lIValuelistelement.data));
        ListCell[] listCellArray = new ListCell[]{iconCell, textListCell, integerListCell};
        this.setCells(listCellArray);
    }

    public boolean equals(Object object) {
        boolean bl = false;
        if (object instanceof TelListRow) {
            int n = ((TelListRow)object).getOffset();
            bl = this.getOffset() == n;
        }
        return bl;
    }

    public boolean isToRefine() {
        IntegerListCell integerListCell = (IntegerListCell)this.getCell(2);
        return integerListCell.getValue() == 1;
    }

    public int getIcon() {
        IconCell iconCell = (IconCell)this.getCell(0);
        return iconCell.getResourceId();
    }

    public String getTelNumber() {
        TextListCell textListCell = (TextListCell)this.getCell(1);
        return textListCell.getText();
    }

    public String getSelectionInput() {
        return this.getTelNumber();
    }

    public boolean areChildrenAvailable() {
        return this.childrenAvailable;
    }

    public static int getMaxColumns() {
        return 3;
    }

    public String getAnchor() {
        return this.getSelectionInput();
    }

    public SlidingListRowBuilder getBuilder() {
        return telListRowBuilder;
    }

    private static final class TelListRowBuilder
    implements SlidingListRowBuilder {
        private TelListRowBuilder() {
        }

        public ListRow buildListRow(LIValuelistelement lIValuelistelement, int n) {
            return new TelListRow(lIValuelistelement, n);
        }
    }
}

