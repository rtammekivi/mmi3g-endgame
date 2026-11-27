/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  org.dsi.ifc.base.DSIListener
 *  org.dsi.ifc.navigation.CPNavVersionInfo
 *  org.dsi.ifc.navigation.CalculatedRouteListElement
 *  org.dsi.ifc.navigation.DSINavigationListener
 *  org.dsi.ifc.navigation.DistanceToNextManeuver
 *  org.dsi.ifc.navigation.LDListElement
 *  org.dsi.ifc.navigation.LISpellerData
 *  org.dsi.ifc.navigation.LIValuelist
 *  org.dsi.ifc.navigation.Location
 *  org.dsi.ifc.navigation.ManeuverElement
 *  org.dsi.ifc.navigation.NavLaneData
 *  org.dsi.ifc.navigation.NavPoiInfo
 *  org.dsi.ifc.navigation.NavRmRouteListArrayData
 *  org.dsi.ifc.navigation.NavRouteListData
 *  org.dsi.ifc.navigation.NavTraceListData
 *  org.dsi.ifc.navigation.NavTraceMemoryUtilization
 *  org.dsi.ifc.navigation.PosPosition
 *  org.dsi.ifc.navigation.RRListElement
 *  org.dsi.ifc.navigation.RgRouteCostChangeInformation
 *  org.dsi.ifc.navigation.Route
 *  org.dsi.ifc.navigation.RouteOptions
 *  org.dsi.ifc.navigation.SegmentID
 *  org.dsi.ifc.navigation.TryBestMatchResultData
 *  org.dsi.ifc.navigation.TurnListElement
 */
package de.audi.tghu.dsitrace;

import de.audi.tghu.dsitrace.AbstractListenerTraceProxy;
import de.audi.tghu.dsitrace.Buffer;
import de.audi.tghu.dsitrace.ITraceRegistry;
import de.audi.tghu.dsitrace.TransportUtils;
import de.audi.tghu.dsitrace.Transport_navigation;
import java.util.Dictionary;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.navigation.CPNavVersionInfo;
import org.dsi.ifc.navigation.CalculatedRouteListElement;
import org.dsi.ifc.navigation.DSINavigationListener;
import org.dsi.ifc.navigation.DistanceToNextManeuver;
import org.dsi.ifc.navigation.LDListElement;
import org.dsi.ifc.navigation.LISpellerData;
import org.dsi.ifc.navigation.LIValuelist;
import org.dsi.ifc.navigation.Location;
import org.dsi.ifc.navigation.ManeuverElement;
import org.dsi.ifc.navigation.NavLaneData;
import org.dsi.ifc.navigation.NavPoiInfo;
import org.dsi.ifc.navigation.NavRmRouteListArrayData;
import org.dsi.ifc.navigation.NavRouteListData;
import org.dsi.ifc.navigation.NavTraceListData;
import org.dsi.ifc.navigation.NavTraceMemoryUtilization;
import org.dsi.ifc.navigation.PosPosition;
import org.dsi.ifc.navigation.RRListElement;
import org.dsi.ifc.navigation.RgRouteCostChangeInformation;
import org.dsi.ifc.navigation.Route;
import org.dsi.ifc.navigation.RouteOptions;
import org.dsi.ifc.navigation.SegmentID;
import org.dsi.ifc.navigation.TryBestMatchResultData;
import org.dsi.ifc.navigation.TurnListElement;

public final class DSINavigationListenerProxy
extends AbstractListenerTraceProxy
implements DSINavigationListener {

    public DSINavigationListenerProxy(ITraceRegistry iTraceRegistry, int n, Object object, Dictionary dictionary) {
        super(iTraceRegistry, n, object, dictionary);
        this.yySetTypeName(org.dsi.ifc.navigation.DSINavigationListener.class.getName());
    }

    public DSINavigationListenerProxy(ITraceRegistry iTraceRegistry, DSIListener dSIListener, int n) {
        super(iTraceRegistry, dSIListener, n);
        this.yySetTypeName(org.dsi.ifc.navigation.DSINavigationListener.class.getName());
    }

    public void updateAfaMode(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateAfaMode");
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
        ((DSINavigationListener)this.yyDestService).updateAfaMode(n, n2);
    }

    public void updateAfaSpeaking(boolean bl, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateAfaSpeaking");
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
        ((DSINavigationListener)this.yyDestService).updateAfaSpeaking(bl, n);
    }

    public void updateDiskDatabaseAccess(boolean bl, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateDiskDatabaseAccess");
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
        ((DSINavigationListener)this.yyDestService).updateDiskDatabaseAccess(bl, n);
    }

    public void updateEtcDemoModeState(boolean bl, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateEtcDemoModeState");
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
        ((DSINavigationListener)this.yyDestService).updateEtcDemoModeState(bl, n);
    }

    public void updateEtcLanguage_LoadProgress(long l, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateEtcLanguage_LoadProgress");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packLong(buffer, l);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigationListener)this.yyDestService).updateEtcLanguage_LoadProgress(l, n);
    }

    public void updateEtcLanguage_LoadStatus(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateEtcLanguage_LoadStatus");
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
        ((DSINavigationListener)this.yyDestService).updateEtcLanguage_LoadStatus(n, n2);
    }

    public void updateEtcMetricSystem(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateEtcMetricSystem");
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
        ((DSINavigationListener)this.yyDestService).updateEtcMetricSystem(n, n2);
    }

    public void updateDmLastDestinationsList(LDListElement[] lDListElementArray, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateDmLastDestinationsList");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_navigation.packLDListElementArray(buffer, lDListElementArray);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigationListener)this.yyDestService).updateDmLastDestinationsList(lDListElementArray, n);
    }

    public void updateDmRecentRoutesList(RRListElement[] rRListElementArray, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateDmRecentRoutesList");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_navigation.packRRListElementArray(buffer, rRListElementArray);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigationListener)this.yyDestService).updateDmRecentRoutesList(rRListElementArray, n);
    }

    public void updateLispIsSpellerActive(boolean bl, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateLispIsSpellerActive");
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
        ((DSINavigationListener)this.yyDestService).updateLispIsSpellerActive(bl, n);
    }

    public void updateRgActive(boolean bl, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateRgActive");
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
        ((DSINavigationListener)this.yyDestService).updateRgActive(bl, n);
    }

    public void updateRgAirDistanceToNextDestination(long l, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateRgAirDistanceToNextDestination");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packLong(buffer, l);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigationListener)this.yyDestService).updateRgAirDistanceToNextDestination(l, n);
    }

    public void updateRgCurrentRoute(Route route, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateRgCurrentRoute");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_navigation.packRoute(buffer, route);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigationListener)this.yyDestService).updateRgCurrentRoute(route, n);
    }

    public void updateRgCurrentRouteOptions(RouteOptions routeOptions, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateRgCurrentRouteOptions");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_navigation.packRouteOptions(buffer, routeOptions);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigationListener)this.yyDestService).updateRgCurrentRouteOptions(routeOptions, n);
    }

    public void updateRgCurrentStreet(String string, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateRgCurrentStreet");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packString(buffer, string);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigationListener)this.yyDestService).updateRgCurrentStreet(string, n);
    }

    public void updateRgDirectionToNextDestination(short s, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateRgDirectionToNextDestination");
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
        ((DSINavigationListener)this.yyDestService).updateRgDirectionToNextDestination(s, n);
    }

    public void updateRgDistanceToNextDestination(long l, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateRgDistanceToNextDestination");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packLong(buffer, l);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigationListener)this.yyDestService).updateRgDistanceToNextDestination(l, n);
    }

    public void updateRgLaneRecommendation(NavLaneData[] navLaneDataArray, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateRgLaneRecommendation");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_navigation.packNavLaneDataArray(buffer, navLaneDataArray);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigationListener)this.yyDestService).updateRgLaneRecommendation(navLaneDataArray, n);
    }

    public void updateRgStopped(boolean bl, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateRgStopped");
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
        ((DSINavigationListener)this.yyDestService).updateRgStopped(bl, n);
    }

    public void updateRgTimeToNextDestination(long l, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateRgTimeToNextDestination");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packLong(buffer, l);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigationListener)this.yyDestService).updateRgTimeToNextDestination(l, n);
    }

    public void updateRgTurnToStreet(String string, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateRgTurnToStreet");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packString(buffer, string);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigationListener)this.yyDestService).updateRgTurnToStreet(string, n);
    }

    public void updateRgUnfulfilledRouteOptions(RouteOptions routeOptions, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateRgUnfulfilledRouteOptions");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_navigation.packRouteOptions(buffer, routeOptions);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigationListener)this.yyDestService).updateRgUnfulfilledRouteOptions(routeOptions, n);
    }

    public void updateRgDestinationInfo(NavRouteListData[] navRouteListDataArray, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateRgDestinationInfo");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_navigation.packNavRouteListDataArray(buffer, navRouteListDataArray);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigationListener)this.yyDestService).updateRgDestinationInfo(navRouteListDataArray, n);
    }

    public void updateRgStreetList(NavRouteListData[] navRouteListDataArray, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateRgStreetList");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_navigation.packNavRouteListDataArray(buffer, navRouteListDataArray);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigationListener)this.yyDestService).updateRgStreetList(navRouteListDataArray, n);
    }

    public void updateRgPoiInfo(NavPoiInfo[] navPoiInfoArray, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateRgPoiInfo");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_navigation.packNavPoiInfoArray(buffer, navPoiInfoArray);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigationListener)this.yyDestService).updateRgPoiInfo(navPoiInfoArray, n);
    }

    public void updateRgNextManeuver(ManeuverElement[] maneuverElementArray, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateRgNextManeuver");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_navigation.packManeuverElementArray(buffer, maneuverElementArray);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigationListener)this.yyDestService).updateRgNextManeuver(maneuverElementArray, n);
    }

    public void updateRgBlockActive(boolean bl, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateRgBlockActive");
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
        ((DSINavigationListener)this.yyDestService).updateRgBlockActive(bl, n);
    }

    public void updateSoPosPosition(PosPosition posPosition, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateSoPosPosition");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_navigation.packPosPosition(buffer, posPosition);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigationListener)this.yyDestService).updateSoPosPosition(posPosition, n);
    }

    public void updateSoPosPositionDescription(Location location, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateSoPosPositionDescription");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_navigation.packLocation(buffer, location);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigationListener)this.yyDestService).updateSoPosPositionDescription(location, n);
    }

    public void updateSdsCallStatus(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateSdsCallStatus");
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
        ((DSINavigationListener)this.yyDestService).updateSdsCallStatus(n, n2);
    }

    public void updateRrdActive(boolean bl, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateRrdActive");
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
        ((DSINavigationListener)this.yyDestService).updateRrdActive(bl, n);
    }

    public void updateRrdCalculationInfo(int[] nArray, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateRrdCalculationInfo");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packIntArray(buffer, nArray);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigationListener)this.yyDestService).updateRrdCalculationInfo(nArray, n);
    }

    public void updateSoHeight(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateSoHeight");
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
        ((DSINavigationListener)this.yyDestService).updateSoHeight(n, n2);
    }

    public void updateEtcVersionInfo(CPNavVersionInfo cPNavVersionInfo, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateEtcVersionInfo");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_navigation.packCPNavVersionInfo(buffer, cPNavVersionInfo);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigationListener)this.yyDestService).updateEtcVersionInfo(cPNavVersionInfo, n);
    }

    public void updateRgiString(short[] sArray, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateRgiString");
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
        ((DSINavigationListener)this.yyDestService).updateRgiString(sArray, n);
    }

    public void updateAfaRequestAudio(boolean bl, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateAfaRequestAudio");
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
        ((DSINavigationListener)this.yyDestService).updateAfaRequestAudio(bl, n);
    }

    public void updateRgDetailedStreetList(NavRouteListData[] navRouteListDataArray, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateRgDetailedStreetList");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_navigation.packNavRouteListDataArray(buffer, navRouteListDataArray);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigationListener)this.yyDestService).updateRgDetailedStreetList(navRouteListDataArray, n);
    }

    public void updateRmPersistentRoute(Route route, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateRmPersistentRoute");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_navigation.packRoute(buffer, route);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigationListener)this.yyDestService).updateRmPersistentRoute(route, n);
    }

    public void updateRgTimeAfaToDestination(long l, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateRgTimeAfaToDestination");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packLong(buffer, l);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigationListener)this.yyDestService).updateRgTimeAfaToDestination(l, n);
    }

    public void updateEtcSensorDataReplayRoute(Route route, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateEtcSensorDataReplayRoute");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_navigation.packRoute(buffer, route);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigationListener)this.yyDestService).updateEtcSensorDataReplayRoute(route, n);
    }

    public void updateEtcSensorDataReplayGuidance(boolean bl, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateEtcSensorDataReplayGuidance");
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
        ((DSINavigationListener)this.yyDestService).updateEtcSensorDataReplayGuidance(bl, n);
    }

    public void updateRgCalculatedRoutes(CalculatedRouteListElement[] calculatedRouteListElementArray, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateRgCalculatedRoutes");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_navigation.packCalculatedRouteListElementArray(buffer, calculatedRouteListElementArray);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigationListener)this.yyDestService).updateRgCalculatedRoutes(calculatedRouteListElementArray, n);
    }

    public void updateRgRouteCostChangeInformation(RgRouteCostChangeInformation rgRouteCostChangeInformation, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateRgRouteCostChangeInformation");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_navigation.packRgRouteCostChangeInformation(buffer, rgRouteCostChangeInformation);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigationListener)this.yyDestService).updateRgRouteCostChangeInformation(rgRouteCostChangeInformation, n);
    }

    public void updateSoPosPositionCountryAbbreviation(String string, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateSoPosPositionCountryAbbreviation");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packString(buffer, string);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigationListener)this.yyDestService).updateSoPosPositionCountryAbbreviation(string, n);
    }

    public void updateTrMemoryUtilization(NavTraceMemoryUtilization navTraceMemoryUtilization, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateTrMemoryUtilization");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_navigation.packNavTraceMemoryUtilization(buffer, navTraceMemoryUtilization);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigationListener)this.yyDestService).updateTrMemoryUtilization(navTraceMemoryUtilization, n);
    }

    public void updateTrOperatingMode(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateTrOperatingMode");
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
        ((DSINavigationListener)this.yyDestService).updateTrOperatingMode(n, n2);
    }

    public void updateTrTraceList(NavTraceListData[] navTraceListDataArray, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateTrTraceList");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_navigation.packNavTraceListDataArray(buffer, navTraceListDataArray);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigationListener)this.yyDestService).updateTrTraceList(navTraceListDataArray, n);
    }

    public void updateRmRouteList(NavRmRouteListArrayData[] navRmRouteListArrayDataArray, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateRmRouteList");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_navigation.packNavRmRouteListArrayDataArray(buffer, navRmRouteListArrayDataArray);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigationListener)this.yyDestService).updateRmRouteList(navRmRouteListArrayDataArray, n);
    }

    public void updateRgRouteCalculationState(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateRgRouteCalculationState");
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
        ((DSINavigationListener)this.yyDestService).updateRgRouteCalculationState(n, n2);
    }

    public void updateLiIsStreetNameFirstAvailable(boolean bl, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateLiIsStreetNameFirstAvailable");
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
        ((DSINavigationListener)this.yyDestService).updateLiIsStreetNameFirstAvailable(bl, n);
    }

    public void updateLiIsStreetNameInCityAvailable(boolean bl, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateLiIsStreetNameInCityAvailable");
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
        ((DSINavigationListener)this.yyDestService).updateLiIsStreetNameInCityAvailable(bl, n);
    }

    public void updateNavstateOfOperation(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateNavstateOfOperation");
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
        ((DSINavigationListener)this.yyDestService).updateNavstateOfOperation(n, n2);
    }

    public void updateNavMedia(String[] stringArray, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateNavMedia");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packStringArray(buffer, stringArray);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigationListener)this.yyDestService).updateNavMedia(stringArray, n);
    }

    public void updateRgTurnList(TurnListElement[] turnListElementArray, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateRgTurnList");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_navigation.packTurnListElementArray(buffer, turnListElementArray);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigationListener)this.yyDestService).updateRgTurnList(turnListElementArray, n);
    }

    public void updateAvailableLanguages(String[] stringArray, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateAvailableLanguages");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packStringArray(buffer, stringArray);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigationListener)this.yyDestService).updateAvailableLanguages(stringArray, n);
    }

    public void updateLanguage(String string, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateLanguage");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packString(buffer, string);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigationListener)this.yyDestService).updateLanguage(string, n);
    }

    public void updateDistanceToNextManeuver(DistanceToNextManeuver distanceToNextManeuver, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateDistanceToNextManeuver");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_navigation.packDistanceToNextManeuver(buffer, distanceToNextManeuver);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigationListener)this.yyDestService).updateDistanceToNextManeuver(distanceToNextManeuver, n);
    }

    public void updateEtcConfigBase(String string, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateEtcConfigBase");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packString(buffer, string);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigationListener)this.yyDestService).updateEtcConfigBase(string, n);
    }

    public void updateCurrentSegmentIdList(SegmentID[] segmentIDArray, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateCurrentSegmentIdList");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_navigation.packSegmentIDArray(buffer, segmentIDArray);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigationListener)this.yyDestService).updateCurrentSegmentIdList(segmentIDArray, n);
    }

    public void rgSetRouteGuidanceModeResult() {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "rgSetRouteGuidanceModeResult");
                if (n == 2) {
                    // empty if block
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigationListener)this.yyDestService).rgSetRouteGuidanceModeResult();
    }

    public void dmLastDestinationsGetResult(long l, Location location) {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "dmLastDestinationsGetResult");
                if (n == 2) {
                    buffer.append("|");
                    TransportUtils.packLong(buffer, l);
                    buffer.append("|");
                    Transport_navigation.packLocation(buffer, location);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigationListener)this.yyDestService).dmLastDestinationsGetResult(l, location);
    }

    public void dmRecentRoutesGetResult(long l, Route route) {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "dmRecentRoutesGetResult");
                if (n == 2) {
                    buffer.append("|");
                    TransportUtils.packLong(buffer, l);
                    buffer.append("|");
                    Transport_navigation.packRoute(buffer, route);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigationListener)this.yyDestService).dmRecentRoutesGetResult(l, route);
    }

    public void dmResult(long l, long l2) {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "dmResult");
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
        ((DSINavigationListener)this.yyDestService).dmResult(l, l2);
    }

    public void liGetStateResult(LISpellerData lISpellerData) {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "liGetStateResult");
                if (n == 2) {
                    buffer.append("|");
                    Transport_navigation.packLISpellerData(buffer, lISpellerData);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigationListener)this.yyDestService).liGetStateResult(lISpellerData);
    }

    public void liResult(long l) {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "liResult");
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
        ((DSINavigationListener)this.yyDestService).liResult(l);
    }

    public void lispUpdateSpellerResult(String string, int n, boolean bl, boolean bl2, String string2, int n2, int n3, boolean bl3, boolean bl4, long l) {
        int n4 = this.yyTraceMode;
        if (n4 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "lispUpdateSpellerResult");
                if (n4 == 2) {
                    buffer.append("|");
                    TransportUtils.packString(buffer, string);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packBoolean(buffer, bl);
                    buffer.append("|");
                    TransportUtils.packBoolean(buffer, bl2);
                    buffer.append("|");
                    TransportUtils.packString(buffer, string2);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n2);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n3);
                    buffer.append("|");
                    TransportUtils.packBoolean(buffer, bl3);
                    buffer.append("|");
                    TransportUtils.packBoolean(buffer, bl4);
                    buffer.append("|");
                    TransportUtils.packLong(buffer, l);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigationListener)this.yyDestService).lispUpdateSpellerResult(string, n, bl, bl2, string2, n2, n3, bl3, bl4, l);
    }

    public void liCurrentState(boolean bl, Location location, boolean bl2, boolean bl3, boolean bl4, int[] nArray, long l) {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "liCurrentState");
                if (n == 2) {
                    buffer.append("|");
                    TransportUtils.packBoolean(buffer, bl);
                    buffer.append("|");
                    Transport_navigation.packLocation(buffer, location);
                    buffer.append("|");
                    TransportUtils.packBoolean(buffer, bl2);
                    buffer.append("|");
                    TransportUtils.packBoolean(buffer, bl3);
                    buffer.append("|");
                    TransportUtils.packBoolean(buffer, bl4);
                    buffer.append("|");
                    TransportUtils.packIntArray(buffer, nArray);
                    buffer.append("|");
                    TransportUtils.packLong(buffer, l);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigationListener)this.yyDestService).liCurrentState(bl, location, bl2, bl3, bl4, nArray, l);
    }

    public void liValueList(LIValuelist lIValuelist, long l) {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "liValueList");
                if (n == 2) {
                    buffer.append("|");
                    Transport_navigation.packLIValuelist(buffer, lIValuelist);
                    buffer.append("|");
                    TransportUtils.packLong(buffer, l);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigationListener)this.yyDestService).liValueList(lIValuelist, l);
    }

    public void poiGetDetailsResult(Location location) {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "poiGetDetailsResult");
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
        ((DSINavigationListener)this.yyDestService).poiGetDetailsResult(location);
    }

    public void poiValueList(LIValuelist lIValuelist, long l) {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "poiValueList");
                if (n == 2) {
                    buffer.append("|");
                    Transport_navigation.packLIValuelist(buffer, lIValuelist);
                    buffer.append("|");
                    TransportUtils.packLong(buffer, l);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigationListener)this.yyDestService).poiValueList(lIValuelist, l);
    }

    public void sdsFileFromDBIDGetResult(String string, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "sdsFileFromDBIDGetResult");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packString(buffer, string);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigationListener)this.yyDestService).sdsFileFromDBIDGetResult(string, n);
    }

    public void sdsFileInfoResult(String[] stringArray, String[] stringArray2, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "sdsFileInfoResult");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packStringArray(buffer, stringArray);
                    buffer.append("|");
                    TransportUtils.packStringArray(buffer, stringArray2);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigationListener)this.yyDestService).sdsFileInfoResult(stringArray, stringArray2, n);
    }

    public void sdsFileStatusResult(String string, int n, int n2, int n3) {
        int n4 = this.yyTraceMode;
        if (n4 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "sdsFileStatusResult");
                if (n4 == 2) {
                    buffer.append("|");
                    TransportUtils.packString(buffer, string);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n2);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n3);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigationListener)this.yyDestService).sdsFileStatusResult(string, n, n2, n3);
    }

    public void sdsSetPoiModeResult() {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "sdsSetPoiModeResult");
                if (n == 2) {
                    // empty if block
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigationListener)this.yyDestService).sdsSetPoiModeResult();
    }

    public void sdsSetDestinationResult(String string, int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "sdsSetDestinationResult");
                if (n3 == 2) {
                    buffer.append("|");
                    TransportUtils.packString(buffer, string);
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
        ((DSINavigationListener)this.yyDestService).sdsSetDestinationResult(string, n, n2);
    }

    public void sdsSetPoiAttributeResult(int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "sdsSetPoiAttributeResult");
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
        ((DSINavigationListener)this.yyDestService).sdsSetPoiAttributeResult(n);
    }

    public void soSatellites(long l, long l2) {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "soSatellites");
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
        ((DSINavigationListener)this.yyDestService).soSatellites(l, l2);
    }

    public void liGetLocationDescriptionTransformResult(Location location) {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "liGetLocationDescriptionTransformResult");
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
        ((DSINavigationListener)this.yyDestService).liGetLocationDescriptionTransformResult(location);
    }

    public void rmMakeRoutePersistentResult(long l) {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "rmMakeRoutePersistentResult");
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
        ((DSINavigationListener)this.yyDestService).rmMakeRoutePersistentResult(l);
    }

    public void liTryBestMatchResult(short s, TryBestMatchResultData tryBestMatchResultData) {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "liTryBestMatchResult");
                if (n == 2) {
                    buffer.append("|");
                    TransportUtils.packShort(buffer, s);
                    buffer.append("|");
                    Transport_navigation.packTryBestMatchResultData(buffer, tryBestMatchResultData);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigationListener)this.yyDestService).liTryBestMatchResult(s, tryBestMatchResultData);
    }

    public void etcGetCountryAbbreviationResult(String string, long l) {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "etcGetCountryAbbreviationResult");
                if (n == 2) {
                    buffer.append("|");
                    TransportUtils.packString(buffer, string);
                    buffer.append("|");
                    TransportUtils.packLong(buffer, l);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigationListener)this.yyDestService).etcGetCountryAbbreviationResult(string, l);
    }

    public void sdsPoiShortcutSetResult(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "sdsPoiShortcutSetResult");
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
        ((DSINavigationListener)this.yyDestService).sdsPoiShortcutSetResult(n, n2);
    }

    public void trStartTraceRecordingResult(int n, long l, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "trStartTraceRecordingResult");
                if (n3 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packLong(buffer, l);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n2);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigationListener)this.yyDestService).trStartTraceRecordingResult(n, l, n2);
    }

    public void trStopTraceRecordingResult(int n, long l, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "trStopTraceRecordingResult");
                if (n3 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packLong(buffer, l);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n2);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigationListener)this.yyDestService).trStopTraceRecordingResult(n, l, n2);
    }

    public void trStoreTraceResult(int n, long l, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "trStoreTraceResult");
                if (n3 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packLong(buffer, l);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n2);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigationListener)this.yyDestService).trStoreTraceResult(n, l, n2);
    }

    public void trRenameTraceResult(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "trRenameTraceResult");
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
        ((DSINavigationListener)this.yyDestService).trRenameTraceResult(n, n2);
    }

    public void trDeleteTraceResult(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "trDeleteTraceResult");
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
        ((DSINavigationListener)this.yyDestService).trDeleteTraceResult(n, n2);
    }

    public void trDeleteAllTracesResult(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "trDeleteAllTracesResult");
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
        ((DSINavigationListener)this.yyDestService).trDeleteAllTracesResult(n, n2);
    }

    public void trRestartGuidanceAfterRebootResult(int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "trRestartGuidanceAfterRebootResult");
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
        ((DSINavigationListener)this.yyDestService).trRestartGuidanceAfterRebootResult(n);
    }

    public void rmRouteAddResult(int n, long l) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "rmRouteAddResult");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packLong(buffer, l);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigationListener)this.yyDestService).rmRouteAddResult(n, l);
    }

    public void rmRouteDeleteResult(int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "rmRouteDeleteResult");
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
        ((DSINavigationListener)this.yyDestService).rmRouteDeleteResult(n);
    }

    public void rmRouteDeleteAllResult(int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "rmRouteDeleteAllResult");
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
        ((DSINavigationListener)this.yyDestService).rmRouteDeleteAllResult(n);
    }

    public void rmRouteGetResult(int n, Route route) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "rmRouteGetResult");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    Transport_navigation.packRoute(buffer, route);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigationListener)this.yyDestService).rmRouteGetResult(n, route);
    }

    public void rmRouteRenameResult(int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "rmRouteRenameResult");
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
        ((DSINavigationListener)this.yyDestService).rmRouteRenameResult(n);
    }

    public void sdsNaviDestinationDataTypeGetResult(int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "sdsNaviDestinationDataTypeGetResult");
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
        ((DSINavigationListener)this.yyDestService).sdsNaviDestinationDataTypeGetResult(n);
    }

    public void updateCreateExportFile(int n, boolean bl) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateCreateExportFile");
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
        ((DSINavigationListener)this.yyDestService).updateCreateExportFile(n, bl);
    }

    public void updateImportFile(int n, boolean bl) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateImportFile");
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
        ((DSINavigationListener)this.yyDestService).updateImportFile(n, bl);
    }

    public void languageSpellableCharactersResult(String string) {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "languageSpellableCharactersResult");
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
        ((DSINavigationListener)this.yyDestService).languageSpellableCharactersResult(string);
    }

    public void rgNotPossible() {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "rgNotPossible");
                if (n == 2) {
                    // empty if block
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigationListener)this.yyDestService).rgNotPossible();
    }

    public void sdsScriptFileGetResult(int n, String string) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "sdsScriptFileGetResult");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packString(buffer, string);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigationListener)this.yyDestService).sdsScriptFileGetResult(n, string);
    }

    public void sdsDestinationGetResult(int n, int n2, String string, String string2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "sdsDestinationGetResult");
                if (n3 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n2);
                    buffer.append("|");
                    TransportUtils.packString(buffer, string);
                    buffer.append("|");
                    TransportUtils.packString(buffer, string2);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigationListener)this.yyDestService).sdsDestinationGetResult(n, n2, string, string2);
    }

}

