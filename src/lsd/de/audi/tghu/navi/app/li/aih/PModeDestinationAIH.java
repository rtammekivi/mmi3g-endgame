/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.li.aih;

import de.audi.atip.log.LogChannel;
import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.RouteManager;
import de.audi.tghu.navi.app.command.CheckMapFreezeStatusCommand;
import de.audi.tghu.navi.app.command.Command;
import de.audi.tghu.navi.app.command.CommandList;
import de.audi.tghu.navi.app.li.aih.AddressInputHandler;
import de.audi.tghu.navi.app.map.MapInterface;
import de.audi.tghu.navi.app.util.Util;
import org.dsi.ifc.navigation.Location;
import org.dsi.ifc.navigation.Route;
import org.dsi.ifc.navigation.RouteDestination;

public class PModeDestinationAIH
extends AddressInputHandler {
    public CommandList handleCompleteLocation(final Location currentLocation, LogChannel logChannel) {
        this.logRouteInformations(logChannel, "PModeDestinationAIH#handleCompleteLocation()", currentLocation);
        CommandList commandList = new CommandList();
        commandList.add(new Command("handleCompleteLocation"){

            public void execute() {
                CommandList commandList = null;
                Route route = new Route();
                route.addDestinationAtPosition(new RouteDestination(currentLocation, null), 0);
                RouteManager.getInstance().updateCurrentRoute(route);
                if (currentLocation.isNavigable() && !Util.isBasic()) {
                    Navigation.getModelBank().navRPStageFormFinishedChoice.setValue(1);
                    MapInterface.GetInstance().crosshairSetupMap();
                    commandList = new CommandList();
                    commandList.add(new CheckMapFreezeStatusCommand());
                } else {
                    Navigation.getModelBank().navRPStageFormFinishedChoice.setValue(0);
                }
                this.getCommandList().commandFinishedWithPostSequence(commandList);
            }
        });
        return commandList;
    }
}

