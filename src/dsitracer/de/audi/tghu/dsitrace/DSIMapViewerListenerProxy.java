/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  org.dsi.ifc.base.DSIListener
 *  org.dsi.ifc.mapviewer.CPAvailableRoute
 *  org.dsi.ifc.mapviewer.CPNavLocationWgs84
 *  org.dsi.ifc.mapviewer.CPPoint
 *  org.dsi.ifc.mapviewer.CPPosInfo
 *  org.dsi.ifc.mapviewer.CPRect
 *  org.dsi.ifc.mapviewer.DSIMapViewerListener
 *  org.dsi.ifc.mapviewer.PoiTypeVisibility
 *  org.dsi.ifc.mapviewer.RouteBrowserInfo
 *  org.dsi.ifc.mapviewer.ViewPort
 */
package de.audi.tghu.dsitrace;

import de.audi.tghu.dsitrace.AbstractListenerTraceProxy;
import de.audi.tghu.dsitrace.Buffer;
import de.audi.tghu.dsitrace.ITraceRegistry;
import de.audi.tghu.dsitrace.TransportUtils;
import de.audi.tghu.dsitrace.Transport_mapviewer;
import java.util.Dictionary;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.mapviewer.CPAvailableRoute;
import org.dsi.ifc.mapviewer.CPNavLocationWgs84;
import org.dsi.ifc.mapviewer.CPPoint;
import org.dsi.ifc.mapviewer.CPPosInfo;
import org.dsi.ifc.mapviewer.CPRect;
import org.dsi.ifc.mapviewer.DSIMapViewerListener;
import org.dsi.ifc.mapviewer.PoiTypeVisibility;
import org.dsi.ifc.mapviewer.RouteBrowserInfo;
import org.dsi.ifc.mapviewer.ViewPort;

public final class DSIMapViewerListenerProxy
extends AbstractListenerTraceProxy
implements DSIMapViewerListener {

    public DSIMapViewerListenerProxy(ITraceRegistry iTraceRegistry, int n, Object object, Dictionary dictionary) {
        super(iTraceRegistry, n, object, dictionary);
        this.yySetTypeName(org.dsi.ifc.mapviewer.DSIMapViewerListener.class.getName());
    }

    public DSIMapViewerListenerProxy(ITraceRegistry iTraceRegistry, DSIListener dSIListener, int n) {
        super(iTraceRegistry, dSIListener, n);
        this.yySetTypeName(org.dsi.ifc.mapviewer.DSIMapViewerListener.class.getName());
    }

    public void updateReady(boolean bl, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateReady");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packBoolean(buffer, bl);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMapViewerListener)this.yyDestService).updateReady(bl, n);
    }

    public void updateCurrentViewIndex(short s, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateCurrentViewIndex");
                if (n2 == 2) {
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
        ((DSIMapViewerListener)this.yyDestService).updateCurrentViewIndex(s, n);
    }

    public void updateCurrentViewType(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateCurrentViewType");
                if (n3 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n2);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMapViewerListener)this.yyDestService).updateCurrentViewType(n, n2);
    }

    public void updateDayNightView(boolean bl, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateDayNightView");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packBoolean(buffer, bl);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMapViewerListener)this.yyDestService).updateDayNightView(bl, n);
    }

    public void updateViewConfiguredList(short[] sArray, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateViewConfiguredList");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packShortArray(buffer, sArray);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMapViewerListener)this.yyDestService).updateViewConfiguredList(sArray, n);
    }

    public void updateViewScreenViewPort(CPRect[] cPRectArray, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateViewScreenViewPort");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_mapviewer.packCPRectArray(buffer, cPRectArray);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMapViewerListener)this.yyDestService).updateViewScreenViewPort(cPRectArray, n);
    }

    public void updateViewVisible(boolean[] blArray, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateViewVisible");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packBooleanArray(buffer, blArray);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMapViewerListener)this.yyDestService).updateViewVisible(blArray, n);
    }

    public void updateViewFreeze(boolean[] blArray, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateViewFreeze");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packBooleanArray(buffer, blArray);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMapViewerListener)this.yyDestService).updateViewFreeze(blArray, n);
    }

    public void updateZoomLevel(float f, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateZoomLevel");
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
        ((DSIMapViewerListener)this.yyDestService).updateZoomLevel(f, n);
    }

    public void updateZoomList(float[] fArray, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateZoomList");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packFloatArray(buffer, fArray);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMapViewerListener)this.yyDestService).updateZoomList(fArray, n);
    }

    public void updateZoomListIndex(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateZoomListIndex");
                if (n3 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n2);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMapViewerListener)this.yyDestService).updateZoomListIndex(n, n2);
    }

    public void updateMapRotation(short s, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateMapRotation");
                if (n2 == 2) {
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
        ((DSIMapViewerListener)this.yyDestService).updateMapRotation(s, n);
    }

    public void updateMapPosition(CPNavLocationWgs84 cPNavLocationWgs84, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateMapPosition");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_mapviewer.packCPNavLocationWgs84(buffer, cPNavLocationWgs84);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMapViewerListener)this.yyDestService).updateMapPosition(cPNavLocationWgs84, n);
    }

    public void updateMapOrientation(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateMapOrientation");
                if (n3 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n2);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMapViewerListener)this.yyDestService).updateMapOrientation(n, n2);
    }

    public void updateCarPosition(CPPoint cPPoint, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateCarPosition");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_mapviewer.packCPPoint(buffer, cPPoint);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMapViewerListener)this.yyDestService).updateCarPosition(cPPoint, n);
    }

    public void updateTmcVisible(boolean bl, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateTmcVisible");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packBoolean(buffer, bl);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMapViewerListener)this.yyDestService).updateTmcVisible(bl, n);
    }

    public void updatePoiVisible(PoiTypeVisibility[] poiTypeVisibilityArray, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updatePoiVisible");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_mapviewer.packPoiTypeVisibilityArray(buffer, poiTypeVisibilityArray);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMapViewerListener)this.yyDestService).updatePoiVisible(poiTypeVisibilityArray, n);
    }

    public void updateAutoZoomEnabled(boolean bl, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateAutoZoomEnabled");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packBoolean(buffer, bl);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMapViewerListener)this.yyDestService).updateAutoZoomEnabled(bl, n);
    }

    public void updateManoeuvreZoomEnabled(boolean bl, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateManoeuvreZoomEnabled");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packBoolean(buffer, bl);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMapViewerListener)this.yyDestService).updateManoeuvreZoomEnabled(bl, n);
    }

    public void updateZoomEngineState(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateZoomEngineState");
                if (n3 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n2);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMapViewerListener)this.yyDestService).updateZoomEngineState(n, n2);
    }

    public void updateRecommendedZoom(float f, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateRecommendedZoom");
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
        ((DSIMapViewerListener)this.yyDestService).updateRecommendedZoom(f, n);
    }

    public void updateManoeuvreViewsAvailable(short[] sArray, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateManoeuvreViewsAvailable");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packShortArray(buffer, sArray);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMapViewerListener)this.yyDestService).updateManoeuvreViewsAvailable(sArray, n);
    }

    public void updateManoeuvreViewActive(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateManoeuvreViewActive");
                if (n3 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n2);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMapViewerListener)this.yyDestService).updateManoeuvreViewActive(n, n2);
    }

    public void updateType3D(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateType3D");
                if (n3 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n2);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMapViewerListener)this.yyDestService).updateType3D(n, n2);
    }

    public void updateRBInfoOfSelectedSegments(RouteBrowserInfo routeBrowserInfo, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateRBInfoOfSelectedSegments");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_mapviewer.packRouteBrowserInfo(buffer, routeBrowserInfo);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMapViewerListener)this.yyDestService).updateRBInfoOfSelectedSegments(routeBrowserInfo, n);
    }

    public void updateMapMode(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateMapMode");
                if (n3 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n2);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMapViewerListener)this.yyDestService).updateMapMode(n, n2);
    }

    public void updateSelectedPoi(CPPosInfo cPPosInfo, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateSelectedPoi");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_mapviewer.packCPPosInfo(buffer, cPPosInfo);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMapViewerListener)this.yyDestService).updateSelectedPoi(cPPosInfo, n);
    }

    public void updateSpeedAndFlowVisible(boolean bl, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateSpeedAndFlowVisible");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packBoolean(buffer, bl);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMapViewerListener)this.yyDestService).updateSpeedAndFlowVisible(bl, n);
    }

    public void updateAvailableRoutes(CPAvailableRoute[] cPAvailableRouteArray, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateAvailableRoutes");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_mapviewer.packCPAvailableRouteArray(buffer, cPAvailableRouteArray);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMapViewerListener)this.yyDestService).updateAvailableRoutes(cPAvailableRouteArray, n);
    }

    public void updateViewPort(ViewPort viewPort, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateViewPort");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_mapviewer.packViewPort(buffer, viewPort);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMapViewerListener)this.yyDestService).updateViewPort(viewPort, n);
    }

    public void getNumberOfPOIs(long l) {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "getNumberOfPOIs");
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
        ((DSIMapViewerListener)this.yyDestService).getNumberOfPOIs(l);
    }

    public void unpackPOIContainerResult(boolean bl) {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "unpackPOIContainerResult");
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
        ((DSIMapViewerListener)this.yyDestService).unpackPOIContainerResult(bl);
    }

    public void configureFlags(long[] lArray) {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "configureFlags");
                if (n == 2) {
                    buffer.append("|");
                    TransportUtils.packLongArray(buffer, lArray);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMapViewerListener)this.yyDestService).configureFlags(lArray);
    }

    public void showLandmark(float f) {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "showLandmark");
                if (n == 2) {
                    buffer.append("|");
                    TransportUtils.packFloat(buffer, f);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMapViewerListener)this.yyDestService).showLandmark(f);
    }

    public void getInfoForPosition(CPPosInfo[] cPPosInfoArray) {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "getInfoForPosition");
                if (n == 2) {
                    buffer.append("|");
                    Transport_mapviewer.packCPPosInfoArray(buffer, cPPosInfoArray);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMapViewerListener)this.yyDestService).getInfoForPosition(cPPosInfoArray);
    }

}

