/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.redengineering.app.ie.handler;

import de.audi.atip.log.LogChannel;
import de.audi.tghu.redengineering.app.ie.IEClient;
import de.audi.tghu.redengineering.app.ie.handler.AbstractClient;
import de.audi.tghu.redengineering.app.ie.tasks.IETask;
import org.dsi.ifc.global.DSIGlobal;
import org.dsi.ifc.navigation.CPNavVersionInfo;
import org.dsi.ifc.navigation.CalculatedRouteListElement;
import org.dsi.ifc.navigation.DSINavigation;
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

public class NaviHandler
extends AbstractClient
implements DSINavigationListener {
    private DSINavigation dsiNavigation;

    public NaviHandler(LogChannel logChannel) {
        super(logChannel, IEClient.IE_FILE_NAVI_HB);
    }

    public String toString() {
        return "NaviHandler";
    }

    public int getID() {
        return 2;
    }

    public void registerDSI(DSIGlobal dSIGlobal) {
        this.dsiNavigation = (DSINavigation)dSIGlobal;
    }

    public void unregisterDSI() {
        this.dsiNavigation = null;
    }

    public void startExport(IETask iETask) {
        this.lc.log(10000000, 1114204, (Object)this.file, 0L);
        this.setTask(iETask);
        try {
            this.dsiNavigation.createExportFile(this.file, 0);
            this.setDSIState(1);
        }
        catch (NullPointerException nullPointerException) {
            this.lc.log(10000, 1114205);
            iETask.updateClientResult(this, "<failed>", false);
        }
        catch (Exception exception) {
            this.lc.log(10000, 1114206, (Object)this.file, (Throwable)exception);
            iETask.updateClientResult(this, "<failed>", false);
        }
    }

    public void startImport(IETask iETask) {
        this.lc.log(10000000, 1114207, (Object)this.file, 0L);
        this.setTask(iETask);
        try {
            this.dsiNavigation.importFile(this.file, 0);
            this.setDSIState(1);
        }
        catch (NullPointerException nullPointerException) {
            this.lc.log(10000, 0x110060);
            iETask.updateClientResult(this, "<failed>", false);
        }
        catch (Exception exception) {
            this.lc.log(10000, 0x110061, (Object)this.file, (Throwable)exception);
            iETask.updateClientResult(this, "<failed>", false);
        }
    }

    public void updateCreateExportFile(int n, boolean bl) {
        this.lc.log(10000000, 1114210, bl, (long)n);
        this.setDSIState(0);
        try {
            this.getTask().updateClientResult(this, this.file, bl);
        }
        catch (NullPointerException nullPointerException) {
            this.lc.log(10000, 1114211);
        }
    }

    public void updateImportFile(int n, boolean bl) {
        this.lc.log(10000000, 1114212, bl, (long)n);
        this.setDSIState(0);
        try {
            this.getTask().updateClientResult(this, this.file, bl);
        }
        catch (NullPointerException nullPointerException) {
            this.lc.log(10000, 1114213);
        }
    }

    public void dmLastDestinationsGetResult(long l, Location location) {
    }

    public void rgNotPossible() {
    }

    public void dmRecentRoutesGetResult(long l, Route route) {
    }

    public void dmResult(long l, long l2) {
    }

    public void sdsScriptFileGetResult(int n) {
    }

    public void sdsDestinationGetResult(int n, int n2, String string, String string2) {
    }

    public void etcGetCountryAbbreviationResult(String string, long l) {
    }

    public void liCurrentState(boolean bl, Location location, boolean bl2, boolean bl3, boolean bl4, int[] nArray, long l) {
    }

    public void liGetLocationDescriptionTransformResult(Location location) {
    }

    public void liGetStateResult(LISpellerData lISpellerData) {
    }

    public void liResult(long l) {
    }

    public void liTryBestMatchResult(short s, TryBestMatchResultData tryBestMatchResultData) {
    }

    public void liValueList(LIValuelist lIValuelist, long l) {
    }

    public void lispUpdateSpellerResult(String string, int n, boolean bl, boolean bl2, String string2, int n2, int n3, boolean bl3, boolean bl4, long l) {
    }

    public void poiGetDetailsResult(Location location) {
    }

    public void poiValueList(LIValuelist lIValuelist, long l) {
    }

    public void rgSetRouteGuidanceModeResult() {
    }

    public void rmMakeRoutePersistentResult(long l) {
    }

    public void rmRouteAddResult(int n, long l) {
    }

    public void rmRouteDeleteAllResult(int n) {
    }

    public void rmRouteDeleteResult(int n) {
    }

    public void rmRouteGetResult(int n, Route route) {
    }

    public void rmRouteRenameResult(int n) {
    }

    public void updateCurrentSegmentIdList(SegmentID[] segmentIDArray, int n) {
    }

    public void sdsFileFromDBIDGetResult(String string, int n) {
    }

    public void sdsFileInfoResult(String[] stringArray, String[] stringArray2, int n) {
    }

    public void sdsFileStatusResult(String string, int n, int n2, int n3) {
    }

    public void sdsNaviDestinationDataTypeGetResult(int n) {
    }

    public void sdsPoiShortcutSetResult(int n, int n2) {
    }

    public void sdsSetDestinationResult(String string, int n, int n2) {
    }

    public void sdsSetPoiAttributeResult(int n) {
    }

    public void sdsSetPoiModeResult() {
    }

    public void soSatellites(long l, long l2) {
    }

    public void trDeleteAllTracesResult(int n, int n2) {
    }

    public void trDeleteTraceResult(int n, int n2) {
    }

    public void trRenameTraceResult(int n, int n2) {
    }

    public void trRestartGuidanceAfterRebootResult(int n) {
    }

    public void trStartTraceRecordingResult(int n, long l, int n2) {
    }

    public void trStopTraceRecordingResult(int n, long l, int n2) {
    }

    public void trStoreTraceResult(int n, long l, int n2) {
    }

    public void updateAfaMode(int n, int n2) {
    }

    public void updateAfaRequestAudio(boolean bl, int n) {
    }

    public void updateAfaSpeaking(boolean bl, int n) {
    }

    public void updateDiskDatabaseAccess(boolean bl, int n) {
    }

    public void updateDmLastDestinationsList(LDListElement[] lDListElementArray, int n) {
    }

    public void updateDmRecentRoutesList(RRListElement[] rRListElementArray, int n) {
    }

    public void updateEtcDemoModeState(boolean bl, int n) {
    }

    public void updateEtcLanguage_LoadProgress(long l, int n) {
    }

    public void updateEtcLanguage_LoadStatus(int n, int n2) {
    }

    public void updateEtcMetricSystem(int n, int n2) {
    }

    public void updateEtcSensorDataReplayGuidance(boolean bl, int n) {
    }

    public void updateEtcSensorDataReplayRoute(Route route, int n) {
    }

    public void updateEtcVersionInfo(CPNavVersionInfo cPNavVersionInfo, int n) {
    }

    public void updateLanguage(String string, int n) {
    }

    public void updateLiIsStreetNameFirstAvailable(boolean bl, int n) {
    }

    public void updateLiIsStreetNameInCityAvailable(boolean bl, int n) {
    }

    public void updateLispIsSpellerActive(boolean bl, int n) {
    }

    public void updateNavMedia(String[] stringArray, int n) {
    }

    public void updateNavstateOfOperation(int n, int n2) {
    }

    public void updateRgActive(boolean bl, int n) {
    }

    public void updateRgAirDistanceToNextDestination(long l, int n) {
    }

    public void updateRgBlockActive(boolean bl, int n) {
    }

    public void updateRgCalculatedRoutes(CalculatedRouteListElement[] calculatedRouteListElementArray, int n) {
    }

    public void updateRgCurrentRoute(Route route, int n) {
    }

    public void updateRgCurrentRouteOptions(RouteOptions routeOptions, int n) {
    }

    public void updateRgCurrentStreet(String string, int n) {
    }

    public void updateRgDestinationInfo(NavRouteListData[] navRouteListDataArray, int n) {
    }

    public void updateRgDetailedStreetList(NavRouteListData[] navRouteListDataArray, int n) {
    }

    public void updateRgDirectionToNextDestination(short s, int n) {
    }

    public void updateRgDistanceToNextDestination(long l, int n) {
    }

    public void updateRgLaneRecommendation(NavLaneData[] navLaneDataArray, int n) {
    }

    public void updateRgNextManeuver(ManeuverElement[] maneuverElementArray, int n) {
    }

    public void updateRgPoiInfo(NavPoiInfo[] navPoiInfoArray, int n) {
    }

    public void updateRgRouteCalculationState(int n, int n2) {
    }

    public void updateRgRouteCostChangeInformation(RgRouteCostChangeInformation rgRouteCostChangeInformation, int n) {
    }

    public void updateRgStopped(boolean bl, int n) {
    }

    public void updateRgStreetList(NavRouteListData[] navRouteListDataArray, int n) {
    }

    public void updateRgTimeAfaToDestination(long l, int n) {
    }

    public void updateRgTimeToNextDestination(long l, int n) {
    }

    public void updateRgTurnList(TurnListElement[] turnListElementArray, int n) {
    }

    public void updateRgTurnToStreet(String string, int n) {
    }

    public void updateRgUnfulfilledRouteOptions(RouteOptions routeOptions, int n) {
    }

    public void updateRgiString(short[] sArray, int n) {
    }

    public void updateRmPersistentRoute(Route route, int n) {
    }

    public void updateRmRouteList(NavRmRouteListArrayData[] navRmRouteListArrayDataArray, int n) {
    }

    public void updateRrdActive(boolean bl, int n) {
    }

    public void updateSdsCallStatus(int n, int n2) {
    }

    public void updateSoHeight(int n, int n2) {
    }

    public void updateSoPosPosition(PosPosition posPosition, int n) {
    }

    public void updateSoPosPositionCountryAbbreviation(String string, int n) {
    }

    public void updateSoPosPositionDescription(Location location, int n) {
    }

    public void updateTrMemoryUtilization(NavTraceMemoryUtilization navTraceMemoryUtilization, int n) {
    }

    public void updateTrOperatingMode(int n, int n2) {
    }

    public void updateTrTraceList(NavTraceListData[] navTraceListDataArray, int n) {
    }

    public void updateAvailableLanguages(String[] stringArray, int n) {
    }

    public void updateDistanceToNextManeuver(DistanceToNextManeuver distanceToNextManeuver, int n) {
    }

    public void updateRrdCalculationInfo(int[] nArray, int n) {
    }

    public void languageSpellableCharactersResult(String string) {
    }

    public void updateEtcConfigBase(String string, int n) {
    }

    public void sdsScriptFileGetResult(int n, String string) {
    }
}

