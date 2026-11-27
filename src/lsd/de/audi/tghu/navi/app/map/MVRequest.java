// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.navi.app.map;

import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.mapviewer.CPMapFlag;
import org.dsi.ifc.mapviewer.PoiTypeVisibility;
import de.audi.tghu.navi.app.util.LocationFormatter;
import org.dsi.ifc.navigation.Location;
import org.dsi.ifc.mapviewer.CPPoint;
import org.dsi.ifc.mapviewer.CPNavLocationWgs84;
import org.dsi.ifc.mapviewer.CPRect;
import de.audi.atip.base.Framework;
import org.dsi.ifc.mapviewer.DSIMapViewer;
import de.audi.atip.log.LogChannel;

class MVRequest
{
    private static MVRequest sInstance;
    private LogChannel mDSILogChannel;
    private DSIMapViewer mDSI;
    private boolean mGetNumberOfPOIsActive;
    private boolean mGetInfoForPositionActive;
    private boolean mQueueGetInfoForPosition;
    private boolean mShowLandmarkActive;
    private boolean mConfigureFlagsActive;
    private boolean mUnpackPOIContainerActive;
    
    public static synchronized MVRequest GetInstance() {
        if (MVRequest.sInstance == null) {
            MVRequest.sInstance = new MVRequest();
        }
        return MVRequest.sInstance;
    }
    
    private MVRequest() {
        this.mGetNumberOfPOIsActive = false;
        this.mGetInfoForPositionActive = false;
        this.mQueueGetInfoForPosition = false;
        this.mShowLandmarkActive = false;
        this.mConfigureFlagsActive = false;
        this.mUnpackPOIContainerActive = false;
        this.mDSILogChannel = Framework.getLogChannel("App.Map.DSI");
    }
    
    void setDSIMapViewer(final DSIMapViewer mdsi) {
        this.mDSI = mdsi;
    }
    
    DSIMapViewer getDSIMapViewer() {
        return this.mDSI;
    }
    
    void viewSetScreenViewport(final short n, final CPRect cpRect) {
        try {
            this.mDSILogChannel.log(10000000, 263185, cpRect.toString(), n);
            this.mDSI.viewSetScreenViewport(n, cpRect);
        }
        catch (final Exception ex) {
            this.mDSILogChannel.log(10000, 263186);
        }
    }
    
    void viewSetVisible(final short n, final boolean b) {
        try {
            this.mDSILogChannel.log(10000000, 263187, b, n);
            Map.GetInstance().getActiveContext().setRequestedVisibility(n, b);
            this.mDSI.viewSetVisible(n, b);
        }
        catch (final Exception ex) {
            this.mDSILogChannel.log(10000, 263188);
        }
    }
    
    void viewFreeze(final short n, final boolean b) {
        try {
            this.mDSILogChannel.log(10000000, 263189, b, n);
            Map.GetInstance().getActiveContext().setRequestedFreeze(n, b);
            this.mDSI.viewFreeze(n, b);
        }
        catch (final Exception ex) {
            this.mDSILogChannel.log(10000, 263190);
        }
    }
    
    void setDayView() {
        try {
            this.mDSILogChannel.log(10000000, 263191);
            this.mDSI.setDayView();
        }
        catch (final Exception ex) {
            this.mDSILogChannel.log(10000, 263192);
        }
    }
    
    void setNightView() {
        try {
            this.mDSILogChannel.log(10000000, 263193);
            this.mDSI.setNightView();
        }
        catch (final Exception ex) {
            this.mDSILogChannel.log(10000, 263194);
        }
    }
    
    void selectView(final short n) {
        try {
            this.mDSILogChannel.log(10000000, 263195, n);
            this.mDSI.selectView(n);
        }
        catch (final Exception ex) {
            this.mDSILogChannel.log(10000, 263196);
        }
    }
    
    void setViewType(final int n) {
        try {
            this.mDSILogChannel.log(10000000, 263197, n);
            Map.GetInstance().getActiveContext().setRequestedViewType(n);
            this.mDSI.setViewType(n);
        }
        catch (final Exception ex) {
            this.mDSILogChannel.log(10000, 263198);
        }
    }
    
    void setMode(final int mode) {
        try {
            this.mDSILogChannel.log(10000000, 263199, mode);
            this.mDSI.setMode(mode);
        }
        catch (final Exception ex) {
            this.mDSILogChannel.log(10000, 263200);
        }
    }
    
    void setMapPosition(final CPNavLocationWgs84 mapPosition) {
        try {
            this.mDSILogChannel.log(10000000, 263201, mapPosition.toString());
            this.mDSI.setMapPosition(mapPosition);
        }
        catch (final Exception ex) {
            this.mDSILogChannel.log(10000, 263202);
        }
    }
    
    void setMapViewPort(final CPNavLocationWgs84 cpNavLocationWgs84, final short n, final int n2) {
        try {
            this.mDSILogChannel.log(10000000, 263203, cpNavLocationWgs84.toString(), n, n2);
            this.mDSI.setMapViewPort(cpNavLocationWgs84, n, n2);
        }
        catch (final Exception ex) {
            this.mDSILogChannel.log(10000, 263204);
        }
    }
    
    void zoomIn() {
        try {
            this.mDSILogChannel.log(10000000, 263205);
            this.mDSI.zoomIn();
        }
        catch (final Exception ex) {
            this.mDSILogChannel.log(10000, 263206);
        }
    }
    
    void zoomOut() {
        try {
            this.mDSILogChannel.log(10000000, 263207);
            this.mDSI.zoomOut();
        }
        catch (final Exception ex) {
            this.mDSILogChannel.log(10000, 263208);
        }
    }
    
    void setZoomLevel(final int requestedZoomListIndex) {
        try {
            this.mDSILogChannel.log(10000000, 263209, requestedZoomListIndex);
            if (requestedZoomListIndex > -1) {
                Map.GetInstance().getActiveContext().setRequestedZoomListIndex(requestedZoomListIndex);
            }
            this.mDSI.setZoomLevel(-1.0f, requestedZoomListIndex);
        }
        catch (final Exception ex) {
            this.mDSILogChannel.log(10000, 263210);
        }
    }
    
    void setRotation(final short rotation) {
        try {
            this.mDSILogChannel.log(10000000, 263211, rotation);
            this.mDSI.setRotation(rotation);
        }
        catch (final Exception ex) {
            this.mDSILogChannel.log(10000, 263212);
        }
    }
    
    void setOrientation(final int n) {
        try {
            this.mDSILogChannel.log(10000000, 263213, n);
            this.mDSI.setOrientation(n, new CPPoint());
        }
        catch (final Exception ex) {
            this.mDSILogChannel.log(10000, 263214);
        }
    }
    
    void setMapViewportByLD(final Location location, final Location location2) {
        try {
            this.mDSILogChannel.log(10000000, 263215, LocationFormatter.formatLocationShort(location), LocationFormatter.formatLocationShort(location2));
            this.mDSI.setMapViewportByLD(location, location2);
        }
        catch (final Exception ex) {
            this.mDSILogChannel.log(10000, 263216);
        }
    }
    
    void setLocation(final int n, final int n2) {
        try {
            this.mDSILogChannel.log(10000000, 263217, n, n2);
            this.mDSI.setLocation(n, (short)n2);
        }
        catch (final Exception ex) {
            this.mDSILogChannel.log(10000, 263218);
        }
    }
    
    void setLocationByLocation(final Location locationByLocation) {
        try {
            this.mDSILogChannel.log(10000000, 263219, LocationFormatter.formatLocationShort(locationByLocation));
            this.mDSI.setLocationByLocation(locationByLocation);
        }
        catch (final Exception ex) {
            this.mDSILogChannel.log(10000, 263220);
        }
    }
    
    void setCarPosition(final CPPoint carPosition) {
        try {
            this.mDSILogChannel.log(10000000, 263221, carPosition.toString());
            this.mDSI.setCarPosition(carPosition);
        }
        catch (final Exception ex) {
            this.mDSILogChannel.log(10000, 263222);
        }
    }
    
    void getInfoForPosition() {
        if (this.getInfoForPositionIsActive(true)) {
            this.mDSILogChannel.log(100000, 263223);
            this.mQueueGetInfoForPosition = true;
            return;
        }
        try {
            this.mDSILogChannel.log(10000000, 263224);
            this.mDSI.getInfoForPosition();
        }
        catch (final Exception ex) {
            this.mDSILogChannel.log(10000, 263225);
        }
    }
    
    synchronized boolean getInfoForPositionIsActive(final boolean mGetInfoForPositionActive) {
        final boolean mGetInfoForPositionActive2 = this.mGetInfoForPositionActive;
        this.mGetInfoForPositionActive = mGetInfoForPositionActive;
        return mGetInfoForPositionActive2;
    }
    
    boolean getQueueGetInfoForPosition() {
        final boolean mQueueGetInfoForPosition = this.mQueueGetInfoForPosition;
        this.mQueueGetInfoForPosition = false;
        return mQueueGetInfoForPosition;
    }
    
    void selectNextPOI() {
        try {
            this.mDSILogChannel.log(10000000, 263226);
            this.mDSI.selectNextPOI();
        }
        catch (final Exception ex) {
            this.mDSILogChannel.log(10000, 263227);
        }
    }
    
    void selectPrevPOI() {
        try {
            this.mDSILogChannel.log(10000000, 263228);
            this.mDSI.selectPrevPOI();
        }
        catch (final Exception ex) {
            this.mDSILogChannel.log(10000, 263229);
        }
    }
    
    void startScrollToDirection(final int n) {
        try {
            this.mDSILogChannel.log(10000000, 263230, n);
            this.mDSI.startScrollToDirection(n);
        }
        catch (final Exception ex) {
            this.mDSILogChannel.log(10000, 263231);
        }
    }
    
    void stopScrollToDirection() {
        try {
            this.mDSILogChannel.log(10000000, 263232);
            this.mDSI.stopScrollToDirection();
        }
        catch (final Exception ex) {
            this.mDSILogChannel.log(10000, 263233);
        }
    }
    
    void configureVisiblePOIs(final PoiTypeVisibility[] array) {
        if (array == null || array.length == 0) {
            this.mDSILogChannel.log(10000000, "Calling configureVisiblePOIs() - Ignoring configureVisiblePOIs since array is empty!");
            return;
        }
        try {
            this.mDSILogChannel.log(10000000, 263234, array.length);
            this.mDSI.configureVisiblePOIs(array);
        }
        catch (final Exception ex) {
            this.mDSILogChannel.log(10000, 263235);
        }
    }
    
    void showTMCMessages(final boolean b) {
        try {
            this.mDSILogChannel.log(10000000, 263236, b);
            this.mDSI.showTMCMessages(b);
        }
        catch (final Exception ex) {
            this.mDSILogChannel.log(10000, 263237);
        }
    }
    
    void goToTMCMessage(final long n) {
        try {
            this.mDSILogChannel.log(10000000, 263238, n);
            this.mDSI.goToTMCMessage(n);
        }
        catch (final Exception ex) {
            this.mDSILogChannel.log(10000, 263239);
        }
    }
    
    void autoZoomEnable(final boolean b) {
        try {
            this.mDSILogChannel.log(10000000, 263240, b);
            this.mDSI.autoZoomEnable(b);
        }
        catch (final Exception ex) {
            this.mDSILogChannel.log(10000, 263241);
        }
    }
    
    void manoeuvreZoomEnable(final boolean b) {
        try {
            this.mDSILogChannel.log(10000000, 263242, b);
            this.mDSI.manoeuvreZoomEnable(b);
        }
        catch (final Exception ex) {
            this.mDSILogChannel.log(10000, 263243);
        }
    }
    
    void configureISZ(final short n) {
        try {
            this.mDSILogChannel.log(10000000, 263244, n);
            this.mDSI.configureISZ(n);
        }
        catch (final Exception ex) {
            this.mDSILogChannel.log(10000, 263245);
        }
    }
    
    void selectManoeuvreView(final int n, final boolean b) {
        try {
            this.mDSILogChannel.log(10000000, 263246, b, n);
            this.mDSI.selectManoeuvreView(n, b);
        }
        catch (final Exception ex) {
            this.mDSILogChannel.log(10000, 263247);
        }
    }
    
    void hideManoeuvreView() {
        try {
            this.mDSILogChannel.log(10000000, 263248);
            this.mDSI.hideManoeuvreView();
        }
        catch (final Exception ex) {
            this.mDSILogChannel.log(10000, 263249);
        }
    }
    
    void setDistanceString(final String distanceString) {
        try {
            this.mDSILogChannel.log(100000000, 263250, distanceString);
            this.mDSI.setDistanceString(distanceString);
        }
        catch (final Exception ex) {
            this.mDSILogChannel.log(10000, 263251);
        }
    }
    
    void rbSelectNextSegment() {
        try {
            this.mDSILogChannel.log(10000000, 263252);
            this.mDSI.rbSelectNextSegment();
        }
        catch (final Exception ex) {
            this.mDSILogChannel.log(10000, 263253);
        }
    }
    
    void rbSelectPreviousSegment() {
        try {
            this.mDSILogChannel.log(10000000, 263254);
            this.mDSI.rbSelectPreviousSegment();
        }
        catch (final Exception ex) {
            this.mDSILogChannel.log(10000, 263255);
        }
    }
    
    void rbSelectAlternativeRoute(final int n) {
        try {
            this.mDSILogChannel.log(10000000, 263256, n);
            this.mDSI.rbSelectAlternativeRoute(n);
        }
        catch (final Exception ex) {
            this.mDSILogChannel.log(10000, 263257);
        }
    }
    
    void rbSetSegmentScales(final long n, final long n2) {
        try {
            this.mDSILogChannel.log(10000000, 263258, n, n2);
            this.mDSI.rbSetSegmentScales(n, n2);
        }
        catch (final Exception ex) {
            this.mDSILogChannel.log(10000, 263259);
        }
    }
    
    void rbStartOfSelection() {
        try {
            this.mDSILogChannel.log(10000000, 263260);
            this.mDSI.rbStartOfSelection();
        }
        catch (final Exception ex) {
            this.mDSILogChannel.log(10000, 263261);
        }
    }
    
    void rbBlockSegments() {
        try {
            this.mDSILogChannel.log(10000000, 263262);
            this.mDSI.rbBlockSegments();
        }
        catch (final Exception ex) {
            this.mDSILogChannel.log(10000, 263263);
        }
    }
    
    void rbUnblockAllSegments() {
        try {
            this.mDSILogChannel.log(10000000, 263264);
            this.mDSI.rbUnblockAllSegments();
        }
        catch (final Exception ex) {
            this.mDSILogChannel.log(10000, 263265);
        }
    }
    
    void setZoomArea(final CPRect zoomArea) {
        try {
            this.mDSILogChannel.log(10000000, 263266, zoomArea);
            this.mDSI.setZoomArea(zoomArea);
        }
        catch (final Exception ex) {
            this.mDSILogChannel.log(10000, 263267);
        }
    }
    
    void showLandmark(final CPPoint cpPoint, final long n) {
        if (this.showLandmarkIsActive(true)) {
            this.mDSILogChannel.log(100000, 263268);
            return;
        }
        try {
            this.mDSILogChannel.log(10000000, 263269, cpPoint, n);
            this.mDSI.showLandmark(cpPoint, n);
        }
        catch (final Exception ex) {
            this.mDSILogChannel.log(10000, 263270);
        }
    }
    
    synchronized boolean showLandmarkIsActive(final boolean mShowLandmarkActive) {
        final boolean mShowLandmarkActive2 = this.mShowLandmarkActive;
        this.mShowLandmarkActive = mShowLandmarkActive;
        return mShowLandmarkActive2;
    }
    
    void hideLandmark() {
        try {
            this.mDSILogChannel.log(10000000, 263271);
            this.mDSI.hideLandmark();
        }
        catch (final Exception ex) {
            this.mDSILogChannel.log(10000, 263270);
        }
    }
    
    void getNumberOfPOIs() {
        if (this.getNumberOfPOIsActive(true)) {
            this.mDSILogChannel.log(100000, 263272);
            return;
        }
        try {
            this.mDSILogChannel.log(10000000, 263273);
            this.mDSI.getNumberOfPOIs();
        }
        catch (final Exception ex) {
            this.mDSILogChannel.log(10000, 263274);
        }
    }
    
    synchronized boolean getNumberOfPOIsActive(final boolean mGetNumberOfPOIsActive) {
        final boolean mGetNumberOfPOIsActive2 = this.mGetNumberOfPOIsActive;
        this.mGetNumberOfPOIsActive = mGetNumberOfPOIsActive;
        return mGetNumberOfPOIsActive2;
    }
    
    void unpackPOIContainer(final long n) {
        if (this.unpackPOIContainerIsActive(true)) {
            this.mDSILogChannel.log(100000, 263275);
            return;
        }
        try {
            this.mDSILogChannel.log(10000000, 263276, n);
            this.mDSI.unpackPOIContainer(n);
        }
        catch (final Exception ex) {
            this.mDSILogChannel.log(10000, 263277);
        }
    }
    
    synchronized boolean unpackPOIContainerIsActive(final boolean mUnpackPOIContainerActive) {
        final boolean mUnpackPOIContainerActive2 = this.mUnpackPOIContainerActive;
        this.mUnpackPOIContainerActive = mUnpackPOIContainerActive;
        return mUnpackPOIContainerActive2;
    }
    
    void packPOIContainer() {
        try {
            this.mDSILogChannel.log(10000000, 263278);
            this.mDSI.packPOIContainer();
        }
        catch (final Exception ex) {
            this.mDSILogChannel.log(10000, 263279);
        }
    }
    
    void configureFlags(final int n, final CPMapFlag[] array) {
        if (this.configureFlagsIsActive(true)) {
            this.mDSILogChannel.log(100000, 263280);
            return;
        }
        try {
            this.mDSILogChannel.log(10000000, 263281, n, array.length);
            this.mDSI.configureFlags(n, array);
        }
        catch (final Exception ex) {
            this.mDSILogChannel.log(10000, 263282);
        }
    }
    
    synchronized boolean configureFlagsIsActive(final boolean mConfigureFlagsActive) {
        final boolean mConfigureFlagsActive2 = this.mConfigureFlagsActive;
        this.mConfigureFlagsActive = mConfigureFlagsActive;
        return mConfigureFlagsActive2;
    }
    
    void showSpeedAndFlow(final boolean b) {
        try {
            this.mDSILogChannel.log(10000000, 263283, b);
            this.mDSI.showSpeedAndFlow(b);
        }
        catch (final Exception ex) {
            this.mDSILogChannel.log(10000, 263284);
        }
    }
    
    void rbSetPosition(final int n) {
        try {
            this.mDSILogChannel.log(10000000, 263285, n);
            this.mDSI.rbSetPosition(n);
        }
        catch (final Exception ex) {
            this.mDSILogChannel.log(10000, 263286);
        }
    }
    
    void setCitymodelVisible(final boolean citymodelVisible) {
        try {
            this.mDSILogChannel.log(10000000, 263287, citymodelVisible);
            this.mDSI.setCitymodelVisible(citymodelVisible);
        }
        catch (final Exception ex) {
            this.mDSILogChannel.log(10000, 263288);
        }
    }
    
    void setNotification(final short[] array, final DSIListener dsiListener) {
        try {
            this.mDSILogChannel.log(10000000, 263289, dsiListener.toString(), array.length);
            this.mDSI.setNotification(array, dsiListener);
        }
        catch (final Exception ex) {
            this.mDSILogChannel.log(10000, 263290);
        }
    }
    
    void setNotification(final short n, final DSIListener dsiListener) {
        try {
            this.mDSILogChannel.log(10000000, 263291, dsiListener.toString(), n);
            this.mDSI.setNotification(n, dsiListener);
        }
        catch (final Exception ex) {
            this.mDSILogChannel.log(10000, 263290);
        }
    }
    
    void setNotification(final DSIListener notification) {
        try {
            this.mDSILogChannel.log(10000000, 263292, notification.toString());
            this.mDSI.setNotification(notification);
        }
        catch (final Exception ex) {
            this.mDSILogChannel.log(10000, 263290);
        }
    }
    
    void clearNotification(final short[] array, final DSIListener dsiListener) {
        try {
            this.mDSILogChannel.log(10000000, 263293, dsiListener.toString(), array.length);
            this.mDSI.clearNotification(array, dsiListener);
        }
        catch (final Exception ex) {
            this.mDSILogChannel.log(10000, 263294);
        }
    }
    
    void clearNotification(final short n, final DSIListener dsiListener) {
        try {
            this.mDSILogChannel.log(10000000, 263295, dsiListener.toString(), n);
            this.mDSI.clearNotification(n, dsiListener);
        }
        catch (final Exception ex) {
            this.mDSILogChannel.log(10000, 263294);
        }
    }
    
    void clearNotification(final DSIListener dsiListener) {
        try {
            this.mDSILogChannel.log(10000000, 263296, dsiListener.toString());
            this.mDSI.clearNotification(dsiListener);
        }
        catch (final Exception ex) {
            this.mDSILogChannel.log(10000, 263294);
        }
    }
    
    static {
        MVRequest.sInstance = null;
    }
}
