/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  org.dsi.ifc.navigation.CPNavVersionInfo
 *  org.dsi.ifc.navigation.CalculatedRouteListElement
 *  org.dsi.ifc.navigation.DistanceToNextManeuver
 *  org.dsi.ifc.navigation.LDListElement
 *  org.dsi.ifc.navigation.LISpellerData
 *  org.dsi.ifc.navigation.LIValuelist
 *  org.dsi.ifc.navigation.LIValuelistelement
 *  org.dsi.ifc.navigation.Location
 *  org.dsi.ifc.navigation.LocationDescriptor
 *  org.dsi.ifc.navigation.ManeuverElement
 *  org.dsi.ifc.navigation.NavLaneData
 *  org.dsi.ifc.navigation.NavPoiInfo
 *  org.dsi.ifc.navigation.NavRectangle
 *  org.dsi.ifc.navigation.NavRmRouteListArrayData
 *  org.dsi.ifc.navigation.NavRmRouteListData
 *  org.dsi.ifc.navigation.NavRouteListData
 *  org.dsi.ifc.navigation.NavTraceListData
 *  org.dsi.ifc.navigation.NavTraceMemoryUtilization
 *  org.dsi.ifc.navigation.PosPosition
 *  org.dsi.ifc.navigation.RRListElement
 *  org.dsi.ifc.navigation.RgRouteCostChangeInformation
 *  org.dsi.ifc.navigation.Route
 *  org.dsi.ifc.navigation.RouteDestination
 *  org.dsi.ifc.navigation.RouteOptions
 *  org.dsi.ifc.navigation.SegmentID
 *  org.dsi.ifc.navigation.TryBestMatchResultData
 *  org.dsi.ifc.navigation.TurnListElement
 *  org.dsi.ifc.navigation.VicinityDescription
 */
package de.audi.tghu.dsitrace;

import de.audi.tghu.dsitrace.Buffer;
import de.audi.tghu.dsitrace.TransportUtils;
import org.dsi.ifc.navigation.CPNavVersionInfo;
import org.dsi.ifc.navigation.CalculatedRouteListElement;
import org.dsi.ifc.navigation.DistanceToNextManeuver;
import org.dsi.ifc.navigation.LDListElement;
import org.dsi.ifc.navigation.LISpellerData;
import org.dsi.ifc.navigation.LIValuelist;
import org.dsi.ifc.navigation.LIValuelistelement;
import org.dsi.ifc.navigation.Location;
import org.dsi.ifc.navigation.LocationDescriptor;
import org.dsi.ifc.navigation.ManeuverElement;
import org.dsi.ifc.navigation.NavLaneData;
import org.dsi.ifc.navigation.NavPoiInfo;
import org.dsi.ifc.navigation.NavRectangle;
import org.dsi.ifc.navigation.NavRmRouteListArrayData;
import org.dsi.ifc.navigation.NavRmRouteListData;
import org.dsi.ifc.navigation.NavRouteListData;
import org.dsi.ifc.navigation.NavTraceListData;
import org.dsi.ifc.navigation.NavTraceMemoryUtilization;
import org.dsi.ifc.navigation.PosPosition;
import org.dsi.ifc.navigation.RRListElement;
import org.dsi.ifc.navigation.RgRouteCostChangeInformation;
import org.dsi.ifc.navigation.Route;
import org.dsi.ifc.navigation.RouteDestination;
import org.dsi.ifc.navigation.RouteOptions;
import org.dsi.ifc.navigation.SegmentID;
import org.dsi.ifc.navigation.TryBestMatchResultData;
import org.dsi.ifc.navigation.TurnListElement;
import org.dsi.ifc.navigation.VicinityDescription;

public final class Transport_navigation
extends TransportUtils {

    public static void packCPNavVersionInfo(Buffer buffer, CPNavVersionInfo cPNavVersionInfo) {
        if (cPNavVersionInfo == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.navigation.CPNavVersionInfo.class.getName());
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(cPNavVersionInfo.navVersion));
        buffer.append("}");
    }

    public static void packCPNavVersionInfoArray(Buffer buffer, CPNavVersionInfo[] cPNavVersionInfoArray) {
        if (cPNavVersionInfoArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.navigation.CPNavVersionInfo.class.getName());
        buffer.append("[]");
        for (int i = 0; i < cPNavVersionInfoArray.length; ++i) {
            buffer.append(":");
            Transport_navigation.packCPNavVersionInfo(buffer, cPNavVersionInfoArray[i]);
        }
        buffer.append("}");
    }

    public static void packCalculatedRouteListElement(Buffer buffer, CalculatedRouteListElement calculatedRouteListElement) {
        if (calculatedRouteListElement == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.navigation.CalculatedRouteListElement.class.getName());
        buffer.append(":");
        buffer.append(Long.toString(calculatedRouteListElement.distance));
        buffer.append(":");
        buffer.append(Long.toString(calculatedRouteListElement.eta));
        buffer.append(":");
        buffer.append(Long.toString(calculatedRouteListElement.motorwayLength));
        buffer.append(":");
        buffer.append(Long.toString(calculatedRouteListElement.tollLength));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(calculatedRouteListElement.hasTunnel));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(calculatedRouteListElement.hasFerry));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(calculatedRouteListElement.isTimeRestricted));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(calculatedRouteListElement.hasCarTrain));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(calculatedRouteListElement.isSeasonalRestricted));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(calculatedRouteListElement.needsVignette));
        buffer.append(":");
        Transport_navigation.packSegmentIDArray(buffer, calculatedRouteListElement.segmentIDList);
        buffer.append(":");
        buffer.append(Integer.toString(calculatedRouteListElement.calculationState));
        buffer.append("}");
    }

    public static void packCalculatedRouteListElementArray(Buffer buffer, CalculatedRouteListElement[] calculatedRouteListElementArray) {
        if (calculatedRouteListElementArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.navigation.CalculatedRouteListElement.class.getName());
        buffer.append("[]");
        for (int i = 0; i < calculatedRouteListElementArray.length; ++i) {
            buffer.append(":");
            Transport_navigation.packCalculatedRouteListElement(buffer, calculatedRouteListElementArray[i]);
        }
        buffer.append("}");
    }

    public static void packDistanceToNextManeuver(Buffer buffer, DistanceToNextManeuver distanceToNextManeuver) {
        if (distanceToNextManeuver == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.navigation.DistanceToNextManeuver.class.getName());
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(distanceToNextManeuver.showDistance));
        buffer.append(":");
        buffer.append(Integer.toString(distanceToNextManeuver.distance));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(distanceToNextManeuver.showBargraph));
        buffer.append(":");
        buffer.append(Integer.toString(distanceToNextManeuver.bargraph));
        buffer.append("}");
    }

    public static void packDistanceToNextManeuverArray(Buffer buffer, DistanceToNextManeuver[] distanceToNextManeuverArray) {
        if (distanceToNextManeuverArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.navigation.DistanceToNextManeuver.class.getName());
        buffer.append("[]");
        for (int i = 0; i < distanceToNextManeuverArray.length; ++i) {
            buffer.append(":");
            Transport_navigation.packDistanceToNextManeuver(buffer, distanceToNextManeuverArray[i]);
        }
        buffer.append("}");
    }

    public static void packLDListElement(Buffer buffer, LDListElement lDListElement) {
        if (lDListElement == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.navigation.LDListElement.class.getName());
        buffer.append(":");
        buffer.append(Long.toString(lDListElement.id));
        buffer.append(":");
        buffer.append(Long.toString(lDListElement.flag));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(lDListElement.title));
        buffer.append("}");
    }

    public static void packLDListElementArray(Buffer buffer, LDListElement[] lDListElementArray) {
        if (lDListElementArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.navigation.LDListElement.class.getName());
        buffer.append("[]");
        for (int i = 0; i < lDListElementArray.length; ++i) {
            buffer.append(":");
            Transport_navigation.packLDListElement(buffer, lDListElementArray[i]);
        }
        buffer.append("}");
    }

    public static void packLISpellerData(Buffer buffer, LISpellerData lISpellerData) {
        if (lISpellerData == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.navigation.LISpellerData.class.getName());
        buffer.append(":");
        TransportUtils.packShortArray(buffer, lISpellerData.spellerStateData);
        buffer.append("}");
    }

    public static void packLISpellerDataArray(Buffer buffer, LISpellerData[] lISpellerDataArray) {
        if (lISpellerDataArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.navigation.LISpellerData.class.getName());
        buffer.append("[]");
        for (int i = 0; i < lISpellerDataArray.length; ++i) {
            buffer.append(":");
            Transport_navigation.packLISpellerData(buffer, lISpellerDataArray[i]);
        }
        buffer.append("}");
    }

    public static void packLIValuelist(Buffer buffer, LIValuelist lIValuelist) {
        if (lIValuelist == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.navigation.LIValuelist.class.getName());
        buffer.append(":");
        Transport_navigation.packLIValuelistelementArray(buffer, lIValuelist.list);
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(lIValuelist.hasNextPage));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(lIValuelist.hasPrevPage));
        buffer.append("}");
    }

    public static void packLIValuelistArray(Buffer buffer, LIValuelist[] lIValuelistArray) {
        if (lIValuelistArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.navigation.LIValuelist.class.getName());
        buffer.append("[]");
        for (int i = 0; i < lIValuelistArray.length; ++i) {
            buffer.append(":");
            Transport_navigation.packLIValuelist(buffer, lIValuelistArray[i]);
        }
        buffer.append("}");
    }

    public static void packLIValuelistelement(Buffer buffer, LIValuelistelement lIValuelistelement) {
        if (lIValuelistelement == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.navigation.LIValuelistelement.class.getName());
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(lIValuelistelement.data));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(lIValuelistelement.validDestination));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(lIValuelistelement.toRefine));
        buffer.append(":");
        buffer.append(Integer.toString(lIValuelistelement.realDistance));
        buffer.append(":");
        buffer.append(Integer.toString(lIValuelistelement.criteriaNumber));
        buffer.append(":");
        buffer.append(Integer.toString(lIValuelistelement.iconIndex));
        buffer.append(":");
        buffer.append(Integer.toString(lIValuelistelement.subIconIndex));
        buffer.append(":");
        buffer.append(Integer.toString(lIValuelistelement.longitude));
        buffer.append(":");
        buffer.append(Integer.toString(lIValuelistelement.latitude));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(lIValuelistelement.countryAbbreviation));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(lIValuelistelement.hasGeoIndex));
        buffer.append(":");
        buffer.append(Integer.toString(lIValuelistelement.geoIndex));
        buffer.append(":");
        buffer.append(Integer.toString(lIValuelistelement.additionalFlags));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(lIValuelistelement.town));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(lIValuelistelement.street));
        buffer.append("}");
    }

    public static void packLIValuelistelementArray(Buffer buffer, LIValuelistelement[] lIValuelistelementArray) {
        if (lIValuelistelementArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.navigation.LIValuelistelement.class.getName());
        buffer.append("[]");
        for (int i = 0; i < lIValuelistelementArray.length; ++i) {
            buffer.append(":");
            Transport_navigation.packLIValuelistelement(buffer, lIValuelistelementArray[i]);
        }
        buffer.append("}");
    }

    public static void packLocation(Buffer buffer, Location location) {
        if (location == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.navigation.Location.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(location.versionOfLocationStructure));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(location.versionOfLocationStructureValid));
        buffer.append(":");
        Transport_navigation.packLocationDescriptorArray(buffer, location.location);
        buffer.append(":");
        Transport_navigation.packLocationDescriptorArray(buffer, location.detail);
        buffer.append(":");
        Transport_navigation.packLocationDescriptorArray(buffer, location.guidable);
        buffer.append("}");
    }

    public static void packLocationArray(Buffer buffer, Location[] locationArray) {
        if (locationArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.navigation.Location.class.getName());
        buffer.append("[]");
        for (int i = 0; i < locationArray.length; ++i) {
            buffer.append(":");
            Transport_navigation.packLocation(buffer, locationArray[i]);
        }
        buffer.append("}");
    }

    public static void packLocationDescriptor(Buffer buffer, LocationDescriptor locationDescriptor) {
        if (locationDescriptor == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.navigation.LocationDescriptor.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(locationDescriptor.selectionCriterion));
        buffer.append(":");
        buffer.append(Integer.toString(locationDescriptor.dataType));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(locationDescriptor.data));
        buffer.append(":");
        buffer.append(Integer.toString(locationDescriptor.longitude));
        buffer.append(":");
        buffer.append(Integer.toString(locationDescriptor.latitude));
        buffer.append("}");
    }

    public static void packLocationDescriptorArray(Buffer buffer, LocationDescriptor[] locationDescriptorArray) {
        if (locationDescriptorArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.navigation.LocationDescriptor.class.getName());
        buffer.append("[]");
        for (int i = 0; i < locationDescriptorArray.length; ++i) {
            buffer.append(":");
            Transport_navigation.packLocationDescriptor(buffer, locationDescriptorArray[i]);
        }
        buffer.append("}");
    }

    public static void packManeuverElement(Buffer buffer, ManeuverElement maneuverElement) {
        if (maneuverElement == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.navigation.ManeuverElement.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(maneuverElement.element));
        buffer.append(":");
        buffer.append(Short.toString(maneuverElement.direction));
        buffer.append(":");
        buffer.append(Short.toString(maneuverElement.attribute));
        buffer.append("}");
    }

    public static void packManeuverElementArray(Buffer buffer, ManeuverElement[] maneuverElementArray) {
        if (maneuverElementArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.navigation.ManeuverElement.class.getName());
        buffer.append("[]");
        for (int i = 0; i < maneuverElementArray.length; ++i) {
            buffer.append(":");
            Transport_navigation.packManeuverElement(buffer, maneuverElementArray[i]);
        }
        buffer.append("}");
    }

    public static void packNavLaneData(Buffer buffer, NavLaneData navLaneData) {
        if (navLaneData == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.navigation.NavLaneData.class.getName());
        buffer.append(":");
        buffer.append(Short.toString(navLaneData.laneType));
        buffer.append(":");
        buffer.append(Byte.toString(navLaneData.direction1));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(navLaneData.multiDirection1));
        buffer.append(":");
        buffer.append(Byte.toString(navLaneData.direction2));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(navLaneData.multiDirection2));
        buffer.append(":");
        buffer.append(Byte.toString(navLaneData.direction3));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(navLaneData.multiDirection3));
        buffer.append(":");
        buffer.append(Byte.toString(navLaneData.direction4));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(navLaneData.multiDirection4));
        buffer.append(":");
        buffer.append(Byte.toString(navLaneData.direction5));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(navLaneData.multiDirection5));
        buffer.append(":");
        buffer.append(Byte.toString(navLaneData.direction6));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(navLaneData.multiDirection6));
        buffer.append(":");
        buffer.append(Short.toString(navLaneData.recommendation));
        buffer.append(":");
        buffer.append(Short.toString(navLaneData.laneshape));
        buffer.append("}");
    }

    public static void packNavLaneDataArray(Buffer buffer, NavLaneData[] navLaneDataArray) {
        if (navLaneDataArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.navigation.NavLaneData.class.getName());
        buffer.append("[]");
        for (int i = 0; i < navLaneDataArray.length; ++i) {
            buffer.append(":");
            Transport_navigation.packNavLaneData(buffer, navLaneDataArray[i]);
        }
        buffer.append("}");
    }

    public static void packNavPoiInfo(Buffer buffer, NavPoiInfo navPoiInfo) {
        if (navPoiInfo == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.navigation.NavPoiInfo.class.getName());
        buffer.append(":");
        buffer.append(Long.toString(navPoiInfo.distance));
        buffer.append(":");
        buffer.append(Long.toString(navPoiInfo.remainingTime));
        buffer.append(":");
        Transport_navigation.packLocationArray(buffer, navPoiInfo.poiLocations);
        buffer.append("}");
    }

    public static void packNavPoiInfoArray(Buffer buffer, NavPoiInfo[] navPoiInfoArray) {
        if (navPoiInfoArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.navigation.NavPoiInfo.class.getName());
        buffer.append("[]");
        for (int i = 0; i < navPoiInfoArray.length; ++i) {
            buffer.append(":");
            Transport_navigation.packNavPoiInfo(buffer, navPoiInfoArray[i]);
        }
        buffer.append("}");
    }

    public static void packNavRectangle(Buffer buffer, NavRectangle navRectangle) {
        if (navRectangle == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.navigation.NavRectangle.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(navRectangle.x_left));
        buffer.append(":");
        buffer.append(Integer.toString(navRectangle.x_right));
        buffer.append(":");
        buffer.append(Integer.toString(navRectangle.y_bottom));
        buffer.append(":");
        buffer.append(Integer.toString(navRectangle.y_up));
        buffer.append("}");
    }

    public static void packNavRectangleArray(Buffer buffer, NavRectangle[] navRectangleArray) {
        if (navRectangleArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.navigation.NavRectangle.class.getName());
        buffer.append("[]");
        for (int i = 0; i < navRectangleArray.length; ++i) {
            buffer.append(":");
            Transport_navigation.packNavRectangle(buffer, navRectangleArray[i]);
        }
        buffer.append("}");
    }

    public static void packNavRmRouteListArrayData(Buffer buffer, NavRmRouteListArrayData navRmRouteListArrayData) {
        if (navRmRouteListArrayData == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.navigation.NavRmRouteListArrayData.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(navRmRouteListArrayData.rmId));
        buffer.append(":");
        Transport_navigation.packNavRmRouteListDataArray(buffer, navRmRouteListArrayData.routeList);
        buffer.append("}");
    }

    public static void packNavRmRouteListArrayDataArray(Buffer buffer, NavRmRouteListArrayData[] navRmRouteListArrayDataArray) {
        if (navRmRouteListArrayDataArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.navigation.NavRmRouteListArrayData.class.getName());
        buffer.append("[]");
        for (int i = 0; i < navRmRouteListArrayDataArray.length; ++i) {
            buffer.append(":");
            Transport_navigation.packNavRmRouteListArrayData(buffer, navRmRouteListArrayDataArray[i]);
        }
        buffer.append("}");
    }

    public static void packNavRmRouteListData(Buffer buffer, NavRmRouteListData navRmRouteListData) {
        if (navRmRouteListData == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.navigation.NavRmRouteListData.class.getName());
        buffer.append(":");
        buffer.append(Long.toString(navRmRouteListData.routeId));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(navRmRouteListData.name));
        buffer.append("}");
    }

    public static void packNavRmRouteListDataArray(Buffer buffer, NavRmRouteListData[] navRmRouteListDataArray) {
        if (navRmRouteListDataArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.navigation.NavRmRouteListData.class.getName());
        buffer.append("[]");
        for (int i = 0; i < navRmRouteListDataArray.length; ++i) {
            buffer.append(":");
            Transport_navigation.packNavRmRouteListData(buffer, navRmRouteListDataArray[i]);
        }
        buffer.append("}");
    }

    public static void packNavRouteListData(Buffer buffer, NavRouteListData navRouteListData) {
        if (navRouteListData == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.navigation.NavRouteListData.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(navRouteListData.startDistance));
        buffer.append(":");
        buffer.append(Integer.toString(navRouteListData.endDistance));
        buffer.append(":");
        buffer.append(Integer.toString(navRouteListData.remainingTravelTime));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(navRouteListData.streetname));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(navRouteListData.isIpd));
        buffer.append("}");
    }

    public static void packNavRouteListDataArray(Buffer buffer, NavRouteListData[] navRouteListDataArray) {
        if (navRouteListDataArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.navigation.NavRouteListData.class.getName());
        buffer.append("[]");
        for (int i = 0; i < navRouteListDataArray.length; ++i) {
            buffer.append(":");
            Transport_navigation.packNavRouteListData(buffer, navRouteListDataArray[i]);
        }
        buffer.append("}");
    }

    public static void packNavTraceListData(Buffer buffer, NavTraceListData navTraceListData) {
        if (navTraceListData == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.navigation.NavTraceListData.class.getName());
        buffer.append(":");
        buffer.append(Long.toString(navTraceListData.traceID));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(navTraceListData.name));
        buffer.append("}");
    }

    public static void packNavTraceListDataArray(Buffer buffer, NavTraceListData[] navTraceListDataArray) {
        if (navTraceListDataArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.navigation.NavTraceListData.class.getName());
        buffer.append("[]");
        for (int i = 0; i < navTraceListDataArray.length; ++i) {
            buffer.append(":");
            Transport_navigation.packNavTraceListData(buffer, navTraceListDataArray[i]);
        }
        buffer.append("}");
    }

    public static void packNavTraceMemoryUtilization(Buffer buffer, NavTraceMemoryUtilization navTraceMemoryUtilization) {
        if (navTraceMemoryUtilization == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.navigation.NavTraceMemoryUtilization.class.getName());
        buffer.append(":");
        buffer.append(Long.toString(navTraceMemoryUtilization.firstTrackpoint));
        buffer.append(":");
        buffer.append(Long.toString(navTraceMemoryUtilization.numberOfTrackpoints));
        buffer.append(":");
        buffer.append(Short.toString(navTraceMemoryUtilization.utilization));
        buffer.append(":");
        buffer.append(Integer.toString(navTraceMemoryUtilization.recordingDistance));
        buffer.append(":");
        buffer.append(Integer.toString(navTraceMemoryUtilization.remainingDistance));
        buffer.append(":");
        buffer.append(Integer.toString(navTraceMemoryUtilization.remainingTime));
        buffer.append("}");
    }

    public static void packNavTraceMemoryUtilizationArray(Buffer buffer, NavTraceMemoryUtilization[] navTraceMemoryUtilizationArray) {
        if (navTraceMemoryUtilizationArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.navigation.NavTraceMemoryUtilization.class.getName());
        buffer.append("[]");
        for (int i = 0; i < navTraceMemoryUtilizationArray.length; ++i) {
            buffer.append(":");
            Transport_navigation.packNavTraceMemoryUtilization(buffer, navTraceMemoryUtilizationArray[i]);
        }
        buffer.append("}");
    }

    public static void packPosPosition(Buffer buffer, PosPosition posPosition) {
        if (posPosition == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.navigation.PosPosition.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(posPosition.longitude));
        buffer.append(":");
        buffer.append(Integer.toString(posPosition.latitude));
        buffer.append(":");
        buffer.append(Integer.toString(posPosition.heading));
        buffer.append(":");
        buffer.append(Integer.toString(posPosition.speed));
        buffer.append(":");
        buffer.append(Integer.toString(posPosition.reliability));
        buffer.append("}");
    }

    public static void packPosPositionArray(Buffer buffer, PosPosition[] posPositionArray) {
        if (posPositionArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.navigation.PosPosition.class.getName());
        buffer.append("[]");
        for (int i = 0; i < posPositionArray.length; ++i) {
            buffer.append(":");
            Transport_navigation.packPosPosition(buffer, posPositionArray[i]);
        }
        buffer.append("}");
    }

    public static void packRRListElement(Buffer buffer, RRListElement rRListElement) {
        if (rRListElement == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.navigation.RRListElement.class.getName());
        buffer.append(":");
        buffer.append(Long.toString(rRListElement.id));
        buffer.append(":");
        buffer.append(Long.toString(rRListElement.flag));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(rRListElement.title));
        buffer.append("}");
    }

    public static void packRRListElementArray(Buffer buffer, RRListElement[] rRListElementArray) {
        if (rRListElementArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.navigation.RRListElement.class.getName());
        buffer.append("[]");
        for (int i = 0; i < rRListElementArray.length; ++i) {
            buffer.append(":");
            Transport_navigation.packRRListElement(buffer, rRListElementArray[i]);
        }
        buffer.append("}");
    }

    public static void packRgRouteCostChangeInformation(Buffer buffer, RgRouteCostChangeInformation rgRouteCostChangeInformation) {
        if (rgRouteCostChangeInformation == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.navigation.RgRouteCostChangeInformation.class.getName());
        buffer.append(":");
        Transport_navigation.packCalculatedRouteListElement(buffer, rgRouteCostChangeInformation.OldRoute);
        buffer.append(":");
        Transport_navigation.packCalculatedRouteListElement(buffer, rgRouteCostChangeInformation.NewRoute);
        buffer.append(":");
        buffer.append(Integer.toString(rgRouteCostChangeInformation.TmcMsgId));
        buffer.append(":");
        Transport_navigation.packNavRectangle(buffer, rgRouteCostChangeInformation.BoundingRectangle);
        buffer.append("}");
    }

    public static void packRgRouteCostChangeInformationArray(Buffer buffer, RgRouteCostChangeInformation[] rgRouteCostChangeInformationArray) {
        if (rgRouteCostChangeInformationArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.navigation.RgRouteCostChangeInformation.class.getName());
        buffer.append("[]");
        for (int i = 0; i < rgRouteCostChangeInformationArray.length; ++i) {
            buffer.append(":");
            Transport_navigation.packRgRouteCostChangeInformation(buffer, rgRouteCostChangeInformationArray[i]);
        }
        buffer.append("}");
    }

    public static void packRoute(Buffer buffer, Route route) {
        if (route == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.navigation.Route.class.getName());
        buffer.append(":");
        Transport_navigation.packRouteDestinationArray(buffer, route.routelist);
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(route.routename));
        buffer.append(":");
        buffer.append(Long.toString(route.routeID));
        buffer.append(":");
        buffer.append(Long.toString(route.indexOfCurrentDestination));
        buffer.append("}");
    }

    public static void packRouteArray(Buffer buffer, Route[] routeArray) {
        if (routeArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.navigation.Route.class.getName());
        buffer.append("[]");
        for (int i = 0; i < routeArray.length; ++i) {
            buffer.append(":");
            Transport_navigation.packRoute(buffer, routeArray[i]);
        }
        buffer.append("}");
    }

    public static void packRouteDestination(Buffer buffer, RouteDestination routeDestination) {
        if (routeDestination == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.navigation.RouteDestination.class.getName());
        buffer.append(":");
        Transport_navigation.packLocation(buffer, routeDestination.RouteLocation);
        buffer.append(":");
        Transport_navigation.packRouteOptions(buffer, routeDestination.routeOptions);
        buffer.append(":");
        buffer.append(Integer.toString(routeDestination.destinationType));
        buffer.append("}");
    }

    public static void packRouteDestinationArray(Buffer buffer, RouteDestination[] routeDestinationArray) {
        if (routeDestinationArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.navigation.RouteDestination.class.getName());
        buffer.append("[]");
        for (int i = 0; i < routeDestinationArray.length; ++i) {
            buffer.append(":");
            Transport_navigation.packRouteDestination(buffer, routeDestinationArray[i]);
        }
        buffer.append("}");
    }

    public static void packRouteOptions(Buffer buffer, RouteOptions routeOptions) {
        if (routeOptions == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.navigation.RouteOptions.class.getName());
        buffer.append(":");
        buffer.append(Long.toString(routeOptions.routeOptions));
        buffer.append(":");
        buffer.append(Long.toString(routeOptions.routeOptions2));
        buffer.append("}");
    }

    public static void packRouteOptionsArray(Buffer buffer, RouteOptions[] routeOptionsArray) {
        if (routeOptionsArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.navigation.RouteOptions.class.getName());
        buffer.append("[]");
        for (int i = 0; i < routeOptionsArray.length; ++i) {
            buffer.append(":");
            Transport_navigation.packRouteOptions(buffer, routeOptionsArray[i]);
        }
        buffer.append("}");
    }

    public static void packSegmentID(Buffer buffer, SegmentID segmentID) {
        if (segmentID == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.navigation.SegmentID.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(segmentID.l0));
        buffer.append(":");
        buffer.append(Integer.toString(segmentID.l1));
        buffer.append(":");
        buffer.append(Integer.toString(segmentID.l2));
        buffer.append(":");
        buffer.append(Integer.toString(segmentID.l3));
        buffer.append("}");
    }

    public static void packSegmentIDArray(Buffer buffer, SegmentID[] segmentIDArray) {
        if (segmentIDArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.navigation.SegmentID.class.getName());
        buffer.append("[]");
        for (int i = 0; i < segmentIDArray.length; ++i) {
            buffer.append(":");
            Transport_navigation.packSegmentID(buffer, segmentIDArray[i]);
        }
        buffer.append("}");
    }

    public static void packTryBestMatchResultData(Buffer buffer, TryBestMatchResultData tryBestMatchResultData) {
        if (tryBestMatchResultData == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.navigation.TryBestMatchResultData.class.getName());
        buffer.append(":");
        Transport_navigation.packLocation(buffer, tryBestMatchResultData.location);
        buffer.append(":");
        TransportUtils.packShortArray(buffer, tryBestMatchResultData.locationDescriptorStates);
        buffer.append("}");
    }

    public static void packTryBestMatchResultDataArray(Buffer buffer, TryBestMatchResultData[] tryBestMatchResultDataArray) {
        if (tryBestMatchResultDataArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.navigation.TryBestMatchResultData.class.getName());
        buffer.append("[]");
        for (int i = 0; i < tryBestMatchResultDataArray.length; ++i) {
            buffer.append(":");
            Transport_navigation.packTryBestMatchResultData(buffer, tryBestMatchResultDataArray[i]);
        }
        buffer.append("}");
    }

    public static void packTurnListElement(Buffer buffer, TurnListElement turnListElement) {
        if (turnListElement == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.navigation.TurnListElement.class.getName());
        buffer.append(":");
        buffer.append(Long.toString(turnListElement.distance));
        buffer.append(":");
        buffer.append(Long.toString(turnListElement.eta));
        buffer.append(":");
        Transport_navigation.packManeuverElementArray(buffer, turnListElement.maneuver);
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(turnListElement.turnToStreet));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(turnListElement.streetIconText));
        buffer.append(":");
        buffer.append(Integer.toString(turnListElement.streetIconId));
        buffer.append(":");
        buffer.append(Integer.toString(turnListElement.exitNumber));
        buffer.append("}");
    }

    public static void packTurnListElementArray(Buffer buffer, TurnListElement[] turnListElementArray) {
        if (turnListElementArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.navigation.TurnListElement.class.getName());
        buffer.append("[]");
        for (int i = 0; i < turnListElementArray.length; ++i) {
            buffer.append(":");
            Transport_navigation.packTurnListElement(buffer, turnListElementArray[i]);
        }
        buffer.append("}");
    }

    public static void packVicinityDescription(Buffer buffer, VicinityDescription vicinityDescription) {
        if (vicinityDescription == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.navigation.VicinityDescription.class.getName());
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(vicinityDescription.dummy));
        buffer.append("}");
    }

    public static void packVicinityDescriptionArray(Buffer buffer, VicinityDescription[] vicinityDescriptionArray) {
        if (vicinityDescriptionArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.navigation.VicinityDescription.class.getName());
        buffer.append("[]");
        for (int i = 0; i < vicinityDescriptionArray.length; ++i) {
            buffer.append(":");
            Transport_navigation.packVicinityDescription(buffer, vicinityDescriptionArray[i]);
        }
        buffer.append("}");
    }

}

