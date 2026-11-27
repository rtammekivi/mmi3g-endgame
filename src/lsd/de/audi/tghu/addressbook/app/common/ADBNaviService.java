/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.addressbook.app.common;

import org.dsi.ifc.addressbook.ADBEntry;
import org.dsi.ifc.navigation.Location;

public interface ADBNaviService {
    public void navigateTo(Location var1, String var2);

    public void sdsSetAddressbookDestination(Location var1, String var2);

    public void sdsAlternativeRouteGet();

    public void sdsEntryNavigate();

    public void registerHandler(LocationInputHandler var1, ADBEntry var2, short var3);

    public void registerHandler(LocationInputHandler var1, Location var2);

    public String getLocationTitle(Location var1);

    public static interface LocationInputHandler {
        public void updateLocation(Location var1);

        public void sessionClosed();
    }
}

