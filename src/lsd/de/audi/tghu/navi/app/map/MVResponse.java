/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.map;

import de.audi.atip.base.Framework;
import de.audi.atip.log.LogChannel;
import de.audi.tghu.navi.app.map.MVRequest;
import de.audi.tghu.navi.app.map.Map;
import org.dsi.ifc.mapviewer.CPAvailableRoute;
import org.dsi.ifc.mapviewer.CPNavLocationWgs84;
import org.dsi.ifc.mapviewer.CPPoint;
import org.dsi.ifc.mapviewer.CPPosInfo;
import org.dsi.ifc.mapviewer.CPRect;
import org.dsi.ifc.mapviewer.DSIMapViewerListener;
import org.dsi.ifc.mapviewer.PoiTypeVisibility;
import org.dsi.ifc.mapviewer.RouteBrowserInfo;
import org.dsi.ifc.mapviewer.ViewPort;

class MVResponse
implements DSIMapViewerListener {
    private static MVResponse sInstance = null;
    private LogChannel mDSILogChannel = Framework.getLogChannel("App.Map.DSI");

    public static synchronized MVResponse GetInstance() {
        if (sInstance == null) {
            sInstance = new MVResponse();
        }
        return sInstance;
    }

    private MVResponse() {
    }

    public void updateReady(boolean bl, int n) {
        if (n == 1) {
            this.mDSILogChannel.log(10000000, 263310, bl);
            Map.GetInstance().getActiveContext().updateReady(bl);
        }
    }

    public void updateCurrentViewIndex(short s, int n) {
        if (n == 1) {
            this.mDSILogChannel.log(10000000, 263311);
            Map.GetInstance().getActiveContext().updateCurrentViewIndex(s);
        }
    }

    public void updateCurrentViewType(int n, int n2) {
        if (n2 == 1) {
            this.mDSILogChannel.log(10000000, 263312);
            Map.GetInstance().getActiveContext().updateCurrentViewType(n);
        }
    }

    public void updateDayNightView(boolean bl, int n) {
        if (n == 1) {
            this.mDSILogChannel.log(10000000, 263313);
            Map.GetInstance().getActiveContext().updateDayNightView(bl);
        }
    }

    public void updateViewConfiguredList(short[] sArray, int n) {
        if (n == 1) {
            this.mDSILogChannel.log(10000000, 263314);
            Map.GetInstance().getActiveContext().updateViewConfiguredList(sArray);
        }
    }

    public void updateViewScreenViewPort(CPRect[] cPRectArray, int n) {
        if (n == 1) {
            this.mDSILogChannel.log(10000000, 263315);
            Map.GetInstance().getActiveContext().updateViewScreenViewPort(cPRectArray);
        }
    }

    public void updateViewVisible(boolean[] blArray, int n) {
        if (n == 1) {
            this.mDSILogChannel.log(10000000, 263316, blArray[0]);
            Map.GetInstance().getActiveContext().updateViewVisible(blArray);
        }
    }

    public void updateViewFreeze(boolean[] blArray, int n) {
        if (n == 1) {
            this.mDSILogChannel.log(10000000, 263317, blArray[0]);
            Map.GetInstance().getActiveContext().updateViewFreeze(blArray);
        }
    }

    public void updateZoomLevel(float f, int n) {
    }

    public void updateZoomList(float[] fArray, int n) {
        if (n == 1) {
            this.mDSILogChannel.log(10000000, 263318);
            Map.GetInstance().getActiveContext().updateZoomList(fArray);
        }
    }

    public void updateZoomListIndex(int n, int n2) {
        if (n2 == 1) {
            this.mDSILogChannel.log(10000000, 263319, (long)n);
            Map.GetInstance().getActiveContext().updateZoomListIndex(n);
        }
    }

    public void updateMapRotation(short s, int n) {
        if (n == 1) {
            this.mDSILogChannel.log(100000000, 263320, (long)s);
            Map.GetInstance().getActiveContext().updateMapRotation(s);
        }
    }

    public void updateMapPosition(CPNavLocationWgs84 cPNavLocationWgs84, int n) {
        if (n == 1) {
            this.mDSILogChannel.log(100000000, 263321);
            Map.GetInstance().getActiveContext().updateMapPosition(cPNavLocationWgs84);
        }
    }

    public void updateMapOrientation(int n, int n2) {
        if (n2 == 1) {
            this.mDSILogChannel.log(10000000, 263322, (long)n);
            Map.GetInstance().getActiveContext().updateMapOrientation(n);
        }
    }

    public void updateCarPosition(CPPoint cPPoint, int n) {
        if (n == 1) {
            this.mDSILogChannel.log(100000000, 263323);
            Map.GetInstance().getActiveContext().updateCarPosition(cPPoint);
        }
    }

    public void updateTmcVisible(boolean bl, int n) {
        if (n == 1) {
            this.mDSILogChannel.log(10000000, 263324);
            Map.GetInstance().getActiveContext().updateTmcVisible(bl);
        }
    }

    public void updatePoiVisible(PoiTypeVisibility[] poiTypeVisibilityArray, int n) {
        if (n == 1) {
            this.mDSILogChannel.log(10000000, 263325);
            Map.GetInstance().getActiveContext().updatePoiVisible(poiTypeVisibilityArray);
        }
    }

    public void updateSelectedPoi(CPPosInfo cPPosInfo, int n) {
        if (n == 1) {
            this.mDSILogChannel.log(10000000, 263326);
            Map.GetInstance().getActiveContext().updateSelectedPoi(cPPosInfo);
        }
    }

    public void updateAutoZoomEnabled(boolean bl, int n) {
        if (n == 1) {
            this.mDSILogChannel.log(10000000, 263327, bl);
            Map.GetInstance().getActiveContext().updateAutoZoomEnabled(bl);
        }
    }

    public void updateManoeuvreZoomEnabled(boolean bl, int n) {
        if (n == 1) {
            this.mDSILogChannel.log(10000000, 263328, bl);
            Map.GetInstance().getActiveContext().updateManoeuvreZoomEnabled(bl);
        }
    }

    public void updateZoomEngineState(int n, int n2) {
        if (n2 == 1) {
            this.mDSILogChannel.log(10000000, 263329, (long)n);
            Map.GetInstance().getActiveContext().updateZoomEngineState(n);
        }
    }

    public void updateRecommendedZoom(float f, int n) {
        if (n == 1) {
            this.mDSILogChannel.log(10000000, 263330, (double)f);
            Map.GetInstance().getActiveContext().updateRecommendedZoom(f / 100.0f);
        }
    }

    public void updateManoeuvreViewsAvailable(short[] sArray, int n) {
        if (n == 1) {
            this.mDSILogChannel.log(10000000, 263331);
            Map.GetInstance().getActiveContext().updateManoeuvreViewsAvailable(sArray);
        }
    }

    public void updateManoeuvreViewActive(int n, int n2) {
        if (n2 == 1) {
            this.mDSILogChannel.log(10000000, 263332);
            Map.GetInstance().getActiveContext().updateManoeuvreViewActive(n);
        }
    }

    public void updateType3D(int n, int n2) {
    }

    public void getNumberOfPOIs(long l) {
        this.mDSILogChannel.log(10000000, 263333, l);
        MVRequest.GetInstance().getNumberOfPOIsActive(false);
        Map.GetInstance().getActiveContext().updateNumberOfPOIs(l);
    }

    public void updateRBInfoOfSelectedSegments(RouteBrowserInfo routeBrowserInfo, int n) {
        this.mDSILogChannel.log(10000000, 263334);
        Map.GetInstance().getActiveContext().updateRBInfoOfSelectedSegments(routeBrowserInfo);
    }

    public void getInfoForPosition(CPPosInfo[] cPPosInfoArray) {
        this.mDSILogChannel.log(10000000, 263335);
        MVRequest.GetInstance().getInfoForPositionIsActive(false);
        if (MVRequest.GetInstance().getQueueGetInfoForPosition()) {
            MVRequest.GetInstance().getInfoForPosition();
        } else {
            Map.GetInstance().getActiveContext().updateInfoForPosition(cPPosInfoArray);
        }
    }

    public void unpackPOIContainerResult(boolean bl) {
        this.mDSILogChannel.log(10000000, 263336);
        MVRequest.GetInstance().unpackPOIContainerIsActive(false);
        Map.GetInstance().getActiveContext().unpackPOIContainerResult(bl);
    }

    public void configureFlags(long[] lArray) {
        this.mDSILogChannel.log(10000000, 263337);
        MVRequest.GetInstance().configureFlagsIsActive(false);
        Map.GetInstance().getActiveContext().configureFlags(lArray);
    }

    public void showLandmark(float f) {
        this.mDSILogChannel.log(10000000, 263338);
        MVRequest.GetInstance().showLandmarkIsActive(false);
        Map.GetInstance().getActiveContext().showLandmark(f);
    }

    public void updateMapMode(int n, int n2) {
        if (n2 == 1) {
            this.mDSILogChannel.log(10000000, 263339);
            Map.GetInstance().getActiveContext().updateMapMode(n);
        }
    }

    public void updateSpeedAndFlowVisible(boolean bl, int n) {
        if (n == 1) {
            this.mDSILogChannel.log(10000000, 263340);
            Map.GetInstance().getActiveContext().updateSpeedAndFlowVisible(bl);
        }
    }

    public void updateAvailableRoutes(CPAvailableRoute[] cPAvailableRouteArray, int n) {
        if (n == 1) {
            this.mDSILogChannel.log(10000000, 263341);
            Map.GetInstance().getActiveContext().updateAvailableRoutes(cPAvailableRouteArray);
        }
    }

    public void updateViewPort(ViewPort viewPort, int n) {
        if (n == 1) {
            this.mDSILogChannel.log(100000000, 263342);
            Map.GetInstance().getActiveContext().updateViewPort(viewPort);
        }
    }

    public void asyncException(int n, String string, int n2) {
        this.mDSILogChannel.log(10000, "Response: asyncException:\ncode = %2\nmsg = %1\ntype = %3", (Object)string, (long)n, (long)n2);
    }

    public void getSoftJumpRunning(boolean bl) {
    }

    public void getSoftRotationRunning(boolean bl) {
    }

    public void getSoftTiltRunning(boolean bl) {
    }

    public void getSoftZoomRunning(boolean bl) {
    }

    public void updateInterplolationRunning(short s, int n) {
    }
}

