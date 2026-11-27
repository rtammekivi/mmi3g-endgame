/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.addressbook.app;

import de.audi.atip.log.LogChannel;
import de.audi.tghu.addressbook.app.AddressBookApplication;
import de.audi.tghu.addressbook.app.common.ADBNaviService;
import org.dsi.ifc.addressbook.ADBEntry;
import org.dsi.ifc.navigation.Location;

public class NaviGateway {
    private ADBNaviService naviService;
    private LogChannel log;

    public NaviGateway(LogChannel logChannel) {
        this.log = logChannel;
    }

    public void setNaviService(ADBNaviService aDBNaviService) {
        this.naviService = aDBNaviService;
    }

    public void navigateTo(Location location, String string) {
        if (this.naviService == null) {
            this.log.log(10000, 458824);
            return;
        }
        this.naviService.navigateTo(location, string);
    }

    public void sdsSetAddressbookDestination(Location location, String string) {
        if (this.naviService == null) {
            this.log.log(10000, 458825);
            return;
        }
        this.naviService.sdsSetAddressbookDestination(location, string);
    }

    public void sdsEntryNavigate() {
        if (this.naviService == null) {
            this.log.log(10000, 458826);
            return;
        }
        this.naviService.sdsEntryNavigate();
    }

    public void sdsAlternativeRouteGet() {
        if (this.naviService == null) {
            this.log.log(10000, 458827);
            return;
        }
        this.naviService.sdsAlternativeRouteGet();
    }

    public void registerHandler(ADBNaviService.LocationInputHandler locationInputHandler, ADBEntry aDBEntry, short s) {
        if (this.naviService == null) {
            this.log.log(10000, 458828);
            return;
        }
        this.log.log(10000000, 458829, (Object)aDBEntry, (long)s);
        AddressBookApplication.getInstance().getModelBank().adrEditNavCreateStartTryBestMatchChoice.setValue(1);
        AddressBookApplication.getInstance().setLocationInputDirty(false, null);
        this.naviService.registerHandler(locationInputHandler, aDBEntry, s);
    }

    public void registerHandler(ADBNaviService.LocationInputHandler locationInputHandler, Location location) {
        if (this.naviService == null) {
            this.log.log(10000, 458828);
            return;
        }
        this.log.log(10000000, 458830, (Object)location);
        AddressBookApplication.getInstance().getModelBank().adrEditNavCreateStartTryBestMatchChoice.setValue(0);
        AddressBookApplication.getInstance().setLocationInputDirty(false, location);
        this.naviService.registerHandler(locationInputHandler, location);
    }

    public String getLocationTitle(Location location) {
        if (this.naviService == null) {
            this.log.log(10000, 458831);
            return "";
        }
        return this.naviService.getLocationTitle(location);
    }
}

