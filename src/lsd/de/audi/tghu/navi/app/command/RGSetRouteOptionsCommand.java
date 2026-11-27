/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command;

import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.command.Command;
import org.dsi.ifc.navigation.RouteOptions;

public class RGSetRouteOptionsCommand
extends Command {
    private RouteOptions routeOptions = null;

    public RGSetRouteOptionsCommand(RouteOptions routeOptions) {
        this.routeOptions = routeOptions;
    }

    public void execute() {
        try {
            Command.logChannel.log(10000000, 262465);
            Navigation.getInstance().getDSINav().rgSetRouteOptions(this.routeOptions);
        }
        catch (Exception exception) {
            this.getCommandList().commandAborted(exception);
        }
        this.getCommandList().commandFinished();
    }
}

