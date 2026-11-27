/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.li.aih;

import de.audi.atip.log.LogChannel;
import de.audi.tghu.navi.app.HMIListenerManager;
import de.audi.tghu.navi.app.RouteManager;
import de.audi.tghu.navi.app.command.CommandList;
import de.audi.tghu.navi.app.command.RGStopGuidanceCommand;
import de.audi.tghu.navi.app.command.ReenterNDFCommand;
import de.audi.tghu.navi.app.command.RmMakeRoutePersistentCommand;
import de.audi.tghu.navi.app.li.aih.AddressInputHandler;
import de.audi.tghu.navi.app.util.RouteUtil;
import org.dsi.ifc.navigation.Location;
import org.dsi.ifc.navigation.Route;
import org.dsi.ifc.navigation.RouteDestination;

public class TopPOIDestinationAIH
extends AddressInputHandler {
    public CommandList handleCompleteLocation(Location location, LogChannel logChannel) {
        this.logRouteInformations(logChannel, "TopPOIDestinationAIH#handleCompleteLocation()", location);
        Route route = RouteManager.getInstance().getCurrentRoute();
        int n = RouteUtil.getRouteLength(route);
        int n2 = (int)route.getIndexOfCurrentDestination();
        if (n > 0) {
            int n3 = n2;
            logChannel.log(10000000, 263083, (long)n2);
            route.addDestinationAtPosition(new RouteDestination(location, HMIListenerManager.getInstance().getRouteListener().getConfiguredRouteOptions()), n3);
        } else {
            logChannel.log(100000, 263084);
            route = new Route();
            route.addDestinationAtPosition(new RouteDestination(location, HMIListenerManager.getInstance().getRouteListener().getConfiguredRouteOptions()), 0);
        }
        CommandList commandList = new CommandList();
        commandList.add(new RGStopGuidanceCommand());
        commandList.add(new RmMakeRoutePersistentCommand(route));
        if (route.getRoutelist().length > 1) {
            commandList.add(new ReenterNDFCommand());
        }
        return commandList;
    }
}

