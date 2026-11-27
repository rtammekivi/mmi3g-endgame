/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.navigation;

import org.dsi.ifc.base.DSIListener;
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

public interface DSINavigationListener
extends DSIListener {
    public void updateAfaMode(int var1, int var2);

    public void updateAfaSpeaking(boolean var1, int var2);

    public void updateDiskDatabaseAccess(boolean var1, int var2);

    public void updateEtcDemoModeState(boolean var1, int var2);

    public void updateEtcLanguage_LoadProgress(long var1, int var3);

    public void updateEtcLanguage_LoadStatus(int var1, int var2);

    public void updateEtcMetricSystem(int var1, int var2);

    public void updateDmLastDestinationsList(LDListElement[] var1, int var2);

    public void updateDmRecentRoutesList(RRListElement[] var1, int var2);

    public void updateLispIsSpellerActive(boolean var1, int var2);

    public void updateRgActive(boolean var1, int var2);

    public void updateRgAirDistanceToNextDestination(long var1, int var3);

    public void updateRgCurrentRoute(Route var1, int var2);

    public void updateRgCurrentRouteOptions(RouteOptions var1, int var2);

    public void updateRgCurrentStreet(String var1, int var2);

    public void updateRgDirectionToNextDestination(short var1, int var2);

    public void updateRgDistanceToNextDestination(long var1, int var3);

    public void updateRgLaneRecommendation(NavLaneData[] var1, int var2);

    public void updateRgStopped(boolean var1, int var2);

    public void updateRgTimeToNextDestination(long var1, int var3);

    public void updateRgTurnToStreet(String var1, int var2);

    public void updateRgUnfulfilledRouteOptions(RouteOptions var1, int var2);

    public void updateRgDestinationInfo(NavRouteListData[] var1, int var2);

    public void updateRgStreetList(NavRouteListData[] var1, int var2);

    public void updateRgPoiInfo(NavPoiInfo[] var1, int var2);

    public void updateRgNextManeuver(ManeuverElement[] var1, int var2);

    public void updateRgBlockActive(boolean var1, int var2);

    public void updateSoPosPosition(PosPosition var1, int var2);

    public void updateSoPosPositionDescription(Location var1, int var2);

    public void updateSdsCallStatus(int var1, int var2);

    public void updateRrdActive(boolean var1, int var2);

    public void updateRrdCalculationInfo(int[] var1, int var2);

    public void updateSoHeight(int var1, int var2);

    public void updateEtcVersionInfo(CPNavVersionInfo var1, int var2);

    public void updateRgiString(short[] var1, int var2);

    public void updateAfaRequestAudio(boolean var1, int var2);

    public void updateRgDetailedStreetList(NavRouteListData[] var1, int var2);

    public void updateRmPersistentRoute(Route var1, int var2);

    public void updateRgTimeAfaToDestination(long var1, int var3);

    public void updateEtcSensorDataReplayRoute(Route var1, int var2);

    public void updateEtcSensorDataReplayGuidance(boolean var1, int var2);

    public void updateRgCalculatedRoutes(CalculatedRouteListElement[] var1, int var2);

    public void updateRgRouteCostChangeInformation(RgRouteCostChangeInformation var1, int var2);

    public void updateSoPosPositionCountryAbbreviation(String var1, int var2);

    public void updateTrMemoryUtilization(NavTraceMemoryUtilization var1, int var2);

    public void updateTrOperatingMode(int var1, int var2);

    public void updateTrTraceList(NavTraceListData[] var1, int var2);

    public void updateRmRouteList(NavRmRouteListArrayData[] var1, int var2);

    public void updateRgRouteCalculationState(int var1, int var2);

    public void updateLiIsStreetNameFirstAvailable(boolean var1, int var2);

    public void updateLiIsStreetNameInCityAvailable(boolean var1, int var2);

    public void updateNavstateOfOperation(int var1, int var2);

    public void updateNavMedia(String[] var1, int var2);

    public void updateRgTurnList(TurnListElement[] var1, int var2);

    public void updateAvailableLanguages(String[] var1, int var2);

    public void updateLanguage(String var1, int var2);

    public void updateDistanceToNextManeuver(DistanceToNextManeuver var1, int var2);

    public void updateEtcConfigBase(String var1, int var2);

    public void updateCurrentSegmentIdList(SegmentID[] var1, int var2);

    public void rgSetRouteGuidanceModeResult();

    public void dmLastDestinationsGetResult(long var1, Location var3);

    public void dmRecentRoutesGetResult(long var1, Route var3);

    public void dmResult(long var1, long var3);

    public void liGetStateResult(LISpellerData var1);

    public void liResult(long var1);

    public void lispUpdateSpellerResult(String var1, int var2, boolean var3, boolean var4, String var5, int var6, int var7, boolean var8, boolean var9, long var10);

    public void liCurrentState(boolean var1, Location var2, boolean var3, boolean var4, boolean var5, int[] var6, long var7);

    public void liValueList(LIValuelist var1, long var2);

    public void poiGetDetailsResult(Location var1);

    public void poiValueList(LIValuelist var1, long var2);

    public void sdsFileFromDBIDGetResult(String var1, int var2);

    public void sdsFileInfoResult(String[] var1, String[] var2, int var3);

    public void sdsFileStatusResult(String var1, int var2, int var3, int var4);

    public void sdsSetPoiModeResult();

    public void sdsSetDestinationResult(String var1, int var2, int var3);

    public void sdsSetPoiAttributeResult(int var1);

    public void soSatellites(long var1, long var3);

    public void liGetLocationDescriptionTransformResult(Location var1);

    public void rmMakeRoutePersistentResult(long var1);

    public void liTryBestMatchResult(short var1, TryBestMatchResultData var2);

    public void etcGetCountryAbbreviationResult(String var1, long var2);

    public void sdsPoiShortcutSetResult(int var1, int var2);

    public void trStartTraceRecordingResult(int var1, long var2, int var4);

    public void trStopTraceRecordingResult(int var1, long var2, int var4);

    public void trStoreTraceResult(int var1, long var2, int var4);

    public void trRenameTraceResult(int var1, int var2);

    public void trDeleteTraceResult(int var1, int var2);

    public void trDeleteAllTracesResult(int var1, int var2);

    public void trRestartGuidanceAfterRebootResult(int var1);

    public void rmRouteAddResult(int var1, long var2);

    public void rmRouteDeleteResult(int var1);

    public void rmRouteDeleteAllResult(int var1);

    public void rmRouteGetResult(int var1, Route var2);

    public void rmRouteRenameResult(int var1);

    public void sdsNaviDestinationDataTypeGetResult(int var1);

    public void updateCreateExportFile(int var1, boolean var2);

    public void updateImportFile(int var1, boolean var2);

    public void languageSpellableCharactersResult(String var1);

    public void rgNotPossible();

    public void sdsScriptFileGetResult(int var1, String var2);

    public void sdsDestinationGetResult(int var1, int var2, String var3, String var4);
}

