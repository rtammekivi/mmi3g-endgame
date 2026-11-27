/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.map;

import de.audi.tghu.navi.app.map.CtxFreeMap;
import de.audi.tghu.navi.app.map.GUIInterface;
import de.audi.tghu.navi.app.map.MVRequest;
import de.audi.tghu.navi.app.map.NaviInterface;
import de.audi.tghu.navi.app.map.RouteInfo;
import org.dsi.ifc.mapviewer.CPNavLocationWgs84;
import org.dsi.ifc.mapviewer.CPRect;
import org.dsi.ifc.navigation.Location;

class CtxCrosshairSetupMap
extends CtxFreeMap {
    CtxCrosshairSetupMap() {
    }

    void enter() {
        this.freezeMap();
        int n = this.getScreenWidth();
        int n2 = this.getScreenHeight();
        MVRequest.GetInstance().setZoomArea(new CPRect(0, 0, n, n2));
        this.setHotPoint(n >> 1, n2 >> 1);
        MVRequest.GetInstance().setMode(3);
        MVRequest.GetInstance().setRotation((short)0);
        int n3 = this.retriveZoomListIndex(100.0f);
        MVRequest.GetInstance().setZoomLevel(n3);
        GUIInterface.GetInstance().setMagnification(n3);
        Location location = NaviInterface.GetInstance().getCurrentLocation();
        if (location != null) {
            int n6;
            int n7;
            int n5;
            int n4;
            if (this.getMapPosition() == null) {
                n5 = 0;
                n4 = 0;
            } else {
                n5 = this.getMapPosition().getLongitude();
                n4 = this.getMapPosition().getLatitude();
            }
            n6 = location.getLongitude();
            n7 = location.getLatitude();
            if (n6 == 0 && n7 == 0) {
                MVRequest.GetInstance().setLocationByLocation(location);
            } else if (n5 != n6 || n4 != n7) {
                MVRequest.GetInstance().setMapPosition(new CPNavLocationWgs84(n6, n7));
            }
        }
        super.enter();
        MVRequest.GetInstance().setViewType(0);
        MVRequest.GetInstance().setCitymodelVisible(false);
        GUIInterface.GetInstance().switchToRightSidebar();
        this.shutdownAdditionalInfos();
        RouteInfo.GetInstance().hide();
        GUIInterface.GetInstance().setTopBarVisible(true);
        this.showMap(true);
        this.unfreezeMap();
    }

    void exit() {
        super.exit();
        GUIInterface.GetInstance().setTopBarVisible(false);
    }

    void updateViewFreeze(boolean[] blArray) {
        super.updateViewFreeze(blArray);
        if (!blArray[this.getCurrentViewIndex()]) {
            MVRequest.GetInstance().getInfoForPosition();
            this.setCrosshairTimerDelay(100L);
        }
    }

    void setSetupOrientation(int n, boolean bl) {
    }

    void keyPressed(int n) {
        super.keyPressed(n);
        switch (n) {
            case 40535: {
                if (!(this.getActiveInfoListIndex() == -1)) {
                    GUIInterface.GetInstance().fireModelEvent(n);
                }
                break;
            }
            default:
        }
    }

    void keyReleased(int n) {
        super.keyReleased(n);
        if (n == 40535) {
            GUIInterface.GetInstance().fireModelEvent(40617);
        }
    }
}

