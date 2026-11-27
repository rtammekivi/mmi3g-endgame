/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.li.aih;

import de.audi.atip.log.LogChannel;
import de.audi.tghu.navi.app.HMIListenerManager;
import de.audi.tghu.navi.app.RouteManager;
import de.audi.tghu.navi.app.command.CommandList;
import de.audi.tghu.navi.app.command.DSIResponseContainer;
import de.audi.tghu.navi.app.command.RGStopGuidanceCommand;
import de.audi.tghu.navi.app.command.RmMakeRoutePersistentCommand;
import de.audi.tghu.navi.app.li.aih.AddressInputHandler;
import de.audi.tghu.navi.app.util.RouteUtil;
import org.dsi.ifc.navigation.Location;
import org.dsi.ifc.navigation.Route;
import org.dsi.ifc.navigation.RouteDestination;

public class SDSDestinationAIH
extends AddressInputHandler {
    private boolean stopoverMode;

    public SDSDestinationAIH(boolean bl) {
        this.stopoverMode = bl;
    }

    public CommandList handleCompleteLocation(Location location, LogChannel logChannel) {
        this.logRouteInformations(logChannel, "SDSDestinationAIH#handleCompleteLocation()", location);
        logChannel.log(10000000, 263080, this.stopoverMode);
        Route route = RouteManager.getInstance().getCurrentRoute();
        int n = RouteUtil.getRouteLength(route);
        boolean bl = DSIResponseContainer.getInstance().isRgActive();
        if (this.stopoverMode || n > 1) {
            logChannel.log(10000000, 263081);
            int n2 = (int)route.getIndexOfCurrentDestination();
            int n3 = 0;
            if (bl && n2 >= 0) {
                n3 = n2;
            }
            route.addDestinationAtPosition(new RouteDestination(location, HMIListenerManager.getInstance().getRouteListener().getConfiguredRouteOptions()), n3);
        } else {
            logChannel.log(10000000, 263082);
            route = new Route();
            route.addDestinationAtPosition(new RouteDestination(location, HMIListenerManager.getInstance().getRouteListener().getConfiguredRouteOptions()), 0);
        }
        CommandList commandList = new CommandList();
        commandList.add(new RGStopGuidanceCommand());
        commandList.add(new RmMakeRoutePersistentCommand(route));
        return commandList;
    }
}

