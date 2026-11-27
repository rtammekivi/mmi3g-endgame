/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.mapviewer;

import com.harmanbecker.dsi.base.DSIBaseImpl;
import com.harmanbecker.dsi.base.DSIManager;
import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.mapviewer.CPMapFlagImpl;
import com.harmanbecker.dsi.mapviewer.CPNavLocationWgs84Impl;
import com.harmanbecker.dsi.mapviewer.CPPointImpl;
import com.harmanbecker.dsi.mapviewer.CPRectImpl;
import com.harmanbecker.dsi.mapviewer.PoiTypeVisibilityImpl;
import com.harmanbecker.dsi.navigation.LocationImpl;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.mapviewer.CPMapFlag;
import org.dsi.ifc.mapviewer.CPNavLocationWgs84;
import org.dsi.ifc.mapviewer.CPPoint;
import org.dsi.ifc.mapviewer.CPRect;
import org.dsi.ifc.mapviewer.DSIMapViewer;
import org.dsi.ifc.mapviewer.DSIMapViewerListener;
import org.dsi.ifc.mapviewer.PoiTypeVisibility;
import org.dsi.ifc.navigation.Location;

public class DSIMapViewerImpl
extends DSIBaseImpl
implements DSIMapViewer {
    public static final short COMPONENTTYPE = 17;
    public static final short ET_ROUTEBROWSERINFO = 1;
    public static final short ET_CPPOINT = 2;
    public static final short ET_CPRECT = 3;
    public static final short ET_CPNAVLOCATIONWGS84 = 4;
    public static final short ET_POITYPEVISIBILITY = 9;
    public static final short ET_CPMAPFLAG = 12;
    public static final short ET_CPPOSINFO = 16;
    public static final short ET_CPNAVSEGMENTID = 18;
    public static final short ET_CPAVAILABLEROUTE = 19;
    public static final short ET_VIEWPORT = 21;

    public DSIMapViewerImpl(DSIManager dSIManager) {
        super((short)17, 0, dSIManager);
    }

    public DSIMapViewerImpl(DSIManager dSIManager, int n) {
        super((short)17, n, dSIManager);
    }

    public DSIMapViewerImpl(DSIManager dSIManager, int n, int n2) {
        super((short)17, n, n2, dSIManager);
    }

    public void viewSetScreenViewport(short s, CPRect cPRect) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)17, this.getInstanceNumber(), (short)3, (short)1000, n);
        dSIStream.addElement(s);
        if (null == cPRect) {
            throw new DSINonFatalException("failed calling request - parameter 'screenViewPort' is null!");
        }
        CPRectImpl cPRectImpl = new CPRectImpl(cPRect);
        dSIStream.addElement(cPRectImpl);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void viewSetVisible(short s, boolean bl) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)17, this.getInstanceNumber(), (short)3, (short)1001, n);
        dSIStream.addElement(s);
        dSIStream.addElement(bl);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void viewFreeze(short s, boolean bl) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)17, this.getInstanceNumber(), (short)3, (short)1002, n);
        dSIStream.addElement(s);
        dSIStream.addElement(bl);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setDayView() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)17, this.getInstanceNumber(), (short)3, (short)1003, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setNightView() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)17, this.getInstanceNumber(), (short)3, (short)1004, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void selectView(short s) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)17, this.getInstanceNumber(), (short)3, (short)1005, n);
        dSIStream.addElement(s);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setViewType(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)17, this.getInstanceNumber(), (short)3, (short)1006, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setMode(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)17, this.getInstanceNumber(), (short)3, (short)1007, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setMapPosition(CPNavLocationWgs84 cPNavLocationWgs84) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)17, this.getInstanceNumber(), (short)3, (short)1008, n);
        if (null == cPNavLocationWgs84) {
            throw new DSINonFatalException("failed calling request - parameter 'position' is null!");
        }
        CPNavLocationWgs84Impl cPNavLocationWgs84Impl = new CPNavLocationWgs84Impl(cPNavLocationWgs84);
        dSIStream.addElement(cPNavLocationWgs84Impl);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setMapViewPort(CPNavLocationWgs84 cPNavLocationWgs84, short s, int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)17, this.getInstanceNumber(), (short)3, (short)1009, n2);
        if (null == cPNavLocationWgs84) {
            throw new DSINonFatalException("failed calling request - parameter 'position' is null!");
        }
        CPNavLocationWgs84Impl cPNavLocationWgs84Impl = new CPNavLocationWgs84Impl(cPNavLocationWgs84);
        dSIStream.addElement(cPNavLocationWgs84Impl);
        dSIStream.addElement(s);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void zoomIn() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)17, this.getInstanceNumber(), (short)3, (short)1010, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void zoomOut() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)17, this.getInstanceNumber(), (short)3, (short)1011, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setZoomLevel(float f, int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)17, this.getInstanceNumber(), (short)3, (short)1012, n2);
        dSIStream.addElement(f);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setRotation(short s) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)17, this.getInstanceNumber(), (short)3, (short)1013, n);
        dSIStream.addElement(s);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setOrientation(int n, CPPoint cPPoint) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)17, this.getInstanceNumber(), (short)3, (short)1014, n2);
        dSIStream.addElement(n);
        if (null == cPPoint) {
            throw new DSINonFatalException("failed calling request - parameter 'orientationPoint' is null!");
        }
        CPPointImpl cPPointImpl = new CPPointImpl(cPPoint);
        dSIStream.addElement(cPPointImpl);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setMapViewportByLD(Location location, Location location2) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)17, this.getInstanceNumber(), (short)3, (short)1015, n);
        if (null == location) {
            throw new DSINonFatalException("failed calling request - parameter 'firstLocation' is null!");
        }
        LocationImpl locationImpl = new LocationImpl(location);
        dSIStream.addElement(locationImpl);
        if (null == location2) {
            throw new DSINonFatalException("failed calling request - parameter 'secondLocation' is null!");
        }
        LocationImpl locationImpl2 = new LocationImpl(location2);
        dSIStream.addElement(locationImpl2);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setLocation(int n, short s) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)17, this.getInstanceNumber(), (short)3, (short)1016, n2);
        dSIStream.addElement(n);
        dSIStream.addElement(s);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setLocationByLocation(Location location) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)17, this.getInstanceNumber(), (short)3, (short)1017, n);
        if (null == location) {
            throw new DSINonFatalException("failed calling request - parameter 'locationDescr' is null!");
        }
        LocationImpl locationImpl = new LocationImpl(location);
        dSIStream.addElement(locationImpl);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setLocationByLocationAndView(Location location, short s, int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)17, this.getInstanceNumber(), (short)3, (short)1018, n2);
        if (null == location) {
            throw new DSINonFatalException("failed calling request - parameter 'locationDescr' is null!");
        }
        LocationImpl locationImpl = new LocationImpl(location);
        dSIStream.addElement(locationImpl);
        dSIStream.addElement(s);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setCarPosition(CPPoint cPPoint) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)17, this.getInstanceNumber(), (short)3, (short)1019, n);
        if (null == cPPoint) {
            throw new DSINonFatalException("failed calling request - parameter 'screenCarPosition' is null!");
        }
        CPPointImpl cPPointImpl = new CPPointImpl(cPPoint);
        dSIStream.addElement(cPPointImpl);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void selectNextPOI() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)17, this.getInstanceNumber(), (short)3, (short)1020, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void selectPrevPOI() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)17, this.getInstanceNumber(), (short)3, (short)1021, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void startScrollToDirection(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)17, this.getInstanceNumber(), (short)3, (short)1022, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void stopScrollToDirection() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)17, this.getInstanceNumber(), (short)3, (short)1023, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void configureVisiblePOIs(PoiTypeVisibility[] poiTypeVisibilityArray) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)17, this.getInstanceNumber(), (short)3, (short)1024, n);
        if (null == poiTypeVisibilityArray) {
            poiTypeVisibilityArray = new PoiTypeVisibility[]{};
        }
        dSIStream.addElement(poiTypeVisibilityArray.length);
        for (int i = 0; i < poiTypeVisibilityArray.length; ++i) {
            PoiTypeVisibilityImpl poiTypeVisibilityImpl = new PoiTypeVisibilityImpl(poiTypeVisibilityArray[i]);
            dSIStream.addElement(poiTypeVisibilityImpl);
        }
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void showTMCMessages(boolean bl) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)17, this.getInstanceNumber(), (short)3, (short)1025, n);
        dSIStream.addElement(bl);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void goToTMCMessage(long l) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)17, this.getInstanceNumber(), (short)3, (short)1026, n);
        dSIStream.addElement(l);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void autoZoomEnable(boolean bl) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)17, this.getInstanceNumber(), (short)3, (short)1027, n);
        dSIStream.addElement(bl);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void manoeuvreZoomEnable(boolean bl) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)17, this.getInstanceNumber(), (short)3, (short)1028, n);
        dSIStream.addElement(bl);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setType3D(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)17, this.getInstanceNumber(), (short)3, (short)1029, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void configureISZ(short s) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)17, this.getInstanceNumber(), (short)3, (short)1030, n);
        dSIStream.addElement(s);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void selectManoeuvreView(int n, boolean bl) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)17, this.getInstanceNumber(), (short)3, (short)1031, n2);
        dSIStream.addElement(n);
        dSIStream.addElement(bl);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void hideManoeuvreView() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)17, this.getInstanceNumber(), (short)3, (short)1032, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setDistanceString(String string) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)17, this.getInstanceNumber(), (short)3, (short)1033, n);
        dSIStream.addElement(string);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void rbSelectNextSegment() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)17, this.getInstanceNumber(), (short)3, (short)1034, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void rbSelectPreviousSegment() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)17, this.getInstanceNumber(), (short)3, (short)1035, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void rbSelectAlternativeRoute(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)17, this.getInstanceNumber(), (short)3, (short)1036, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void rbSetSegmentScales(long l, long l2) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)17, this.getInstanceNumber(), (short)3, (short)1037, n);
        dSIStream.addElement(l);
        dSIStream.addElement(l2);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void rbStartOfSelection() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)17, this.getInstanceNumber(), (short)3, (short)1038, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void rbBlockSegments() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)17, this.getInstanceNumber(), (short)3, (short)1039, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void rbUnblockAllSegments() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)17, this.getInstanceNumber(), (short)3, (short)1040, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void showLandmark(CPPoint cPPoint, long l) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)17, this.getInstanceNumber(), (short)3, (short)1041, n);
        if (null == cPPoint) {
            throw new DSINonFatalException("failed calling request - parameter 'wgs84position' is null!");
        }
        CPPointImpl cPPointImpl = new CPPointImpl(cPPoint);
        dSIStream.addElement(cPPointImpl);
        dSIStream.addElement(l);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void getNumberOfPOIs() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)17, this.getInstanceNumber(), (short)3, (short)1042, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void unpackPOIContainer(long l) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)17, this.getInstanceNumber(), (short)3, (short)1043, n);
        dSIStream.addElement(l);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void packPOIContainer() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)17, this.getInstanceNumber(), (short)3, (short)1044, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void hideLandmark() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)17, this.getInstanceNumber(), (short)3, (short)1045, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void configureFlags(int n, CPMapFlag[] cPMapFlagArray) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)17, this.getInstanceNumber(), (short)3, (short)1046, n2);
        dSIStream.addElement(n);
        if (null == cPMapFlagArray) {
            cPMapFlagArray = new CPMapFlag[]{};
        }
        dSIStream.addElement(cPMapFlagArray.length);
        for (int i = 0; i < cPMapFlagArray.length; ++i) {
            CPMapFlagImpl cPMapFlagImpl = new CPMapFlagImpl(cPMapFlagArray[i]);
            dSIStream.addElement(cPMapFlagImpl);
        }
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setZoomArea(CPRect cPRect) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)17, this.getInstanceNumber(), (short)3, (short)1047, n);
        if (null == cPRect) {
            throw new DSINonFatalException("failed calling request - parameter 'zoomArea' is null!");
        }
        CPRectImpl cPRectImpl = new CPRectImpl(cPRect);
        dSIStream.addElement(cPRectImpl);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void getInfoForPosition() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)17, this.getInstanceNumber(), (short)3, (short)1048, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void showSpeedAndFlow(boolean bl) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)17, this.getInstanceNumber(), (short)3, (short)1049, n);
        dSIStream.addElement(bl);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void rbSetPosition(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)17, this.getInstanceNumber(), (short)3, (short)1050, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setCitymodelVisible(boolean bl) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)17, this.getInstanceNumber(), (short)3, (short)1051, n);
        dSIStream.addElement(bl);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void changeCarUpdateInterval(long l) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)17, this.getInstanceNumber(), (short)3, (short)1052, n);
        dSIStream.addElement(l);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void scrollToDirection(short s, int n, short s2) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)17, this.getInstanceNumber(), (short)3, (short)1053, n2);
        dSIStream.addElement(s);
        dSIStream.addElement(n);
        dSIStream.addElement(s2);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public String getServiceAdapterVersion() {
        return "18.3G1.138.3";
    }

    public Class getServiceAdapterInterfaceClass() {
        return DSIMapViewer.class;
    }

    public void setNotification(DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        this.setNotification(dSIListener, this.getAllAttributes(), DSIMapViewerListener.class.getName());
    }

    public void setNotification(short[] sArray, DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        this.setNotification(dSIListener, sArray, DSIMapViewerListener.class.getName());
    }

    public short[] getAllAttributes() {
        if (null == this.attributes) {
            short[] sArray = new short[]{1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30};
            this.attributes = sArray;
        }
        return this.attributes;
    }
}

