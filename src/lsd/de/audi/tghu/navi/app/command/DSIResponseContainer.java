// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.navi.app.command;

import org.dsi.ifc.navigation.TryBestMatchResultData;
import org.dsi.ifc.navigation.DistanceToNextManeuver;
import org.dsi.ifc.navigation.PosPosition;
import org.dsi.ifc.navigation.Route;
import org.dsi.ifc.navigation.CalculatedRouteListElement;
import org.dsi.ifc.navigation.NavRouteListData;
import org.dsi.ifc.navigation.NavRmRouteListData;
import org.dsi.ifc.navigation.LDListElement;
import org.dsi.ifc.navigation.Location;
import org.dsi.ifc.navigation.LIValuelist;

public class DSIResponseContainer
{
    private String lispCurrentInput;
    private int lispCurrentSelectionCriterion;
    private int lispPreviousSelectionCriterion;
    private boolean lispIsFullMatch;
    private boolean lispIsUndoAvailable;
    private String lispValidCharacters;
    private int lispMultiCriteriaCriterion1;
    private int lispMultiCriteriaCriterion2;
    private boolean lispMultiCriteriaIsActive;
    private boolean lispMultiCriteriaIsAmbiguous;
    private LIValuelist lispValueList;
    private long lispValueListCount;
    private boolean liIsRefinementRequired;
    private Location liCurrentLD;
    private boolean liIsValidDestination;
    private boolean liIsZipCodeStreetListAvailable;
    private boolean liIsZipCodeTownListAvailable;
    private int[] liAvailableSelectionCriteria;
    private boolean liIsSpellerActive;
    private Location dmLastDestination;
    private LDListElement[] dmLastDestinations;
    private NavRmRouteListData[] rmRoutesTourplan;
    private boolean rgActive;
    private boolean rgStopped;
    private boolean etcDemoMode;
    private LIValuelist poiValueList;
    private long poiValueListCount;
    private NavRouteListData[] rgStreetList;
    private NavRouteListData[] rgDetailedStreetList;
    private CalculatedRouteListElement[] rgCalculatedRoutes;
    private int indexOfCalculatedRoutes;
    private Route rmPersistentRoute;
    private boolean rrdActive;
    private Location transformedLocation;
    private Location detailedLocation;
    private boolean afaRequestAudio;
    private boolean afaSpeaking;
    private long timeToNextDestination;
    private short[] rgiString;
    private Route rmRouteGet;
    private long addedRouteId;
    private PosPosition soPosPosition;
    private Location soPosPositionDescription;
    private String language;
    private String[] availableLanguages;
    private NavRouteListData[] rgDestinationInfo;
    private int navstateOfOperation;
    private int soHeight;
    private int soSatellites;
    private long rgDistanceToNextDestination;
    private String soPosPositionCountryAbbreviation;
    private DistanceToNextManeuver distanceToNextManeuver;
    private boolean liIsStreetNameInCityAvailable;
    private long rgTimeAfaToDestination;
    private TryBestMatchResultData tryBestMatchResultData;
    private long rgAirDistanceToNextDestination;
    private int etcMetricSystem;
    private String[] navMedia;
    private String etcConfigBase;
    private static DSIResponseContainer instance;
    
    private DSIResponseContainer() {
        this.lispCurrentSelectionCriterion = -1;
        this.lispPreviousSelectionCriterion = -1;
    }
    
    public static synchronized DSIResponseContainer getInstance() {
        if (DSIResponseContainer.instance == null) {
            DSIResponseContainer.instance = new DSIResponseContainer();
        }
        return DSIResponseContainer.instance;
    }
    
    public synchronized int[] getLiAvailableSelectionCriteria() {
        return this.liAvailableSelectionCriteria;
    }
    
    public synchronized void setLiAvailableSelectionCriteria(final int[] liAvailableSelectionCriteria) {
        this.liAvailableSelectionCriteria = liAvailableSelectionCriteria;
    }
    
    public synchronized Location getLiCurrentLD() {
        return this.liCurrentLD;
    }
    
    public synchronized void setLiCurrentLD(final Location liCurrentLD) {
        this.liCurrentLD = liCurrentLD;
    }
    
    public synchronized boolean isLiIsRefinementRequired() {
        return this.liIsRefinementRequired;
    }
    
    public synchronized void setLiIsRefinementRequired(final boolean liIsRefinementRequired) {
        this.liIsRefinementRequired = liIsRefinementRequired;
    }
    
    public synchronized boolean isLiIsValidDestination() {
        return this.liIsValidDestination;
    }
    
    public synchronized void setLiIsValidDestination(final boolean liIsValidDestination) {
        this.liIsValidDestination = liIsValidDestination;
    }
    
    public synchronized boolean isLiIsZipCodeStreetListAvailable() {
        return this.liIsZipCodeStreetListAvailable;
    }
    
    public synchronized void setLiIsZipCodeStreetListAvailable(final boolean liIsZipCodeStreetListAvailable) {
        this.liIsZipCodeStreetListAvailable = liIsZipCodeStreetListAvailable;
    }
    
    public synchronized boolean isLiIsZipCodeTownListAvailable() {
        return this.liIsZipCodeTownListAvailable;
    }
    
    public synchronized void setLiIsZipCodeTownListAvailable(final boolean liIsZipCodeTownListAvailable) {
        this.liIsZipCodeTownListAvailable = liIsZipCodeTownListAvailable;
    }
    
    public synchronized String getLispCurrentInput() {
        return this.lispCurrentInput;
    }
    
    public synchronized void setLispCurrentInput(final String lispCurrentInput) {
        this.lispCurrentInput = lispCurrentInput;
    }
    
    public synchronized int getLispCurrentSelectionCriterion() {
        return this.lispCurrentSelectionCriterion;
    }
    
    public synchronized void setLispCurrentSelectionCriterion(final int lispCurrentSelectionCriterion) {
        this.lispCurrentSelectionCriterion = lispCurrentSelectionCriterion;
    }
    
    public synchronized boolean isLispIsFullMatch() {
        return this.lispIsFullMatch;
    }
    
    public synchronized void setLispIsFullMatch(final boolean lispIsFullMatch) {
        this.lispIsFullMatch = lispIsFullMatch;
    }
    
    public synchronized boolean isLispIsUndoAvailable() {
        return this.lispIsUndoAvailable;
    }
    
    public synchronized void setLispIsUndoAvailable(final boolean lispIsUndoAvailable) {
        this.lispIsUndoAvailable = lispIsUndoAvailable;
    }
    
    public synchronized int getLispMultiCriteriaCriterion1() {
        return this.lispMultiCriteriaCriterion1;
    }
    
    public synchronized void setLispMultiCriteriaCriterion1(final int lispMultiCriteriaCriterion1) {
        this.lispMultiCriteriaCriterion1 = lispMultiCriteriaCriterion1;
    }
    
    public synchronized int getLispMultiCriteriaCriterion2() {
        return this.lispMultiCriteriaCriterion2;
    }
    
    public synchronized void setLispMultiCriteriaCriterion2(final int lispMultiCriteriaCriterion2) {
        this.lispMultiCriteriaCriterion2 = lispMultiCriteriaCriterion2;
    }
    
    public synchronized boolean isLispMultiCriteriaIsActive() {
        return this.lispMultiCriteriaIsActive;
    }
    
    public synchronized void setLispMultiCriteriaIsActive(final boolean lispMultiCriteriaIsActive) {
        this.lispMultiCriteriaIsActive = lispMultiCriteriaIsActive;
    }
    
    public synchronized boolean isLispMultiCriteriaIsAmbiguous() {
        return this.lispMultiCriteriaIsAmbiguous;
    }
    
    public synchronized void setLispMultiCriteriaIsAmbiguous(final boolean lispMultiCriteriaIsAmbiguous) {
        this.lispMultiCriteriaIsAmbiguous = lispMultiCriteriaIsAmbiguous;
    }
    
    public synchronized String getLispValidCharacters() {
        return this.lispValidCharacters;
    }
    
    public synchronized void setLispValidCharacters(final String lispValidCharacters) {
        this.lispValidCharacters = lispValidCharacters;
    }
    
    public synchronized LIValuelist getLispValueList() {
        return this.lispValueList;
    }
    
    public synchronized void setLispValueList(final LIValuelist lispValueList) {
        this.lispValueList = lispValueList;
    }
    
    public synchronized long getLispValueListCount() {
        return this.lispValueListCount;
    }
    
    public synchronized void setLispValueListCount(final long lispValueListCount) {
        this.lispValueListCount = lispValueListCount;
    }
    
    public synchronized boolean isLiIsSpellerActive() {
        return this.liIsSpellerActive;
    }
    
    public synchronized void setLiIsSpellerActive(final boolean liIsSpellerActive) {
        this.liIsSpellerActive = liIsSpellerActive;
    }
    
    public synchronized void setLispUpdateSpellerResult(final String lispCurrentInput, final int lispCurrentSelectionCriterion, final boolean lispIsFullMatch, final boolean lispIsUndoAvailable, final String lispValidCharacters, final int lispMultiCriteriaCriterion1, final int lispMultiCriteriaCriterion2, final boolean lispMultiCriteriaIsActive, final boolean lispMultiCriteriaIsAmbiguous) {
        this.lispCurrentInput = lispCurrentInput;
        if (lispCurrentSelectionCriterion == 127 && this.lispCurrentSelectionCriterion != 127) {
            if (this.lispCurrentSelectionCriterion == 0) {
                this.lispPreviousSelectionCriterion = this.lispMultiCriteriaCriterion1;
            }
            else {
                this.lispPreviousSelectionCriterion = this.lispCurrentSelectionCriterion;
            }
        }
        this.lispCurrentSelectionCriterion = lispCurrentSelectionCriterion;
        this.lispIsFullMatch = lispIsFullMatch;
        this.lispIsUndoAvailable = lispIsUndoAvailable;
        this.lispValidCharacters = lispValidCharacters;
        this.lispMultiCriteriaCriterion1 = lispMultiCriteriaCriterion1;
        this.lispMultiCriteriaCriterion2 = lispMultiCriteriaCriterion2;
        this.lispMultiCriteriaIsActive = lispMultiCriteriaIsActive;
        this.lispMultiCriteriaIsAmbiguous = lispMultiCriteriaIsAmbiguous;
    }
    
    public synchronized void setLiValueList(final LIValuelist lispValueList, final long lispValueListCount) {
        this.lispValueList = lispValueList;
        this.lispValueListCount = lispValueListCount;
    }
    
    public synchronized void setLiCurrentState(final boolean liIsRefinementRequired, final Location liCurrentLD, final boolean liIsValidDestination, final boolean liIsZipCodeStreetListAvailable, final boolean liIsZipCodeTownListAvailable, final int[] liAvailableSelectionCriteria) {
        this.liIsRefinementRequired = liIsRefinementRequired;
        this.liCurrentLD = liCurrentLD;
        this.liIsValidDestination = liIsValidDestination;
        this.liIsZipCodeStreetListAvailable = liIsZipCodeStreetListAvailable;
        this.liIsZipCodeTownListAvailable = liIsZipCodeTownListAvailable;
        this.liAvailableSelectionCriteria = liAvailableSelectionCriteria;
    }
    
    public synchronized Location getDmLastDestination() {
        return this.dmLastDestination;
    }
    
    public synchronized void setDmLastDestination(final Location dmLastDestination) {
        this.dmLastDestination = dmLastDestination;
    }
    
    public synchronized int getLispPreviousSelectionCriterion() {
        return this.lispPreviousSelectionCriterion;
    }
    
    public synchronized boolean selectionCriterionAvailable(final int n) {
        if (this.liAvailableSelectionCriteria == null) {
            return false;
        }
        for (int i = 0; i < this.liAvailableSelectionCriteria.length; ++i) {
            if (this.liAvailableSelectionCriteria[i] == n) {
                return true;
            }
        }
        return false;
    }
    
    public synchronized LDListElement[] getDmLastDestinations() {
        return this.dmLastDestinations;
    }
    
    public synchronized void setDmLastDestinations(final LDListElement[] dmLastDestinations) {
        this.dmLastDestinations = dmLastDestinations;
    }
    
    public synchronized void setRmRoutesTourplan(final NavRmRouteListData[] rmRoutesTourplan) {
        this.rmRoutesTourplan = rmRoutesTourplan;
    }
    
    public synchronized NavRmRouteListData[] getRmRoutesTourplan() {
        return this.rmRoutesTourplan;
    }
    
    public synchronized void setRgActive(final boolean rgActive) {
        this.rgActive = rgActive;
    }
    
    public synchronized boolean isRgActive() {
        return this.rgActive;
    }
    
    public synchronized void setRgStopped(final boolean rgStopped) {
        this.rgStopped = rgStopped;
    }
    
    public synchronized boolean isRgStopped() {
        return this.rgStopped;
    }
    
    public synchronized void setEtcDemoMode(final boolean etcDemoMode) {
        this.etcDemoMode = etcDemoMode;
    }
    
    public synchronized boolean isEtcDemoMode() {
        return this.etcDemoMode;
    }
    
    public synchronized void setPOIValueList(final LIValuelist poiValueList) {
        this.poiValueList = poiValueList;
    }
    
    public synchronized void setPOIValueListCount(final long poiValueListCount) {
        this.poiValueListCount = poiValueListCount;
    }
    
    public synchronized LIValuelist getPOIValueList() {
        return this.poiValueList;
    }
    
    public synchronized long getPOIValueListCount() {
        return this.poiValueListCount;
    }
    
    public synchronized void setRgStreetList(final NavRouteListData[] rgStreetList) {
        this.rgStreetList = rgStreetList;
    }
    
    public synchronized void setRgDetailedStreetList(final NavRouteListData[] rgDetailedStreetList) {
        this.rgDetailedStreetList = rgDetailedStreetList;
    }
    
    public synchronized NavRouteListData[] getRgDetailedStreetList() {
        return this.rgDetailedStreetList;
    }
    
    public synchronized void setCalculatedRoutes(final CalculatedRouteListElement[] rgCalculatedRoutes) {
        this.rgCalculatedRoutes = rgCalculatedRoutes;
    }
    
    public synchronized CalculatedRouteListElement[] getCalculatedRoutes() {
        return this.rgCalculatedRoutes;
    }
    
    public synchronized void setIndexOfCalculatedRoutes(final int indexOfCalculatedRoutes) {
        this.indexOfCalculatedRoutes = indexOfCalculatedRoutes;
    }
    
    public synchronized int getIndexOfCalculatedRoutes() {
        return this.indexOfCalculatedRoutes;
    }
    
    public synchronized NavRouteListData[] getRgStreetList() {
        return this.rgStreetList;
    }
    
    public synchronized void setRmPersistentRoute(final Route rmPersistentRoute) {
        this.rmPersistentRoute = rmPersistentRoute;
    }
    
    public synchronized Route getRmPersistentRoute() {
        return this.rmPersistentRoute;
    }
    
    public synchronized void setRRDActive(final boolean rrdActive) {
        this.rrdActive = rrdActive;
    }
    
    public synchronized boolean isRRDActive() {
        return this.rrdActive;
    }
    
    public synchronized Location getTransformedLocation() {
        return this.transformedLocation;
    }
    
    public synchronized void setTransformedLocation(final Location transformedLocation) {
        this.transformedLocation = transformedLocation;
    }
    
    public synchronized Location getDetailedLocation() {
        return this.detailedLocation;
    }
    
    public synchronized void setDetailedLocation(final Location detailedLocation) {
        this.detailedLocation = detailedLocation;
    }
    
    public synchronized void setAfaRequestAudio(final boolean afaRequestAudio) {
        this.afaRequestAudio = afaRequestAudio;
    }
    
    public synchronized boolean isAfaRequestAudio() {
        return this.afaRequestAudio;
    }
    
    public synchronized void setAfaSpeaking(final boolean afaSpeaking) {
        this.afaSpeaking = afaSpeaking;
    }
    
    public synchronized boolean isAfaSpeaking() {
        return this.afaSpeaking;
    }
    
    public synchronized void setRgTimeToNextDestination(final long timeToNextDestination) {
        this.timeToNextDestination = timeToNextDestination;
    }
    
    public synchronized long getRgTimeToNextDestination() {
        return this.timeToNextDestination;
    }
    
    public synchronized void setRGIString(final short[] rgiString) {
        this.rgiString = rgiString;
    }
    
    public synchronized short[] getRGIString() {
        return this.rgiString;
    }
    
    public synchronized void setRmRouteGet(final Route rmRouteGet) {
        this.rmRouteGet = rmRouteGet;
    }
    
    public synchronized Route getRmRouteGet() {
        return this.rmRouteGet;
    }
    
    public long getAddedRouteId() {
        return this.addedRouteId;
    }
    
    public void setAddedRouteId(final long addedRouteId) {
        this.addedRouteId = addedRouteId;
    }
    
    public synchronized PosPosition getSoPosPosition() {
        return this.soPosPosition;
    }
    
    public synchronized void setSoPosPosition(final PosPosition soPosPosition) {
        this.soPosPosition = soPosPosition;
    }
    
    public synchronized void setSoPosPositionDescription(final Location soPosPositionDescription) {
        this.soPosPositionDescription = soPosPositionDescription;
    }
    
    public synchronized Location getSoPosPositionDescription() {
        return this.soPosPositionDescription;
    }
    
    public synchronized void setSoPosPositionCountryAbbreviation(final String soPosPositionCountryAbbreviation) {
        this.soPosPositionCountryAbbreviation = soPosPositionCountryAbbreviation;
    }
    
    public synchronized String getSoPosPositionCountryAbbreviation() {
        return this.soPosPositionCountryAbbreviation;
    }
    
    public synchronized void setLanguage(final String language) {
        this.language = language;
    }
    
    public synchronized String getLanguage() {
        return this.language;
    }
    
    public synchronized void setAvailableLanguages(final String[] availableLanguages) {
        this.availableLanguages = availableLanguages;
    }
    
    public synchronized String[] getAvailableLanguages() {
        return this.availableLanguages;
    }
    
    public synchronized void setRgDestinationInfo(final NavRouteListData[] rgDestinationInfo) {
        this.rgDestinationInfo = rgDestinationInfo;
    }
    
    public synchronized NavRouteListData[] getRgDestinationInfo() {
        return this.rgDestinationInfo;
    }
    
    public synchronized void setNavstateOfOperation(final int navstateOfOperation) {
        this.navstateOfOperation = navstateOfOperation;
    }
    
    public synchronized int getNavstateOfOperation() {
        return this.navstateOfOperation;
    }
    
    public synchronized void setSoHeight(final int soHeight) {
        this.soHeight = soHeight;
    }
    
    public synchronized int getSoHeight() {
        return this.soHeight;
    }
    
    public synchronized void setSoSatellites(final int soSatellites) {
        this.soSatellites = soSatellites;
    }
    
    public synchronized int getSoSatellites() {
        return this.soSatellites;
    }
    
    public synchronized void setRgDistanceToNextDestination(final long rgDistanceToNextDestination) {
        this.rgDistanceToNextDestination = rgDistanceToNextDestination;
    }
    
    public synchronized long getRgDistanceToNextDestination() {
        return this.rgDistanceToNextDestination;
    }
    
    public synchronized void setDistanceToNextManeuver(final DistanceToNextManeuver distanceToNextManeuver) {
        this.distanceToNextManeuver = distanceToNextManeuver;
    }
    
    public synchronized DistanceToNextManeuver getDistanceToNextManeuver() {
        return this.distanceToNextManeuver;
    }
    
    public synchronized void setLiIsStreetNameInCityAvailable(final boolean liIsStreetNameInCityAvailable) {
        this.liIsStreetNameInCityAvailable = liIsStreetNameInCityAvailable;
    }
    
    public synchronized boolean isLiIsStreetNameInCityAvailable() {
        return this.liIsStreetNameInCityAvailable;
    }
    
    public synchronized void setRgTimeAfaToDestination(final long rgTimeAfaToDestination) {
        this.rgTimeAfaToDestination = rgTimeAfaToDestination;
    }
    
    public synchronized long getRgTimeAfaToDestination() {
        return this.rgTimeAfaToDestination;
    }
    
    public synchronized void setTryBestMatchResultData(final TryBestMatchResultData tryBestMatchResultData) {
        this.tryBestMatchResultData = tryBestMatchResultData;
    }
    
    public synchronized TryBestMatchResultData getTryBestMatchResultData() {
        return this.tryBestMatchResultData;
    }
    
    public synchronized void setRgAirDistanceToNextDestination(final long rgAirDistanceToNextDestination) {
        this.rgAirDistanceToNextDestination = rgAirDistanceToNextDestination;
    }
    
    public synchronized long getRgAirDistanceToNextDestination() {
        return this.rgAirDistanceToNextDestination;
    }
    
    public synchronized void setEtcMetricSystem(final int etcMetricSystem) {
        this.etcMetricSystem = etcMetricSystem;
    }
    
    public synchronized int getEtcMetricSystem() {
        return this.etcMetricSystem;
    }
    
    public synchronized void setNavMedia(final String[] navMedia) {
        this.navMedia = navMedia;
    }
    
    public synchronized String[] getNavMedia() {
        return this.navMedia;
    }
    
    public synchronized void setEtcConfigBase(final String etcConfigBase) {
        this.etcConfigBase = etcConfigBase;
    }
    
    public synchronized String getEtcConfigBase() {
        return this.etcConfigBase;
    }
    
    static {
        DSIResponseContainer.instance = null;
    }
}
