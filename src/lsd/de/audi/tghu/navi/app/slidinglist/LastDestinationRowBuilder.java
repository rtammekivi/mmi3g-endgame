/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.slidinglist;

import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.ListRow;
import de.audi.tghu.navi.app.slidinglist.SlidingListRowBuilder;
import org.dsi.ifc.navigation.LIValuelistelement;
import org.dsi.ifc.navigation.Location;

public interface LastDestinationRowBuilder
extends SlidingListRowBuilder {
    public ListCell[] buildPreviewListRow(LIValuelistelement var1, int var2);

    public ListCell[] buildPreviewListRow(Location var1);

    public ListRow buildListRow(LIValuelistelement var1, int var2);

    public ListRow buildListRow(Location var1);
}

