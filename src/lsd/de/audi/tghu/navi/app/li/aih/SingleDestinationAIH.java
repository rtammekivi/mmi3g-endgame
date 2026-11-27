/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.li.aih;

import de.audi.atip.log.LogChannel;
import de.audi.tghu.navi.app.HMIListenerManager;
import de.audi.tghu.navi.app.command.CommandList;
import de.audi.tghu.navi.app.command.RGStopGuidanceCommand;
import de.audi.tghu.navi.app.command.RmMakeRoutePersistentCommand;
import de.audi.tghu.navi.app.li.aih.AddressInputHandler;
import org.dsi.ifc.navigation.Location;
import org.dsi.ifc.navigation.Route;
import org.dsi.ifc.navigation.RouteDestination;

public class SingleDestinationAIH
extends AddressInputHandler {
    public CommandList handleCompleteLocation(Location location, LogChannel logChannel) {
        this.logRouteInformations(logChannel, "SingleDestinationAIH#handleCompleteLocation()", location);
        CommandList commandList = new CommandList();
        Route route = new Route();
        route.addDestinationAtPosition(new RouteDestination(location, HMIListenerManager.getInstance().getRouteListener().getConfiguredRouteOptions()), 0);
        commandList.add(new RGStopGuidanceCommand());
        commandList.add(new RmMakeRoutePersistentCommand(route));
        return commandList;
    }
}

