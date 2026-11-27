/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.map;

import de.audi.tghu.navi.app.map.Context;
import de.audi.tghu.navi.app.map.CtxShown;
import de.audi.tghu.navi.app.map.GUIInterface;
import de.audi.tghu.navi.app.map.MVRequest;
import de.audi.tghu.navi.app.map.Map;
import de.audi.tghu.navi.app.map.NaviInterface;
import de.audi.tghu.navi.app.map.RouteInfo;

class CtxDestinationMap
extends CtxShown {
    CtxDestinationMap() {
    }

    void enter() {
        super.enter();
        GUIInterface.GetInstance().switchToRightSidebar();
        GUIInterface.GetInstance().enableOrientation(false);
        RouteInfo.GetInstance().show();
        MVRequest.GetInstance().setViewType(0);
        MVRequest.GetInstance().setMode(9);
        this.initAdditionalInfos();
        MVRequest.GetInstance().setRotation((short)0);
        if (Map.GetInstance().getOldActiveContextIndex() != 13) {
            int n = this.retriveZoomListIndex(400.0f);
            MVRequest.GetInstance().setZoomLevel(n);
            GUIInterface.GetInstance().setMagnification(n);
        }
        if (!(Context.sManoeuvreZoomDisabledWithReturn || Map.GetInstance().getActiveContextIndex() == 4 || this.getZoomEngineState() != 3 || this.getSetupAutoZoom() != 0 && this.getSetupAutoZoom() != -1)) {
            Map.GetInstance().getActiveContext().setSwitchbackToDestinationMap(true);
            Map.GetInstance().switchToContext(10);
        }
        this.showMap(true);
        this.unfreezeMap();
    }

    void stopoverHasBeenPassed() {
        super.stopoverHasBeenPassed();
        this.setMapPosition();
    }

    void initAdditionalInfos() {
        super.initAdditionalInfos();
        this.setMapPosition();
    }

    void updateZoomEngineState(int n) {
        super.updateZoomEngineState(n);
        if (n == 3 && (this.getSetupAutoZoom() == 0 || this.getSetupAutoZoom() == -1)) {
            Context.sManoeuvreZoomDisabledWithReturn = false;
            Map.GetInstance().switchToContext(10);
            Map.GetInstance().getActiveContext().setSwitchbackToDestinationMap(true);
        }
    }

    private void setMapPosition() {
        int n = 2;
        long l = NaviInterface.GetInstance().stopover();
        if (l >= (long)(NaviInterface.GetInstance().getRouteListLength() - 1)) {
            n = 1;
        }
        this.getLogChannel().log(1000000, "setting map to " + (n == 2 ? "stopover #" + l : "destination"));
        this.setVisibleArea();
        MVRequest.GetInstance().setLocation(n, (int)l);
    }

    void setUserZoomIndex(int n) {
    }

    void updateRgActive(boolean bl) {
        super.updateRgActive(bl);
        this.setVisibleArea();
    }
}

