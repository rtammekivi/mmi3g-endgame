/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.settings.app;

import de.audi.tghu.settings.app.LanguageProcessor;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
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

public class NaviListener
implements DSINavigationListener {
    LanguageProcessor languageProcessor;
    short[] attributes = new short[]{56, 55};

    public void setDSIValue(int n) {
    }

    public NaviListener(LanguageProcessor languageProcessor) {
        this.languageProcessor = languageProcessor;
        this.createNaviListener();
    }

    void createNaviListener() {
        if (this.languageProcessor.dsiNavi != null) {
            try {
                this.languageProcessor.dsiNavi.setNotification(this.attributes, (DSIListener)this);
            }
            catch (DSINonFatalException dSINonFatalException) {
                this.languageProcessor.logMain.log(10000000, 721006);
                dSINonFatalException.printStackTrace();
            }
            catch (DSIFatalException dSIFatalException) {
                this.languageProcessor.logMain.log(10000000, 721007);
                dSIFatalException.printStackTrace();
            }
            this.languageProcessor.logMain.log(10000000, 721008);
        } else {
            this.languageProcessor.logMain.log(10000000, 721009);
        }
    }

    public void asyncException(int n, String string, int n2) {
    }

    public void rgNotPossible() {
    }

    public void updateAfaMode(int n, int n2) {
    }

    public void updateAfaSpeaking(boolean bl, int n) {
    }

    public void updateDiskDatabaseAccess(boolean bl, int n) {
    }

    public void updateEtcDemoModeState(boolean bl, int n) {
    }

    public void sdsScriptFileGetResult(int n) {
    }

    public void updateEtcLanguage_LoadProgress(long l, int n) {
    }

    public void updateEtcLanguage_LoadStatus(int n, int n2) {
    }

    public void updateEtcMetricSystem(int n, int n2) {
    }

    public void updateDmLastDestinationsList(LDListElement[] lDListElementArray, int n) {
    }

    public void updateDmRecentRoutesList(RRListElement[] rRListElementArray, int n) {
    }

    public void updateLispIsSpellerActive(boolean bl, int n) {
    }

    public void updateRgActive(boolean bl, int n) {
    }

    public void updateRgAirDistanceToNextDestination(long l, int n) {
    }

    public void updateRgCurrentRoute(Route route, int n) {
    }

    public void updateRgCurrentRouteOptions(RouteOptions routeOptions, int n) {
    }

    public void updateRgCurrentStreet(String string, int n) {
    }

    public void updateRgDirectionToNextDestination(short s, int n) {
    }

    public void updateRgDistanceToNextDestination(long l, int n) {
    }

    public void updateRgLaneRecommendation(NavLaneData[] navLaneDataArray, int n) {
    }

    public void updateRgStopped(boolean bl, int n) {
    }

    public void updateRgTimeToNextDestination(long l, int n) {
    }

    public void updateRgTurnToStreet(String string, int n) {
    }

    public void updateRgUnfulfilledRouteOptions(RouteOptions routeOptions, int n) {
    }

    public void updateRgDestinationInfo(NavRouteListData[] navRouteListDataArray, int n) {
    }

    public void updateRgStreetList(NavRouteListData[] navRouteListDataArray, int n) {
    }

    public void updateRgPoiInfo(NavPoiInfo[] navPoiInfoArray, int n) {
    }

    public void updateRgNextManeuver(ManeuverElement[] maneuverElementArray, int n) {
    }

    public void liCurrentState(boolean bl, Location location, boolean bl2, boolean bl3, boolean bl4, int[] nArray, long l) {
    }

    public void sdsDestinationGetResult(int n, int n2, String string, String string2) {
    }

    public void updateDistanceToNextManeuver(DistanceToNextManeuver distanceToNextManeuver, int n) {
    }

    public void updateRgTurnList(TurnListElement[] turnListElementArray, int n) {
    }

    public void updateRgBlockActive(boolean bl, int n) {
    }

    public void updateSoPosPosition(PosPosition posPosition, int n) {
    }

    public void updateSoPosPositionDescription(Location location, int n) {
    }

    public void updateSdsCallStatus(int n, int n2) {
    }

    public void updateRrdActive(boolean bl, int n) {
    }

    public void updateRrdCalculationInfo(int[] nArray, int n) {
    }

    public void updateSoHeight(int n, int n2) {
    }

    public void updateEtcVersionInfo(CPNavVersionInfo cPNavVersionInfo, int n) {
    }

    public void updateRgiString(short[] sArray, int n) {
    }

    public void updateAfaRequestAudio(boolean bl, int n) {
    }

    public void updateRgDetailedStreetList(NavRouteListData[] navRouteListDataArray, int n) {
    }

    public void updateRmPersistentRoute(Route route, int n) {
    }

    public void updateRgTimeAfaToDestination(long l, int n) {
    }

    public void updateEtcSensorDataReplayRoute(Route route, int n) {
    }

    public void updateEtcSensorDataReplayGuidance(boolean bl, int n) {
    }

    public void updateRgCalculatedRoutes(CalculatedRouteListElement[] calculatedRouteListElementArray, int n) {
    }

    public void updateRgRouteCostChangeInformation(RgRouteCostChangeInformation rgRouteCostChangeInformation, int n) {
    }

    public void updateSoPosPositionCountryAbbreviation(String string, int n) {
    }

    public void updateTrMemoryUtilization(NavTraceMemoryUtilization navTraceMemoryUtilization, int n) {
    }

    public void updateTrOperatingMode(int n, int n2) {
    }

    public void updateTrTraceList(NavTraceListData[] navTraceListDataArray, int n) {
    }

    public void updateRmRouteList(NavRmRouteListArrayData[] navRmRouteListArrayDataArray, int n) {
    }

    public void updateRgRouteCalculationState(int n, int n2) {
    }

    public void updateLiIsStreetNameFirstAvailable(boolean bl, int n) {
    }

    public void updateNavstateOfOperation(int n, int n2) {
    }

    public void updateNavMedia(String[] stringArray, int n) {
    }

    public void updateAvailableLanguages(String[] stringArray, int n) {
        this.languageProcessor.logDSI.log(1000000, 721010, (Object)stringArray, (long)n);
        if (n != 1) {
            this.languageProcessor.logDSI.log(1000000, 721011);
            return;
        }
        for (int i = 0; i < stringArray.length; ++i) {
            this.languageProcessor.logDSI.log(1000000, 721012, (Object)stringArray[i]);
        }
        this.languageProcessor.availableNaviLanguages = stringArray;
    }

    public void updateLanguage(String string, int n) {
        this.languageProcessor.logDSI.log(1000000, 721013, (Object)string, (long)n);
        if (n != 1) {
            this.languageProcessor.logDSI.log(1000000, 721011);
            return;
        }
        this.languageProcessor.currentNaviLanguage = string;
        this.languageProcessor.languageChanged();
    }

    public void rgSetRouteGuidanceModeResult() {
    }

    public void dmLastDestinationsGetResult(long l, Location location) {
    }

    public void dmRecentRoutesGetResult(long l, Route route) {
    }

    public void dmResult(long l, long l2) {
    }

    public void liGetStateResult(LISpellerData lISpellerData) {
    }

    public void liResult(long l) {
    }

    public void lispUpdateSpellerResult(String string, int n, boolean bl, boolean bl2, String string2, int n2, int n3, boolean bl3, boolean bl4, long l) {
    }

    public void liValueList(LIValuelist lIValuelist, long l) {
    }

    public void poiGetDetailsResult(Location location) {
    }

    public void poiValueList(LIValuelist lIValuelist, long l) {
    }

    public void sdsFileFromDBIDGetResult(String string, int n) {
    }

    public void sdsFileInfoResult(String[] stringArray, String[] stringArray2, int n) {
    }

    public void sdsSetPoiModeResult() {
    }

    public void sdsSetDestinationResult(String string, int n, int n2) {
    }

    public void sdsSetPoiAttributeResult(int n) {
    }

    public void soSatellites(long l, long l2) {
    }

    public void liGetLocationDescriptionTransformResult(Location location) {
    }

    public void rmMakeRoutePersistentResult(long l) {
    }

    public void liTryBestMatchResult(short s, TryBestMatchResultData tryBestMatchResultData) {
    }

    public void etcGetCountryAbbreviationResult(String string, long l) {
    }

    public void sdsPoiShortcutSetResult(int n, int n2) {
    }

    public void trStartTraceRecordingResult(int n, long l, int n2) {
    }

    public void trStopTraceRecordingResult(int n, long l, int n2) {
    }

    public void trStoreTraceResult(int n, long l, int n2) {
    }

    public void trRenameTraceResult(int n, int n2) {
    }

    public void trDeleteTraceResult(int n, int n2) {
    }

    public void trDeleteAllTracesResult(int n, int n2) {
    }

    public void trRestartGuidanceAfterRebootResult(int n) {
    }

    public void rmRouteAddResult(int n, long l) {
    }

    public void rmRouteDeleteResult(int n) {
    }

    public void rmRouteDeleteAllResult(int n) {
    }

    public void rmRouteGetResult(int n, Route route) {
    }

    public void rmRouteRenameResult(int n) {
    }

    public void sdsNaviDestinationDataTypeGetResult(int n) {
    }

    public void updateLiIsStreetNameInCityAvailable(boolean bl, int n) {
    }

    public void updateCreateExportFile(int n, boolean bl) {
    }

    public void updateImportFile(int n, boolean bl) {
    }

    public void sdsFileStatusResult(String string, int n, int n2, int n3) {
    }

    public void languageSpellableCharactersResult(String string) {
    }

    public void updateEtcConfigBase(String string, int n) {
    }

    public void sdsScriptFileGetResult(int n, String string) {
    }

    public void updateCurrentSegmentIdList(SegmentID[] segmentIDArray, int n) {
    }
}

