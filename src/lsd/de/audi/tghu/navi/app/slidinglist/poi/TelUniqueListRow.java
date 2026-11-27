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

public class TelUniqueListRow
extends NavigationSlidingListRow {
    private static final int COLUMN_ICON = 0;
    private static final int COLUMN_ENTRY_NAME = 1;
    private static final int COLUMN_SELECTION_INPUT = 3;
    private static final int LLD_ICON_TEXT = 0;
    private static final int LLD_TEXT = 1;
    private static final TelUniqueListRowBuilder telUniqueListRowBuilder = new TelUniqueListRowBuilder();
    protected boolean childrenAvailable;

    public TelUniqueListRow(LIValuelistelement lIValuelistelement, int n) {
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
        TextListCell textListCell = new TextListCell(Util.beautifyRotatingListEntry(lIValuelistelement.data));
        TextListCell textListCell2 = new TextListCell(lIValuelistelement.getDataForSetInput());
        ListCell[] listCellArray = new ListCell[]{iconCell, textListCell, integerListCell, textListCell2};
        this.setCells(listCellArray);
    }

    public boolean equals(Object object) {
        boolean bl = false;
        if (object instanceof TelUniqueListRow) {
            int n = ((TelUniqueListRow)object).getOffset();
            bl = this.getOffset() == n;
        }
        return bl;
    }

    public int getIcon() {
        IconCell iconCell = (IconCell)this.getCell(0);
        return iconCell.getResourceId();
    }

    public String getEntryName() {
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
        return telUniqueListRowBuilder;
    }

    private static final class TelUniqueListRowBuilder
    implements SlidingListRowBuilder {
        private TelUniqueListRowBuilder() {
        }

        public ListRow buildListRow(LIValuelistelement lIValuelistelement, int n) {
            return new TelUniqueListRow(lIValuelistelement, n);
        }
    }
}

