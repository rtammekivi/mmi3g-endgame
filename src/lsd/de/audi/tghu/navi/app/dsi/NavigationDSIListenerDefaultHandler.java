/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.dsi;

import de.audi.atip.interapp.icon.RenderingInfoProvider;
import de.audi.atip.sysapp.SysApp;
import de.audi.atip.timer.Timer;
import de.audi.tghu.navi.app.HMIListenerManager;
import de.audi.tghu.navi.app.NavInfoListener;
import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.OperationManager;
import de.audi.tghu.navi.app.RouteManager;
import de.audi.tghu.navi.app.StreetListListener;
import de.audi.tghu.navi.app.TMCGateway;
import de.audi.tghu.navi.app.audio.AudioStateMachine;
import de.audi.tghu.navi.app.command.CommandList;
import de.audi.tghu.navi.app.command.DSIResponseContainer;
import de.audi.tghu.navi.app.command.RGStartGuidanceRoute;
import de.audi.tghu.navi.app.command.RGStopGuidanceCommand;
import de.audi.tghu.navi.app.command.ReenterNDFCommand;
import de.audi.tghu.navi.app.command.RmMakeRoutePersistentCommand;
import de.audi.tghu.navi.app.command.SetLDCommand;
import de.audi.tghu.navi.app.db.DatabaseUpdateManager;
import de.audi.tghu.navi.app.dsi.NavigationDSIListenerHandler;
import de.audi.tghu.navi.app.guidance.ClusterService;
import de.audi.tghu.navi.app.guidance.DetourHandler;
import de.audi.tghu.navi.app.guidance.TravelGuide;
import de.audi.tghu.navi.app.li.AddressInputManager;
import de.audi.tghu.navi.app.map.MapInterface;
import de.audi.tghu.navi.app.poi.POIDistanceCalculator;
import de.audi.tghu.navi.app.util.RouteUtil;
import de.audi.tghu.navi.app.util.Util;
import org.dsi.ifc.navigation.CPNavVersionInfo;
import org.dsi.ifc.navigation.CalculatedRouteListElement;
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

public class NavigationDSIListenerDefaultHandler
implements NavigationDSIListenerHandler {
    private static final long TIME_DIFF = Long.parseLong(System.getProperty("TIMEDIFFNAVI", "500"));
    private static long timeDest = 0L;
    private static long timeMan = 0L;
    private static final boolean etcSensorDataReplayEnabled = Boolean.getBoolean("ETC_SENSOR_DATA_REPLAY");

    public NavigationDSIListenerDefaultHandler() {
        SysApp.getInstance().getModelBank().settingsVersionNaviDBVersionLabel.setText("");
    }

    public void asyncException(int n, String string, int n2) {
        Navigation.getDSILogChannel().log(10000, 262902, (Object)string, (long)n, (long)n2);
    }

    public void updateDistanceToNextManeuver(DistanceToNextManeuver distanceToNextManeuver) {
        Navigation.getDSILogChannel().log(10000000, 262903);
        DSIResponseContainer.getInstance().setDistanceToNextManeuver(distanceToNextManeuver);
        if (System.currentTimeMillis() - timeMan > TIME_DIFF) {
            timeMan = System.currentTimeMillis();
            ClusterService.getInstance().refreshDistanceToNextManeuver();
            MapInterface.GetInstance().updateDistanceToNextManeuver(distanceToNextManeuver.distance);
        }
    }

    public void dmLastDestinationsGetResult(long l, Location location) {
        Navigation.getDSILogChannel().log(10000, 262904);
    }

    public void dmRecentRoutesGetResult(long l, Route route) {
        Navigation.getDSILogChannel().log(10000, 262905);
    }

    public void dmResult(long l, long l2) {
        Navigation.getDSILogChannel().log(10000000, 262906);
    }

    public void liCurrentState(boolean bl, Location location, boolean bl2, boolean bl3, boolean bl4, int[] nArray, long l) {
        Navigation.getDSILogChannel().log(10000, 262907);
    }

    public void liGetLocationDescriptionTransformResult(Location location) {
        Navigation.getDSILogChannel().log(10000000, 262908);
    }

    public void liGetStateResult(LISpellerData lISpellerData) {
        Navigation.getDSILogChannel().log(10000, 262909);
    }

    public void liResult(long l) {
        Navigation.getDSILogChannel().log(10000000, 262910);
    }

    public void liValueList(LIValuelist lIValuelist, long l) {
        Navigation.getDSILogChannel().log(10000, 262911);
    }

    public void lispUpdateSpellerResult(String string, int n, boolean bl, boolean bl2, String string2, int n2, int n3, boolean bl3, boolean bl4, long l) {
        Navigation.getDSILogChannel().log(10000, 262912);
    }

    public void poiGetDetailsResult(Location location) {
        Navigation.getDSILogChannel().log(10000000, 262913);
    }

    public void poiValueList(LIValuelist lIValuelist, long l) {
        Navigation.getDSILogChannel().log(10000000, 262914);
    }

    public void updateRgRouteCalculationState(int n) {
        Navigation.getDSILogChannel().log(10000000, 262915, (long)n);
        Navigation.getInstance().getSdsHandler().updateRgRouteCalculationState(n);
        MapInterface.GetInstance().updateRgRouteCalculationState(n);
    }

    public void rmMakeRoutePersistentResult(long l) {
        Navigation.getDSILogChannel().log(10000, 262916);
    }

    public void rmRouteAddResult(int n, long l) {
        Navigation.getDSILogChannel().log(10000, 262917);
    }

    public void rmRouteDeleteAllResult(int n) {
        Navigation.getDSILogChannel().log(10000, 262918);
    }

    public void rmRouteDeleteResult(int n) {
        Navigation.getDSILogChannel().log(10000, 262919);
    }

    public void rmRouteGetResult(int n, Route route) {
        Navigation.getDSILogChannel().log(10000, 262920);
    }

    public void rmRouteRenameResult(int n) {
        Navigation.getDSILogChannel().log(10000, 262921);
    }

    public void sdsDestinationGetResult(int n, int n2, String string, String string2) {
        Navigation.getDSILogChannel().log(10000, 262922);
    }

    public void sdsNaviDestinationDataTypeGetResult(int n) {
        Navigation.getDSILogChannel().log(10000000, 262923);
        Navigation.getInstance().getSdsHandler().sdsDestinationDataTypeGetResult(n);
        Navigation.getDSILogChannel().log(10000000, 262924);
    }

    public void sdsFileFromDBIDGetResult(String string, int n) {
        Navigation.getDSILogChannel().log(10000000, 262925);
        Navigation.getInstance().getSdsHandler().sdsFileFromDBIDGetResult(string, n);
        Navigation.getDSILogChannel().log(10000000, 262926);
    }

    public void sdsFileInfoResult(String[] stringArray, String[] stringArray2, int n) {
        Navigation.getDSILogChannel().log(10000000, 262927);
        Navigation.getInstance().getSdsHandler().sdsFileInfoResult(stringArray, stringArray2, n);
        Navigation.getDSILogChannel().log(10000000, 262928);
    }

    public void sdsFileStatusResult(String string, int n, int n2, int n3) {
        Navigation.getDSILogChannel().log(10000000, 262929);
        Navigation.getInstance().getSdsHandler().sdsFileStatusWaitResult(string, n, n2, n3);
        Navigation.getDSILogChannel().log(10000000, 262930);
    }

    public void sdsSetDestinationResult(String string, int n, int n2) {
        Navigation.getDSILogChannel().log(10000000, 262931);
        Navigation.getInstance().getSdsHandler().sdsSetDestinationResult(string, n, n2);
        Navigation.getDSILogChannel().log(10000000, 262932);
    }

    public void sdsPoiShortcutSetResult(int n, int n2) {
        Navigation.getDSILogChannel().log(10000000, 262933);
        Navigation.getInstance().getSdsHandler().sdsPOIShortcutSetResult(n, n2);
        Navigation.getDSILogChannel().log(10000000, 262933);
    }

    public void sdsSetPoiAttributeResult(int n) {
        Navigation.getDSILogChannel().log(10000000, 262934);
    }

    public void sdsSetPoiModeResult() {
        Navigation.getDSILogChannel().log(10000000, 262935);
        Navigation.getInstance().getSdsHandler().sdsPOIModeSetResult();
        Navigation.getDSILogChannel().log(10000000, 262935);
    }

    public void sdsScriptFileGetResult(int n, String string) {
        Navigation.getDSILogChannel().log(10000, 262936);
    }

    public void soSatellites(long l, long l2) {
        Navigation.getDSILogChannel().log(10000000, 262937);
        DSIResponseContainer.getInstance().setSoSatellites((int)l2);
        NavInfoListener.getInstance().refreshSatellites();
        Navigation.getDSILogChannel().log(10000000, 262938);
    }

    public void trDeleteAllTracesResult(int n, int n2) {
        Navigation.getDSILogChannel().log(10000, 262939);
    }

    public void trDeleteTraceResult(int n, int n2) {
        Navigation.getDSILogChannel().log(10000, 262940);
    }

    public void trRenameTraceResult(int n, int n2) {
        Navigation.getDSILogChannel().log(10000, 262941);
    }

    public void trRestartGuidanceAfterRebootResult(int n) {
        Navigation.getDSILogChannel().log(10000, 262942);
    }

    public void trStartTraceRecordingResult(int n, long l, int n2) {
        Navigation.getDSILogChannel().log(10000, 262943);
    }

    public void trStopTraceRecordingResult(int n, long l, int n2) {
        Navigation.getDSILogChannel().log(10000, 262944);
    }

    public void trStoreTraceResult(int n, long l, int n2) {
        Navigation.getDSILogChannel().log(10000, 262945);
    }

    public void rgSetRouteGuidanceModeResult() {
        Navigation.getDSILogChannel().log(10000, 262945);
    }

    public void updateAfaMode(int n) {
        Navigation.getDSILogChannel().log(10000000, 262946);
    }

    public void updateAfaRequestAudio(boolean bl) {
        Navigation.getDSILogChannel().log(10000000, "NavigationDSIListenerDefaultHandler#updateAfaRequestAudio( %1 )", bl);
        DSIResponseContainer.getInstance().setAfaRequestAudio(bl);
        AudioStateMachine.getInstance().updateAfaRequestAudio(bl);
        Navigation.getDSILogChannel().log(10000000, 262948);
    }

    public void updateAfaSpeaking(boolean bl) {
        Navigation.getDSILogChannel().log(10000000, "NavigationDSIListenerDefaultHandler#updateAfaSpeaking( %1 )", bl);
        DSIResponseContainer.getInstance().setAfaSpeaking(bl);
    }

    public void updateDiskDatabaseAccess(boolean bl) {
        Navigation.getDSILogChannel().log(10000000, 262951);
    }

    public void updateDmLastDestinationsList(LDListElement[] lDListElementArray) {
        Navigation.getDSILogChannel().log(10000000, 262952);
        DSIResponseContainer.getInstance().setDmLastDestinations(lDListElementArray);
        HMIListenerManager.getInstance().getStoredListener().updateDmLastDestinationsList(lDListElementArray);
        Navigation.getDSILogChannel().log(10000000, 262953);
    }

    public void updateDmRecentRoutesList(RRListElement[] rRListElementArray) {
        Navigation.getDSILogChannel().log(10000000, 262954);
    }

    public void updateEtcDemoModeState(boolean bl) {
        Navigation.getDSILogChannel().log(10000000, 262955);
        DSIResponseContainer.getInstance().setEtcDemoMode(bl);
        HMIListenerManager.getInstance().getSetupListener().updateEtcDemoModeState(bl);
        Navigation.getDSILogChannel().log(10000000, 262956);
    }

    public void updateAvailableLanguages(String[] stringArray) {
        Navigation.getDSILogChannel().log(10000000, "NavigationDSIListenerDefaultHandler#updateAvailableLanguages( %1 )", (Object)stringArray);
        DSIResponseContainer.getInstance().setAvailableLanguages(stringArray);
    }

    public void updateLanguage(String string) {
        Navigation.getDSILogChannel().log(10000000, 262959, (Object)string);
        DSIResponseContainer.getInstance().setLanguage(string);
    }

    public void updateEtcLanguage_LoadProgress(long l) {
        Navigation.getDSILogChannel().log(10000000, 262960, l);
    }

    public void updateEtcLanguage_LoadStatus(int n) {
        Navigation.getDSILogChannel().log(10000000, 262961, (long)n);
    }

    public void updateEtcMetricSystem(int n) {
        int n2;
        Navigation.getDSILogChannel().log(10000000, 262962, (long)n);
        DSIResponseContainer.getInstance().setEtcMetricSystem(n);
        switch (n) {
            case 2: {
                n2 = 0;
                break;
            }
            case 3: 
            case 4: {
                n2 = 1;
                break;
            }
            default: {
                n2 = 0;
            }
        }
        Navigation.getModelBank().navMetricsSystemChoice.setValue(n2);
    }

    public void updateEtcSensorDataReplayRoute(Route route) {
        Navigation.getDSILogChannel().log(10000000, 262963, (Object)RouteUtil.formatRouteShort(route));
        if (!etcSensorDataReplayEnabled) {
            Navigation.getLogChannel().log(10000000, 262964);
            return;
        }
        if (RouteManager.getInstance().getCurrentRouteType() != 0) {
            Navigation.getLogChannel().log(10000000, 262965, (Object)RouteManager.getInstance().getCurrentRouteTypeString());
            return;
        }
        if (!OperationManager.getInstance().isFullyOperable()) {
            Navigation.getLogChannel().log(10000000, 262966);
            return;
        }
        if (RouteUtil.getRouteLength(route) <= 0) {
            Navigation.getLogChannel().log(10000000, 262967);
            return;
        }
        CommandList commandList = new CommandList(1);
        commandList.add(new RGStopGuidanceCommand());
        commandList.add(AddressInputManager.getInstance().abortAddressInput(false));
        commandList.add(new RmMakeRoutePersistentCommand(route));
        commandList.add(new ReenterNDFCommand());
        commandList.add(new SetLDCommand());
        commandList.execute("NavigationDSIListenerDefaultHandler#updateEtcSensorDataReplayRoute");
    }

    public void updateEtcSensorDataReplayGuidance(boolean bl) {
        Navigation.getDSILogChannel().log(10000000, 262968, bl);
        if (!etcSensorDataReplayEnabled) {
            Navigation.getLogChannel().log(10000000, 262969);
            return;
        }
        CommandList commandList = new CommandList(1);
        if (bl) {
            commandList.add(new RGStartGuidanceRoute(0, false));
        } else {
            commandList.add(new RGStopGuidanceCommand());
        }
        commandList.execute("NavigationDSIListenerDefaultHandler#updateEtcSensorDataReplayGuidance");
    }

    public void updateEtcVersionInfo(CPNavVersionInfo cPNavVersionInfo) {
        Navigation.getDSILogChannel().log(10000000, 262970, (Object)cPNavVersionInfo);
        if (cPNavVersionInfo != null) {
            SysApp.getInstance().getModelBank().settingsVersionNaviDBVersionLabel.setText(cPNavVersionInfo.getNavVersion());
        }
    }

    public void updateEtcConfigBase(String string) {
        Navigation.getLogChannel().log(10000000, 262971, (Object)string);
        DSIResponseContainer.getInstance().setEtcConfigBase(string);
        Navigation.getModelBank().navMediumChoice.setValue(Util.mountPathToMediumID(string));
    }

    public void updateLispIsSpellerActive(boolean bl) {
        Navigation.getDSILogChannel().log(10000000, 262972);
        DSIResponseContainer.getInstance().setLiIsSpellerActive(bl);
        Navigation.getDSILogChannel().log(10000000, 262973);
    }

    public void updateLiIsStreetNameInCityAvailable(boolean bl) {
        Navigation.getDSILogChannel().log(10000000, 262974);
        DSIResponseContainer.getInstance().setLiIsStreetNameInCityAvailable(bl);
        Navigation.getDSILogChannel().log(10000000, 262975);
    }

    public void rgNotPossible() {
        Navigation.getDSILogChannel().log(10000000, 262976);
        TravelGuide.getInstance().setCurrentTrip(null);
        HMIListenerManager.getInstance().getGuidanceListener().setCalculationError();
    }

    public void updateRgActive(boolean bl) {
        Navigation.getDSILogChannel().log(10000000, 262977, bl);
        if (!bl) {
            Navigation.getModelBank().navOffrBTTracingChoice.setValue(0);
        }
        boolean bl2 = bl != DSIResponseContainer.getInstance().isRgActive();
        DSIResponseContainer.getInstance().setRgActive(bl);
        HMIListenerManager.getInstance().getGuidanceListener().updateRouteGuidanceState();
        if (bl2) {
            ClusterService.getInstance().updateRouteGuidanceState(bl);
        }
        Navigation.getModelBank().navOffrWPRouteGuidanceStateChoice.setValue(bl ? 1 : 0);
        MapInterface.GetInstance().updateRgActive(bl);
        TMCGateway.getInstance().updateRgActive(bl);
        DetourHandler.getInstance().updateRgActive(bl);
        TravelGuide.getInstance().updateRgActive(bl);
        Navigation.getInstance().getSdsHandler().updateSdsGuidanceSet(bl);
    }

    public void updateRgAirDistanceToNextDestination(long l) {
        Navigation.getDSILogChannel().log(10000000, 262978);
        DSIResponseContainer.getInstance().setRgAirDistanceToNextDestination(l);
        HMIListenerManager.getInstance().getGuidanceListener().refreshRGAirDistanceToNextDestination();
        Navigation.getDSILogChannel().log(10000000, 262979);
    }

    public void updateRgBlockActive(boolean bl) {
        Navigation.getDSILogChannel().log(10000000, 262980, bl);
        DetourHandler.getInstance().updateRgBlockActive(bl);
    }

    public void updateRgCalculatedRoutes(CalculatedRouteListElement[] calculatedRouteListElementArray) {
        int n = calculatedRouteListElementArray == null ? 0 : calculatedRouteListElementArray.length;
        Navigation.getDSILogChannel().log(10000000, 262981, (long)n);
        DSIResponseContainer.getInstance().setCalculatedRoutes(calculatedRouteListElementArray);
        MapInterface.GetInstance().updateRgCalculatedRoutes(calculatedRouteListElementArray);
    }

    public void updateCurrentSegmentIdList(SegmentID[] segmentIDArray) {
        int n = segmentIDArray == null ? 0 : segmentIDArray.length;
        Navigation.getLogChannel().log(10000000, "NavigationDSIListenerDefaultHandler#updateCurrentSegmentIdList() - length: %1", (long)n);
        MapInterface.GetInstance().updateCurrentSegmentIdList(segmentIDArray);
    }

    public void updateRgCurrentRoute(Route route) {
        Navigation.getDSILogChannel().log(10000000, 262982, (Object)RouteUtil.formatRouteShort(route));
        int n2 = RouteUtil.getRouteLength(route);
        if (n2 == 0) {
            Navigation.getLogChannel().log(100000, "NavigationDSIListenerDefaultHandler#updateRgCurrentRoute() - invalid rgCurrentRoute!");
            return;
        }
        Route route2 = RouteManager.getInstance().getRoute(0);
        int n3 = RouteUtil.getRouteLength(route2);
        if (n2 != n3) {
            Navigation.getLogChannel().log(100000, "NavigationDSIListenerDefaultHandler#updateRgCurrentRoute() - length mismatch! rgCurrentRoute: %1, onRoadRouteLength: %2", (Object)RouteUtil.formatRouteShort(route), (Object)RouteUtil.formatRouteShort(route2));
            return;
        }
        int n4 = (int)route.getIndexOfCurrentDestination();
        int n = (int)route2.getIndexOfCurrentDestination();
        if (n4 != n) {
            boolean bl = n4 >= n2;
            TravelGuide.getInstance().setAllDestinationsReached(bl);
            if (bl) {
                Navigation.getLogChannel().log(1000000, 262984);
            } else {
                Navigation.getLogChannel().log(1000000, "NavigationDSIListenerDefaultHandler#updateRgCurrentRoute() - persisting latest indexOfCurrentDestination: %1!", (long)n4);
                CommandList commandList = new CommandList(1);
                commandList.add(new RmMakeRoutePersistentCommand(route, 0));
                commandList.execute("NavigationDSIListenerDefaultHandler#updateRgCurrentRoute()");
            }
        } else {
            Navigation.getLogChannel().log(100000, "NavigationDSIListenerDefaultHandler#updateRgCurrentRoute() - indexOfCurrentDestination ( %1 ) has not been updated!", (long)n4);
            return;
        }
    }

    public void updateRgCurrentRouteOptions(RouteOptions routeOptions) {
        Navigation.getDSILogChannel().log(10000000, 262985);
    }

    public void updateRgCurrentStreet(String string) {
        Navigation.getDSILogChannel().log(10000000, 262986, (Object)string);
        TravelGuide.getInstance().updateRgCurrentStreet(string);
    }

    public void updateRgDestinationInfo(NavRouteListData[] navRouteListDataArray) {
        Navigation.getDSILogChannel().log(10000000, 262987);
        DSIResponseContainer.getInstance().setRgDestinationInfo(navRouteListDataArray);
        NavInfoListener.getInstance().refreshRouteData();
    }

    public void updateRgDetailedStreetList(NavRouteListData[] navRouteListDataArray) {
        Navigation.getDSILogChannel().log(10000000, 262988);
        DSIResponseContainer.getInstance().setRgDetailedStreetList(navRouteListDataArray);
        StreetListListener.getInstance().refreshStreetList();
    }

    public void updateRgStreetList(NavRouteListData[] navRouteListDataArray) {
        Navigation.getDSILogChannel().log(10000000, 262989);
        DSIResponseContainer.getInstance().setRgStreetList(navRouteListDataArray);
        StreetListListener.getInstance().refreshStreetList();
    }

    public void updateRgDirectionToNextDestination(short s) {
        Navigation.getDSILogChannel().log(10000000, 262990);
    }

    public void updateRgDistanceToNextDestination(long l) {
        Navigation.getDSILogChannel().log(10000000, 262991);
        if (l == 0xFFFFFFFFL) {
            l = 0L;
        }
        DSIResponseContainer.getInstance().setRgDistanceToNextDestination(l);
        TMCGateway.getInstance().updateDistanceToDestination(l);
        if (System.currentTimeMillis() - timeDest > TIME_DIFF) {
            timeDest = System.currentTimeMillis();
            NavInfoListener.getInstance().refreshRouteData();
        }
        Navigation.getDSILogChannel().log(10000000, 262992);
    }

    public void updateRgLaneRecommendation(NavLaneData[] navLaneDataArray) {
        Navigation.getDSILogChannel().log(10000000, 262993);
    }

    public void updateRgNextManeuver(ManeuverElement[] maneuverElementArray) {
        Navigation.getDSILogChannel().log(10000000, 262994);
        if (maneuverElementArray == null || maneuverElementArray.length == 0) {
            TravelGuide.getInstance().setOffroad(false);
            return;
        }
        boolean bl = maneuverElementArray[0].getElement() == 6;
        TravelGuide.getInstance().setOffroad(bl);
        Navigation.getDSILogChannel().log(10000000, 262995);
    }

    public void updateRgPoiInfo(NavPoiInfo[] navPoiInfoArray) {
        Navigation.getDSILogChannel().log(10000000, 262996);
        MapInterface.GetInstance().updateRgPoiInfo(navPoiInfoArray);
    }

    public void updateRgRouteCostChangeInformation(RgRouteCostChangeInformation rgRouteCostChangeInformation) {
        Navigation.getDSILogChannel().log(10000000, 262997);
        MapInterface.GetInstance().updateRgRouteCostChangeInformation(rgRouteCostChangeInformation);
        TMCGateway.getInstance().updateRcci();
        Navigation.getDSILogChannel().log(10000000, 262998);
    }

    public void updateRgStopped(boolean bl) {
        Navigation.getDSILogChannel().log(10000000, 262999, bl);
        DSIResponseContainer.getInstance().setRgStopped(bl);
        Navigation.getInstance().getSdsHandler().updateSdsGuidanceSet(bl);
    }

    public void updateRgTimeAfaToDestination(long l) {
        Navigation.getDSILogChannel().log(10000000, 263000, l);
        DSIResponseContainer.getInstance().setRgTimeAfaToDestination(l);
        TMCGateway.getInstance().refreshTimeToNextAnnouncement();
    }

    public void updateRgTimeToNextDestination(long l) {
        Navigation.getDSILogChannel().log(10000000, 263001, l);
        DSIResponseContainer.getInstance().setRgTimeToNextDestination(l);
        NavInfoListener.getInstance().refreshETA();
    }

    public void updateRgTurnList(TurnListElement[] turnListElementArray) {
        Navigation.getDSILogChannel().log(10000000, 263002);
        MapInterface.GetInstance().updateRgTurnList(turnListElementArray);
    }

    public void updateRgTurnToStreet(String string) {
        Navigation.getDSILogChannel().log(10000000, 263003, (Object)string);
        ClusterService.getInstance().updateTurnToStreet(string);
    }

    public void updateRgUnfulfilledRouteOptions(RouteOptions routeOptions) {
        Navigation.getDSILogChannel().log(10000000, 263004);
    }

    public void updateRmPersistentRoute(Route route) {
        Navigation.getDSILogChannel().log(10000000, 263005, (Object)RouteUtil.formatRouteShort(route));
        if (route.getIndexOfCurrentDestination() < 0L || route.getIndexOfCurrentDestination() >= (long)route.getRoutelist().length) {
            route.indexOfCurrentDestination = 0L;
        }
        DSIResponseContainer.getInstance().setRmPersistentRoute(route);
    }

    public void updateRmRouteList(NavRmRouteListArrayData[] navRmRouteListArrayDataArray) {
        Navigation.getDSILogChannel().log(10000000, 263006);
        for (int i = 0; i < navRmRouteListArrayDataArray.length; ++i) {
            if (navRmRouteListArrayDataArray[i].getRmId() == 0) {
                HMIListenerManager.getInstance().getOffroadWPListener().updateRmRouteList(navRmRouteListArrayDataArray[i].getRouteList());
                continue;
            }
            if (navRmRouteListArrayDataArray[i].getRmId() == 1) {
                DSIResponseContainer.getInstance().setRmRoutesTourplan(navRmRouteListArrayDataArray[i].getRouteList());
                HMIListenerManager.getInstance().getStoredListener().updateRmRoutesTourplan(navRmRouteListArrayDataArray[i].getRouteList());
            }
        }
        Navigation.getDSILogChannel().log(10000000, 263007);
    }

    public void updateRgiString(short[] sArray) {
        Navigation.getDSILogChannel().log(10000000, 263008);
        DSIResponseContainer.getInstance().setRGIString(sArray);
        ClusterService.getInstance().updateRGIString(sArray);
    }

    public void updateRrdActive(boolean bl) {
        Navigation.getDSILogChannel().log(10000000, 263009);
        DSIResponseContainer.getInstance().setRRDActive(bl);
        Navigation.getDSILogChannel().log(10000000, 263010);
    }

    public void updateRrdCalculationInfo(int[] nArray) {
        Navigation.getDSILogChannel().log(10000000, 263011);
        POIDistanceCalculator.getInstance().updateRRDCalculationInfo(nArray);
        Navigation.getDSILogChannel().log(10000000, 263012);
    }

    public void updateSdsCallStatus(int n) {
        Navigation.getDSILogChannel().log(10000000, 263013);
        Navigation.getInstance().getSdsHandler().updateSdsCallStatus(n);
        Navigation.getDSILogChannel().log(10000000, 263014);
    }

    public void updateSoHeight(int n) {
        Navigation.getDSILogChannel().log(10000000, 263015);
        DSIResponseContainer.getInstance().setSoHeight(n);
        NavInfoListener.getInstance().refreshHeight();
        MapInterface.GetInstance().setHeight(n);
        Navigation.getDSILogChannel().log(10000000, 263016);
    }

    public void updateSoPosPosition(PosPosition posPosition) {
        Navigation.getDSILogChannel().log(10000000, 263017);
        DSIResponseContainer.getInstance().setSoPosPosition(posPosition);
        OperationManager.getInstance().updateOperationState();
        NavInfoListener.getInstance().refreshPosPosition();
        MapInterface.GetInstance().setCarPosition(posPosition);
        Navigation.getDSILogChannel().log(10000000, 263018);
    }

    public void updateSoPosPositionDescription(Location location) {
        Navigation.getDSILogChannel().log(10000000, 263019);
        DSIResponseContainer.getInstance().setSoPosPositionDescription(location);
        NavInfoListener.getInstance().refreshPositionDescription();
        Navigation.getDSILogChannel().log(10000000, 263020);
    }

    public void updateSoPosPositionCountryAbbreviation(String string) {
        Navigation.getDSILogChannel().log(10000000, 263021);
        DSIResponseContainer.getInstance().setSoPosPositionCountryAbbreviation(string);
        NavInfoListener.getInstance().refreshPositionDescription();
        Navigation.getDSILogChannel().log(10000000, 263022);
    }

    public void updateTrMemoryUtilization(NavTraceMemoryUtilization navTraceMemoryUtilization) {
        Navigation.getDSILogChannel().log(10000000, 263023);
        HMIListenerManager.getInstance().getOffroadBTListener().updateTrMemoryUtilization(navTraceMemoryUtilization);
        Navigation.getDSILogChannel().log(10000000, 263024);
    }

    public void updateTrOperatingMode(int n) {
        Navigation.getDSILogChannel().log(10000000, 263025);
        HMIListenerManager.getInstance().getOffroadBTListener().updateTrOperatingMode(n);
        Navigation.getDSILogChannel().log(10000000, 263026);
    }

    public void updateTrTraceList(NavTraceListData[] navTraceListDataArray) {
        Navigation.getDSILogChannel().log(10000000, 263027);
        HMIListenerManager.getInstance().getOffroadBTListener().updateTrTraceList(navTraceListDataArray);
        Navigation.getDSILogChannel().log(10000000, 263028);
    }

    public void liTryBestMatchResult(short s, TryBestMatchResultData tryBestMatchResultData) {
        Navigation.getDSILogChannel().log(10000, 263029);
    }

    public void updateNavstateOfOperation(int n) {
        Navigation.getLogChannel().log(10000000, 263030, (long)n);
        DSIResponseContainer.getInstance().setNavstateOfOperation(n);
        OperationManager.getInstance().updateOperationState();
    }

    public void updateNavMedia(String[] stringArray) {
        Navigation.getLogChannel().log(10000000, "NavigationDSIListenerDefaultHandler#updateNavMedia( %1 )", (Object)stringArray);
        DSIResponseContainer.getInstance().setNavMedia(stringArray);
        DatabaseUpdateManager.getInstance().checkDatabaseNodes();
    }

    public void updateRenderingInfoProvider(RenderingInfoProvider renderingInfoProvider) {
        Navigation.getLogChannel().log(10000000, 263031, (Object)renderingInfoProvider);
        Navigation.getInstance().setRenderingInfoProvider(renderingInfoProvider);
    }

    public void updateMapReady(boolean bl) {
        Navigation.getLogChannel().log(10000000, 263032, bl);
        OperationManager.getInstance().setMapInitialized(bl);
    }

    public void refreshMapFreeze() {
    }

    public void updateClockAdjusted(boolean bl) {
    }

    public void cancelTimer(Timer timer) {
    }

    public void fireTimer(Timer timer) {
    }
}

