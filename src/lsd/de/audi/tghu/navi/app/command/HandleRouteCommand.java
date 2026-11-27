/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command;

import de.audi.tghu.navi.app.RouteManager;
import de.audi.tghu.navi.app.command.Command;
import de.audi.tghu.navi.app.command.CommandList;
import de.audi.tghu.navi.app.command.DSIResponseContainer;
import de.audi.tghu.navi.app.command.LIGetCurrentStateCommand;
import de.audi.tghu.navi.app.command.LISetCurrentLDCommand;
import de.audi.tghu.navi.app.util.RouteUtil;
import org.dsi.ifc.navigation.Location;
import org.dsi.ifc.navigation.Route;

public class HandleRouteCommand
extends Command {
    public void execute() {
        Route route = DSIResponseContainer.getInstance().getRmPersistentRoute();
        RouteManager.getInstance().initializeRoute(0, route);
        RouteManager.getInstance().setInitialRouteType(0);
        Command.logChannel.log(10000000, "HandleRouteCommand#execute() - route: %1", (Object)RouteUtil.formatRouteShort(route));
        CommandList commandList = new CommandList();
        Location location = null;
        switch (RouteUtil.getRouteLength(route)) {
            case 0: {
                commandList.add(new LIGetCurrentStateCommand());
                break;
            }
            case 1: {
                location = route.getDestinationAtPosition(0).getRouteLocation();
                commandList.add(new LISetCurrentLDCommand(location));
                break;
            }
            default: {
                int n = (int)route.getIndexOfCurrentDestination();
                if (n < 0) {
                    n = 0;
                }
                location = route.getDestinationAtPosition(n).getRouteLocation();
                commandList.add(new LISetCurrentLDCommand(location));
            }
        }
        this.getCommandList().commandFinishedWithPostSequence(commandList);
    }
}

