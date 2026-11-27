/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  org.dsi.ifc.base.DSIFatalException
 *  org.dsi.ifc.base.DSIListener
 *  org.dsi.ifc.base.DSINonFatalException
 *  org.dsi.ifc.mapviewer.CPMapFlag
 *  org.dsi.ifc.mapviewer.CPNavLocationWgs84
 *  org.dsi.ifc.mapviewer.CPPoint
 *  org.dsi.ifc.mapviewer.CPRect
 *  org.dsi.ifc.mapviewer.DSIMapViewer
 *  org.dsi.ifc.mapviewer.PoiTypeVisibility
 *  org.dsi.ifc.navigation.Location
 */
package de.audi.tghu.dsitrace;

import de.audi.tghu.dsitrace.AbstractBaseTraceProxy;
import de.audi.tghu.dsitrace.Buffer;
import de.audi.tghu.dsitrace.DSIMapViewerListenerProxy;
import de.audi.tghu.dsitrace.IDSIListenerFacade;
import de.audi.tghu.dsitrace.ITraceRegistry;
import de.audi.tghu.dsitrace.TransportUtils;
import de.audi.tghu.dsitrace.Transport_mapviewer;
import de.audi.tghu.dsitrace.Transport_navigation;
import java.util.Dictionary;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.mapviewer.CPMapFlag;
import org.dsi.ifc.mapviewer.CPNavLocationWgs84;
import org.dsi.ifc.mapviewer.CPPoint;
import org.dsi.ifc.mapviewer.CPRect;
import org.dsi.ifc.mapviewer.DSIMapViewer;
import org.dsi.ifc.mapviewer.PoiTypeVisibility;
import org.dsi.ifc.navigation.Location;

public final class DSIMapViewerProxy
extends AbstractBaseTraceProxy
implements DSIMapViewer {

    public DSIMapViewerProxy(ITraceRegistry iTraceRegistry, int n, Object object, Dictionary dictionary) {
        super(iTraceRegistry, n, object, dictionary);
        this.yySetTypeName(org.dsi.ifc.mapviewer.DSIMapViewer.class.getName());
    }

    protected IDSIListenerFacade yyGetListenerFacade(DSIListener dSIListener) {
        IDSIListenerFacade iDSIListenerFacade = this.yyRegistry.getListenerFacade(dSIListener, org.dsi.ifc.mapviewer.DSIMapViewerListener.class.getName());
        if (iDSIListenerFacade == null) {
            iDSIListenerFacade = new DSIMapViewerListenerProxy(this.yyRegistry, dSIListener, this.yyTraceMode);
            this.yyRegistry.registerListenerFacade(iDSIListenerFacade);
        }
        return iDSIListenerFacade;
    }

    public void viewSetScreenViewport(short s, CPRect cPRect) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "viewSetScreenViewport");
                if (n == 2) {
                    buffer.append("|");
                    TransportUtils.packShort(buffer, s);
                    buffer.append("|");
                    Transport_mapviewer.packCPRect(buffer, cPRect);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMapViewer)this.yyDestService).viewSetScreenViewport(s, cPRect);
    }

    public void viewSetVisible(short s, boolean bl) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "viewSetVisible");
                if (n == 2) {
                    buffer.append("|");
                    TransportUtils.packShort(buffer, s);
                    buffer.append("|");
                    TransportUtils.packBoolean(buffer, bl);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMapViewer)this.yyDestService).viewSetVisible(s, bl);
    }

    public void viewFreeze(short s, boolean bl) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "viewFreeze");
                if (n == 2) {
                    buffer.append("|");
                    TransportUtils.packShort(buffer, s);
                    buffer.append("|");
                    TransportUtils.packBoolean(buffer, bl);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMapViewer)this.yyDestService).viewFreeze(s, bl);
    }

    public void setDayView() throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "setDayView");
                if (n == 2) {
                    // empty if block
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMapViewer)this.yyDestService).setDayView();
    }

    public void setNightView() throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "setNightView");
                if (n == 2) {
                    // empty if block
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMapViewer)this.yyDestService).setNightView();
    }

    public void selectView(short s) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "selectView");
                if (n == 2) {
                    buffer.append("|");
                    TransportUtils.packShort(buffer, s);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMapViewer)this.yyDestService).selectView(s);
    }

    public void setViewType(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "setViewType");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMapViewer)this.yyDestService).setViewType(n);
    }

    public void setMode(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "setMode");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMapViewer)this.yyDestService).setMode(n);
    }

    public void setMapPosition(CPNavLocationWgs84 cPNavLocationWgs84) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "setMapPosition");
                if (n == 2) {
                    buffer.append("|");
                    Transport_mapviewer.packCPNavLocationWgs84(buffer, cPNavLocationWgs84);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMapViewer)this.yyDestService).setMapPosition(cPNavLocationWgs84);
    }

    public void setMapViewPort(CPNavLocationWgs84 cPNavLocationWgs84, short s, int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "setMapViewPort");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_mapviewer.packCPNavLocationWgs84(buffer, cPNavLocationWgs84);
                    buffer.append("|");
                    TransportUtils.packShort(buffer, s);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMapViewer)this.yyDestService).setMapViewPort(cPNavLocationWgs84, s, n);
    }

    public void zoomIn() throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "zoomIn");
                if (n == 2) {
                    // empty if block
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMapViewer)this.yyDestService).zoomIn();
    }

    public void zoomOut() throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "zoomOut");
                if (n == 2) {
                    // empty if block
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMapViewer)this.yyDestService).zoomOut();
    }

    public void setZoomLevel(float f, int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "setZoomLevel");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packFloat(buffer, f);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMapViewer)this.yyDestService).setZoomLevel(f, n);
    }

    public void setRotation(short s) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "setRotation");
                if (n == 2) {
                    buffer.append("|");
                    TransportUtils.packShort(buffer, s);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMapViewer)this.yyDestService).setRotation(s);
    }

    public void setOrientation(int n, CPPoint cPPoint) throws DSINonFatalException, DSIFatalException {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "setOrientation");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    Transport_mapviewer.packCPPoint(buffer, cPPoint);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMapViewer)this.yyDestService).setOrientation(n, cPPoint);
    }

    public void setMapViewportByLD(Location location, Location location2) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "setMapViewportByLD");
                if (n == 2) {
                    buffer.append("|");
                    Transport_navigation.packLocation(buffer, location);
                    buffer.append("|");
                    Transport_navigation.packLocation(buffer, location2);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMapViewer)this.yyDestService).setMapViewportByLD(location, location2);
    }

    public void setLocation(int n, short s) throws DSINonFatalException, DSIFatalException {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "setLocation");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packShort(buffer, s);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMapViewer)this.yyDestService).setLocation(n, s);
    }

    public void setLocationByLocation(Location location) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "setLocationByLocation");
                if (n == 2) {
                    buffer.append("|");
                    Transport_navigation.packLocation(buffer, location);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMapViewer)this.yyDestService).setLocationByLocation(location);
    }

    public void setLocationByLocationAndView(Location location, short s, int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "setLocationByLocationAndView");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_navigation.packLocation(buffer, location);
                    buffer.append("|");
                    TransportUtils.packShort(buffer, s);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMapViewer)this.yyDestService).setLocationByLocationAndView(location, s, n);
    }

    public void setCarPosition(CPPoint cPPoint) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "setCarPosition");
                if (n == 2) {
                    buffer.append("|");
                    Transport_mapviewer.packCPPoint(buffer, cPPoint);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMapViewer)this.yyDestService).setCarPosition(cPPoint);
    }

    public void selectNextPOI() throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "selectNextPOI");
                if (n == 2) {
                    // empty if block
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMapViewer)this.yyDestService).selectNextPOI();
    }

    public void selectPrevPOI() throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "selectPrevPOI");
                if (n == 2) {
                    // empty if block
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMapViewer)this.yyDestService).selectPrevPOI();
    }

    public void startScrollToDirection(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "startScrollToDirection");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMapViewer)this.yyDestService).startScrollToDirection(n);
    }

    public void stopScrollToDirection() throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "stopScrollToDirection");
                if (n == 2) {
                    // empty if block
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMapViewer)this.yyDestService).stopScrollToDirection();
    }

    public void configureVisiblePOIs(PoiTypeVisibility[] poiTypeVisibilityArray) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "configureVisiblePOIs");
                if (n == 2) {
                    buffer.append("|");
                    Transport_mapviewer.packPoiTypeVisibilityArray(buffer, poiTypeVisibilityArray);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMapViewer)this.yyDestService).configureVisiblePOIs(poiTypeVisibilityArray);
    }

    public void showTMCMessages(boolean bl) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "showTMCMessages");
                if (n == 2) {
                    buffer.append("|");
                    TransportUtils.packBoolean(buffer, bl);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMapViewer)this.yyDestService).showTMCMessages(bl);
    }

    public void goToTMCMessage(long l) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "goToTMCMessage");
                if (n == 2) {
                    buffer.append("|");
                    TransportUtils.packLong(buffer, l);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMapViewer)this.yyDestService).goToTMCMessage(l);
    }

    public void autoZoomEnable(boolean bl) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "autoZoomEnable");
                if (n == 2) {
                    buffer.append("|");
                    TransportUtils.packBoolean(buffer, bl);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMapViewer)this.yyDestService).autoZoomEnable(bl);
    }

    public void manoeuvreZoomEnable(boolean bl) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "manoeuvreZoomEnable");
                if (n == 2) {
                    buffer.append("|");
                    TransportUtils.packBoolean(buffer, bl);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMapViewer)this.yyDestService).manoeuvreZoomEnable(bl);
    }

    public void setType3D(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "setType3D");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMapViewer)this.yyDestService).setType3D(n);
    }

    public void configureISZ(short s) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "configureISZ");
                if (n == 2) {
                    buffer.append("|");
                    TransportUtils.packShort(buffer, s);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMapViewer)this.yyDestService).configureISZ(s);
    }

    public void selectManoeuvreView(int n, boolean bl) throws DSINonFatalException, DSIFatalException {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "selectManoeuvreView");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packBoolean(buffer, bl);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMapViewer)this.yyDestService).selectManoeuvreView(n, bl);
    }

    public void hideManoeuvreView() throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "hideManoeuvreView");
                if (n == 2) {
                    // empty if block
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMapViewer)this.yyDestService).hideManoeuvreView();
    }

    public void setDistanceString(String string) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "setDistanceString");
                if (n == 2) {
                    buffer.append("|");
                    TransportUtils.packString(buffer, string);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMapViewer)this.yyDestService).setDistanceString(string);
    }

    public void rbSelectNextSegment() throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "rbSelectNextSegment");
                if (n == 2) {
                    // empty if block
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMapViewer)this.yyDestService).rbSelectNextSegment();
    }

    public void rbSelectPreviousSegment() throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "rbSelectPreviousSegment");
                if (n == 2) {
                    // empty if block
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMapViewer)this.yyDestService).rbSelectPreviousSegment();
    }

    public void rbSelectAlternativeRoute(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "rbSelectAlternativeRoute");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMapViewer)this.yyDestService).rbSelectAlternativeRoute(n);
    }

    public void rbSetSegmentScales(long l, long l2) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "rbSetSegmentScales");
                if (n == 2) {
                    buffer.append("|");
                    TransportUtils.packLong(buffer, l);
                    buffer.append("|");
                    TransportUtils.packLong(buffer, l2);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMapViewer)this.yyDestService).rbSetSegmentScales(l, l2);
    }

    public void rbStartOfSelection() throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "rbStartOfSelection");
                if (n == 2) {
                    // empty if block
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMapViewer)this.yyDestService).rbStartOfSelection();
    }

    public void rbBlockSegments() throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "rbBlockSegments");
                if (n == 2) {
                    // empty if block
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMapViewer)this.yyDestService).rbBlockSegments();
    }

    public void rbUnblockAllSegments() throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "rbUnblockAllSegments");
                if (n == 2) {
                    // empty if block
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMapViewer)this.yyDestService).rbUnblockAllSegments();
    }

    public void showLandmark(CPPoint cPPoint, long l) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "showLandmark");
                if (n == 2) {
                    buffer.append("|");
                    Transport_mapviewer.packCPPoint(buffer, cPPoint);
                    buffer.append("|");
                    TransportUtils.packLong(buffer, l);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMapViewer)this.yyDestService).showLandmark(cPPoint, l);
    }

    public void getNumberOfPOIs() throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "getNumberOfPOIs");
                if (n == 2) {
                    // empty if block
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMapViewer)this.yyDestService).getNumberOfPOIs();
    }

    public void unpackPOIContainer(long l) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "unpackPOIContainer");
                if (n == 2) {
                    buffer.append("|");
                    TransportUtils.packLong(buffer, l);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMapViewer)this.yyDestService).unpackPOIContainer(l);
    }

    public void packPOIContainer() throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "packPOIContainer");
                if (n == 2) {
                    // empty if block
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMapViewer)this.yyDestService).packPOIContainer();
    }

    public void hideLandmark() throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "hideLandmark");
                if (n == 2) {
                    // empty if block
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMapViewer)this.yyDestService).hideLandmark();
    }

    public void configureFlags(int n, CPMapFlag[] cPMapFlagArray) throws DSINonFatalException, DSIFatalException {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "configureFlags");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    Transport_mapviewer.packCPMapFlagArray(buffer, cPMapFlagArray);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMapViewer)this.yyDestService).configureFlags(n, cPMapFlagArray);
    }

    public void setZoomArea(CPRect cPRect) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "setZoomArea");
                if (n == 2) {
                    buffer.append("|");
                    Transport_mapviewer.packCPRect(buffer, cPRect);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMapViewer)this.yyDestService).setZoomArea(cPRect);
    }

    public void getInfoForPosition() throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "getInfoForPosition");
                if (n == 2) {
                    // empty if block
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMapViewer)this.yyDestService).getInfoForPosition();
    }

    public void showSpeedAndFlow(boolean bl) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "showSpeedAndFlow");
                if (n == 2) {
                    buffer.append("|");
                    TransportUtils.packBoolean(buffer, bl);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMapViewer)this.yyDestService).showSpeedAndFlow(bl);
    }

    public void rbSetPosition(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "rbSetPosition");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMapViewer)this.yyDestService).rbSetPosition(n);
    }

    public void setCitymodelVisible(boolean bl) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "setCitymodelVisible");
                if (n == 2) {
                    buffer.append("|");
                    TransportUtils.packBoolean(buffer, bl);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMapViewer)this.yyDestService).setCitymodelVisible(bl);
    }

    public void changeCarUpdateInterval(long l) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "changeCarUpdateInterval");
                if (n == 2) {
                    buffer.append("|");
                    TransportUtils.packLong(buffer, l);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMapViewer)this.yyDestService).changeCarUpdateInterval(l);
    }

    public void scrollToDirection(short s, int n, short s2) throws DSINonFatalException, DSIFatalException {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "scrollToDirection");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packShort(buffer, s);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packShort(buffer, s2);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMapViewer)this.yyDestService).scrollToDirection(s, n, s2);
    }

}

