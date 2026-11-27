/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.li.aih;

import de.audi.atip.log.LogChannel;
import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.RouteManager;
import de.audi.tghu.navi.app.command.Command;
import de.audi.tghu.navi.app.command.CommandList;
import de.audi.tghu.navi.app.command.RGStopGuidanceCommand;
import de.audi.tghu.navi.app.command.RmMakeRoutePersistentCommand;
import de.audi.tghu.navi.app.li.aih.AddressInputHandler;
import org.dsi.ifc.navigation.Location;
import org.dsi.ifc.navigation.Route;

public class TourplanEditAIH
extends AddressInputHandler {
    private final int pos;

    public TourplanEditAIH(int n) {
        this.pos = n;
    }

    public CommandList handleCompleteLocation(Location location, LogChannel logChannel) {
        this.logRouteInformations(logChannel, "TourplanEditAIH#handleCompleteLocation()", location);
        logChannel.log(10000000, 263087, (long)this.pos);
        CommandList commandList = null;
        if (location.isNavigable()) {
            Route route = RouteManager.getInstance().getCurrentRoute();
            route.getDestinationAtPosition(this.pos).setRouteLocation(location);
            commandList = new CommandList();
            commandList.add(new RGStopGuidanceCommand());
            commandList.add(new RmMakeRoutePersistentCommand(route));
            commandList.add(new Command("TourplanEditAIH.handleCompleteLocation"){

                public void execute() {
                    Navigation.getModelBank().navRPStageFormFinishedChoice.setValue(1);
                    this.getCommandList().commandFinished();
                }
            });
        }
        return commandList;
    }
}

