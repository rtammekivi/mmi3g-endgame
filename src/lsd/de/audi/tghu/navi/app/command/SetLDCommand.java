/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command;

import de.audi.tghu.navi.app.RouteManager;
import de.audi.tghu.navi.app.command.Command;
import de.audi.tghu.navi.app.command.LISetCurrentLDCommand;
import de.audi.tghu.navi.app.util.LocationFormatter;
import org.dsi.ifc.navigation.Location;
import org.dsi.ifc.navigation.Route;

public class SetLDCommand
extends LISetCurrentLDCommand {
    public static final int INDEX_FINAL_DESTINATION = -1;
    private int routeType;
    private int index;

    public SetLDCommand() {
        this(0, -1);
    }

    public SetLDCommand(int n, int n2) {
        this.routeType = n;
        this.index = n2;
    }

    public void execute() {
        Route route = RouteManager.getInstance().getRoute(this.routeType);
        int n = RouteManager.getInstance().getRouteLength(this.routeType);
        if (this.index == -1) {
            this.index = n - 1;
        }
        if (0 <= this.index && this.index < n) {
            Location location = route.getDestinationAtPosition(this.index).getRouteLocation();
            this.setLocation(location);
            Command.logChannel.log(10000000, 262540, (Object)LocationFormatter.formatLocationShort(location));
            super.execute();
        } else {
            Command.logChannel.log(100000, 262541, (long)this.index, (long)n);
            this.getCommandList().commandFinished();
        }
    }
}

