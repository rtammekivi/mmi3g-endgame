/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.map;

import de.audi.atip.base.Framework;
import de.audi.atip.interapp.maptmc.MapService;
import de.audi.atip.log.LogChannel;
import de.audi.tghu.navi.app.command.CommandList;
import de.audi.tghu.navi.app.map.Context;
import de.audi.tghu.navi.app.map.GUIInterface;
import de.audi.tghu.navi.app.map.MVRequest;
import de.audi.tghu.navi.app.map.MVResponse;
import de.audi.tghu.navi.app.map.Map;
import de.audi.tghu.navi.app.map.MapConsts;
import de.audi.tghu.navi.app.map.RouteCalculationHandler;
import de.audi.tghu.navi.app.map.RouteInfo;
import de.audi.tghu.navi.app.util.LocationFormatter;
import org.dsi.ifc.addressbook.ADBEntry;
import org.dsi.ifc.mapviewer.CPNavLocationWgs84;
import org.dsi.ifc.mapviewer.DSIMapViewer;
import org.dsi.ifc.mapviewer.DSIMapViewerListener;
import org.dsi.ifc.mapviewer.PoiTypeVisibility;
import org.dsi.ifc.navigation.CalculatedRouteListElement;
import org.dsi.ifc.navigation.Location;
import org.dsi.ifc.navigation.NavPoiInfo;
import org.dsi.ifc.navigation.PosPosition;
import org.dsi.ifc.navigation.RgRouteCostChangeInformation;
import org.dsi.ifc.navigation.SegmentID;
import org.dsi.ifc.navigation.TurnListElement;
import org.dsi.ifc.tmc.TmcMessageExt;

public class MapInterface
implements MapConsts {
    private static MapInterface sInstance = null;
    private boolean mapFreeze;
    private LogChannel mLogChannel = Framework.getLogChannel("App.Map.Main");

    public static synchronized MapInterface GetInstance() {
        if (sInstance == null) {
            sInstance = new MapInterface();
        }
        return sInstance;
    }

    MapInterface() {
    }

    public void setDSIMapViewer(DSIMapViewer dSIMapViewer) {
        this.mLogChannel.log(10000000, 263371, (Object)dSIMapViewer);
        Map.GetInstance().setDSIMapViewer(dSIMapViewer);
    }

    public DSIMapViewerListener getDSIListener() {
        this.mLogChannel.log(10000000, 263372);
        return MVResponse.GetInstance();
    }

    public void enterMapScreen() {
        this.mLogChannel.log(10000000, 263373);
        Map.GetInstance().getActiveContext().enterMapScreen();
    }

    public void exitMapScreen() {
        this.mLogChannel.log(10000000, "MapInterface: exitMapScreen()");
        Map.GetInstance().getActiveContext().exitMapScreen();
    }

    public void abortAltRouteSelection() {
        this.mLogChannel.log(10000000, "MapInterface: abortAltRouteSelection()");
        Map.GetInstance().getActiveContext().abortAltRouteSelection();
    }

    public void startCalculatedRoute() {
        this.mLogChannel.log(10000000, "MapInterface#startCalculatedRoute()");
        Map.GetInstance().getActiveContext().startCalculatedRoute();
    }

    public void navigationEntered() {
        this.mLogChannel.log(10000000, "MapInterface: navigationEntered()");
        Map.GetInstance().getActiveContext().navigationEntered();
    }

    public void enterNavSetup() {
        this.mLogChannel.log(10000000, "MapInterface: enterNavSetup()");
        Map.GetInstance().getActiveContext().enterNavSetup();
    }

    public void exitNavSetup() {
        this.mLogChannel.log(10000000, "MapInterface: exitNavSetup()");
        Map.GetInstance().getActiveContext().exitNavSetup();
    }

    public void abortRouteCalculation() {
        this.mLogChannel.log(10000000, 263378);
        Map.GetInstance().getActiveContext().abortRouteCalculation();
    }

    public void crosshairEnterInMap(Location location) {
        this.mLogChannel.log(10000000, 263379, (Object)LocationFormatter.formatLocationShort(location));
        Map.GetInstance().getActiveContext().setSavedZoomListIndex(Map.GetInstance().getActiveContext().retriveZoomListIndex(100.0f), false);
        Map.GetInstance().getActiveContext().setEnterInMapLocation(location);
        Map.GetInstance().switchToContext(14);
    }

    public void crosshairSetupMap() {
        this.mLogChannel.log(10000000, 263380);
        Map.GetInstance().switchToContext(15);
    }

    public MapService getTMCMap() {
        this.mLogChannel.log(10000000, 263381);
        return Map.GetInstance().getTMCMap();
    }

    public boolean isInAltRoutesSelection() {
        return Map.GetInstance().getActiveContextIndex() == 6;
    }

    public void altRoutesSelectionInProgress() {
        this.mLogChannel.log(10000000, 263382);
        Map.GetInstance().getActiveContext().setSelectingAltRoutesInProgress(true);
        RouteCalculationHandler.GetInstance().activate();
    }

    public void selectSingleRoute() {
        this.mLogChannel.log(10000000, 263383);
        Map.GetInstance().getActiveContext().setSelectingAltRoutesInProgress(false);
        RouteCalculationHandler.GetInstance().activate();
    }

    public void delayRouteInfo() {
        this.mLogChannel.log(10000000, 263384);
        RouteInfo.GetInstance().delayRouteInfo();
    }

    public CommandList startRouteGuidance() {
        this.mLogChannel.log(10000000, 263385);
        CommandList commandList = Map.GetInstance().getActiveContext().startRouteGuidance(false);
        Map.GetInstance().switchToAShownContext();
        return commandList;
    }

    public void updateRgCalculatedRoutes(CalculatedRouteListElement[] calculatedRouteListElementArray) {
        this.mLogChannel.log(10000000, 263386);
        Map.GetInstance().getActiveContext().updateRgCalculatedRoutes(calculatedRouteListElementArray);
    }

    public void updateCurrentSegmentIdList(SegmentID[] segmentIDArray) {
        this.mLogChannel.log(10000000, "MapInterface: updateCurrentSegmentIdList()");
        Map.GetInstance().getActiveContext().updateCurrentSegmentIdList(segmentIDArray);
    }

    public void updateRgRouteCalculationState(int n) {
        this.mLogChannel.log(10000000, 263387, (long)n);
        Map.GetInstance().getActiveContext().updateRgRouteCalculationState(n);
    }

    public void setCurrentStreet(String string) {
        this.mLogChannel.log(10000000, 263388, (Object)string);
        RouteInfo.GetInstance().setCurrentStreet(string);
    }

    public void setTravelParameters(boolean bl, long l, long l2, int n) {
        this.mLogChannel.log(100000000, 263389, l, l2, (long)n);
        RouteInfo.GetInstance().setDestDistanceNoUpdate(n);
        GUIInterface.GetInstance().setDestDistanceNoUpdate(bl, n);
        GUIInterface.GetInstance().setETA(l2);
        RouteInfo.GetInstance().setRTT(l);
    }

    public void setHeight(int n) {
        this.mLogChannel.log(10000000, 263390, (long)n);
        GUIInterface.GetInstance().setHeight(n);
    }

    public void sdsSetMapType(int n) {
        this.mLogChannel.log(10000000, 263391, (long)n);
        if (n == 4) {
            Map.GetInstance().switchToContext(8);
        } else {
            Map.GetInstance().getActiveContext().setSetupMapType(n, true);
            Framework.getStorageManager().flush();
            Map.GetInstance().getActiveContext().freezeMapLevel1();
            Map.GetInstance().forceSwitchToAShownContext();
            Map.GetInstance().getActiveContext().requestPreferredViewType();
            Map.GetInstance().getActiveContext().sdsChangedMapType();
            Map.GetInstance().getActiveContext().unfreezeMapLevel1();
        }
    }

    public void sdsSetMapColor(int n) {
        this.mLogChannel.log(10000000, 263392, (long)n);
        Map.GetInstance().getActiveContext().setSetupDayNightView(n, true);
        Framework.getStorageManager().flush();
        Map.GetInstance().getActiveContext().freezeMapLevel1();
        Map.GetInstance().getActiveContext().switchDayNight();
        Map.GetInstance().getActiveContext().unfreezeMapLevel1();
    }

    public void sdsSetSetupAutoZoom(int n) {
        this.mLogChannel.log(10000000, 263393, (long)n);
        Map.GetInstance().getActiveContext().setSetupAutoZoom(n, true);
        Framework.getStorageManager().flush();
        Map.GetInstance().switchToAShownContext();
    }

    public void sdsSetSetupAdditionalInfos(int n) {
        this.mLogChannel.log(10000000, 263394, (long)n);
        Map.GetInstance().getActiveContext().setSetupAdditionalInfos(n, true);
        Framework.getStorageManager().flush();
        Map.GetInstance().getActiveContext().freezeMapLevel1();
        Map.GetInstance().getActiveContext().initAdditionalInfos();
        Map.GetInstance().getActiveContext().unfreezeMapLevel1();
    }

    public void sdsSetSetupOrientation(int n) {
        this.mLogChannel.log(10000000, 263395, (long)n);
        Map.GetInstance().getActiveContext().setSetupOrientation(n, true);
        Framework.getStorageManager().flush();
        Map.GetInstance().getActiveContext().freezeMapLevel1();
        Map.GetInstance().getActiveContext().activateOrientationAccordingToSetup();
        Map.GetInstance().getActiveContext().unfreezeMapLevel1();
    }

    public void sdsSetZoomLevel(float f) {
        this.mLogChannel.log(10000000, 263396, (double)f);
        int n = Map.GetInstance().getActiveContext().retriveZoomListIndex(f / 100.0f);
        Map.GetInstance().getActiveContext().sdsSetZoomLevel(n);
    }

    public void sdsIncrementalZoom(final int n) {
        this.mLogChannel.log(10000000, 263397, n);
        int zoomListIndex = Map.GetInstance().getActiveContext().getZoomListIndex();
        final int[] sdsZoomLevelIndexes = Map.GetInstance().getActiveContext().getSDSZoomLevelIndexes();
        if (n > 0) {
            for (int i = 0; i < sdsZoomLevelIndexes.length; ++i) {
                if (sdsZoomLevelIndexes[i] > zoomListIndex) {
                    zoomListIndex = sdsZoomLevelIndexes[i];
                    break;
                }
            }
        }
        else if (n < 0) {
            for (int j = sdsZoomLevelIndexes.length - 1; j >= 0; --j) {
                if (sdsZoomLevelIndexes[j] < zoomListIndex) {
                    zoomListIndex = sdsZoomLevelIndexes[j];
                    break;
                }
            }
        }
        final int n2 = Map.GetInstance().getActiveContext().getZoomList().length - 1;
        if (zoomListIndex < 0) {
            zoomListIndex = 0;
        }
        else if (zoomListIndex > n2) {
            zoomListIndex = n2;
        }
        Map.GetInstance().getActiveContext().sdsSetZoomLevel(zoomListIndex);
    }

    public void sdsDisplayCurrentRoute() {
        Map.GetInstance().getActiveContext().displayCurrentRoute();
    }

    public void updateRgTurnList(TurnListElement[] turnListElementArray) {
        this.mLogChannel.log(10000000, 263398, (long)turnListElementArray.length);
        RouteInfo.GetInstance().updateRgTurnList(turnListElementArray);
    }

    public void updateRgPoiInfo(NavPoiInfo[] navPoiInfoArray) {
        this.mLogChannel.log(10000000, 263399, (long)navPoiInfoArray.length);
        RouteInfo.GetInstance().updateRgPoiInfo(navPoiInfoArray);
    }

    public void updateTmcMessagesAhead(TmcMessageExt[] tmcMessageExtArray) {
        this.mLogChannel.log(10000000, 263400, (long)tmcMessageExtArray.length);
        Map.GetInstance().getActiveContext().updateTmcMessagesAhead(tmcMessageExtArray);
        RouteInfo.GetInstance().updateTmcMessagesAhead(tmcMessageExtArray);
    }

    public void updateRgActive(boolean bl) {
        this.mLogChannel.log(10000000, 263401, bl);
        Map.GetInstance().getActiveContext().updateRgActive(bl);
        RouteInfo.GetInstance().updateRgActive(bl);
    }

    public void stopoverHasBeenPassed() {
        this.mLogChannel.log(10000000, 263402);
        Map.GetInstance().getActiveContext().stopoverHasBeenPassed();
    }

    public void setTopDestination(ADBEntry[] aDBEntryArray) {
        this.mLogChannel.log(10000000, 263403, (long)aDBEntryArray.length);
        Map.GetInstance().getActiveContext().setTopDestination(aDBEntryArray);
    }

    public void externLightActive(boolean bl) {
        this.mLogChannel.log(10000000, 263404, bl);
        Map.GetInstance().getActiveContext().setExternLightActive(bl ? 1 : 0);
    }

    public void setCarPosition(PosPosition posPosition) {
        this.mLogChannel.log(100000000, 263405, (Object)posPosition);
        Map.GetInstance().getActiveContext().setPosition(posPosition);
    }

    public void setCarIsMoving(boolean bl) {
        this.mLogChannel.log(10000000, 263406, bl);
        Map.GetInstance().getActiveContext().setCarIsMoving(bl);
    }

    public void updateRgRouteCostChangeInformation(RgRouteCostChangeInformation rgRouteCostChangeInformation) {
        this.mLogChannel.log(10000000, 263407, (Object)rgRouteCostChangeInformation);
        Map.GetInstance().getActiveContext().updateRgRouteCostChangeInformation(rgRouteCostChangeInformation);
    }

    public void enterRCCIPopup() {
        this.mLogChannel.log(10000000, 263408);
        Map.GetInstance().switchToContext(21);
    }

    public void exitRCCIPopup() {
        this.mLogChannel.log(10000000, 263409);
        Map.GetInstance().switchToContext(Map.GetInstance().getOldActiveContextIndex());
    }

    public void screenVisible() {
        this.mLogChannel.log(10000000, 263410);
        Map.GetInstance().getActiveContext().screenVisible();
    }

    public void screenHidden() {
        this.mLogChannel.log(10000000, 263411);
        Map.GetInstance().getActiveContext().screenHidden();
    }

    public Location getTransformedCrosshairLocation() {
        this.mLogChannel.log(10000000, 263412);
        return Map.GetInstance().getActiveContext().getTransformedCrosshairLocation();
    }

    public Location getDemoModeStartPosition() {
        CPNavLocationWgs84 cPNavLocationWgs84 = Map.GetInstance().getActiveContext().getMapPosition();
        return new Location(cPNavLocationWgs84.Longitude, cPNavLocationWgs84.Latitude);
    }

    public void enterBlockInRoute() {
        this.mLogChannel.log(10000000, 263413);
        Map.GetInstance().getActiveContext().setBlockInRouteInProgress(true);
        Map.GetInstance().switchToContext(22);
    }

    public void exitBlockInRoute() {
        this.mLogChannel.log(10000000, 263414);
        Map.GetInstance().getActiveContext().setBlockInRouteInProgress(false);
        Map.GetInstance().switchToContext(3);
    }

    public void resetSettings() {
        this.mLogChannel.log(10000000, 263415);
        Context context = Map.GetInstance().getActiveContext();
        int n = context.retriveZoomListIndex(400.0f);
        context.setSavedZoomListIndex(n, true);
        context.setUserZoomIndex(n);
        context.setSetupDayNightView(2, true);
        context.setSetupOrientation(2, true);
        context.setSetupMapType(context.isBasic() ? 1 : 2, true);
        context.setSetupAutoZoom(1, true);
        context.setSetupAdditionalInfos(context.isBasic() ? 3 : 0, true);
        context.setSetupTMCSymbols(true, true);
        context.setSetup3DLandmarks(false, true);
        context.setSetup3DBuildings(true, true);
        context.setSetupTopBusiness(true, true);
        context.setSetupTopPrivate(true, true);
        PoiTypeVisibility[] poiTypeVisibilityArray = context.getPoiVisible();
        if (poiTypeVisibilityArray != null) {
            for (int i = 0; i < poiTypeVisibilityArray.length; ++i) {
                poiTypeVisibilityArray[i].visible = true;
            }
        }
        context.setSetupPoiVisible(poiTypeVisibilityArray, true);
    }

    public void setSDSDialogActive(boolean bl) {
        this.mLogChannel.log(10000000, 263416, bl);
        Map.GetInstance().getActiveContext().setSDSDialogActive(bl);
    }

    public void enterEnterPositionInMap() {
        this.mLogChannel.log(10000000, 263417);
        Map.GetInstance().switchToContext(15);
    }

    public void updateTmcMessage(TmcMessageExt tmcMessageExt) {
        this.mLogChannel.log(10000000, 263418);
        Map.GetInstance().getActiveContext().updateTmcMessage(tmcMessageExt);
    }

    public void freezeMap(boolean bl) {
        this.mLogChannel.log(10000000, 263419, bl);
        short s = Map.GetInstance().getActiveContext().getCurrentViewIndex();
        MVRequest.GetInstance().viewFreeze(s, bl);
    }

    public void setLanguage(String string) {
        this.mLogChannel.log(10000000, "MapInterface: setLanguage(%1)", (Object)string);
        RouteInfo.GetInstance().setLanguage(string);
    }

    public boolean is3DMapActive() {
        this.mLogChannel.log(10000000, 263421);
        int n = Map.GetInstance().getActiveContext().getCurrentViewType();
        if (n == 2 || n == 1) {
            return true;
        }
        return false;
    }

    public boolean isOverviewMapActive() {
        this.mLogChannel.log(10000000, "MapInterface: isOverviewMapActive()");
        int n = Map.GetInstance().getActiveContextIndex();
        if (n == 11) {
            return true;
        }
        return false;
    }

    public void switchToMap() {
        this.mLogChannel.log(10000000, 263422);
        Map.GetInstance().getActiveContext().switchToMap();
    }

    public void updateDistanceToNextManeuver(int n) {
        this.mLogChannel.log(100000000, 263423, (long)n);
        Map.GetInstance().getActiveContext().updateDistanceToNextManeuver(n);
    }

    public String getStartupState() {
        return Map.GetInstance().getActiveContext().getStartupState();
    }

    public void setMapFreeze(boolean bl) {
        this.mapFreeze = bl;
    }

    public boolean isMapFrozen() {
        return this.mapFreeze;
    }
}

