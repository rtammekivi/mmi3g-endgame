/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.li.aih;

import de.audi.atip.log.LogChannel;
import de.audi.tghu.addressbook.app.common.ADBNaviService;
import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.RouteManager;
import de.audi.tghu.navi.app.command.Command;
import de.audi.tghu.navi.app.command.CommandList;
import de.audi.tghu.navi.app.li.aih.AddressInputHandler;
import de.audi.tghu.navi.app.util.LocationFormatter;
import org.dsi.ifc.navigation.Location;
import org.dsi.ifc.navigation.Route;
import org.dsi.ifc.navigation.RouteDestination;

public class AddressbookDestinationAIH
extends AddressInputHandler {
    public CommandList handleCompleteLocation(final Location currentLocation, LogChannel logChannel) {
        this.logRouteInformations(logChannel, "AddressbookDestinationAIH#handleCompleteLocation()", currentLocation);
        ADBNaviService.LocationInputHandler locationInputHandler = Navigation.getInstance().getInterAppService().getCurrentLocationInputHandler();
        if (locationInputHandler == null) {
            logChannel.log(100000, 263085);
        } else if (currentLocation.isNavigable()) {
            locationInputHandler.updateLocation(currentLocation);
        } else {
            logChannel.log(100000, 263086, (Object)LocationFormatter.formatLocationShort(currentLocation));
        }
        CommandList commandList = new CommandList();
        commandList.add(new Command("handleCompleteLocation"){

            public void execute() {
                Route route = new Route();
                route.addDestinationAtPosition(new RouteDestination(currentLocation, null), 0);
                RouteManager.getInstance().updateCurrentRoute(route);
                this.getCommandList().commandFinished();
            }
        });
        return commandList;
    }
}

