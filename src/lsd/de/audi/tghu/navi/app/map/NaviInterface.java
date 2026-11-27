/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.map;

import de.audi.atip.base.Framework;
import de.audi.atip.log.LogChannel;
import de.audi.tghu.navi.app.HMIListenerManager;
import de.audi.tghu.navi.app.NaviModelBank;
import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.RouteManager;
import de.audi.tghu.navi.app.TMCOnRouteService;
import de.audi.tghu.navi.app.adb.AddressBookHandler;
import de.audi.tghu.navi.app.command.Command;
import de.audi.tghu.navi.app.command.CommandList;
import de.audi.tghu.navi.app.command.DSIResponseContainer;
import de.audi.tghu.navi.app.command.EnableRgPoiInfoCommand;
import de.audi.tghu.navi.app.command.GetDetailsForLDCommand;
import de.audi.tghu.navi.app.command.LISetCurrentLDCommand;
import de.audi.tghu.navi.app.command.RGStartGuidanceCalculatedRoute;
import de.audi.tghu.navi.app.dsi.NavigationDSIListener;
import de.audi.tghu.navi.app.li.AddressInputManager;
import de.audi.tghu.navi.app.li.aih.MapDestinationAIH;
import de.audi.tghu.navi.app.map.GUIInterface;
import de.audi.tghu.navi.app.map.Map;
import de.audi.tghu.navi.app.map.MapInterface;
import de.audi.tghu.navi.app.util.LocationFormatter;
import org.dsi.ifc.navigation.Location;
import org.dsi.ifc.navigation.Route;

class NaviInterface {
    private static NaviInterface sInstance = null;
    private LogChannel mLogChannel = Framework.getLogChannel("App.Map.Main");

    public static synchronized NaviInterface GetInstance() {
        if (sInstance == null) {
            sInstance = new NaviInterface();
        }
        return sInstance;
    }

    private NaviInterface() {
    }

    NaviModelBank getNaviModelBank() {
        return Navigation.getModelBank();
    }

    void mapReady() {
        this.mLogChannel.log(10000000, 263136);
        NavigationDSIListener.getInstance().updateMapReady(true);
    }

    void updateMapFreeze(boolean bl) {
        this.mLogChannel.log(10000000, 263137, bl);
        MapInterface.GetInstance().setMapFreeze(bl);
        NavigationDSIListener.getInstance().refreshMapFreeze();
    }

    CommandList startGuidanceCalculatedRoute(boolean bl) {
        int n = DSIResponseContainer.getInstance().getIndexOfCalculatedRoutes();
        if (bl) {
            n = 0;
        }
        this.mLogChannel.log(10000000, 263138, (long)n);
        CommandList commandList = new CommandList(1);
        commandList.add(new RGStartGuidanceCalculatedRoute(n));
        return commandList;
    }

    void setIndexOfCalculatedRoutes(int n) {
        this.mLogChannel.log(10000000, 263139);
        DSIResponseContainer.getInstance().setIndexOfCalculatedRoutes(n);
    }

    int getIndexOfCalculatedRoutes() {
        this.mLogChannel.log(10000000, 263140);
        return DSIResponseContainer.getInstance().getIndexOfCalculatedRoutes();
    }

    int getRouteListLength() {
        this.mLogChannel.log(10000000, 263141);
        return RouteManager.getInstance().getRouteLength(0);
    }

    long stopover() {
        this.mLogChannel.log(10000000, 263142);
        Route route = RouteManager.getInstance().getRoute(0);
        if (route != null) {
            return route.getIndexOfCurrentDestination();
        }
        return -1L;
    }

    void setLocationInDestForm(Location location, boolean bl) {
        this.mLogChannel.log(10000000, 263143, (Object)LocationFormatter.formatLocationShort(location));
        CommandList commandList = new CommandList(0);
        commandList.add(NaviInterface.GetInstance().putLocationIntoDestForm(location, bl));
        commandList.execute("NaviInterface#setLocationInDestForm");
    }

    private CommandList putLocationIntoDestForm(Location location, boolean bl) {
        this.mLogChannel.log(10000000, 263144, bl, (Object)LocationFormatter.formatLocationShort(location));
        int n = RouteManager.getInstance().getRouteLength(0);
        CommandList commandList = new CommandList(0);
        commandList.add(AddressInputManager.getInstance().abortAddressInput(false));
        if (bl && n > 1) {
            commandList.add(RouteManager.getInstance().reduceRouteToFinalDestination());
        }
        commandList.add(new LISetCurrentLDCommand(location));
        commandList.add(AddressInputManager.getInstance().acceptCurrentInput(new MapDestinationAIH(bl)));
        return commandList;
    }

    CommandList resolveMapLocation(Location location) {
        CommandList commandList = new CommandList(0);
        commandList.add(new GetDetailsForLDCommand(location));
        commandList.add(new Command("NaviInterface#resolveMapLocation"){

            public void execute() {
                Location location = DSIResponseContainer.getInstance().getDetailedLocation();
                Map.GetInstance().getActiveContext().setTransformedCrosshairLocation(location);
                GUIInterface.GetInstance().showMapLocationFollowup(location);
                this.getCommandList().commandFinished();
            }
        });
        return commandList;
    }

    void addressbookMapActive(boolean bl) {
        this.mLogChannel.log(10000000, 263145, bl);
        AddressBookHandler.getInstance().mapActive(bl);
    }

    Location getCurrentLocation() {
        this.mLogChannel.log(10000000, 263146);
        return DSIResponseContainer.getInstance().getLiCurrentLD();
    }

    boolean isRouteNavigable() {
        this.mLogChannel.log(10000000, 263147);
        return RouteManager.getInstance().isRouteNavigable(0);
    }

    void requestTmcMessage(int n) {
        this.mLogChannel.log(10000000, 263148);
        TMCOnRouteService.getInstance().getTmcMessage(n);
    }

    void hideRouteCalculationScreen() {
        this.mLogChannel.log(10000000, 263149);
        HMIListenerManager.getInstance().getGuidanceListener().hideRouteCalculationScreen(true);
    }

    void enablePOIOnRoute(boolean bl) {
        this.mLogChannel.log(10000000, 263150, bl);
        CommandList commandList = new CommandList(1);
        commandList.add(new EnableRgPoiInfoCommand(bl));
        commandList.execute("NaviInterface#enablePOIOnRoute");
    }
}

