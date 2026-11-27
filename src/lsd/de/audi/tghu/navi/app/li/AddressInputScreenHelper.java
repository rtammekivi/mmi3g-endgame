/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.li;

import de.audi.atip.log.LogChannel;
import de.audi.tghu.navi.app.NaviModelBank;
import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.RouteManager;
import de.audi.tghu.navi.app.command.DSIResponseContainer;
import de.audi.tghu.navi.app.util.LocationFormatter;
import de.audi.tghu.navi.app.util.RouteUtil;
import de.audi.tghu.navi.app.util.ScreenUtil;
import de.audi.tghu.navi.app.util.Util;
import org.dsi.ifc.navigation.Location;

public class AddressInputScreenHelper {
    private static LogChannel logChannel = Navigation.getLogChannel();
    private NaviModelBank modelBank = Navigation.getModelBank();
    private static AddressInputScreenHelper instance;

    private AddressInputScreenHelper() {
    }

    public static AddressInputScreenHelper getInstance() {
        if (instance == null) {
            instance = new AddressInputScreenHelper();
        }
        return instance;
    }

    public void updateNavDestForm() {
        Location location = DSIResponseContainer.getInstance().getLiCurrentLD();
        int n = this.modelBank.navDestFormScreenChoice.getValue();
        logChannel.log(10000000, 263071, (Object)LocationFormatter.formatLocationShort(location), (long)n);
        this.evalLocationInfo(location, n);
        this.enableDisableInputFields(location, n);
    }

    private void evalLocationInfo(Location location, int n) {
        if (location == null) {
            return;
        }
        switch (n) {
            case 3: {
                this.evalLocationInfoSetup(location);
                break;
            }
            case 4: {
                this.evalLocationInfoADB(location);
                break;
            }
            default: {
                this.evalLocationInfoDest(location);
            }
        }
    }

    private void evalLocationInfoSetup(Location location) {
        logChannel.log(10000000, 263072);
        String string = LocationFormatter.formatCountry(location);
        String string2 = LocationFormatter.formatCityZipTextfield(location);
        String string3 = LocationFormatter.formatStreetTextfield(location);
        String string4 = LocationFormatter.formatHousenumber(location);
        String string5 = LocationFormatter.formatTownCenter(location);
        String string6 = LocationFormatter.formatJunction(location);
        this.modelBank.navDestFormTypeChoice.setValue(ScreenUtil.computeNDFTypeByLocation(location));
        this.modelBank.navSetupPosMenuCountryTextfield.setText1(string);
        this.modelBank.navSetupPosMenuCityZIPTextfield.setText1(string2);
        this.modelBank.navCityFollowupCityLabel.setText(string2);
        if (!Util.isEmpty(string5)) {
            this.modelBank.empty2Textfield.setText1(string5);
        }
        this.modelBank.navSetupPosMenuStreetTextfield.setText1(string3);
        this.modelBank.navStreetFollowupStreetLabel.setText(string3);
        this.modelBank.navSetupPosMenuHousenumberTextfield.setText1(string4);
        this.modelBank.navSetupPosMenuCrossingTextfield.setText1(string6);
    }

    private void evalLocationInfoADB(Location location) {
        logChannel.log(10000000, 263073);
        String string = LocationFormatter.formatCountry(location);
        String string2 = LocationFormatter.formatCityZipTextfield(location);
        String string3 = LocationFormatter.formatStreetTextfield(location);
        String string4 = LocationFormatter.formatHousenumber(location);
        String string5 = LocationFormatter.formatTownCenter(location);
        String string6 = LocationFormatter.formatJunction(location);
        String string7 = LocationFormatter.formatGeocoordinates(location);
        String string8 = LocationFormatter.formatPOIName(location);
        String string9 = LocationFormatter.formatPOICategory(location);
        int n = LocationFormatter.getIconRessourceID(location);
        this.modelBank.adrEditNavDestFormTypeChoice.setValue(ScreenUtil.computeNDFTypeByLocation(location));
        this.modelBank.adrEditNavDestFormCountryTextfield.setText1(string);
        this.modelBank.adrEditNavDestFormCityZIPTextfield.setText1(string2);
        this.modelBank.navCityFollowupCityLabel.setText(string2);
        if (!Util.isEmpty(string5)) {
            this.modelBank.empty2Textfield.setText1(string5);
        }
        this.modelBank.adrEditNavDestFormStreetTextfield.setText1(string3);
        this.modelBank.navStreetFollowupStreetLabel.setText(string3);
        this.modelBank.adrEditNavDestFormHousenumberTextfield.setText1(string4);
        this.modelBank.adrEditNavDestFormCrossingTextfield.setText1(string6);
        this.modelBank.adrEditNavDestFormGeoposTextfield.setText1(string7);
        this.modelBank.adrEditNavDestFormPOITextfield.setTexts(string9, string8);
        this.modelBank.adrEditNavDestFormPOITextfield.setBitmapRessourceID(n);
    }

    private void evalLocationInfoDest(Location location) {
        logChannel.log(10000000, 263074);
        String string = LocationFormatter.formatCountry(location);
        String string2 = LocationFormatter.formatCityZipTextfield(location);
        String string3 = LocationFormatter.formatStreetTextfield(location);
        String string4 = LocationFormatter.formatHousenumber(location);
        String string5 = LocationFormatter.formatTownCenter(location);
        String string6 = LocationFormatter.formatJunction(location);
        String string7 = LocationFormatter.formatGeocoordinates(location);
        String string8 = LocationFormatter.formatPOIName(location);
        String string9 = LocationFormatter.formatPOICategory(location);
        int n = LocationFormatter.getIconRessourceID(location);
        int n2 = ScreenUtil.computeNDFTypeByLocation(location);
        this.modelBank.navDestFormTypeChoice.setValue(n2);
        this.modelBank.navAddDestFormTypeChoice.setValue(n2);
        if (this.isSingleDestinationMode()) {
            this.modelBank.countryTextfield.setText1(string);
            this.modelBank.cityZIPTextfield.setText1(string2);
            this.modelBank.navCityFollowupCityLabel.setText(string2);
            if (!Util.isEmpty(string5)) {
                this.modelBank.empty2Textfield.setText1(string5);
            }
            this.modelBank.streetTextfield.setText1(string3);
            this.modelBank.navStreetFollowupStreetLabel.setText(string3);
            this.modelBank.houseNumberTextfield.setText1(string4);
            this.modelBank.crossingTextfield.setText1(string6);
            this.modelBank.navDestFormGeoposTextfield.setText1(string7);
            this.modelBank.poiTextfield.setTexts(string9, string8);
            this.modelBank.poiTextfield.setBitmapRessourceID(n);
        } else {
            this.modelBank.navAddDestFormCountryTextfield.setText1(string);
            this.modelBank.navAddDestFormCityZIPTextfield.setText1(string2);
            this.modelBank.navCityFollowupCityLabel.setText(string2);
            if (!Util.isEmpty(string5)) {
                this.modelBank.empty2Textfield.setText1(string5);
            }
            this.modelBank.navAddDestFormStreetTextfield.setText1(string3);
            this.modelBank.navStreetFollowupStreetLabel.setText(string3);
            this.modelBank.navAddDestFormHouseNumberTextfield.setText1(string4);
            this.modelBank.navAddDestFormCrossingTextfield.setText1(string6);
            this.modelBank.navAddDestFormGeoposTextfield.setText1(string7);
            this.modelBank.navAddDestFormPoiTextfield.setTexts(string9, string8);
            this.modelBank.navAddDestFormPoiTextfield.setBitmapRessourceID(n);
        }
    }

    private void enableDisableInputFields(Location location, int n) {
        if (!DSIResponseContainer.getInstance().selectionCriterionAvailable(1)) {
            logChannel.log(100000, 263075);
        }
        switch (n) {
            case 3: {
                this.enableDisableInputFieldsSetup(location);
                break;
            }
            case 4: {
                this.enableDisableInputFieldsADB(location);
                break;
            }
            default: {
                this.enableDisableInputFieldsDest(location);
            }
        }
    }

    private void enableDisableInputFieldsDest(Location location) {
        logChannel.log(10000000, 263076);
        boolean zIsNavigable = location.isNavigable();
        boolean zIsLiIsStreetNameInCityAvailable = DSIResponseContainer.getInstance().isLiIsStreetNameInCityAvailable();
        boolean zSelectionCriterionAvailable = DSIResponseContainer.getInstance().selectionCriterionAvailable(4096);
        boolean zIsSingleDestinationMode = isSingleDestinationMode();
        if (zIsSingleDestinationMode) {
            this.modelBank.navDestFormCountryEnabledChoice.setValue(1);
            this.modelBank.navDestFormHousenumberEnabledChoice.setValue(DSIResponseContainer.getInstance().selectionCriterionAvailable(5) ? 1 : 0);
            this.modelBank.navStreetFollowupHnEnabledChoice.setValue(DSIResponseContainer.getInstance().selectionCriterionAvailable(5) ? 1 : 0);
            this.modelBank.navDestFormStreetEnabledChoice.setValue(DSIResponseContainer.getInstance().selectionCriterionAvailable(3) ? 1 : 0);
            this.modelBank.navDestFormEmptyStreetEnabledChoice.setValue((this.modelBank.streetTextfield.getText1() != null && this.modelBank.streetTextfield.getText1().length() > 0) ? 0 : 1);
            this.modelBank.navDestFormTowncenterEnabledChoice.setValue(DSIResponseContainer.getInstance().selectionCriterionAvailable(16) ? 1 : 0);
            this.modelBank.navDestFormTownEnabledChoice.setValue(DSIResponseContainer.getInstance().selectionCriterionAvailable(2) ? 1 : 0);
            this.modelBank.navDestFormStartEnabledChoice.setValue(zIsNavigable ? 1 : 0);
            this.modelBank.navStreetFollowupCrossingEnabledChoice.setValue(DSIResponseContainer.getInstance().selectionCriterionAvailable(4) ? 1 : 0);
            this.modelBank.navDestCityFollowupStreetAvailableChoice.setValue(zIsLiIsStreetNameInCityAvailable ? 1 : 0);
            this.modelBank.navPOIAvailableChoice.setValue(zSelectionCriterionAvailable ? 1 : 0);
        } else {
            this.modelBank.navAddDestFormCountryEnabledChoice.setValue(1);
            this.modelBank.navAddDestFormCrossroadEnabledChoice.setValue(DSIResponseContainer.getInstance().selectionCriterionAvailable(4) ? 1 : 0);
            this.modelBank.navAddDestFormHousenumberEnabledChoice.setValue(DSIResponseContainer.getInstance().selectionCriterionAvailable(5) ? 1 : 0);
            this.modelBank.navStreetFollowupHnEnabledChoice.setValue(DSIResponseContainer.getInstance().selectionCriterionAvailable(5) ? 1 : 0);
            this.modelBank.navAddDestFormStreetEnabledChoice.setValue(DSIResponseContainer.getInstance().selectionCriterionAvailable(3) ? 1 : 0);
            this.modelBank.navAddDestFormEmptyStreetEnabledChoice.setValue((this.modelBank.navAddDestFormStreetTextfield.getText1() != null && this.modelBank.navAddDestFormStreetTextfield.getText1().length() > 0) ? 0 : 1);
            this.modelBank.navAddDestFormTowncenterEnabledChoice.setValue(DSIResponseContainer.getInstance().selectionCriterionAvailable(16) ? 1 : 0);
            this.modelBank.navAddDestFormTownEnabledChoice.setValue(DSIResponseContainer.getInstance().selectionCriterionAvailable(2) ? 1 : 0);
            this.modelBank.navAddDestFormStartEnabledChoice.setValue(zIsNavigable ? 1 : 0);
            this.modelBank.navDestFormStartEnabledChoice.setValue(zIsNavigable ? 1 : 0);
            this.modelBank.navStreetFollowupCrossingEnabledChoice.setValue(DSIResponseContainer.getInstance().selectionCriterionAvailable(4) ? 1 : 0);
            this.modelBank.navDestCityFollowupStreetAvailableChoice.setValue(zIsLiIsStreetNameInCityAvailable ? 1 : 0);
            this.modelBank.navPOIAvailableChoice.setValue(zSelectionCriterionAvailable ? 1 : 0);
        }
        int i = 0;
        boolean z = (location != null && location.getTown() != null && location.getTown().length() > 0) ? true : false;
        if (DSIResponseContainer.getInstance().isRgActive() && zIsSingleDestinationMode) {
            i = 8;
        } else if (zIsNavigable) {
            i = 5;
        } else if (DSIResponseContainer.getInstance().selectionCriterionAvailable(5)) {
            i = 3;
        } else if (DSIResponseContainer.getInstance().selectionCriterionAvailable(4)) {
            i = 7;
        } else if ((DSIResponseContainer.getInstance().selectionCriterionAvailable(3) || DSIResponseContainer.getInstance().selectionCriterionAvailable(16)) && z) {
            i = 2;
        } else if (DSIResponseContainer.getInstance().selectionCriterionAvailable(2) || DSIResponseContainer.getInstance().selectionCriterionAvailable(6)) {
            i = 1;
        }
        if (zIsSingleDestinationMode) {
            this.modelBank.navDestFormCursorPosChoice.setValue(i);
        } else {
            this.modelBank.navAddDestFormCursorPosChoice.setValue(i);
        }
    }

    private void enableDisableInputFieldsSetup(Location location) {
        logChannel.log(10000000, 263077);
        boolean zIsNavigable = location.isNavigable();
        boolean zIsLiIsStreetNameInCityAvailable = DSIResponseContainer.getInstance().isLiIsStreetNameInCityAvailable();
        this.modelBank.navSetupPosMenuStreetEnabledChoice.setValue(DSIResponseContainer.getInstance().selectionCriterionAvailable(3) ? 1 : 0);
        this.modelBank.navSetupPosMenuCityZIPEnabledChoice.setValue(DSIResponseContainer.getInstance().selectionCriterionAvailable(2) ? 1 : 0);
        this.modelBank.navSetupPosMenuCrossingEnabledChoice.setValue(DSIResponseContainer.getInstance().selectionCriterionAvailable(4) ? 1 : 0);
        this.modelBank.navDestCityFollowupStreetAvailableChoice.setValue(zIsLiIsStreetNameInCityAvailable ? 1 : 0);
        this.modelBank.navStreetFollowupHnEnabledChoice.setValue(DSIResponseContainer.getInstance().selectionCriterionAvailable(5) ? 1 : 0);
        this.modelBank.navStreetFollowupCrossingEnabledChoice.setValue(DSIResponseContainer.getInstance().selectionCriterionAvailable(4) ? 1 : 0);
        this.modelBank.navSetupPosMenuPlaceInMapEnabledChoice.setValue(zIsNavigable ? 1 : 0);
        int i = 0;
        boolean z = (location != null && location.getTown() != null && location.getTown().length() > 0) ? true : false;
        if (zIsNavigable) {
            i = 5;
        } else if (DSIResponseContainer.getInstance().selectionCriterionAvailable(5)) {
            i = 3;
        } else if (DSIResponseContainer.getInstance().selectionCriterionAvailable(4)) {
            i = 7;
        } else if ((DSIResponseContainer.getInstance().selectionCriterionAvailable(3) || DSIResponseContainer.getInstance().selectionCriterionAvailable(16)) && z) {
            i = 2;
        } else if (DSIResponseContainer.getInstance().selectionCriterionAvailable(2) || DSIResponseContainer.getInstance().selectionCriterionAvailable(6)) {
            i = 1;
        }
        this.modelBank.navSetupPosMenuCursorPosChoice.setValue(i);
    }

    private void enableDisableInputFieldsADB(Location location) {
        logChannel.log(10000000, 263078);
        if (!DSIResponseContainer.getInstance().selectionCriterionAvailable(1)) {
            logChannel.log(100000, 263079);
        }
        boolean zIsLiIsStreetNameInCityAvailable = DSIResponseContainer.getInstance().isLiIsStreetNameInCityAvailable();
        boolean zSelectionCriterionAvailable = DSIResponseContainer.getInstance().selectionCriterionAvailable(4096);
        this.modelBank.adrEditNavDestFormCountryEnabledChoice.setValue(1);
        this.modelBank.adrEditNavDestFormHousenumberEnabledChoice.setValue(DSIResponseContainer.getInstance().selectionCriterionAvailable(5) ? 1 : 0);
        this.modelBank.adrEditNavDestFormStreetEnabledChoice.setValue(DSIResponseContainer.getInstance().selectionCriterionAvailable(3) ? 1 : 0);
        this.modelBank.navDestFormTowncenterEnabledChoice.setValue(DSIResponseContainer.getInstance().selectionCriterionAvailable(16) ? 1 : 0);
        this.modelBank.adrEditNavDestFormTownEnabledChoice.setValue(DSIResponseContainer.getInstance().selectionCriterionAvailable(2) ? 1 : 0);
        this.modelBank.adrNavStreetFollowupCrossingEnabledChoice.setValue(DSIResponseContainer.getInstance().selectionCriterionAvailable(4) ? 1 : 0);
        this.modelBank.adrNavCityFollowupStreetAvailableChoice.setValue(zIsLiIsStreetNameInCityAvailable ? 1 : 0);
        this.modelBank.adrNavCityFollowupPOIEnabledChoice.setValue(zSelectionCriterionAvailable ? 1 : 0);
        int i = 0;
        boolean z = (location != null && location.getTown() != null && location.getTown().length() > 0) ? true : false;
        if (DSIResponseContainer.getInstance().selectionCriterionAvailable(5)) {
            i = 3;
        } else if (DSIResponseContainer.getInstance().selectionCriterionAvailable(4)) {
            i = 7;
        } else if ((DSIResponseContainer.getInstance().selectionCriterionAvailable(3) || DSIResponseContainer.getInstance().selectionCriterionAvailable(16)) && z) {
            i = 2;
        } else if (DSIResponseContainer.getInstance().selectionCriterionAvailable(2) || DSIResponseContainer.getInstance().selectionCriterionAvailable(6)) {
            i = 1;
        }
        this.modelBank.adrEditNavDestFormCursorPosChoice.setValue(i);
    }

    public boolean isFirstStopoverAddActive() {
        int n = RouteUtil.getRouteLength(RouteManager.getInstance().getCurrentRoute());
        return n == 1 && ScreenUtil.isNDFScreenType(1);
    }

    public boolean isSingleDestinationMode() {
        if (RouteManager.getInstance().getCurrentRouteType() == 1) {
            return false;
        }
        int n = RouteUtil.getRouteLength(RouteManager.getInstance().getCurrentRoute());
        if (n == 0) {
            return true;
        }
        if (n == 1) {
            return !ScreenUtil.isNDFScreenType(1);
        }
        return false;
    }

    public boolean isNavDestFormEditActive() {
        return this.modelBank.navDestFormScreenChoice.getValue() == 0;
    }

    public boolean isTourplanDestinationChangeActive() {
        return this.modelBank.navDestFormScreenChoice.getValue() == 2;
    }

    public void setRefineByCity(boolean bl) {
        logChannel.log(10000000, "AddressInputStaticElementListener#setStreetinputMode() - refineByCity: %1", bl);
        this.modelBank.navStreetInputModeChoice.setValue(bl ? 1 : 0);
    }

    public boolean isRefineByCity() {
        return this.modelBank.navStreetInputModeChoice.getValue() == 1;
    }
}

