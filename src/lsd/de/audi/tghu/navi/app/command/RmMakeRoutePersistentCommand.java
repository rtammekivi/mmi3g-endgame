/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command;

import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.RouteManager;
import de.audi.tghu.navi.app.command.Command;
import de.audi.tghu.navi.app.util.RouteUtil;
import org.dsi.ifc.navigation.Route;

public class RmMakeRoutePersistentCommand
extends Command {
    private Route persistentRoute;
    private int routeType = -1;

    public RmMakeRoutePersistentCommand(Route route) {
        this(route, -1);
    }

    public RmMakeRoutePersistentCommand(Route route, int n) {
        this.persistentRoute = route;
        this.routeType = n;
    }

    public void execute() {
        try {
            Command.logChannel.log(10000000, 262506, (Object)RouteUtil.formatRouteShort(this.persistentRoute), (Object)RouteManager.typeToString(this.routeType));
            Navigation.getInstance().getDSINav().rmMakeRoutePersistent(this.persistentRoute);
        }
        catch (Exception exception) {
            this.getCommandList().commandAborted(exception);
        }
    }

    public void updateRmPersistentRoute(Route route) {
        Command.logChannel.log(10000000, 262507, (Object)RouteUtil.formatRouteShort(route));
        super.updateRmPersistentRoute(route);
        if (route != null) {
            int n = RouteUtil.getRouteLength(this.persistentRoute);
            int n2 = RouteUtil.getRouteLength(route);
            long l = this.persistentRoute.getIndexOfCurrentDestination();
            long l2 = route.getIndexOfCurrentDestination();
            if (n == n2 && l == l2) {
                this.persistentRoute = route;
            } else {
                StringBuffer stringBuffer = new StringBuffer();
                stringBuffer.append("(length: ").append(n).append(" -> ").append(n2).append(", index: ").append(l).append(" -> ").append(l2);
                Command.logChannel.log(100000, 262508, (Object)stringBuffer.toString());
            }
        } else {
            Command.logChannel.log(100000, 262509);
        }
    }

    public void rmMakeRoutePersistentResult(long l) {
        Command.logChannel.log(10000000, 262510, (Object)RouteManager.getInstance().getCurrentRouteTypeString(), l);
        if (l == 0L) {
            this.updateRouteManager();
            this.getCommandList().commandFinished();
        } else if (l == 3L) {
            Command.logChannel.log(10000000, 262511);
            this.updateRouteManager();
            this.getCommandList().commandFinished();
        } else {
            this.getCommandList().commandAborted(l);
        }
    }

    private void updateRouteManager() {
        Command.logChannel.log(10000000, 262512, (long)this.routeType);
        if (this.routeType == -1) {
            RouteManager.getInstance().updateCurrentRoute(this.persistentRoute);
        } else {
            RouteManager.getInstance().initializeRoute(this.routeType, this.persistentRoute);
        }
    }
}

