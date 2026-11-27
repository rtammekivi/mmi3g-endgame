// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.navi.app;

import org.dsi.ifc.navigation.RouteDestination;
import de.audi.tghu.navi.app.li.aih.AddAndPositionAIH;
import de.audi.tghu.navi.app.li.aih.TopPOIDestinationAIH;
import de.audi.tghu.navi.app.li.aih.TourplanEditAIH;
import de.audi.tghu.navi.app.li.aih.PModeDestinationAIH;
import de.audi.tghu.navi.app.li.aih.AddressbookDestinationAIH;
import de.audi.tghu.navi.app.li.aih.SingleDestinationAIH;
import de.audi.tghu.navi.app.li.aih.AddressInputHandler;
import de.audi.tghu.navi.app.li.AddressInputScreenHelper;
import de.audi.tghu.navi.app.util.ScreenUtil;
import org.dsi.ifc.navigation.Location;
import de.audi.tghu.navi.app.command.LISetCurrentLDCommand;
import de.audi.tghu.navi.app.command.Command;
import de.audi.tghu.navi.app.command.RmMakeRoutePersistentCommand;
import de.audi.tghu.navi.app.util.Util;
import de.audi.tghu.navi.app.li.AddressInputManager;
import de.audi.tghu.navi.app.command.CommandList;
import de.audi.tghu.navi.app.map.MapInterface;
import de.audi.tghu.navi.app.util.RouteUtil;
import org.dsi.ifc.navigation.Route;
import de.audi.tghu.navi.app.HMIListenerManager;
import de.audi.tghu.navi.app.NavInfoListener;
import de.audi.tghu.navi.app.Navigation;

public class RouteManager
{
    public static final int ROUTE_TYPE_NONE = -1;
    public static final int ROUTE_TYPE_ON_ROAD = 0;
    public static final int ROUTE_TYPE_OFF_ROAD = 1;
    public static final int ROUTE_TYPE_PMODE = 2;
    public static final int ROUTE_TYPE_ADR = 3;
    public static final int ROUTE_TYPE_MAX = 4;
    private static RouteManager instance;
    private Route onRoadRoute;
    private Route offRoadRoute;
    private Route setupRoute;
    private Route adrRoute;
    private int currentEditPos;
    private int currentRouteType;
    private int formerRouteType;
    
    private RouteManager() {
        this.currentRouteType = -1;
        this.formerRouteType = -1;
    }
    
    public static RouteManager getInstance() {
        if (RouteManager.instance == null) {
            RouteManager.instance = new RouteManager();
        }
        return RouteManager.instance;
    }
    
    public void setInitialRouteType(final int currentRouteType) {
        if (this.currentRouteType == -1) {
            this.currentRouteType = currentRouteType;
            this.selectScreenType(this.currentRouteType);
        }
        else {
            Navigation.getLogChannel().log(1000000, 262226, this.currentRouteType);
        }
    }
    
    public void initializeRoute(final int n, final Route route) {
        Navigation.getLogChannel().log(1000000, 262227, typeToString(n), RouteUtil.formatRouteShort(route));
        if (n <= -1 || n >= 4) {
            Navigation.getLogChannel().log(10000, 262228, n);
            return;
        }
        switch (n) {
            case 0: {
                this.onRoadRoute = route;
                NavInfoListener.getInstance().refreshRouteDestinations();
                MapInterface.GetInstance().stopoverHasBeenPassed();
                HMIListenerManager.getInstance().getAddressInputRouteListener().fillCurrentRouteLists();
                break;
            }
            case 1: {
                this.offRoadRoute = route;
                MapInterface.GetInstance().stopoverHasBeenPassed();
                HMIListenerManager.getInstance().getOffroadWPListener().fillRouteLists();
                break;
            }
            case 2: {
                this.setupRoute = route;
                break;
            }
            case 3: {
                this.adrRoute = route;
                break;
            }
            default:
        }
    }
    
    public void updateCurrentRoute(final Route route) {
        this.initializeRoute(this.currentRouteType, route);
        this.selectScreenType(this.currentRouteType);
    }
    
    public void restoreNavigationRoute() {
        Navigation.getLogChannel().log(10000000, 262229, (Object)this.getCurrentRouteTypeString());
        if (this.currentRouteType != 0) {
            CommandList commandList = this.switchCurrentRouteType(0, true);
            commandList.execute("RouteManager#restoreNavigationRoute()");
        }
    }
    
    public CommandList switchCurrentRouteType(final int n) {
        return this.switchCurrentRouteType(n, true);
    }
    
    public CommandList switchCurrentRouteType(int n, boolean bl) {
        if (n <= -1 || n >= 4) {
            Navigation.getLogChannel().log(10000, 262230, (long)n);
            return null;
        }
        CommandList commandList = null;
        if (this.currentRouteType != n) {
            this.formerRouteType = this.currentRouteType;
            this.currentRouteType = n;
            this.selectScreenType(n);
            if (bl) {
                int n2 = Navigation.getModelBank().navEditProcessAbortedChoice.getValue();
                n2 = (n2 + 1) % 2;
                Navigation.getModelBank().navEditProcessAbortedChoice.setValue(n2);
            }
            commandList = AddressInputManager.getInstance().abortAddressInput(false);
        }
        if (commandList == null) {
            commandList = new CommandList();
        }
        Route route = null;
        int n3 = 0;
        Location location = null;
        switch (n) {
            case 0: 
            case 1: {
                route = this.getRoute(n);
                n3 = this.getRouteLength(n);
                location = null;
                if (this.currentEditPos > -1 && n3 > this.currentEditPos) {
                    location = route.getDestinationAtPosition(this.currentEditPos).getRouteLocation();
                } else if (n3 > 0) {
                    location = route.getDestinationAtPosition(0).getRouteLocation();
                } else {
                    location = Util.getVehicleCountryLocation();
                }
                commandList.add(new RmMakeRoutePersistentCommand(this.getRoute(n)));
                commandList.add(new LISetCurrentLDCommand(location));
                break;
            }
            case 2: 
            case 3: {
                route = this.getRoute(n);
                location = null;
                if (RouteUtil.getRouteLength(route) > 0) {
                    location = route.getDestinationAtPosition(0).getRouteLocation();
                }
                if (location == null) {
                    location = Util.getVehicleCountryLocation();
                }
                commandList.add(new LISetCurrentLDCommand(location));
                break;
            }
            default:
        }
        return commandList;
    }
    
    private void selectScreenType(int n) {
        int n2 = this.getRouteLength(n);
        Navigation.getModelBank().navRouteLoadedChoice.setValue(n2 > 1 ? 1 : 0);
        int n3 = ScreenUtil.computeNDFTypeByLocation(null);
        if (n2 > 0) {
            n3 = ScreenUtil.computeNDFTypeByLocation(this.getRoute(n).getDestinationAtPosition(0).getRouteLocation());
        }
        switch (n) {
            case 0: {
                boolean bl = RouteUtil.isRouteNavigable(this.getRoute(n));
                Navigation.getModelBank().navRouteplanValidChoice.setValue(bl ? 1 : 0);
                Navigation.getModelBank().navRouteplanDestinationCountChoice.setValue(this.getRouteLength(0));
                if (!AddressInputScreenHelper.getInstance().isSingleDestinationMode()) {
                    ScreenUtil.preScreenNavRouteplanDestForm();
                    break;
                }
                ScreenUtil.preScreenNavDestMainForm();
                Navigation.getModelBank().navDestFormTypeChoice.setValue(n3);
                break;
            }
            case 1: {
                break;
            }
            case 2: {
                ScreenUtil.preScreenSetupPModeSetPos();
                Navigation.getModelBank().navDestFormTypeChoice.setValue(n3);
                break;
            }
            case 3: {
                ScreenUtil.preScreenAdrEditNavDestForm();
                Navigation.getModelBank().adrEditNavDestFormTypeChoice.setValue(n3);
                break;
            }
            default:
        }
    }
    
    public Route getRoute(final int n) {
        Route route = null;
        switch (n) {
            case 0: {
                route = this.onRoadRoute;
                break;
            }
            case 1: {
                route = this.offRoadRoute;
                break;
            }
            case 2: {
                route = this.setupRoute;
                break;
            }
            case 3: {
                route = this.adrRoute;
                break;
            }
            default:
        }
        return route;
    }
    
    public Route getCurrentRoute() {
        return this.getRoute(this.currentRouteType);
    }
    
    public int getCurrentEditPos() {
        return this.currentEditPos;
    }
    
    public void setCurrentEditPos(final int currentEditPos) {
        this.currentEditPos = currentEditPos;
    }
    
    public AddressInputHandler createAddressInputHandler(final boolean b) {
        return this.createAddressInputHandler(b, false);
    }
    
    public AddressInputHandler createAddressInputHandler(final boolean b, final boolean b2) {
        AddressInputHandler addressInputHandler;
        if (AddressInputScreenHelper.getInstance().isSingleDestinationMode()) {
            switch (this.currentRouteType) {
                case 0:
                case 1: {
                    addressInputHandler = new SingleDestinationAIH();
                    break;
                }
                case 3: {
                    addressInputHandler = new AddressbookDestinationAIH();
                    break;
                }
                case 2: {
                    addressInputHandler = new PModeDestinationAIH();
                    break;
                }
                default: {
                    Navigation.getLogChannel().log(100000, 262231, this.currentRouteType);
                    addressInputHandler = null;
                    break;
                }
            }
        }
        else if (AddressInputScreenHelper.getInstance().isTourplanDestinationChangeActive() && this.currentEditPos != -1) {
            addressInputHandler = new TourplanEditAIH(this.currentEditPos);
        }
        else if (b2) {
            addressInputHandler = new TopPOIDestinationAIH();
        }
        else if (b) {
            addressInputHandler = new AddAndPositionAIH();
        }
        else {
            addressInputHandler = null;
        }
        return addressInputHandler;
    }
    
    public int getCurrentRouteType() {
        return this.currentRouteType;
    }
    
    public int getRouteLength(final int n) {
        return RouteUtil.getRouteLength(this.getRoute(n));
    }
    
    public CommandList reduceRouteToFinalDestination() {
        CommandList commandList = new CommandList();
        int n = this.getRouteLength(0);
        Route route = this.getCurrentRoute();
        if (n > 0) {
            RouteDestination routeDestination = route.getDestinationAtPosition(n - 1);
            Route route2 = new Route(new RouteDestination[]{routeDestination});
            commandList.add(new RmMakeRoutePersistentCommand(route2));
            commandList.add(new LISetCurrentLDCommand(routeDestination.getRouteLocation()));
        } else {
            commandList.add(new RmMakeRoutePersistentCommand(new Route()));
            commandList.add(new LISetCurrentLDCommand(Util.getVehicleCountryLocation()));
        }
        return commandList;
    }
    
    public boolean hasCurrentRouteMaxSize() {
        boolean b = false;
        final int routeLength = this.getRouteLength(this.currentRouteType);
        switch (this.currentRouteType) {
            case 0: {
                b = (routeLength >= 10);
                break;
            }
            case 1: {
                b = (routeLength >= 20);
                break;
            }
            case 2:
            case 3: {
                b = (routeLength >= 1);
                break;
            }
            default:
        }
        return b;
    }
    
    public boolean isRouteNavigable(int n) {
        int n2 = this.getRouteLength(n);
        if (n2 == 0) {
            return false;
        }
        Route route = this.getRoute(n);
        boolean bl = true;
        for (int i = 0; i < n2; ++i) {
            Location location = route.getDestinationAtPosition(i).getRouteLocation();
            bl &= location.isNavigable();
        }
        return bl;
    }
    
    public String getCurrentRouteTypeString() {
        return typeToString(this.currentRouteType);
    }
    
    public String getFormerRouteTypeString() {
        return typeToString(this.formerRouteType);
    }
    
    public static String typeToString(int n) {
        String string;
        switch (n) {
            case 0: {
                string = "ON_ROAD";
                break;
            }
            case 1: {
                string = "OFF_ROAD";
                break;
            }
            case 2: {
                string = "PMODE";
                break;
            }
            case 3: {
                string = "ADR";
                break;
            }
            case -1: {
                string = "NONE";
                break;
            }
            default: {
                string = "UNKNOWN";
            }
        }
        return string;
    }
}
