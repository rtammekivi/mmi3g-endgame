/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command.storage;

import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.command.Command;
import de.audi.tghu.navi.app.command.DSIResponseContainer;
import de.audi.tghu.navi.app.util.RouteUtil;
import org.dsi.ifc.navigation.Route;

public class RmRouteGet
extends Command {
    private int rmID;
    private long routeId;

    public RmRouteGet(int n, long l) {
        this.rmID = n;
        this.routeId = l;
    }

    public void execute() {
        try {
            Command.logChannel.log(10000000, 262693, (long)this.rmID, this.routeId);
            Navigation.getInstance().getDSINav().rmRouteGet(this.rmID, this.routeId);
        }
        catch (Exception exception) {
            this.getCommandList().commandAborted(exception);
        }
    }

    public void rmRouteGetResult(int n, Route route) {
        Command.logChannel.log(10000000, 262694, (Object)RouteUtil.formatRouteShort(route), (long)n);
        if (n == 0) {
            DSIResponseContainer.getInstance().setRmRouteGet(route);
            this.getCommandList().commandFinished();
        } else {
            this.getCommandList().commandAborted(n);
        }
    }
}

