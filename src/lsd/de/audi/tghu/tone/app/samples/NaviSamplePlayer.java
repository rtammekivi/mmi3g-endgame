/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.tone.app.samples;

import de.audi.tghu.tone.app.ToneAppFull;
import org.dsi.ifc.base.DSIListener;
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

public class NaviSamplePlayer
implements DSINavigationListener {
    private static short[] notifications = new short[]{2, 36, 52};
    protected final ToneAppFull tone;
    private final Object mutex = new Object();
    private DSINavigation dsiNav;
    private boolean active = false;
    private boolean naviFullyOperable = false;
    private boolean processingAfaRequestAudio = false;
    private boolean processingAfaSpeaking = false;

    public NaviSamplePlayer(ToneAppFull toneAppFull) {
        this.tone = toneAppFull;
    }

    public void registerDSI(DSINavigation dSINavigation) {
        this.tone.logger.app.log(10000000, 655657, (Object)dSINavigation);
        this.dsiNav = dSINavigation;
        try {
            this.dsiNav.setNotification(notifications, (DSIListener)this);
        }
        catch (Exception exception) {
            this.tone.logger.app.log(10000, 655658, (Throwable)exception);
        }
    }

    public void deregisterDSI() {
        this.tone.logger.app.log(1000000, 655659);
        this.dsiNav = null;
    }

    public void play() {
        this.tone.logger.app.log(10000000, "NaviSamplePlayer.play() Calling DSINavigation.afaRepeat()");
        this.active = true;
        this.callAfaRepeat();
    }

    public void stop() {
        this.tone.logger.app.log(10000000, "NaviSamplePlayer.stop()");
        this.active = false;
        this.callAfaAbort();
        this.unblockRegularNaviAnnouncements();
    }

    private void unblockRegularNaviAnnouncements() {
        this.tone.logger.app.log(1000000, "NaviSamplePlayer.unblockRegularNaviAnnouncements() active:%1 processingAfaRequestAudio:%2 processingAfaSpeaking:%3", this.active, this.processingAfaRequestAudio, this.processingAfaSpeaking);
        if (!(this.active || this.processingAfaRequestAudio || this.processingAfaSpeaking)) {
            this.tone.toneServices.naviInUse(false);
            return;
        }
        this.tone.logger.app.log(1000000, "NaviSamplePlayer.unblockRegularNaviAnnouncements() active:%1 naviFullyOperable:%2", this.active, this.naviFullyOperable);
        if (!this.active && !this.naviFullyOperable) {
            this.tone.toneServices.naviInUse(false);
            return;
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    private void callAfaRepeat() {
        try {
            synchronized (this.mutex) {
                if (this.naviFullyOperable) {
                    this.tone.logger.app.log(10000000, "NaviSamplePlayer.callAfaRepeat() --> DSINavigation.afaRepeat(true ,AFAREPEATSOURCE_NAV_INFO_REPEAT)");
                    this.processingAfaRequestAudio = true;
                    this.dsiNav.afaRepeat(true, 0);
                } else {
                    this.tone.logger.app.log(1000000, "NaviSamplePlayer.callAfaRepeat() --> ignore call (naviFullyOperable:%1)", this.naviFullyOperable);
                }
            }
        }
        catch (Exception exception) {
            this.tone.logger.app.log(10000, 655677, (Throwable)exception);
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    private void callAfaAbort() {
        try {
            synchronized (this.mutex) {
                if (this.naviFullyOperable) {
                    this.tone.logger.app.log(10000000, "NaviSamplePlayer.callAfaAbort() --> DSINavigation.afaAbort()");
                    this.dsiNav.afaAbort();
                } else {
                    this.tone.logger.app.log(1000000, "NaviSamplePlayer.callAfaAbort() --> ignore call (naviFullyOperable:%1)", this.naviFullyOperable);
                }
            }
        }
        catch (Exception exception) {
            this.tone.logger.app.log(10000, 655663, (Throwable)exception);
        }
    }

    public void updateAfaRequestAudio(boolean bl, int n) {
        this.tone.logger.app.log(10000000, "NaviSamplePlayer.updateAfaRequestAudio(%2, %3) active:%1", (Object)String.valueOf(this.active), (Object)String.valueOf(bl), (long)n);
        if (n != 1) {
            this.tone.logger.app.log(10000, 655669, bl, (long)n);
            return;
        }
        this.processingAfaRequestAudio = bl;
        if (this.active && bl) {
            this.tone.logger.app.log(10000000, 655665, bl, (long)n);
            try {
                this.dsiNav.audioTrigger();
            }
            catch (Exception exception) {
                this.tone.logger.app.log(10000, 655667, (Throwable)exception);
            }
        }
        this.unblockRegularNaviAnnouncements();
    }

    public void updateAfaSpeaking(boolean bl, int n) {
        this.tone.logger.app.log(10000000, "DSINavListener.updateAfaSpeaking(%2, %3) active:%1", (Object)String.valueOf(this.active), (Object)String.valueOf(bl), (long)n);
        if (n != 1) {
            this.tone.logger.app.log(10000, 655671, bl, (long)n);
            return;
        }
        this.processingAfaSpeaking = bl;
        if (this.active && !bl) {
            this.tone.logger.app.log(10000000, 655673, bl, (long)n);
            this.callAfaRepeat();
        }
        this.unblockRegularNaviAnnouncements();
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void updateNavstateOfOperation(int n, int n2) {
        synchronized (this.mutex) {
            this.naviFullyOperable = n2 == 1 && n == 5;
            this.tone.logger.app.log(10000000, "DSINavListener.updateNavstateOfOperation(%3, %4) active:%1 naviFullyOperable:%2", (Object)String.valueOf(this.active), (Object)String.valueOf(this.naviFullyOperable), (Object)String.valueOf(n), (long)n2);
            if (!this.active) {
                this.tone.toneServices.naviInUse(false);
            }
        }
    }

    public void updateNavMedia(String[] stringArray, int n) {
    }

    public void updateCurrentSegmentIdList(SegmentID[] segmentIDArray, int n) {
    }

    public void sdsScriptFileGetResult(int n) {
    }

    public void rgNotPossible() {
    }

    public void updateEtcConfigBase(String string, int n) {
    }

    public void languageSpellableCharactersResult(String string) {
    }

    public void updateCreateExportFile(int n, boolean bl) {
    }

    public void updateImportFile(int n, boolean bl) {
    }

    public void updateLiIsStreetNameFirstAvailable(boolean bl, int n) {
    }

    public void dmLastDestinationsGetResult(long l, Location location) {
    }

    public void dmRecentRoutesGetResult(long l, Route route) {
    }

    public void dmResult(long l, long l2) {
    }

    public void etcGetCountryAbbreviationResult(String string, long l) {
    }

    public void liCurrentState(boolean bl, Location location, boolean bl2, boolean bl3, boolean bl4, int[] nArray, long l) {
    }

    public void sdsDestinationGetResult(int n, int n2, String string, String string2) {
    }

    public void liGetLocationDescriptionTransformResult(Location location) {
    }

    public void liGetStateResult(LISpellerData lISpellerData) {
    }

    public void liResult(long l) {
    }

    public void lispUpdateSpellerResult(String string, int n, boolean bl, boolean bl2, String string2, int n2, int n3, boolean bl3, boolean bl4, long l) {
    }

    public void liTryBestMatchResult(short s, TryBestMatchResultData tryBestMatchResultData) {
    }

    public void liValueList(LIValuelist lIValuelist, long l) {
    }

    public void poiGetDetailsResult(Location location) {
    }

    public void poiValueList(LIValuelist lIValuelist, long l) {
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

    public void updateLispIsSpellerActive(boolean bl, int n) {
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

    public void updateRgiString(short[] sArray, int n) {
    }

    public void updateRgLaneRecommendation(NavLaneData[] navLaneDataArray, int n) {
    }

    public void updateRgNextManeuver(ManeuverElement[] maneuverElementArray, int n) {
    }

    public void updateRgPoiInfo(NavPoiInfo[] navPoiInfoArray, int n) {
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

    public void updateRmPersistentRoute(Route route, int n) {
    }

    public void updateRmRouteList(NavRmRouteListArrayData[] navRmRouteListArrayDataArray, int n) {
    }

    public void updateRrdActive(boolean bl, int n) {
    }

    public void updateAvailableLanguages(String[] stringArray, int n) {
    }

    public void updateDistanceToNextManeuver(DistanceToNextManeuver distanceToNextManeuver, int n) {
    }

    public void updateRrdCalculationInfo(int[] nArray, int n) {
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

    public void asyncException(int n, String string, int n2) {
    }

    public void rgSetRouteGuidanceModeResult() {
    }

    public void updateRgRouteCalculationState(int n, int n2) {
    }

    public void updateLanguage(String string, int n) {
    }

    public void updateLiIsStreetNameInCityAvailable(boolean bl, int n) {
    }

    public void sdsScriptFileGetResult(int n, String string) {
    }
}

