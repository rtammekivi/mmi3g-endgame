/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  org.dsi.ifc.mapviewer.CPAvailableRoute
 *  org.dsi.ifc.mapviewer.CPMapFlag
 *  org.dsi.ifc.mapviewer.CPNavLocationWgs84
 *  org.dsi.ifc.mapviewer.CPNavSegmentID
 *  org.dsi.ifc.mapviewer.CPPoint
 *  org.dsi.ifc.mapviewer.CPPosInfo
 *  org.dsi.ifc.mapviewer.CPRect
 *  org.dsi.ifc.mapviewer.PoiTypeVisibility
 *  org.dsi.ifc.mapviewer.RouteBrowserInfo
 *  org.dsi.ifc.mapviewer.ViewPort
 */
package de.audi.tghu.dsitrace;

import de.audi.tghu.dsitrace.Buffer;
import de.audi.tghu.dsitrace.TransportUtils;
import de.audi.tghu.dsitrace.Transport_navigation;
import org.dsi.ifc.mapviewer.CPAvailableRoute;
import org.dsi.ifc.mapviewer.CPMapFlag;
import org.dsi.ifc.mapviewer.CPNavLocationWgs84;
import org.dsi.ifc.mapviewer.CPNavSegmentID;
import org.dsi.ifc.mapviewer.CPPoint;
import org.dsi.ifc.mapviewer.CPPosInfo;
import org.dsi.ifc.mapviewer.CPRect;
import org.dsi.ifc.mapviewer.PoiTypeVisibility;
import org.dsi.ifc.mapviewer.RouteBrowserInfo;
import org.dsi.ifc.mapviewer.ViewPort;

public final class Transport_mapviewer
extends TransportUtils {

    public static void packCPAvailableRoute(Buffer buffer, CPAvailableRoute cPAvailableRoute) {
        if (cPAvailableRoute == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.mapviewer.CPAvailableRoute.class.getName());
        buffer.append(":");
        Transport_mapviewer.packCPNavSegmentID(buffer, cPAvailableRoute.navSegmentID);
        buffer.append(":");
        buffer.append(Long.toString(cPAvailableRoute.changeIndicator));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(cPAvailableRoute.isComplete));
        buffer.append("}");
    }

    public static void packCPAvailableRouteArray(Buffer buffer, CPAvailableRoute[] cPAvailableRouteArray) {
        if (cPAvailableRouteArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.mapviewer.CPAvailableRoute.class.getName());
        buffer.append("[]");
        for (int i = 0; i < cPAvailableRouteArray.length; ++i) {
            buffer.append(":");
            Transport_mapviewer.packCPAvailableRoute(buffer, cPAvailableRouteArray[i]);
        }
        buffer.append("}");
    }

    public static void packCPMapFlag(Buffer buffer, CPMapFlag cPMapFlag) {
        if (cPMapFlag == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.mapviewer.CPMapFlag.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(cPMapFlag.geoX));
        buffer.append(":");
        buffer.append(Integer.toString(cPMapFlag.geoY));
        buffer.append(":");
        buffer.append(Integer.toString(cPMapFlag.styleIndex));
        buffer.append(":");
        buffer.append(Long.toString(cPMapFlag.handle));
        buffer.append("}");
    }

    public static void packCPMapFlagArray(Buffer buffer, CPMapFlag[] cPMapFlagArray) {
        if (cPMapFlagArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.mapviewer.CPMapFlag.class.getName());
        buffer.append("[]");
        for (int i = 0; i < cPMapFlagArray.length; ++i) {
            buffer.append(":");
            Transport_mapviewer.packCPMapFlag(buffer, cPMapFlagArray[i]);
        }
        buffer.append("}");
    }

    public static void packCPNavLocationWgs84(Buffer buffer, CPNavLocationWgs84 cPNavLocationWgs84) {
        if (cPNavLocationWgs84 == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.mapviewer.CPNavLocationWgs84.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(cPNavLocationWgs84.Longitude));
        buffer.append(":");
        buffer.append(Integer.toString(cPNavLocationWgs84.Latitude));
        buffer.append("}");
    }

    public static void packCPNavLocationWgs84Array(Buffer buffer, CPNavLocationWgs84[] cPNavLocationWgs84Array) {
        if (cPNavLocationWgs84Array == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.mapviewer.CPNavLocationWgs84.class.getName());
        buffer.append("[]");
        for (int i = 0; i < cPNavLocationWgs84Array.length; ++i) {
            buffer.append(":");
            Transport_mapviewer.packCPNavLocationWgs84(buffer, cPNavLocationWgs84Array[i]);
        }
        buffer.append("}");
    }

    public static void packCPNavSegmentID(Buffer buffer, CPNavSegmentID cPNavSegmentID) {
        if (cPNavSegmentID == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.mapviewer.CPNavSegmentID.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(cPNavSegmentID.l0));
        buffer.append(":");
        buffer.append(Integer.toString(cPNavSegmentID.l1));
        buffer.append(":");
        buffer.append(Integer.toString(cPNavSegmentID.l2));
        buffer.append(":");
        buffer.append(Integer.toString(cPNavSegmentID.l3));
        buffer.append("}");
    }

    public static void packCPNavSegmentIDArray(Buffer buffer, CPNavSegmentID[] cPNavSegmentIDArray) {
        if (cPNavSegmentIDArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.mapviewer.CPNavSegmentID.class.getName());
        buffer.append("[]");
        for (int i = 0; i < cPNavSegmentIDArray.length; ++i) {
            buffer.append(":");
            Transport_mapviewer.packCPNavSegmentID(buffer, cPNavSegmentIDArray[i]);
        }
        buffer.append("}");
    }

    public static void packCPPoint(Buffer buffer, CPPoint cPPoint) {
        if (cPPoint == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.mapviewer.CPPoint.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(cPPoint.xPos));
        buffer.append(":");
        buffer.append(Integer.toString(cPPoint.yPos));
        buffer.append("}");
    }

    public static void packCPPointArray(Buffer buffer, CPPoint[] cPPointArray) {
        if (cPPointArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.mapviewer.CPPoint.class.getName());
        buffer.append("[]");
        for (int i = 0; i < cPPointArray.length; ++i) {
            buffer.append(":");
            Transport_mapviewer.packCPPoint(buffer, cPPointArray[i]);
        }
        buffer.append("}");
    }

    public static void packCPPosInfo(Buffer buffer, CPPosInfo cPPosInfo) {
        if (cPPosInfo == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.mapviewer.CPPosInfo.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(cPPosInfo.eInfoType));
        buffer.append(":");
        buffer.append(Long.toString(cPPosInfo.ObjectId));
        buffer.append(":");
        Transport_navigation.packLocation(buffer, cPPosInfo.tLocation);
        buffer.append(":");
        Transport_mapviewer.packCPRect(buffer, cPPosInfo.displayPosition);
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(cPPosInfo.infoTxt));
        buffer.append("}");
    }

    public static void packCPPosInfoArray(Buffer buffer, CPPosInfo[] cPPosInfoArray) {
        if (cPPosInfoArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.mapviewer.CPPosInfo.class.getName());
        buffer.append("[]");
        for (int i = 0; i < cPPosInfoArray.length; ++i) {
            buffer.append(":");
            Transport_mapviewer.packCPPosInfo(buffer, cPPosInfoArray[i]);
        }
        buffer.append("}");
    }

    public static void packCPRect(Buffer buffer, CPRect cPRect) {
        if (cPRect == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.mapviewer.CPRect.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(cPRect.kordX));
        buffer.append(":");
        buffer.append(Integer.toString(cPRect.kordY));
        buffer.append(":");
        buffer.append(Integer.toString(cPRect.diffX));
        buffer.append(":");
        buffer.append(Integer.toString(cPRect.diffY));
        buffer.append("}");
    }

    public static void packCPRectArray(Buffer buffer, CPRect[] cPRectArray) {
        if (cPRectArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.mapviewer.CPRect.class.getName());
        buffer.append("[]");
        for (int i = 0; i < cPRectArray.length; ++i) {
            buffer.append(":");
            Transport_mapviewer.packCPRect(buffer, cPRectArray[i]);
        }
        buffer.append("}");
    }

    public static void packPoiTypeVisibility(Buffer buffer, PoiTypeVisibility poiTypeVisibility) {
        if (poiTypeVisibility == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.mapviewer.PoiTypeVisibility.class.getName());
        buffer.append(":");
        buffer.append(Long.toString(poiTypeVisibility.poiType));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(poiTypeVisibility.visible));
        buffer.append("}");
    }

    public static void packPoiTypeVisibilityArray(Buffer buffer, PoiTypeVisibility[] poiTypeVisibilityArray) {
        if (poiTypeVisibilityArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.mapviewer.PoiTypeVisibility.class.getName());
        buffer.append("[]");
        for (int i = 0; i < poiTypeVisibilityArray.length; ++i) {
            buffer.append(":");
            Transport_mapviewer.packPoiTypeVisibility(buffer, poiTypeVisibilityArray[i]);
        }
        buffer.append("}");
    }

    public static void packRouteBrowserInfo(Buffer buffer, RouteBrowserInfo routeBrowserInfo) {
        if (routeBrowserInfo == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.mapviewer.RouteBrowserInfo.class.getName());
        buffer.append(":");
        buffer.append(Long.toString(routeBrowserInfo.lengthOfSelectedSegments));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(routeBrowserInfo.name));
        buffer.append("}");
    }

    public static void packRouteBrowserInfoArray(Buffer buffer, RouteBrowserInfo[] routeBrowserInfoArray) {
        if (routeBrowserInfoArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.mapviewer.RouteBrowserInfo.class.getName());
        buffer.append("[]");
        for (int i = 0; i < routeBrowserInfoArray.length; ++i) {
            buffer.append(":");
            Transport_mapviewer.packRouteBrowserInfo(buffer, routeBrowserInfoArray[i]);
        }
        buffer.append("}");
    }

    public static void packViewPort(Buffer buffer, ViewPort viewPort) {
        if (viewPort == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.mapviewer.ViewPort.class.getName());
        buffer.append(":");
        Transport_mapviewer.packCPNavLocationWgs84(buffer, viewPort.position);
        buffer.append(":");
        buffer.append(Short.toString(viewPort.rotation));
        buffer.append(":");
        buffer.append(Integer.toString(viewPort.zoomIdx));
        buffer.append("}");
    }

    public static void packViewPortArray(Buffer buffer, ViewPort[] viewPortArray) {
        if (viewPortArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.mapviewer.ViewPort.class.getName());
        buffer.append("[]");
        for (int i = 0; i < viewPortArray.length; ++i) {
            buffer.append(":");
            Transport_mapviewer.packViewPort(buffer, viewPortArray[i]);
        }
        buffer.append("}");
    }

}

