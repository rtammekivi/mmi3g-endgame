/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.li.aih;

import de.audi.atip.log.LogChannel;
import de.audi.tghu.navi.app.RouteManager;
import de.audi.tghu.navi.app.command.CommandList;
import de.audi.tghu.navi.app.util.LocationFormatter;
import org.dsi.ifc.navigation.Location;

public abstract class AddressInputHandler {
    public abstract CommandList handleCompleteLocation(Location var1, LogChannel var2);

    protected void logRouteInformations(LogChannel logChannel, String string, Location location) {
        String string2 = LocationFormatter.formatLocationShort(location);
        logChannel.log(10000000, 263089, (Object)string, (Object)string2, (Object)RouteManager.getInstance().getCurrentRouteTypeString());
    }

    public String toString() {
        String string = this.getClass().getName();
        int n = string.lastIndexOf(46);
        if (n >= 0) {
            ++n;
        } else {
            n = 0;
        }
        return string.substring(n);
    }
}

