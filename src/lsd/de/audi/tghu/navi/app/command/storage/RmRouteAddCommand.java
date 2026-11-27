/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command.storage;

import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.command.Command;
import de.audi.tghu.navi.app.command.DSIResponseContainer;
import de.audi.tghu.navi.app.util.RouteUtil;
import org.dsi.ifc.navigation.Route;

public class RmRouteAddCommand
extends Command {
    private int rmID;
    private Route route;
    private String name;

    public RmRouteAddCommand(int n, Route route, String string) {
        this.rmID = n;
        this.route = route;
        this.name = string;
    }

    public void execute() {
        try {
            Command.logChannel.log(10000000, 262699, (Object)RouteUtil.formatRouteShort(this.route), (Object)this.name, (long)this.rmID);
            Navigation.getInstance().getDSINav().rmRouteAdd(this.rmID, this.route, this.name);
        }
        catch (Exception exception) {
            this.getCommandList().commandAborted(exception);
        }
    }

    public void rmRouteAddResult(int n, long l) {
        Command.logChannel.log(10000000, 262700, (long)n, l);
        if (n == 0) {
            DSIResponseContainer.getInstance().setAddedRouteId(l);
            this.getCommandList().commandFinished();
        } else {
            this.getCommandList().commandAborted(n);
        }
    }
}

