/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command;

import de.audi.atip.hmi.modelaccess.SlidingListModelApp;
import de.audi.tghu.navi.app.command.LISPRequestValueList;
import de.audi.tghu.navi.app.slidinglist.LastDestinationRowBuilder;
import de.audi.tghu.navi.app.util.LastDestinationSpellerUtil;
import java.util.ArrayList;
import org.dsi.ifc.navigation.LIValuelistelement;

public class LISPRequestValueListLD
extends LISPRequestValueList {
    private boolean fullMatch;
    private ArrayList lastDestinations;

    public LISPRequestValueListLD(String string, boolean bl, int n, SlidingListModelApp slidingListModelApp, LastDestinationRowBuilder lastDestinationRowBuilder, ArrayList arrayList, boolean bl2) {
        super(string, bl, n, slidingListModelApp, lastDestinationRowBuilder);
        this.lastDestinations = arrayList;
        this.fullMatch = bl2;
    }

    protected void appendAtStart(LIValuelistelement[] lIValuelistelementArray, int n, int n2, int n3) {
        LastDestinationSpellerUtil.appendAtStart(this.list, this.lastDestinations, lIValuelistelementArray, n, n2, n3, (LastDestinationRowBuilder)this.constructor, this.fullMatch);
    }
}

