/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.li.aih;

import de.audi.atip.log.LogChannel;
import de.audi.tghu.navi.app.HMIListenerManager;
import de.audi.tghu.navi.app.RouteManager;
import de.audi.tghu.navi.app.command.CommandList;
import de.audi.tghu.navi.app.command.DSIResponseContainer;
import de.audi.tghu.navi.app.command.RGStartGuidanceRoute;
import de.audi.tghu.navi.app.command.RGStopGuidanceCommand;
import de.audi.tghu.navi.app.command.RmMakeRoutePersistentCommand;
import de.audi.tghu.navi.app.li.aih.AddressInputHandler;
import de.audi.tghu.navi.app.util.Util;
import org.dsi.ifc.navigation.Location;
import org.dsi.ifc.navigation.Route;
import org.dsi.ifc.navigation.RouteDestination;

public class PetrolStationAIH
extends AddressInputHandler {
    public CommandList handleCompleteLocation(Location location, LogChannel logChannel) {
        Util.setPetrolStationFlag(location, true);
        this.logRouteInformations(logChannel, "PetrolStationAIH#handleCompleteLocation()", location);
        Route route = RouteManager.getInstance().getCurrentRoute();
        int n = (int)route.getIndexOfCurrentDestination();
        route.addDestinationAtPosition(new RouteDestination(location, HMIListenerManager.getInstance().getRouteListener().getConfiguredRouteOptions()), n);
        boolean bl = DSIResponseContainer.getInstance().isRgActive();
        CommandList commandList = new CommandList();
        commandList.add(new RGStopGuidanceCommand());
        commandList.add(new RmMakeRoutePersistentCommand(route));
        if (bl) {
            commandList.add(new RGStartGuidanceRoute(0, false));
        }
        return commandList;
    }
}

