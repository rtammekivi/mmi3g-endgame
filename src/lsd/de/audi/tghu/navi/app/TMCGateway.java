/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app;

import de.audi.atip.interapp.navtmc.TMCService;
import de.audi.tghu.navi.app.HMIListenerManager;
import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.command.DSIResponseContainer;

public class TMCGateway
implements TMCService {
    private static TMCGateway instance;
    private TMCService service;

    private TMCGateway() {
    }

    public static TMCGateway getInstance() {
        if (instance == null) {
            instance = new TMCGateway();
        }
        return instance;
    }

    public void setService(TMCService tMCService) {
        this.service = tMCService;
        if (tMCService != null) {
            this.updateDistanceToDestination(DSIResponseContainer.getInstance().getRgDistanceToNextDestination());
            this.updateRgActive(DSIResponseContainer.getInstance().isRgActive());
            this.updateDynamicRgActive(HMIListenerManager.getInstance().getRouteListener().isDynamic());
            this.refreshTimeToNextAnnouncement();
        }
    }

    public int repeatOrAbortTmcMessageReadOutSince(long l) {
        int n = -1;
        if (this.service != null) {
            n = this.service.repeatOrAbortTmcMessageReadOutSince(l);
        } else {
            Navigation.getLogChannel().log(100000, 262145);
        }
        return n;
    }

    public void updateDistanceToDestination(long l) {
        if (this.service != null) {
            this.service.updateDistanceToDestination(l);
        } else {
            Navigation.getLogChannel().log(100000, 262146);
        }
    }

    public void updateRcci() {
        if (this.service != null) {
            this.service.updateRcci();
        } else {
            Navigation.getLogChannel().log(100000, 262147);
        }
    }

    public void updateRgActive(boolean bl) {
        if (this.service != null) {
            this.service.updateRgActive(bl);
        } else {
            Navigation.getLogChannel().log(100000, 262148);
        }
    }

    public void updateTimeToNextAnnouncement(long l) {
        if (this.service != null) {
            this.service.updateTimeToNextAnnouncement(l);
        } else {
            Navigation.getLogChannel().log(100000, 262149);
        }
    }

    public void updateDynamicRgActive(boolean bl) {
        if (this.service != null) {
            this.service.updateDynamicRgActive(bl);
        } else {
            Navigation.getLogChannel().log(100000, 262150);
        }
    }

    public void refreshTimeToNextAnnouncement() {
        long l = DSIResponseContainer.getInstance().getRgTimeToNextDestination();
        long l2 = DSIResponseContainer.getInstance().getRgTimeAfaToDestination();
        long l3 = l - l2;
        l3 *= 1000L;
        Navigation.getLogChannel().log(10000000, 262151, l2);
        this.updateTimeToNextAnnouncement(l3 > 0L ? l3 : l);
    }
}

