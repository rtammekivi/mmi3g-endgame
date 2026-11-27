/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.util;

import de.audi.atip.hmi.model.ListRow;
import de.audi.atip.hmi.modelaccess.ListModelApp;
import de.audi.atip.hmi.modelaccess.MatchspellerModelApp;
import de.audi.atip.hmi.modelaccess.SlidingListModelApp;
import de.audi.tghu.navi.app.command.DSIResponseContainer;
import de.audi.tghu.navi.app.slidinglist.LastDestinationRowBuilder;
import java.util.ArrayList;
import org.dsi.ifc.navigation.LIValuelist;
import org.dsi.ifc.navigation.LIValuelistelement;
import org.dsi.ifc.navigation.Location;

public class LastDestinationSpellerUtil {
    public static LIValuelistelement getFirstValueListElement() {
        LIValuelistelement lIValuelistelement = null;
        LIValuelist lIValuelist = DSIResponseContainer.getInstance().getLispValueList();
        LIValuelistelement[] lIValuelistelementArray;
        if (lIValuelist != null && (lIValuelistelementArray = lIValuelist.getList()) != null && lIValuelistelementArray.length > 0) {
            lIValuelistelement = lIValuelistelementArray[0];
        }
        return lIValuelistelement;
    }

    public static void refreshMatchCount(MatchspellerModelApp matchspellerModelApp) {
        int n = DSIResponseContainer.getInstance().getLispCurrentInput().length() > 0 ? 1 : 0;
        int n2 = (int)DSIResponseContainer.getInstance().getLispValueListCount();
        matchspellerModelApp.setMatchCount(n2, n);
    }

    public static void setPreviewList(final ListModelApp listModelApp, final ArrayList list, final LIValuelist liValuelist, final long n, final LastDestinationRowBuilder lastDestinationRowBuilder, final String s, final boolean b) {
        final LIValuelistelement[] list2 = liValuelist.getList();
        int size = 0;
        int n2 = 0;
        if (list != null) {
            size = list.size();
        }
        listModelApp.beginTransaction();
        listModelApp.clear();
        if (s != null && s.length() > 0) {
            for (int n3 = b ? 0 : 1; n3 < size && n2 < 4; ++n2, ++n3) {
                listModelApp.addRow(lastDestinationRowBuilder.buildPreviewListRow((Location)list.get(n3)));
            }
            for (int n4 = b ? 1 : 0; n4 < list2.length && n2 < 4; ++n2, ++n4) {
                listModelApp.addRow(lastDestinationRowBuilder.buildPreviewListRow(list2[n4], n4));
            }
        }
        listModelApp.endTransaction();
    }

    public static void set(final SlidingListModelApp slidingListModelApp, final ArrayList list, final LIValuelist liValuelist, final long n, final LastDestinationRowBuilder lastDestinationRowBuilder, final boolean b) {
        final LIValuelistelement[] list2 = liValuelist.getList();
        int n2 = 0;
        int length = list2.length;
        int size = 0;
        if (list != null) {
            size = list.size();
            length += size;
        }
        final ListRow[] array = new ListRow[length];
        if (b) {
            array[n2++] = lastDestinationRowBuilder.buildListRow(list2[0], 0);
        }
        for (int i = 0; i < size; ++i) {
            array[n2++] = lastDestinationRowBuilder.buildListRow((Location)list.get(i));
        }
        for (int j = b ? 1 : 0; j < list2.length; ++j) {
            array[n2++] = lastDestinationRowBuilder.buildListRow(list2[j], j);
        }
        slidingListModelApp.clear();
        slidingListModelApp.set(array, true, list2.length >= n, length);
    }

    public static void appendAtStart(SlidingListModelApp slidingListModelApp, ArrayList arrayList, LIValuelistelement[] lIValuelistelementArray, int n, int n2, int n3, LastDestinationRowBuilder lastDestinationRowBuilder, boolean bl) {
        boolean bl2 = n3 == 0;
        boolean bl3 = false;
        ListRow[] listRowArray;
        int n5 = 0;
        int n6 = 0;
        if (bl2) {
            if (arrayList != null) {
                n6 = arrayList.size();
            }
            listRowArray = new ListRow[n2 + n6];
            if (bl) {
                listRowArray[n5++] = lastDestinationRowBuilder.buildListRow(lIValuelistelementArray[n], n3);
                bl3 = true;
            }
            for (int n4 = 0; n4 < n6; ++n4) {
                listRowArray[n5++] = lastDestinationRowBuilder.buildListRow((Location)arrayList.get(n4));
            }
        } else {
            listRowArray = new ListRow[n2];
        }
        for (int n4 = bl3 ? 1 : 0; n4 < n2; ++n4) {
            listRowArray[n5++] = lastDestinationRowBuilder.buildListRow(lIValuelistelementArray[n + n4], n3 + n4);
        }
        slidingListModelApp.appendAtStart(listRowArray, bl2);
    }
}

