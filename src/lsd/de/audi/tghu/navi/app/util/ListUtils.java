/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.util;

import de.audi.atip.hmi.model.ListRow;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.atip.hmi.modelaccess.ListModelApp;
import de.audi.atip.hmi.modelaccess.SlidingListModelApp;
import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.slidinglist.AddressPartListRow;
import org.dsi.ifc.navigation.LIValuelist;

public class ListUtils {
    public static void updateList(final ListModelApp listModelApp, final LIValuelist liValuelist) {
        listModelApp.beginTransaction();
        listModelApp.clear();
        if (listModelApp.getMaxColumns() != 4) {
            listModelApp.setMaxColumns(4);
        }
        listModelApp.setMaxRows(liValuelist.getList().length);
        for (int length = liValuelist.getList().length, i = 0; i < length; ++i) {
            listModelApp.addRow(AddressPartListRow.buildRow(liValuelist.getList()[i].getData(), liValuelist.getList()[i].isValidDestination(), liValuelist.getList()[i].isToRefine()));
        }
        listModelApp.endTransaction();
    }

    public static void initializeAddressPartSlidingList(SlidingListModelApp slidingListModelApp, LIValuelist lIValuelist, long l) {
        slidingListModelApp.clear();
        int n = lIValuelist.getList().length;
        ListRow[] listRowArray = new ListRow[n];
        for (int i = 0; i < n; ++i) {
            listRowArray[i] = new AddressPartListRow(lIValuelist.getList()[i].getData(), lIValuelist.getList()[i].isValidDestination(), lIValuelist.getList()[i].isToRefine(), i);
        }
        slidingListModelApp.set(listRowArray, true, (long)n >= l, n);
    }

    public static String getListText(int n, int n2) {
        return ((TextListCell)((ListModelApp)((Object)Navigation.getModelBank().getModel(n2))).getCell(n, 3)).getText();
    }
}

