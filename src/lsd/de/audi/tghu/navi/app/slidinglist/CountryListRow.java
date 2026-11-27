/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.slidinglist;

import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.ListRow;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.tghu.navi.app.slidinglist.NavigationSlidingListRow;
import de.audi.tghu.navi.app.slidinglist.SlidingListRowBuilder;
import org.dsi.ifc.navigation.LIValuelistelement;

public class CountryListRow
extends NavigationSlidingListRow {
    private static final SlidingListRowBuilder countrySlidingListRowBuilder = new SlidingListRowBuilder(){

        public ListRow buildListRow(LIValuelistelement lIValuelistelement, int n) {
            return new CountryListRow(lIValuelistelement.getData(), n);
        }
    };

    public CountryListRow(String string, int n) {
        super(new ListCell[]{new TextListCell(string)}, n);
    }

    public String getCountry() {
        return ((TextListCell)this.getCell(0)).getText();
    }

    public boolean equals(Object object) {
        return this.getCell(0).equals(((CountryListRow)object).getCell(0));
    }

    public SlidingListRowBuilder getBuilder() {
        return countrySlidingListRowBuilder;
    }

    public String getAnchor() {
        return this.getCountry();
    }
}

