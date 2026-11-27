/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command;

import de.audi.tghu.navi.app.HMIListenerManager;
import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.RouteManager;
import de.audi.tghu.navi.app.command.Command;
import de.audi.tghu.navi.app.guidance.TravelGuide;
import de.audi.tghu.navi.app.map.MapInterface;
import de.audi.tghu.navi.app.util.RouteUtil;
import org.dsi.ifc.navigation.Route;

public class RGStartGuidanceRoute
extends Command {
    private int routeType;
    private boolean prepareMap;

    public RGStartGuidanceRoute(int n, boolean bl) {
        this.routeType = n;
        this.prepareMap = bl;
    }

    public void execute() {
        HMIListenerManager.getInstance().getGuidanceListener().startRemoveGlobeTimer(false);
        Route route = RouteManager.getInstance().getRoute(this.routeType);
        TravelGuide.getInstance().setCurrentTrip(route);
        if (this.prepareMap) {
            MapInterface.GetInstance().selectSingleRoute();
            MapInterface.GetInstance().delayRouteInfo();
        }
        try {
            Command.logChannel.log(10000000, 262608, (Object)RouteUtil.formatRouteShort(route));
            Navigation.getInstance().getDSINav().rgStartGuidanceRoute(route);
        }
        catch (Exception exception) {
            this.getCommandList().commandAborted(exception);
        }
        this.getCommandList().commandFinished();
    }
}

