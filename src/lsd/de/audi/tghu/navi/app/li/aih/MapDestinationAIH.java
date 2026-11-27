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

public class MapDestinationAIH
extends AddressInputHandler {
    private boolean singleDestinationMode;

    public MapDestinationAIH(boolean bl) {
        this.singleDestinationMode = bl;
    }

    public CommandList handleCompleteLocation(Location location, LogChannel logChannel) {
        this.logRouteInformations(logChannel, "MapDestinationAIH#handleCompleteLocation()", location);
        logChannel.log(10000000, 263088, this.singleDestinationMode);
        CommandList commandList = new CommandList();
        if (this.singleDestinationMode) {
            Route route = new Route();
            route.addDestinationAtPosition(new RouteDestination(location, HMIListenerManager.getInstance().getRouteListener().getConfiguredRouteOptions()), 0);
            commandList.add(new RGStopGuidanceCommand());
            commandList.add(new RmMakeRoutePersistentCommand(route));
        } else {
            commandList = HMIListenerManager.getInstance().getAddressInputRouteListener().addAndPositionDestination(location);
        }
        return commandList;
    }
}

