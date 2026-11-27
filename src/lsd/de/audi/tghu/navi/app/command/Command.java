/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command;

import de.audi.atip.base.Framework;
import de.audi.atip.interapp.icon.RenderingInfoProvider;
import de.audi.atip.log.LogChannel;
import de.audi.atip.timer.Timer;
import de.audi.tghu.navi.app.command.CommandList;
import de.audi.tghu.navi.app.dsi.NavigationDSIListener;
import de.audi.tghu.navi.app.dsi.NavigationDSIListenerHandler;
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

public abstract class Command
implements NavigationDSIListenerHandler {
    protected static LogChannel logChannel = Framework.getLogChannel("App.Navi.Command");
    private CommandList commandList;
    private String name;

    public Command() {
        this(null);
    }

    public Command(String string) {
        this.name = string;
    }

    public CommandList getCommandList() {
        return this.commandList;
    }

    public String getName() {
        if (this.name == null) {
            this.name = this.getClass().getName();
        }
        return this.name;
    }

    public String toString() {
        return this.getName();
    }

    public long getTimeout() {
        return Util.isBasic() ? 180000L : 60000L;
    }

    public void setCommandSequence(CommandList commandList) {
        this.commandList = commandList;
    }

    public abstract void execute();

    public void stopped() {
    }

    public void asyncException(int n, String string, int n2) {
        NavigationDSIListener.getInstance().getDefaultHandler().asyncException(n, string, n2);
    }

    public void updateDistanceToNextManeuver(DistanceToNextManeuver distanceToNextManeuver) {
        NavigationDSIListener.getInstance().getDefaultHandler().updateDistanceToNextManeuver(distanceToNextManeuver);
    }

    public void dmLastDestinationsGetResult(long l, Location location) {
        NavigationDSIListener.getInstance().getDefaultHandler().dmLastDestinationsGetResult(l, location);
    }

    public void dmRecentRoutesGetResult(long l, Route route) {
        NavigationDSIListener.getInstance().getDefaultHandler().dmRecentRoutesGetResult(l, route);
    }

    public void dmResult(long l, long l2) {
        NavigationDSIListener.getInstance().getDefaultHandler().dmResult(l, l2);
    }

    public void liCurrentState(boolean bl, Location location, boolean bl2, boolean bl3, boolean bl4, int[] nArray, long l) {
        NavigationDSIListener.getInstance().getDefaultHandler().liCurrentState(bl, location, bl2, bl3, bl4, nArray, l);
    }

    public void liGetLocationDescriptionTransformResult(Location location) {
        NavigationDSIListener.getInstance().getDefaultHandler().liGetLocationDescriptionTransformResult(location);
    }

    public void liGetStateResult(LISpellerData lISpellerData) {
        NavigationDSIListener.getInstance().getDefaultHandler().liGetStateResult(lISpellerData);
    }

    public void liResult(long l) {
        NavigationDSIListener.getInstance().getDefaultHandler().liResult(l);
    }

    public void liValueList(LIValuelist lIValuelist, long l) {
        NavigationDSIListener.getInstance().getDefaultHandler().liValueList(lIValuelist, l);
    }

    public void lispUpdateSpellerResult(String string, int n, boolean bl, boolean bl2, String string2, int n2, int n3, boolean bl3, boolean bl4, long l) {
        NavigationDSIListener.getInstance().getDefaultHandler().lispUpdateSpellerResult(string, n, bl, bl2, string2, n2, n3, bl3, bl4, l);
    }

    public void poiGetDetailsResult(Location location) {
        NavigationDSIListener.getInstance().getDefaultHandler().poiGetDetailsResult(location);
    }

    public void poiValueList(LIValuelist lIValuelist, long l) {
        NavigationDSIListener.getInstance().getDefaultHandler().poiValueList(lIValuelist, l);
    }

    public void updateRgRouteCalculationState(int n) {
        NavigationDSIListener.getInstance().getDefaultHandler().updateRgRouteCalculationState(n);
    }

    public void rmMakeRoutePersistentResult(long l) {
        NavigationDSIListener.getInstance().getDefaultHandler().rmMakeRoutePersistentResult(l);
    }

    public void rmRouteAddResult(int n, long l) {
        NavigationDSIListener.getInstance().getDefaultHandler().rmRouteAddResult(n, l);
    }

    public void rmRouteDeleteAllResult(int n) {
        NavigationDSIListener.getInstance().getDefaultHandler().rmRouteDeleteAllResult(n);
    }

    public void rmRouteDeleteResult(int n) {
        NavigationDSIListener.getInstance().getDefaultHandler().rmRouteDeleteResult(n);
    }

    public void rmRouteGetResult(int n, Route route) {
        NavigationDSIListener.getInstance().getDefaultHandler().rmRouteGetResult(n, route);
    }

    public void rmRouteRenameResult(int n) {
        NavigationDSIListener.getInstance().getDefaultHandler().rmRouteRenameResult(n);
    }

    public void sdsDestinationGetResult(int n, int n2, String string, String string2) {
        NavigationDSIListener.getInstance().getDefaultHandler().sdsDestinationGetResult(n, n2, string, string2);
    }

    public void sdsNaviDestinationDataTypeGetResult(int n) {
        NavigationDSIListener.getInstance().getDefaultHandler().sdsNaviDestinationDataTypeGetResult(n);
    }

    public void sdsFileFromDBIDGetResult(String string, int n) {
        NavigationDSIListener.getInstance().getDefaultHandler().sdsFileFromDBIDGetResult(string, n);
    }

    public void sdsFileInfoResult(String[] stringArray, String[] stringArray2, int n) {
        NavigationDSIListener.getInstance().getDefaultHandler().sdsFileInfoResult(stringArray, stringArray2, n);
    }

    public void sdsFileStatusResult(String string, int n, int n2, int n3) {
        NavigationDSIListener.getInstance().getDefaultHandler().sdsFileStatusResult(string, n, n2, n3);
    }

    public void sdsPoiShortcutSetResult(int n, int n2) {
        NavigationDSIListener.getInstance().getDefaultHandler().sdsPoiShortcutSetResult(n, n2);
    }

    public void sdsSetDestinationResult(String string, int n, int n2) {
        NavigationDSIListener.getInstance().getDefaultHandler().sdsSetDestinationResult(string, n, n2);
    }

    public void sdsSetPoiAttributeResult(int n) {
        NavigationDSIListener.getInstance().getDefaultHandler().sdsSetPoiAttributeResult(n);
    }

    public void sdsSetPoiModeResult() {
        NavigationDSIListener.getInstance().getDefaultHandler().sdsSetPoiModeResult();
    }

    public void sdsScriptFileGetResult(int n, String string) {
        NavigationDSIListener.getInstance().getDefaultHandler().sdsScriptFileGetResult(n, string);
    }

    public void soSatellites(long l, long l2) {
        NavigationDSIListener.getInstance().getDefaultHandler().soSatellites(l, l2);
    }

    public void trDeleteAllTracesResult(int n, int n2) {
        NavigationDSIListener.getInstance().getDefaultHandler().trDeleteAllTracesResult(n, n2);
    }

    public void trDeleteTraceResult(int n, int n2) {
        NavigationDSIListener.getInstance().getDefaultHandler().trDeleteTraceResult(n, n2);
    }

    public void trRenameTraceResult(int n, int n2) {
        NavigationDSIListener.getInstance().getDefaultHandler().trRenameTraceResult(n, n2);
    }

    public void trRestartGuidanceAfterRebootResult(int n) {
        NavigationDSIListener.getInstance().getDefaultHandler().trRestartGuidanceAfterRebootResult(n);
    }

    public void trStartTraceRecordingResult(int n, long l, int n2) {
        NavigationDSIListener.getInstance().getDefaultHandler().trStartTraceRecordingResult(n, l, n2);
    }

    public void trStopTraceRecordingResult(int n, long l, int n2) {
        NavigationDSIListener.getInstance().getDefaultHandler().trStopTraceRecordingResult(n, l, n2);
    }

    public void trStoreTraceResult(int n, long l, int n2) {
        NavigationDSIListener.getInstance().getDefaultHandler().trStoreTraceResult(n, l, n2);
    }

    public void rgSetRouteGuidanceModeResult() {
        NavigationDSIListener.getInstance().getDefaultHandler().rgSetRouteGuidanceModeResult();
    }

    public void updateAfaMode(int n) {
        NavigationDSIListener.getInstance().getDefaultHandler().updateAfaMode(n);
    }

    public void updateAfaRequestAudio(boolean bl) {
        NavigationDSIListener.getInstance().getDefaultHandler().updateAfaRequestAudio(bl);
    }

    public void updateAfaSpeaking(boolean bl) {
        NavigationDSIListener.getInstance().getDefaultHandler().updateAfaSpeaking(bl);
    }

    public void updateDiskDatabaseAccess(boolean bl) {
        NavigationDSIListener.getInstance().getDefaultHandler().updateDiskDatabaseAccess(bl);
    }

    public void updateDmLastDestinationsList(LDListElement[] lDListElementArray) {
        NavigationDSIListener.getInstance().getDefaultHandler().updateDmLastDestinationsList(lDListElementArray);
    }

    public void updateDmRecentRoutesList(RRListElement[] rRListElementArray) {
        NavigationDSIListener.getInstance().getDefaultHandler().updateDmRecentRoutesList(rRListElementArray);
    }

    public void updateEtcDemoModeState(boolean bl) {
        NavigationDSIListener.getInstance().getDefaultHandler().updateEtcDemoModeState(bl);
    }

    public void updateLanguage(String string) {
        NavigationDSIListener.getInstance().getDefaultHandler().updateLanguage(string);
    }

    public void updateAvailableLanguages(String[] stringArray) {
        NavigationDSIListener.getInstance().getDefaultHandler().updateAvailableLanguages(stringArray);
    }

    public void updateEtcLanguage_LoadProgress(long l) {
        NavigationDSIListener.getInstance().getDefaultHandler().updateEtcLanguage_LoadProgress(l);
    }

    public void updateEtcLanguage_LoadStatus(int n) {
        NavigationDSIListener.getInstance().getDefaultHandler().updateEtcLanguage_LoadStatus(n);
    }

    public void updateEtcMetricSystem(int n) {
        NavigationDSIListener.getInstance().getDefaultHandler().updateEtcMetricSystem(n);
    }

    public void updateEtcSensorDataReplayRoute(Route route) {
        NavigationDSIListener.getInstance().getDefaultHandler().updateEtcSensorDataReplayRoute(route);
    }

    public void updateEtcSensorDataReplayGuidance(boolean bl) {
        NavigationDSIListener.getInstance().getDefaultHandler().updateEtcSensorDataReplayGuidance(bl);
    }

    public void updateEtcVersionInfo(CPNavVersionInfo cPNavVersionInfo) {
        NavigationDSIListener.getInstance().getDefaultHandler().updateEtcVersionInfo(cPNavVersionInfo);
    }

    public void updateEtcConfigBase(String string) {
        NavigationDSIListener.getInstance().getDefaultHandler().updateEtcConfigBase(string);
    }

    public void updateLispIsSpellerActive(boolean bl) {
        NavigationDSIListener.getInstance().getDefaultHandler().updateLispIsSpellerActive(bl);
    }

    public void updateLiIsStreetNameInCityAvailable(boolean bl) {
        NavigationDSIListener.getInstance().getDefaultHandler().updateLiIsStreetNameInCityAvailable(bl);
    }

    public void rgNotPossible() {
        NavigationDSIListener.getInstance().getDefaultHandler().rgNotPossible();
    }

    public void updateRgActive(boolean bl) {
        NavigationDSIListener.getInstance().getDefaultHandler().updateRgActive(bl);
    }

    public void updateRgAirDistanceToNextDestination(long l) {
        NavigationDSIListener.getInstance().getDefaultHandler().updateRgAirDistanceToNextDestination(l);
    }

    public void updateRgBlockActive(boolean bl) {
        NavigationDSIListener.getInstance().getDefaultHandler().updateRgBlockActive(bl);
    }

    public void updateRgCalculatedRoutes(CalculatedRouteListElement[] calculatedRouteListElementArray) {
        NavigationDSIListener.getInstance().getDefaultHandler().updateRgCalculatedRoutes(calculatedRouteListElementArray);
    }

    public void updateCurrentSegmentIdList(SegmentID[] segmentIDArray) {
        NavigationDSIListener.getInstance().getDefaultHandler().updateCurrentSegmentIdList(segmentIDArray);
    }

    public void updateRgCurrentRoute(Route route) {
        NavigationDSIListener.getInstance().getDefaultHandler().updateRgCurrentRoute(route);
    }

    public void updateRgCurrentRouteOptions(RouteOptions routeOptions) {
        NavigationDSIListener.getInstance().getDefaultHandler().updateRgCurrentRouteOptions(routeOptions);
    }

    public void updateRgCurrentStreet(String string) {
        NavigationDSIListener.getInstance().getDefaultHandler().updateRgCurrentStreet(string);
    }

    public void updateRgDestinationInfo(NavRouteListData[] navRouteListDataArray) {
        NavigationDSIListener.getInstance().getDefaultHandler().updateRgDestinationInfo(navRouteListDataArray);
    }

    public void updateRgDetailedStreetList(NavRouteListData[] navRouteListDataArray) {
        NavigationDSIListener.getInstance().getDefaultHandler().updateRgDetailedStreetList(navRouteListDataArray);
    }

    public void updateRgDirectionToNextDestination(short s) {
        NavigationDSIListener.getInstance().getDefaultHandler().updateRgDirectionToNextDestination(s);
    }

    public void updateRgDistanceToNextDestination(long l) {
        NavigationDSIListener.getInstance().getDefaultHandler().updateRgDistanceToNextDestination(l);
    }

    public void updateRgLaneRecommendation(NavLaneData[] navLaneDataArray) {
        NavigationDSIListener.getInstance().getDefaultHandler().updateRgLaneRecommendation(navLaneDataArray);
    }

    public void updateRgNextManeuver(ManeuverElement[] maneuverElementArray) {
        NavigationDSIListener.getInstance().getDefaultHandler().updateRgNextManeuver(maneuverElementArray);
    }

    public void updateRgPoiInfo(NavPoiInfo[] navPoiInfoArray) {
        NavigationDSIListener.getInstance().getDefaultHandler().updateRgPoiInfo(navPoiInfoArray);
    }

    public void updateRgRouteCostChangeInformation(RgRouteCostChangeInformation rgRouteCostChangeInformation) {
        NavigationDSIListener.getInstance().getDefaultHandler().updateRgRouteCostChangeInformation(rgRouteCostChangeInformation);
    }

    public void updateRgStopped(boolean bl) {
        NavigationDSIListener.getInstance().getDefaultHandler().updateRgStopped(bl);
    }

    public void updateRgStreetList(NavRouteListData[] navRouteListDataArray) {
        NavigationDSIListener.getInstance().getDefaultHandler().updateRgStreetList(navRouteListDataArray);
    }

    public void updateRgTimeAfaToDestination(long l) {
        NavigationDSIListener.getInstance().getDefaultHandler().updateRgTimeAfaToDestination(l);
    }

    public void updateRgTimeToNextDestination(long l) {
        NavigationDSIListener.getInstance().getDefaultHandler().updateRgTimeToNextDestination(l);
    }

    public void updateRgTurnList(TurnListElement[] turnListElementArray) {
        NavigationDSIListener.getInstance().getDefaultHandler().updateRgTurnList(turnListElementArray);
    }

    public void updateRgTurnToStreet(String string) {
        NavigationDSIListener.getInstance().getDefaultHandler().updateRgTurnToStreet(string);
    }

    public void updateRgUnfulfilledRouteOptions(RouteOptions routeOptions) {
        NavigationDSIListener.getInstance().getDefaultHandler().updateRgUnfulfilledRouteOptions(routeOptions);
    }

    public void updateRgiString(short[] sArray) {
        NavigationDSIListener.getInstance().getDefaultHandler().updateRgiString(sArray);
    }

    public void updateRmPersistentRoute(Route route) {
        NavigationDSIListener.getInstance().getDefaultHandler().updateRmPersistentRoute(route);
    }

    public void updateRmRouteList(NavRmRouteListArrayData[] navRmRouteListArrayDataArray) {
        NavigationDSIListener.getInstance().getDefaultHandler().updateRmRouteList(navRmRouteListArrayDataArray);
    }

    public void updateRrdActive(boolean bl) {
        NavigationDSIListener.getInstance().getDefaultHandler().updateRrdActive(bl);
    }

    public void updateRrdCalculationInfo(int[] nArray) {
        NavigationDSIListener.getInstance().getDefaultHandler().updateRrdCalculationInfo(nArray);
    }

    public void updateSdsCallStatus(int n) {
        NavigationDSIListener.getInstance().getDefaultHandler().updateSdsCallStatus(n);
    }

    public void updateSoHeight(int n) {
        NavigationDSIListener.getInstance().getDefaultHandler().updateSoHeight(n);
    }

    public void updateSoPosPosition(PosPosition posPosition) {
        NavigationDSIListener.getInstance().getDefaultHandler().updateSoPosPosition(posPosition);
    }

    public void updateSoPosPositionDescription(Location location) {
        NavigationDSIListener.getInstance().getDefaultHandler().updateSoPosPositionDescription(location);
    }

    public void updateSoPosPositionCountryAbbreviation(String string) {
        NavigationDSIListener.getInstance().getDefaultHandler().updateSoPosPositionCountryAbbreviation(string);
    }

    public void updateTrMemoryUtilization(NavTraceMemoryUtilization navTraceMemoryUtilization) {
        NavigationDSIListener.getInstance().getDefaultHandler().updateTrMemoryUtilization(navTraceMemoryUtilization);
    }

    public void updateTrOperatingMode(int n) {
        NavigationDSIListener.getInstance().getDefaultHandler().updateTrOperatingMode(n);
    }

    public void updateTrTraceList(NavTraceListData[] navTraceListDataArray) {
        NavigationDSIListener.getInstance().getDefaultHandler().updateTrTraceList(navTraceListDataArray);
    }

    public void liTryBestMatchResult(short s, TryBestMatchResultData tryBestMatchResultData) {
        NavigationDSIListener.getInstance().getDefaultHandler().liTryBestMatchResult(s, tryBestMatchResultData);
    }

    public void updateNavstateOfOperation(int n) {
        NavigationDSIListener.getInstance().getDefaultHandler().updateNavstateOfOperation(n);
    }

    public void updateNavMedia(String[] stringArray) {
        NavigationDSIListener.getInstance().getDefaultHandler().updateNavMedia(stringArray);
    }

    public void updateRenderingInfoProvider(RenderingInfoProvider renderingInfoProvider) {
        NavigationDSIListener.getInstance().getDefaultHandler().updateRenderingInfoProvider(renderingInfoProvider);
    }

    public void updateMapReady(boolean bl) {
        NavigationDSIListener.getInstance().getDefaultHandler().updateMapReady(bl);
    }

    public void refreshMapFreeze() {
        NavigationDSIListener.getInstance().getDefaultHandler().refreshMapFreeze();
    }

    public void updateClockAdjusted(boolean bl) {
    }

    public void fireTimer(Timer timer) {
    }

    public void cancelTimer(Timer timer) {
    }
}

