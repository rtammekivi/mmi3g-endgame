/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.slidinglist.poi;

import de.audi.atip.hmi.model.IconCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.ListRow;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.tghu.navi.app.slidinglist.NavigationSlidingListRow;
import de.audi.tghu.navi.app.slidinglist.SlidingListRowBuilder;
import de.audi.tghu.navi.app.util.Util;
import org.dsi.ifc.navigation.LIValuelistelement;

public class ParentChildCategoryRow
extends NavigationSlidingListRow {
    private static final int COLUMN_ICON = 0;
    private static final int COLUMN_CATEGORY_NAME = 1;
    private static final int COLUMN_SELECTION_INPUT = 2;
    private static final ParentChildCategoryRowBuilder parentChildCategoryRowBuilder = new ParentChildCategoryRowBuilder();

    public ParentChildCategoryRow(LIValuelistelement lIValuelistelement, int n) {
        super(null, n);
        int n2 = Util.resolvePOIIconRessourceID(lIValuelistelement.getIconIndex(), lIValuelistelement.getSubIconIndex());
        ListCell[] listCellArray = new ListCell[]{new IconCell(n2), new TextListCell(Util.beautifyRotatingListEntry(lIValuelistelement.data)), new TextListCell(lIValuelistelement.getDataForSetInput())};
        this.setCells(listCellArray);
    }

    public boolean equals(Object object) {
        boolean bl = false;
        if (object instanceof ParentChildCategoryRow) {
            int n = ((ParentChildCategoryRow)object).getOffset();
            bl = this.getOffset() == n;
        }
        return bl;
    }

    public int getIcon() {
        IconCell iconCell = (IconCell)this.getCell(0);
        return iconCell.getResourceId();
    }

    public String getCategoryName() {
        TextListCell textListCell = (TextListCell)this.getCell(1);
        return textListCell.getText();
    }

    public String getSelectionInput() {
        TextListCell textListCell = (TextListCell)this.getCell(2);
        return textListCell.getText();
    }

    public static int getMaxColumns() {
        return 3;
    }

    public String getAnchor() {
        return this.getSelectionInput();
    }

    public SlidingListRowBuilder getBuilder() {
        return parentChildCategoryRowBuilder;
    }

    private static final class ParentChildCategoryRowBuilder
    implements SlidingListRowBuilder {
        private ParentChildCategoryRowBuilder() {
        }

        public ListRow buildListRow(LIValuelistelement lIValuelistelement, int n) {
            return new ParentChildCategoryRow(lIValuelistelement, n);
        }
    }
}

