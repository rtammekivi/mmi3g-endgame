/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app;

import de.audi.tghu.navi.app.AddressInputRouteListener;
import de.audi.tghu.navi.app.NaviModelBank;
import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.RouteListener;
import de.audi.tghu.navi.app.SetupListener;
import de.audi.tghu.navi.app.StoredListener;
import de.audi.tghu.navi.app.guidance.GuidanceListener;
import de.audi.tghu.navi.app.li.AddressInputDynamicDataListener;
import de.audi.tghu.navi.app.li.AddressInputStaticElementListener;
import de.audi.tghu.navi.app.offroad.OffroadBTListener;
import de.audi.tghu.navi.app.offroad.OffroadListener;
import de.audi.tghu.navi.app.offroad.OffroadWPListener;
import de.audi.tghu.navi.app.poi.POIInputListener;
import de.audi.tghu.navi.app.poi.POISpellCityListener;
import de.audi.tghu.navi.app.poi.POISpellPOIByNameListener;
import de.audi.tghu.navi.app.poi.POISpellPhonenumberListener;
import de.audi.tghu.navi.app.poi.PetrolStationHMIListener;
import de.audi.tghu.navi.app.slidinglist.StreetFirstListRow;

public class HMIListenerManager {
    private static HMIListenerManager instance = null;
    private AddressInputStaticElementListener addressInputStaticElementListener = null;
    private AddressInputDynamicDataListener addressInputDynamicDataListener = null;
    private AddressInputRouteListener addressInputRouteListener = null;
    private StoredListener storedListener = null;
    private GuidanceListener guidanceListener = null;
    private RouteListener routeListener = null;
    private POIInputListener poiInputListener = null;
    private POISpellCityListener poiSpellCityListener = null;
    private POISpellPhonenumberListener poiSpellPhonenumberListener = null;
    private POISpellPOIByNameListener poiSpellPOIByNameListener = null;
    private PetrolStationHMIListener petrolStationHMIListener = null;
    private OffroadListener offroadListener = null;
    private OffroadWPListener offroadWPListener = null;
    private OffroadBTListener offroadBTListener = null;
    private SetupListener setupListener = null;

    private HMIListenerManager() {
        this.setAddressInputStaticElementListener();
        this.setAddressInputDynamicDataListener();
        this.setAddressInputRouteListener();
        this.setStoredListener();
        this.setGuidanceListener();
        this.setRouteListener();
        this.setPOIInputListener();
        this.setPOISpellCityListener();
        this.setPOISpellPhonenumberListener();
        this.setPOISpellPOIByNameListener();
        this.setPetrolStationHMIListener();
        this.setOffroadListener();
        this.setSetupListener();
    }

    public static HMIListenerManager getInstance() {
        if (instance == null) {
            instance = new HMIListenerManager();
        }
        return instance;
    }

    private void setOffroadListener() {
        this.offroadListener = new OffroadListener();
        this.offroadBTListener = new OffroadBTListener();
        this.offroadWPListener = new OffroadWPListener();
        NaviModelBank naviModelBank = Navigation.getModelBank();
        naviModelBank.navOffrEnterButton.setButtonListener(this.offroadListener);
        naviModelBank.navOffrLeaveButton.setButtonListener(this.offroadListener);
        naviModelBank.navOffrBTStartRecordingButton.setButtonListener(this.offroadBTListener);
        naviModelBank.navOffrBTStopRecordingButton.setButtonListener(this.offroadBTListener);
        naviModelBank.navOffrBTStoreButton.setButtonListener(this.offroadBTListener);
        naviModelBank.navOffrBTDiscardButton.setButtonListener(this.offroadBTListener);
        naviModelBank.navOffrBTRenameTraceButton.setButtonListener(this.offroadBTListener);
        naviModelBank.navOffrBTStartBacktraceFromStartButton.setButtonListener(this.offroadBTListener);
        naviModelBank.navOffrBTStartBacktraceFromCurrentPositionButton.setButtonListener(this.offroadBTListener);
        naviModelBank.navOffrBTStartTraceFromStartButton.setButtonListener(this.offroadBTListener);
        naviModelBank.navOffrBTStartTraceFromCurrentPostitionButton.setButtonListener(this.offroadBTListener);
        naviModelBank.navOffrBTStoreButton.setButtonListener(this.offroadBTListener);
        naviModelBank.navOffrBTDiscardButton.setButtonListener(this.offroadBTListener);
        naviModelBank.navOffrBTAbortBacktraceButton.setButtonListener(this.offroadBTListener);
        naviModelBank.navOffrBTAbortTraceButton.setButtonListener(this.offroadBTListener);
        naviModelBank.navOffrBTLoadList.setListListener(this.offroadBTListener);
        naviModelBank.navOffrBTLoadList.setMaxColumns(2);
        naviModelBank.navOffrBTDeleteList.setListListener(this.offroadBTListener);
        naviModelBank.navOffrBTDeleteList.setMaxColumns(2);
        naviModelBank.navOffrBTRenameTraceSpeller.setSpellerListener(this.offroadBTListener);
        naviModelBank.navOffrBTStoreSpeller.setSpellerListener(this.offroadBTListener);
        naviModelBank.navOffrWPAddWaypointButton.setButtonListener(this.offroadWPListener);
        naviModelBank.navOffrWPAddWaypointDestinationButton.setButtonListener(this.offroadWPListener);
        naviModelBank.navOffrWPDiscardTourButton.setButtonListener(this.offroadWPListener);
        naviModelBank.navOffrWPRenameTourButton.setButtonListener(this.offroadWPListener);
        naviModelBank.navOffrWPStartRouteGuidanceButton.setButtonListener(this.offroadWPListener);
        naviModelBank.navOffrWPStopRecordingButton.setButtonListener(this.offroadWPListener);
        naviModelBank.navOffrWPStopRouteGuidanceButton.setButtonListener(this.offroadWPListener);
        naviModelBank.navOffrWPStoreTourButton.setButtonListener(this.offroadWPListener);
        naviModelBank.navOffrWPDeleteList.setListListener(this.offroadWPListener);
        naviModelBank.navOffrWPLoadList.setListListener(this.offroadWPListener);
        naviModelBank.navOffrWPWaypointAlreadyReachedList.setListListener(this.offroadWPListener);
        naviModelBank.navOffrWPWaypointList.setListListener(this.offroadWPListener);
        naviModelBank.navOffrWPDeleteList.setMaxColumns(2);
        naviModelBank.navOffrWPLoadList.setMaxColumns(2);
        naviModelBank.navOffrWPWaypointAlreadyReachedList.setMaxColumns(3);
        naviModelBank.navOffrWPWaypointList.setMaxColumns(3);
        naviModelBank.navOffrWPCurrentWaypointMoveList.setMaxColumns(3);
        naviModelBank.navOffrWPRenameTourSpeller.setMaxLength(30);
        naviModelBank.navOffrWPStoreSpeller.setMaxLength(30);
        naviModelBank.navOffrWPRenameTourSpeller.setSpellerListener(this.offroadWPListener);
        naviModelBank.navOffrWPStoreSpeller.setSpellerListener(this.offroadWPListener);
        naviModelBank.navOffrWPCurrentWaypointAsStartpointButton.setButtonListener(this.offroadWPListener);
        naviModelBank.navOffrWPCurrentWaypointDeleteYesButton.setButtonListener(this.offroadWPListener);
        naviModelBank.navOffrWPCurrentWaypointDisableButton.setButtonListener(this.offroadWPListener);
        naviModelBank.navOffrWPCurrentWaypointEditButton.setButtonListener(this.offroadWPListener);
        naviModelBank.navOffrWPCurrentWaypointIsLastChoice.setButtonListener(this.offroadWPListener);
        naviModelBank.navOffrWPCurrentWaypointMoveButton.setButtonListener(this.offroadWPListener);
        naviModelBank.navOffrWPCurrentWaypointMoveList.setListListener(this.offroadWPListener);
        naviModelBank.navOffrWPCurrentWaypointNextButton.setButtonListener(this.offroadWPListener);
        naviModelBank.navOffrWPCurrentWaypointRenameButton.setButtonListener(this.offroadWPListener);
        naviModelBank.navOffrWPCurrentWaypointRenameSpeller.setSpellerListener(this.offroadWPListener);
        naviModelBank.navOffrWPStartRecordingButton.setButtonListener(this.offroadWPListener);
    }

    private void setSetupListener() {
        this.setupListener = new SetupListener();
        NaviModelBank naviModelBank = Navigation.getModelBank();
        naviModelBank.demoModeChoice.setChoiceListener(this.setupListener);
        naviModelBank.navSetupSpeechNotesChoice.setChoiceListener(this.setupListener);
        naviModelBank.navSetupSpeechNotesBasicChoice.setChoiceListener(this.setupListener);
        naviModelBank.navSetupSpeechTelChoice.setChoiceListener(this.setupListener);
        naviModelBank.navSetupPosMenuGapChoice.setChoiceListener(this.setupListener);
        naviModelBank.navSetupPosConfirmOKButton.setButtonListener(this.setupListener);
        naviModelBank.navSetupLastDestMainDeleteSingleButton.setButtonListener(this.setupListener);
        naviModelBank.navSetupLastDestAllConfirmDeleteButton.setButtonListener(this.setupListener);
        naviModelBank.navSetupPModeSetPosButton.setButtonListener(this.setupListener);
        naviModelBank.navSetupPosMenuAsDestinationButton.setButtonListener(this.setupListener);
    }

    private void setAddressInputStaticElementListener() {
        this.addressInputStaticElementListener = new AddressInputStaticElementListener();
        NaviModelBank naviModelBank = Navigation.getModelBank();
        naviModelBank.cityZIPTextfield.setButtonListener(this.addressInputStaticElementListener);
        naviModelBank.streetTextfield.setButtonListener(this.addressInputStaticElementListener);
        naviModelBank.houseNumberTextfield.setButtonListener(this.addressInputStaticElementListener);
        naviModelBank.countryTextfield.setButtonListener(this.addressInputStaticElementListener);
        naviModelBank.crossingTextfield.setButtonListener(this.addressInputStaticElementListener);
        naviModelBank.emptyTextfield.setButtonListener(this.addressInputStaticElementListener);
        naviModelBank.navDestFormGeoposTextfield.setButtonListener(this.addressInputStaticElementListener);
        naviModelBank.navDestMainFormEnterGeoposButton.setButtonListener(this.addressInputStaticElementListener);
        naviModelBank.navAddDestFormCountryTextfield.setButtonListener(this.addressInputStaticElementListener);
        naviModelBank.navAddDestFormCityZIPTextfield.setButtonListener(this.addressInputStaticElementListener);
        naviModelBank.navAddDestFormStreetTextfield.setButtonListener(this.addressInputStaticElementListener);
        naviModelBank.navAddDestFormHouseNumberTextfield.setButtonListener(this.addressInputStaticElementListener);
        naviModelBank.navAddDestFormCrossingTextfield.setButtonListener(this.addressInputStaticElementListener);
        naviModelBank.navAddDestFormGeoposTextfield.setButtonListener(this.addressInputStaticElementListener);
        naviModelBank.navAddDestFormEnterGeoposButton.setButtonListener(this.addressInputStaticElementListener);
        naviModelBank.navEditStreetSelCitySlidingList.setListListener(this.addressInputStaticElementListener);
        naviModelBank.navCityFollowupStreetButton.setButtonListener(this.addressInputStaticElementListener);
        naviModelBank.navStreetFollowupHnButton.setButtonListener(this.addressInputStaticElementListener);
        naviModelBank.navCityFollowupCenterButton.setButtonListener(this.addressInputStaticElementListener);
        naviModelBank.navCityFollowupSubcenterButton.setButtonListener(this.addressInputStaticElementListener);
        naviModelBank.navDestCityFollowupCitypartsButton.setButtonListener(this.addressInputStaticElementListener);
        naviModelBank.navStreetFollowupCenterButton.setButtonListener(this.addressInputStaticElementListener);
        naviModelBank.navStreetFollowupCrossingButton.setButtonListener(this.addressInputStaticElementListener);
        naviModelBank.navEditStreetSelCityAllCitiesButton.setButtonListener(this.addressInputStaticElementListener);
        naviModelBank.navCityFollowupInputMapButton.setButtonListener(this.addressInputStaticElementListener);
        naviModelBank.navSetupPosMenuCountryTextfield.setButtonListener(this.addressInputStaticElementListener);
        naviModelBank.navSetupPosMenuCityZIPTextfield.setButtonListener(this.addressInputStaticElementListener);
        naviModelBank.navSetupPosMenuCrossingTextfield.setButtonListener(this.addressInputStaticElementListener);
        naviModelBank.navSetupPosMenuHousenumberTextfield.setButtonListener(this.addressInputStaticElementListener);
        naviModelBank.navSetupPosMenuStreetTextfield.setButtonListener(this.addressInputStaticElementListener);
        naviModelBank.adrEditNavDestFormCountryTextfield.setButtonListener(this.addressInputStaticElementListener);
        naviModelBank.adrEditNavDestFormCityZIPTextfield.setButtonListener(this.addressInputStaticElementListener);
        naviModelBank.adrEditNavDestFormStreetTextfield.setButtonListener(this.addressInputStaticElementListener);
        naviModelBank.adrEditNavDestFormHousenumberTextfield.setButtonListener(this.addressInputStaticElementListener);
        naviModelBank.adrEditNavDestFormCrossingTextfield.setButtonListener(this.addressInputStaticElementListener);
        naviModelBank.adrEditNavDestFormGeoposTextfield.setButtonListener(this.addressInputStaticElementListener);
        naviModelBank.navDestEditGeoposMetrics.setMetricsListener(this.addressInputStaticElementListener);
        naviModelBank.navEditStreetSelCitySlidingList.setMaxColumns(StreetFirstListRow.getMaxColumns());
        naviModelBank.navMapMixedList.setMaxColumns(30);
        naviModelBank.navDestMainFormTopxList.setMaxColumns(3);
        naviModelBank.navSDSTopXList.setMaxColumns(3);
    }

    private void setAddressInputDynamicDataListener() {
        this.addressInputDynamicDataListener = new AddressInputDynamicDataListener();
        NaviModelBank naviModelBank = Navigation.getModelBank();
        naviModelBank.cityMatchspeller.setSpellerListener(this.addressInputDynamicDataListener);
        naviModelBank.navDestEditStreetAfterCityMatchspeller.setSpellerListener(this.addressInputDynamicDataListener);
        naviModelBank.crossMatchspeller.setSpellerListener(this.addressInputDynamicDataListener);
        naviModelBank.housenumberMatchspeller.setSpellerListener(this.addressInputDynamicDataListener);
        naviModelBank.navDestSelStreetAmbCityMatchspeller.setSpellerListener(this.addressInputDynamicDataListener);
        naviModelBank.navDestCityFollowUpPartsMatchspeller.setSpellerListener(this.addressInputDynamicDataListener);
        naviModelBank.cityMatchspeller.setMaxLength(128);
        naviModelBank.navDestEditStreetAfterCityMatchspeller.setMaxLength(128);
        naviModelBank.crossMatchspeller.setMaxLength(128);
        naviModelBank.housenumberMatchspeller.setMaxLength(128);
        naviModelBank.navDestSelStreetAmbCityMatchspeller.setMaxLength(128);
        naviModelBank.navDestCityFollowUpPartsMatchspeller.setMaxLength(128);
        naviModelBank.countryList.setListListener(this.addressInputDynamicDataListener);
        naviModelBank.navSelectCitySlidingList.setListListener(this.addressInputDynamicDataListener);
        naviModelBank.navSelectAmbCitySlidingList.setListListener(this.addressInputDynamicDataListener);
        naviModelBank.navSelectAmbStreetSlidingList.setListListener(this.addressInputDynamicDataListener);
        naviModelBank.navSelectStreetSlidingList.setListListener(this.addressInputDynamicDataListener);
        naviModelBank.navSelectHnSlidingList.setListListener(this.addressInputDynamicDataListener);
        naviModelBank.crossSlidingList.setListListener(this.addressInputDynamicDataListener);
        naviModelBank.navDestCityFollowupCenterSlidingList.setListListener(this.addressInputDynamicDataListener);
        naviModelBank.navDestSelAmbZipSlidingList.setListListener(this.addressInputDynamicDataListener);
        naviModelBank.navDestSelStreetAmbCitySlidingList.setListListener(this.addressInputDynamicDataListener);
        naviModelBank.navDestSelStreetAmbCityChoiceSlidingList.setListListener(this.addressInputDynamicDataListener);
        naviModelBank.countryList.setMaxColumns(2);
        naviModelBank.countryList.setMaxRows(128);
        naviModelBank.crossSlidingList.setMaxColumns(4);
        naviModelBank.navDestCityFollowupCenterSlidingList.setMaxColumns(4);
        naviModelBank.navSelectCitySlidingList.setMaxColumns(4);
        naviModelBank.navDestEditStreetAfterCityList.setMaxColumns(4);
        naviModelBank.navDestSelStreetAmbCitySlidingList.setMaxColumns(4);
        naviModelBank.navDestSelStreetAmbCityChoiceSlidingList.setMaxColumns(4);
        naviModelBank.navSelectAmbCitySlidingList.setMaxColumns(4);
        naviModelBank.navSelectAmbStreetSlidingList.setMaxColumns(4);
        naviModelBank.navSelectStreetSlidingList.setMaxColumns(4);
        naviModelBank.navSelectHnSlidingList.setMaxColumns(4);
        naviModelBank.navDestSelAmbZipSlidingList.setMaxColumns(4);
        naviModelBank.navEditCrossPreviewList.setMaxColumns(4);
        naviModelBank.navDestCityFollowUpPartsPreviewList.setMaxColumns(4);
        naviModelBank.navEditCitynamePreviewList.setMaxColumns(4);
        naviModelBank.navDestEditStreetAfterCityList.setMaxColumns(4);
        naviModelBank.navDestSelStreetAmbCityPreviewList.setMaxColumns(4);
        naviModelBank.navEditHnPreviewList.setMaxColumns(4);
    }

    private void setAddressInputRouteListener() {
        this.addressInputRouteListener = new AddressInputRouteListener();
        NaviModelBank naviModelBank = Navigation.getModelBank();
        naviModelBank.navDestMainFormAddDestButton.setButtonListener(this.addressInputRouteListener);
        naviModelBank.navAddDestFormAddDestButton.setButtonListener(this.addressInputRouteListener);
        naviModelBank.navRouteplanDestFormAddDestButton.setButtonListener(this.addressInputRouteListener);
        naviModelBank.navRouteplanDestFormDeleteDestButton.setButtonListener(this.addressInputRouteListener);
        naviModelBank.navRouteplanDestDeleteAllDeleteYesButton.setButtonListener(this.addressInputRouteListener);
        naviModelBank.navRouteplanDestPosFullDeleteYesButton.setButtonListener(this.addressInputRouteListener);
        naviModelBank.navRouteplanDestPosFullDeleteNoButton.setButtonListener(this.addressInputRouteListener);
        naviModelBank.navRouteplanDestPosFullTimerButton.setButtonListener(this.addressInputRouteListener);
        naviModelBank.navRPStageMainChangeDestButton.setButtonListener(this.addressInputRouteListener);
        naviModelBank.navRPStageMainDeleteDestButton.setButtonListener(this.addressInputRouteListener);
        naviModelBank.navRPStageMainMoveDestButton.setButtonListener(this.addressInputRouteListener);
        naviModelBank.navRPStageMainRepeatDestButton.setButtonListener(this.addressInputRouteListener);
        naviModelBank.navRPStageMainInfoList.setListListener(this.addressInputRouteListener);
        naviModelBank.navRPStageDeleteYESButton.setButtonListener(this.addressInputRouteListener);
        naviModelBank.navRPStageMoveDestList.setListListener(this.addressInputRouteListener);
        naviModelBank.navRouteplanDestFormList.setListListener(this.addressInputRouteListener);
        naviModelBank.navRouteplanDestPosList.setListListener(this.addressInputRouteListener);
        naviModelBank.navRouteplanDestReachedList.setListListener(this.addressInputRouteListener);
        naviModelBank.navRouteplanDestDeleteList.setListListener(this.addressInputRouteListener);
        naviModelBank.navRouteplanDestFormList.setMaxColumns(5);
        naviModelBank.navRouteplanDestReachedList.setMaxColumns(5);
        naviModelBank.navRouteplanDestPosList.setMaxColumns(5);
        naviModelBank.navRouteplanDestDeleteList.setMaxColumns(5);
        naviModelBank.navRPStageMoveDestList.setMaxColumns(5);
        naviModelBank.navRPStageMainInfoList.setMaxColumns(3);
    }

    private void setStoredListener() {
        this.storedListener = new StoredListener();
        NaviModelBank naviModelBank = Navigation.getModelBank();
        naviModelBank.memLastDestList.setListListener(this.storedListener);
        naviModelBank.memLastDestDeleteList.setListListener(this.storedListener);
        naviModelBank.navMemRouteLoadList.setListListener(this.storedListener);
        naviModelBank.navMemRouteDelList.setListListener(this.storedListener);
        naviModelBank.memLastDestList.setMaxColumns(4);
        naviModelBank.memLastDestDeleteList.setMaxColumns(4);
        naviModelBank.navMemRouteLoadList.setMaxColumns(2);
        naviModelBank.navMemRouteDelList.setMaxColumns(2);
        naviModelBank.navMemoryMainLastDestinationsButton.setButtonListener(this.storedListener);
        naviModelBank.navMemRouteSaveSpeller.setSpellerListener(this.storedListener);
        naviModelBank.navMemRouteSaveSpeller.setMaxLength(40);
    }

    private void setGuidanceListener() {
        this.guidanceListener = new GuidanceListener();
        NaviModelBank naviModelBank = Navigation.getModelBank();
        naviModelBank.demoModeButton.setButtonListener(this.guidanceListener);
        naviModelBank.normalModeButton.setButtonListener(this.guidanceListener);
        naviModelBank.navStartRouteButton.setButtonListener(this.guidanceListener);
        naviModelBank.navStopRouteButton.setButtonListener(this.guidanceListener);
        naviModelBank.navRouteplanDestFormStartRGButton.setButtonListener(this.guidanceListener);
        naviModelBank.navRouteplanDestFormStopRGButton.setButtonListener(this.guidanceListener);
    }

    private void setRouteListener() {
        this.routeListener = new RouteListener();
        NaviModelBank naviModelBank = Navigation.getModelBank();
        naviModelBank.navSetupAlternativeRouteCountChoice.setChoiceListener(this.routeListener);
        naviModelBank.navRouteOptionDynChoice.setChoiceListener(this.routeListener);
        naviModelBank.navRouteOptionFerryChoice.setChoiceListener(this.routeListener);
        naviModelBank.navRouteOptionHighwayChoice.setChoiceListener(this.routeListener);
        naviModelBank.navRouteOptionTollChoice.setChoiceListener(this.routeListener);
        naviModelBank.navRouteOptionWayChoice.setChoiceListener(this.routeListener);
        naviModelBank.navRouteOptionTunnelChoice.setChoiceListener(this.routeListener);
        naviModelBank.navRouteOptionVignetteChoice.setChoiceListener(this.routeListener);
        naviModelBank.navRouteOptionTrainChoice.setChoiceListener(this.routeListener);
        naviModelBank.navRouteOptionDayChoice.setChoiceListener(this.routeListener);
        naviModelBank.navRouteOptionYearChoice.setChoiceListener(this.routeListener);
    }

    private void setPOIInputListener() {
        this.poiInputListener = new POIInputListener();
    }

    private void setPOISpellCityListener() {
        this.poiSpellCityListener = new POISpellCityListener();
    }

    private void setPOISpellPhonenumberListener() {
        this.poiSpellPhonenumberListener = new POISpellPhonenumberListener();
    }

    private void setPOISpellPOIByNameListener() {
        this.poiSpellPOIByNameListener = new POISpellPOIByNameListener();
    }

    private void setPetrolStationHMIListener() {
        this.petrolStationHMIListener = new PetrolStationHMIListener();
    }

    public AddressInputRouteListener getAddressInputRouteListener() {
        return this.addressInputRouteListener;
    }

    public GuidanceListener getGuidanceListener() {
        return this.guidanceListener;
    }

    public AddressInputDynamicDataListener getAddressInputDynamicDataListener() {
        return this.addressInputDynamicDataListener;
    }

    public RouteListener getRouteListener() {
        return this.routeListener;
    }

    public StoredListener getStoredListener() {
        return this.storedListener;
    }

    public POIInputListener getPOIInputListener() {
        return this.poiInputListener;
    }

    public AddressInputStaticElementListener getAddressInputStaticElementListener() {
        return this.addressInputStaticElementListener;
    }

    public POISpellCityListener getPOISpellCityListener() {
        return this.poiSpellCityListener;
    }

    public POISpellPhonenumberListener getPOISpellPhonenumberListener() {
        return this.poiSpellPhonenumberListener;
    }

    public POISpellPOIByNameListener getPOISpellPOIByNameListener() {
        return this.poiSpellPOIByNameListener;
    }

    public PetrolStationHMIListener getPetrolStationHMIListener() {
        return this.petrolStationHMIListener;
    }

    public OffroadListener getOffroadListener() {
        return this.offroadListener;
    }

    public OffroadWPListener getOffroadWPListener() {
        return this.offroadWPListener;
    }

    public OffroadBTListener getOffroadBTListener() {
        return this.offroadBTListener;
    }

    public SetupListener getSetupListener() {
        return this.setupListener;
    }
}

