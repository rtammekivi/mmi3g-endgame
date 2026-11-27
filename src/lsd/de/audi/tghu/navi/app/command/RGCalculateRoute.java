/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command;

import de.audi.tghu.navi.app.HMIListenerManager;
import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.RouteManager;
import de.audi.tghu.navi.app.command.Command;
import de.audi.tghu.navi.app.command.DSIResponseContainer;
import de.audi.tghu.navi.app.guidance.TravelGuide;
import de.audi.tghu.navi.app.map.MapInterface;
import de.audi.tghu.navi.app.util.RouteUtil;
import org.dsi.ifc.navigation.Route;

public class RGCalculateRoute
extends Command {
    private int numberOfRoutes;
    private int routeType;
    private boolean prepareMap;

    public RGCalculateRoute(int n, int n2, boolean bl) {
        this.routeType = n;
        this.numberOfRoutes = n2;
        this.prepareMap = bl;
    }

    public void execute() {
        DSIResponseContainer.getInstance().setIndexOfCalculatedRoutes(0);
        HMIListenerManager.getInstance().getGuidanceListener().startRemoveGlobeTimer(true);
        Route route = RouteManager.getInstance().getRoute(this.routeType);
        TravelGuide.getInstance().setCurrentTrip(route);
        if (this.prepareMap) {
            MapInterface.GetInstance().altRoutesSelectionInProgress();
            MapInterface.GetInstance().delayRouteInfo();
        }
        try {
            Command.logChannel.log(10000000, 262500, (Object)RouteUtil.formatRouteShort(route), (long)this.numberOfRoutes);
            Navigation.getInstance().getDSINav().rgCalculateRoute(route, this.numberOfRoutes);
        }
        catch (Exception exception) {
            this.getCommandList().commandAborted(exception);
        }
        this.getCommandList().commandFinished();
    }
}

