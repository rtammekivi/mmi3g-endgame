/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.guidance;

import de.audi.atip.log.LogChannel;
import de.audi.tghu.navi.app.DemoModeManager;
import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.RouteManager;
import de.audi.tghu.navi.app.command.Command;
import de.audi.tghu.navi.app.command.CommandList;
import de.audi.tghu.navi.app.command.LISetCurrentLDCommand;
import de.audi.tghu.navi.app.command.ReenterNDFCommand;
import de.audi.tghu.navi.app.command.RmMakeRoutePersistentCommand;
import de.audi.tghu.navi.app.guidance.ClusterService;
import de.audi.tghu.navi.app.li.AddressInputManager;
import de.audi.tghu.navi.app.map.MapInterface;
import de.audi.tghu.navi.app.util.RouteUtil;
import de.audi.tghu.navi.app.util.TextUtil;
import org.dsi.ifc.navigation.Route;
import org.dsi.ifc.navigation.RouteDestination;

public class TravelGuide {
    private static TravelGuide travelGuide;
    private LogChannel logChannel = Navigation.getLogChannel();
    private boolean offroad = false;
    private String currentStreet = "";
    private boolean rgActive;
    private boolean allDestinationsReached;

    private TravelGuide() {
        this.setAllDestinationsReached(false);
    }

    public static TravelGuide getInstance() {
        if (travelGuide == null) {
            travelGuide = new TravelGuide();
        }
        return travelGuide;
    }

    public void updateRgCurrentStreet(String string) {
        Navigation.getGuidanceLogChannel().log(10000000, "TravelGuide#updateRgCurrentStreet( %1 )", (Object)string);
        this.currentStreet = string;
        this.refreshCurrentStreet();
    }

    public void setOffroad(boolean bl) {
        if (this.offroad != bl) {
            Navigation.getGuidanceLogChannel().log(10000000, "TravelGuide#setOffroad( %1 ) - offroad status changed!", bl);
            this.offroad = bl;
            this.refreshCurrentStreet();
        }
    }

    private void refreshCurrentStreet() {
        String string = this.offroad ? TextUtil.getOffRoadName() : this.currentStreet;
        MapInterface.GetInstance().setCurrentStreet(string);
        ClusterService.getInstance().updateCurrentStreet(string);
    }

    public void setCurrentTrip(Route route) {
        this.logChannel.log(10000000, "TravelGuide#setCurrentTrip( %1 )", (Object)RouteUtil.formatRouteShort(route));
        TravelGuide.getInstance().setAllDestinationsReached(false);
        DemoModeManager.getInstance().setDemoModeRoute(route);
    }

    public void setAllDestinationsReached(boolean bl) {
        this.logChannel.log(10000000, "TravelGuide#setAllDestinationsReached( %1 )", bl);
        this.allDestinationsReached = bl;
        this.checkFinalDestinationReached();
    }

    public void updateRgActive(boolean bl) {
        this.logChannel.log(10000000, "TravelGuide#updateRgActive( %1 )", bl);
        this.rgActive = bl;
        this.checkFinalDestinationReached();
    }

    private void checkFinalDestinationReached() {
        this.logChannel.log(10000000, "TravelGuide#checkFinalDestinationReached() - allDestinationsReached: %1, rgActive: %2", this.allDestinationsReached, this.rgActive);
        if (this.allDestinationsReached && !this.rgActive) {
            int n = RouteManager.getInstance().getCurrentRouteType();
            Route route = RouteManager.getInstance().getRoute(0);
            int n2 = RouteUtil.getRouteLength(route);
            if (n2 > 1) {
                this.logChannel.log(10000000, "TravelGuide#checkFinalDestinationReached() - break up tourplan. (currentRouteType: %1)", (Object)RouteManager.typeToString(n));
                RouteDestination routeDestination = route.getDestinationAtPosition(n2 - 1);
                Route route2 = new Route(new RouteDestination[]{routeDestination});
                CommandList commandList = new CommandList(1);
                if (n == 0) {
                    commandList.add(AddressInputManager.getInstance().abortAddressInput(false));
                    commandList.add(new RmMakeRoutePersistentCommand(route2));
                    commandList.add(new LISetCurrentLDCommand(routeDestination.getRouteLocation()));
                    commandList.add(new ReenterNDFCommand());
                } else {
                    commandList.add(new RmMakeRoutePersistentCommand(route2, 0));
                }
                commandList.add(new Command("TravelGuide#checkFinalDestinationReached.checkRepeatingDemoMode"){

                    public void execute() {
                        Command.logChannel.log(10000000, "TravelGuide#checkFinalDestinationReached.checkRepeatingDemoMode#execute()");
                        DemoModeManager.getInstance().checkRepeatingDemoMode();
                        this.getCommandList().commandFinished();
                    }
                });
                commandList.execute("TravelGuide#checkFinalDestinationReached");
            } else {
                this.logChannel.log(10000000, "TravelGuide#checkFinalDestinationReached() - break up tourplan not necessary");
                DemoModeManager.getInstance().checkRepeatingDemoMode();
            }
        }
    }

    public String toString() {
        StringBuffer stringBuffer = new StringBuffer();
        stringBuffer.append("currentStreet: ").append(this.currentStreet).append('\n');
        stringBuffer.append("offroad: ").append(this.offroad).append('\n');
        return stringBuffer.toString();
    }
}

