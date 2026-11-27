/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.mapviewer;

import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.mapviewer.CPAvailableRoute;
import org.dsi.ifc.mapviewer.CPNavLocationWgs84;
import org.dsi.ifc.mapviewer.CPPoint;
import org.dsi.ifc.mapviewer.CPPosInfo;
import org.dsi.ifc.mapviewer.CPRect;
import org.dsi.ifc.mapviewer.PoiTypeVisibility;
import org.dsi.ifc.mapviewer.RouteBrowserInfo;
import org.dsi.ifc.mapviewer.ViewPort;

public interface DSIMapViewerListener
extends DSIListener {
    public void updateReady(boolean var1, int var2);

    public void updateCurrentViewIndex(short var1, int var2);

    public void updateCurrentViewType(int var1, int var2);

    public void updateDayNightView(boolean var1, int var2);

    public void updateViewConfiguredList(short[] var1, int var2);

    public void updateViewScreenViewPort(CPRect[] var1, int var2);

    public void updateViewVisible(boolean[] var1, int var2);

    public void updateViewFreeze(boolean[] var1, int var2);

    public void updateZoomLevel(float var1, int var2);

    public void updateZoomList(float[] var1, int var2);

    public void updateZoomListIndex(int var1, int var2);

    public void updateMapRotation(short var1, int var2);

    public void updateMapPosition(CPNavLocationWgs84 var1, int var2);

    public void updateMapOrientation(int var1, int var2);

    public void updateCarPosition(CPPoint var1, int var2);

    public void updateTmcVisible(boolean var1, int var2);

    public void updatePoiVisible(PoiTypeVisibility[] var1, int var2);

    public void updateAutoZoomEnabled(boolean var1, int var2);

    public void updateManoeuvreZoomEnabled(boolean var1, int var2);

    public void updateZoomEngineState(int var1, int var2);

    public void updateRecommendedZoom(float var1, int var2);

    public void updateManoeuvreViewsAvailable(short[] var1, int var2);

    public void updateManoeuvreViewActive(int var1, int var2);

    public void updateType3D(int var1, int var2);

    public void updateRBInfoOfSelectedSegments(RouteBrowserInfo var1, int var2);

    public void updateMapMode(int var1, int var2);

    public void updateSelectedPoi(CPPosInfo var1, int var2);

    public void updateSpeedAndFlowVisible(boolean var1, int var2);

    public void updateAvailableRoutes(CPAvailableRoute[] var1, int var2);

    public void updateViewPort(ViewPort var1, int var2);

    public void getNumberOfPOIs(long var1);

    public void unpackPOIContainerResult(boolean var1);

    public void configureFlags(long[] var1);

    public void showLandmark(float var1);

    public void getInfoForPosition(CPPosInfo[] var1);
}

