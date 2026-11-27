/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app;

import de.audi.atip.msg.MessageDistributor;
import de.audi.atip.msg.MessageListener;
import de.audi.atip.sysapp.SysApp;
import de.audi.atip.sysapp.SysConst;
import de.audi.tghu.navi.app.CityHistory;
import de.audi.tghu.navi.app.HMIListenerManager;
import de.audi.tghu.navi.app.NavInfoListener;
import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.NavigationActionProxy;
import de.audi.tghu.navi.app.RouteManager;
import de.audi.tghu.navi.app.StreetListListener;
import de.audi.tghu.navi.app.command.CommandList;
import de.audi.tghu.navi.app.command.DSIResponseContainer;
import de.audi.tghu.navi.app.command.ETCSetMetricSystemCommand;
import de.audi.tghu.navi.app.command.RGStopGuidanceCommand;
import de.audi.tghu.navi.app.command.ReenterNDFCommand;
import de.audi.tghu.navi.app.dsi.NavigationDSIListener;
import de.audi.tghu.navi.app.guidance.DetourHandler;
import de.audi.tghu.navi.app.map.MapInterface;
import de.audi.tghu.navi.app.poi.POIDistanceCalculator;
import de.audi.tghu.navi.app.poi.google.GoogleSearchListener;
import de.audi.tghu.navi.app.util.Util;
import org.dsi.ifc.navigation.Location;
import org.dsi.ifc.navigation.Route;
import org.dsi.ifc.navigation.RouteDestination;

public class ManagementServices
implements MessageListener {
    private static ManagementServices managementServices;
    private MessageDistributor messageDistributor;

    private ManagementServices() {
    }

    public static ManagementServices getInstance() {
        if (managementServices == null) {
            managementServices = new ManagementServices();
        }
        return managementServices;
    }

    public MessageDistributor getMessageDistributor() {
        return this.messageDistributor;
    }

    public void addMessageDistributor(MessageDistributor messageDistributor) {
        Navigation.getLogChannel().log(10000000, 262351, (Object)messageDistributor);
        this.messageDistributor = messageDistributor;
    }

    public void processMessage(int n) {
        Navigation.getLogChannel().log(10000000, 262352, (long)n);
        switch (n) {
            case 26: {
                this.stopRG();
                this.resetNavigation();
                HMIListenerManager.getInstance().getStoredListener().resetMemory();
                CityHistory.getInstance().deleteLastCityHistory();
                GoogleSearchListener.getInstance().resetMemory();
                HMIListenerManager.getInstance().getOffroadWPListener().resetMemory();
                break;
            }
            case 27: {
                this.stopRG();
                HMIListenerManager.getInstance().getSetupListener().resetSettings();
                HMIListenerManager.getInstance().getRouteListener().resetSettings();
                MapInterface.GetInstance().resetSettings();
                break;
            }
            case 34: {
                this.refreshMetricsSystem();
                NavInfoListener.getInstance().unitsChanged();
                StreetListListener.getInstance().unitsChanged();
                DetourHandler.getInstance().unitsChanged();
                POIDistanceCalculator.getInstance().unitsChanged();
                break;
            }
            case 35: {
                NavInfoListener.getInstance().phoneLockStateChanged();
                break;
            }
            case 37: 
            case 38: {
                NavInfoListener.getInstance().refreshRouteData();
                break;
            }
            case 42: {
                NavigationDSIListener.getInstance().updateClockAdjusted(SysApp.getInstance().isClockAdjusted());
                break;
            }
            default:
        }
    }

    private void refreshMetricsSystem() {
        Navigation.getLogChannel().log(10000000, 262353);
        int n = Util.getCurrentMetricsSystem();
        if (n != DSIResponseContainer.getInstance().getEtcMetricSystem()) {
            CommandList commandList = new CommandList(1);
            commandList.add(new ETCSetMetricSystemCommand(n));
            commandList.execute("ManagementServices.refreshMetricsSystem");
        }
    }

    private void stopRG() {
        CommandList commandList = new CommandList(1);
        commandList.add(new RGStopGuidanceCommand());
        commandList.execute("ManagementServices.stopRG");
    }

    private void resetNavigation() {
        NavigationActionProxy.getInstance().navigationEntered();
        Location location = this.createDefaultLocation();
        Route route = new Route();
        route.addDestinationAtPosition(new RouteDestination(location, HMIListenerManager.getInstance().getRouteListener().getConfiguredRouteOptions()), 0);
        RouteManager.getInstance().initializeRoute(0, route);
        CommandList commandList = RouteManager.getInstance().switchCurrentRouteType(0);
        commandList.add(new ReenterNDFCommand());
        commandList.execute("ManagementServices.resetNavigation");
    }

    private Location createDefaultLocation() {
        Location location;
        int n = SysConst.getSysConst(29);
        switch (n) {
            case 0: {
                location = Location.createAndReturnCountryLocation("DEUTSCHLAND");
                break;
            }
            case 1: {
                location = Location.createAndReturnCountryLocation("USA");
                break;
            }
            default: {
                Navigation.getLogChannel().log(10000000, 262354, (long)n);
                location = Location.createAndReturnCountryLocation("DEUTSCHLAND");
            }
        }
        return location;
    }
}

