/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app;

import de.audi.atip.interapp.NaviService;
import de.audi.tghu.addressbook.app.common.ADBNaviService;
import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.RouteManager;
import de.audi.tghu.navi.app.adb.AddressBookHandler;
import de.audi.tghu.navi.app.command.CheckTryBestMatchResultCommand;
import de.audi.tghu.navi.app.command.CommandList;
import de.audi.tghu.navi.app.command.DSIResponseContainer;
import de.audi.tghu.navi.app.command.LISetCurrentLDCommand;
import de.audi.tghu.navi.app.command.LITryBestMatchCommand;
import de.audi.tghu.navi.app.li.AddressInputManager;
import de.audi.tghu.navi.app.util.FunctionCounter;
import de.audi.tghu.navi.app.util.Title;
import de.audi.tghu.navi.app.util.Util;
import org.dsi.ifc.addressbook.ADBEntry;
import org.dsi.ifc.navigation.Location;
import org.dsi.ifc.navigation.PosPosition;
import org.dsi.ifc.navigation.Route;
import org.dsi.ifc.navigation.RouteDestination;

public class InterAppService
implements ADBNaviService,
NaviService {
    private ADBNaviService.LocationInputHandler locationInputHandler = null;

    public void navigateTo(Location location, String string) {
        this.removeHandler();
        RouteManager.getInstance().restoreNavigationRoute();
        AddressBookHandler.getInstance().setLocation(location, string);
    }

    public void sdsSetAddressbookDestination(Location location, String string) {
        Navigation.getLogChannel().log(10000000, 262297, (Object)location, (Object)string);
        this.removeHandler();
        RouteManager.getInstance().restoreNavigationRoute();
        Util.setDescriptionOnLocation(location, string);
        Navigation.getInstance().getSdsHandler().setAddressbookDestination(location);
    }

    public void sdsEntryNavigate() {
        Navigation.getLogChannel().log(10000000, 262298);
        Navigation.getInstance().getSdsHandler().startGuidance();
    }

    public void sdsAlternativeRouteGet() {
        Navigation.getLogChannel().log(10000000, 262299);
        AddressBookHandler.getInstance().adbAlternativeRouteGet();
    }

    public void registerHandler(ADBNaviService.LocationInputHandler locationInputHandler, ADBEntry aDBEntry, short s) {
        FunctionCounter.getInstance().incCounter(50);
        this.handlerRegistered(locationInputHandler);
        CommandList commandList = RouteManager.getInstance().switchCurrentRouteType(3);
        commandList.setMode(0);
        commandList.add(AddressInputManager.getInstance().abortAddressInput(false));
        commandList.add(new LITryBestMatchCommand(aDBEntry, s));
        commandList.add(new CheckTryBestMatchResultCommand());
        commandList.add(new LISetCurrentLDCommand(){

            public void execute() {
                super.setLocation(DSIResponseContainer.getInstance().getTryBestMatchResultData().getLocation());
                super.execute();
            }
        });
        commandList.add(AddressInputManager.getInstance().acceptCurrentInput(RouteManager.getInstance().createAddressInputHandler(true)));
        commandList.execute("InterAppService#registerHandler");
    }

    public void registerHandler(ADBNaviService.LocationInputHandler locationInputHandler, Location location) {
        this.handlerRegistered(locationInputHandler);
        Route route = new Route();
        route.addDestinationAtPosition(new RouteDestination(location, null), 0);
        RouteManager.getInstance().initializeRoute(3, route);
        CommandList commandList = new CommandList();
        commandList.add(RouteManager.getInstance().switchCurrentRouteType(3));
        commandList.execute("InterAppService#registerHandler");
    }

    public void removeHandler() {
        Navigation.getLogChannel().log(10000000, 262300, (Object)this.locationInputHandler);
        if (this.locationInputHandler != null) {
            this.locationInputHandler.sessionClosed();
            this.locationInputHandler = null;
        }
    }

    public boolean isHandlerRegistered() {
        return this.locationInputHandler != null;
    }

    public ADBNaviService.LocationInputHandler getCurrentLocationInputHandler() {
        return this.locationInputHandler;
    }

    private void handlerRegistered(ADBNaviService.LocationInputHandler locationInputHandler) {
        if (this.locationInputHandler != null) {
            Navigation.getLogChannel().log(1000000, 262301);
        }
        this.locationInputHandler = locationInputHandler;
    }

    public String getLocationTitle(Location location) {
        Title title = new Title(location, false);
        return title.getDefaultTitle();
    }

    public int computeRelativeDirection(int n, int n2) {
        PosPosition posPosition = Util.getVehiclePosition();
        int n3 = 0;
        if (posPosition != null) {
            int n4 = Util.computeAbsoluteDirection(posPosition, n, n2);
            int n5 = Util.getVehicleHeading();
            n3 = Util.convertRotatingDirection(n4, n5);
        } else {
            Navigation.getLogChannel().log(10000, 262302);
        }
        return n3;
    }

    public int computeRelativeAirDistance(int n, int n2) {
        PosPosition posPosition = Util.getVehiclePosition();
        int n3 = 0;
        if (posPosition != null) {
            n3 = Util.computeAirDistance(posPosition.getLongitude(), posPosition.getLatitude(), n, n2);
        } else {
            Navigation.getLogChannel().log(10000, 262303);
        }
        return n3;
    }
}

