/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.addressbook.app;

import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.LongListCell;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.atip.hmi.modelaccess.ListModelApp;
import de.audi.atip.log.LogChannel;
import de.audi.tghu.addressbook.app.AddressBookApplication;
import de.audi.tghu.addressbook.app.AddressBookModelBank;
import de.audi.tghu.addressbook.app.common.ADBUtils;
import org.dsi.ifc.addressbook.ADBAddressData;
import org.dsi.ifc.addressbook.ADBDataSet;
import org.dsi.ifc.addressbook.ADBEntry;
import org.dsi.ifc.addressbook.ADBNavigationData;
import org.dsi.ifc.addressbook.ADBPhoneData;
import org.dsi.ifc.navigation.Location;

public class AddressBookModelUpdater {
    private static AddressBookModelUpdater instanceRef;
    private AddressBookModelBank modelBank;
    public static final int MAIN_LIST_BUFFER_SIZE = 10;
    public LogChannel log;

    private AddressBookModelUpdater() {
        instanceRef = this;
        this.modelBank = AddressBookApplication.getInstance().getModelBank();
        this.log = AddressBookApplication.getInstance().getLog();
    }

    public static AddressBookModelUpdater getInstance() {
        if (instanceRef == null) {
            return new AddressBookModelUpdater();
        }
        return instanceRef;
    }

    public void updateAddressEntry(ADBEntry aDBEntry) {
        this.updateAddressEntry(aDBEntry, true);
    }

    public void updateAddressEntry(ADBEntry aDBEntry, boolean bl) {
        if (bl) {
            this.modelBank.adrDetailMainEntryIsLocalChoice.setValue(aDBEntry.entryType == 0L ? 1 : 0);
        }
        this.modelBank.adrDetailMainSubtitleIconChoice.setValue(ADBUtils.getEntryTypeChoiceModelValue((int)aDBEntry.entryType));
        this.modelBank.adrDetailSubtitleLabel.setText(ADBUtils.woNull(aDBEntry.getGeneralDescription()));
        this.modelBank.adrDetailMainGDNameLabel.setText(ADBUtils.woNull(aDBEntry.getPersonalData().getLastName()));
        this.modelBank.adrDetailMainGDForenameLabel.setText(ADBUtils.woNull(aDBEntry.getPersonalData().getFirstName()));
        this.modelBank.adrEditFormNameTextfield.setText1(ADBUtils.woNull(aDBEntry.getPersonalData().getLastName()));
        this.modelBank.adrEditFormPhoneticNameTextfield.setText1(ADBUtils.woNull(aDBEntry.getPersonalData().getLastNameSnd()));
        this.modelBank.adrEditFormFirstnameTextfield.setText1(ADBUtils.woNull(aDBEntry.getPersonalData().getFirstName()));
        this.modelBank.adrEditFormPhoneticVNameTextfield.setText1(ADBUtils.woNull(aDBEntry.getPersonalData().getFirstNameSnd()));
        this.modelBank.adrDetailMainGDEmailLabel.setText(ADBUtils.woNull(aDBEntry.messagingData[0].email));
        this.modelBank.adrEditFormEMailTextfield.setText1(ADBUtils.woNull(aDBEntry.messagingData[0].email));
        this.modelBank.adrDetailMainGDWebAddressLabel.setText(ADBUtils.woNull(aDBEntry.messagingData[0].url));
        this.modelBank.adrEditFormWebsiteTextfield.setText1(ADBUtils.woNull(aDBEntry.messagingData[0].url));
        this.modelBank.adrDetailMainPhonenumberAvailableChoice.setValue(ADBUtils.isEmpty(aDBEntry.phoneData[0].number) ? 0 : 1);
        ADBUtils.fillTelNumberList(aDBEntry, this.modelBank.adrDetailMainTelNumberList);
        ADBUtils.fillTelNumberList(aDBEntry, this.modelBank.adrEditFormTelMainTelNumberList);
        this.modelBank.adrDetailMainVoiceTagEntriesVisibleChoice.setValue(aDBEntry.voiceTagID == -1 ? 0 : 1);
        this.modelBank.adrCurrentEntryTelephoneNumberAvailableChoice.setValue(ADBUtils.isEmpty(aDBEntry.phoneData[0].number) ? 0 : 1);
        boolean bl2 = false;
        if (!ADBUtils.isEmptyLocation(aDBEntry.navigationData[0].naviLocation)) {
            this.modelBank.adrDetailMainBNavDestCityLabel.setText(AddressBookApplication.getInstance().getNaviGateway().getLocationTitle(aDBEntry.navigationData[0].naviLocation));
            this.modelBank.adrDetailMainNavDestBusinessAvailableChoice.setValue(1);
            bl2 = true;
        } else {
            this.modelBank.adrDetailMainBNavDestCityLabel.setText("");
            this.modelBank.adrDetailMainNavDestBusinessAvailableChoice.setValue(0);
        }
        if (!ADBUtils.isEmptyLocation(aDBEntry.navigationData[1].naviLocation)) {
            this.modelBank.adrDetailMainPNavDestCityLabel.setText(AddressBookApplication.getInstance().getNaviGateway().getLocationTitle(aDBEntry.navigationData[1].naviLocation));
            this.modelBank.adrDetailMainNavDestPrivateAvailableChoice.setValue(1);
            bl2 = true;
        } else {
            this.modelBank.adrDetailMainPNavDestCityLabel.setText("");
            this.modelBank.adrDetailMainNavDestPrivateAvailableChoice.setValue(0);
        }
        this.modelBank.adrCurrentEntryNavDestinationAvailableChoice.setValue(bl2 ? 1 : 0);
        this.updateAdrEditFormNavModels();
        boolean bl3 = ADBUtils.hasPostalAddressForDisplayInAdrDetailScreen(aDBEntry.addressData[0]);
        this.modelBank.adrDetailMainPostAdrBusinessAvailableChoice.setValue(bl3 ? 1 : 0);
        this.modelBank.adrDetailMainBPostAdrCityLabel.setText(ADBUtils.getFirstDisplayLineOfPostalAddress(aDBEntry.addressData[0]));
        this.modelBank.adrDetailMainBPostAdrStreetLabel.setText(ADBUtils.getSecondDisplayLineOfPostalAddress(aDBEntry.addressData[0]));
        boolean bl4 = ADBUtils.hasPostalAddressForDisplayInAdrDetailScreen(aDBEntry.addressData[1]);
        this.modelBank.adrDetailMainPostAdrPrivateAvailableChoice.setValue(bl4 ? 1 : 0);
        this.modelBank.adrDetailMainPPostAdrCityLabel.setText(ADBUtils.getFirstDisplayLineOfPostalAddress(aDBEntry.addressData[1]));
        this.modelBank.adrDetailMainPPostAdrStreetLabel.setText(ADBUtils.getSecondDisplayLineOfPostalAddress(aDBEntry.addressData[1]));
        this.updateAdrEditFormPostModels();
        AddressBookModelUpdater.getInstance().updateAdrEditFormTelDetailModels();
        this.modelBank.adrDetailMainBDCompanyLabel.setText(ADBUtils.woNull(aDBEntry.personalData.organizationName));
        this.modelBank.adrEditFormCompanyTextfield.setText1(ADBUtils.woNull(aDBEntry.personalData.organizationName));
        this.modelBank.adrDetailMainBDPositionLabel.setText(ADBUtils.woNull(aDBEntry.personalData.position));
        this.modelBank.adrEditFormPositionTextfield.setText1(ADBUtils.woNull(aDBEntry.personalData.position));
        if (ADBUtils.isEmpty(aDBEntry.personalData.position) && ADBUtils.isEmpty(aDBEntry.personalData.organizationName) && ADBUtils.isEmpty(aDBEntry.messagingData[0].email) && ADBUtils.isEmpty(aDBEntry.messagingData[0].url)) {
            this.modelBank.adrDetailMainGeneralDataAvailableChoice.setValue(0);
        } else {
            this.modelBank.adrDetailMainGeneralDataAvailableChoice.setValue(1);
        }
    }

    public void updateAdrEditFormTelDetailModels() {
        ADBPhoneData aDBPhoneData = AddressBookApplication.getInstance().getCurrentlyEditedPhoneNumber();
        this.modelBank.adrEditFormTelDetailSubtitleChoice.setValue(ADBUtils.isEmpty(aDBPhoneData.number) ? 0 : 1);
        this.modelBank.adrEditFormTelDetailNumberTextfield.setText1(ADBUtils.woNull(aDBPhoneData.number));
        this.modelBank.adrDetailEditTelSpeller.setText(ADBUtils.woNull(aDBPhoneData.number));
        this.modelBank.adrDetailEditTelSpellerModelAsia.setText(ADBUtils.woNull(aDBPhoneData.number));
        this.modelBank.adrEditFormTelDetailDefaultNumberChoice.setValue(AddressBookApplication.getInstance().getCurrentEntry().preferedNumber == AddressBookApplication.getInstance().getCurrentlyEditedPhoneNumberIndex() ? 1 : 0);
        this.modelBank.adrEditFormTelDetailNumberTypeChoice.setValue(ADBUtils.getModelTypeFromEntryPhoneType((int)aDBPhoneData.type));
        this.modelBank.adrEditFormTelDetailNumberCategoryChoice.setValue(ADBUtils.getModelCategoryFromEntryPhoneType((int)aDBPhoneData.type));
    }

    public void updateAdrEditFormPostModels() {
        ADBAddressData aDBAddressData = AddressBookApplication.getInstance().getCurrentlyEditedAddress();
        this.modelBank.adrEditFormPostMainCountryTextfield.setText1(aDBAddressData.country);
        this.modelBank.adrEditFormPostMainRegionTextfield.setText1(aDBAddressData.region);
        this.modelBank.adrEditFormPostMainPostCodeTextfield.setText1(aDBAddressData.postalCode);
        this.modelBank.adrEditFormPostMainCityTextfield.setText1(aDBAddressData.locality);
        this.modelBank.adrEditFormPostMainStreetTextfield.setText1(aDBAddressData.street);
        this.modelBank.adrEditFormPostSubtitleChoice.setValue(AddressBookApplication.getInstance().getCurrentlyEditedAddressType());
        this.modelBank.adrEditFormPostMainValidChoice.setValue(ADBUtils.isAddressSet(aDBAddressData) ? 1 : 0);
    }

    public void updateAdrEditFormNavModels() {
        AddressBookApplication addressBookApplication = AddressBookApplication.getInstance();
        ADBNavigationData aDBNavigationData = addressBookApplication.getCurrentEntry().navigationData[addressBookApplication.getCurrentlyEditedNavTarget()];
        Location location = aDBNavigationData.naviLocation;
        if (ADBUtils.isEmptyLocation(location)) {
            this.modelBank.adrEditNavMainDestinationLabel.setText("");
            this.modelBank.adrEditNavMainAsTopDestinationChoice.setValue(0);
            this.modelBank.adrEditNavDeleteSubtitleLabel.setText("");
            this.modelBank.adrEditNavMainAddDestinationButton.setStatus(1);
            this.modelBank.adrEditNavMainChangeDestinationButton.setStatus(0);
        } else {
            String string = AddressBookApplication.getInstance().getNaviGateway().getLocationTitle(location);
            this.modelBank.adrEditNavMainDestinationLabel.setText(string);
            this.modelBank.adrEditNavMainAsTopDestinationChoice.setValue(aDBNavigationData.topDestination ? 1 : 0);
            this.modelBank.adrEditNavDeleteSubtitleLabel.setText(string);
            this.modelBank.adrEditNavMainAddDestinationButton.setStatus(0);
            this.modelBank.adrEditNavMainChangeDestinationButton.setStatus(1);
        }
        ADBNavigationData aDBNavigationData2 = addressBookApplication.getCurrentEntry().navigationData[addressBookApplication.getCurrentlyEditedNavTarget() == 0 ? 1 : 0];
        boolean bl = addressBookApplication.isNewTopDestEntryAvailable() || aDBNavigationData.topDestination || aDBNavigationData2.topDestination;
        this.modelBank.adrNewTopDestEntryAvailableChoice.setValue(bl ? 1 : 0);
    }

    public void updateVoiceTagList(ListModelApp listModelApp, ADBDataSet[] aDBDataSetArray) {
        listModelApp.beginTransaction();
        listModelApp.setMaxRows(aDBDataSetArray.length);
        listModelApp.clear();
        for (int i = 0; i < aDBDataSetArray.length; ++i) {
            listModelApp.addRow(new ListCell[]{new IntegerListCell(ADBUtils.getEntryTypeChoiceModelValue((int)aDBDataSetArray[i].entryType)), new TextListCell(aDBDataSetArray[i].generalDescription), new IntegerListCell(aDBDataSetArray[i].voiceTagID), new LongListCell(aDBDataSetArray[i].entryID)});
        }
        listModelApp.endTransaction();
    }

    public void updateCallListStatus(boolean[] blArray) {
        if (blArray == null || blArray.length != 4) {
            this.log.log(10000, 458754, (Object)blArray);
            return;
        }
        int n = this.modelBank.adrEditFormTelImportSelectionList.getLength();
        for (int i = 0; i < blArray.length; ++i) {
            if (!(i >= n)) {
                this.modelBank.adrEditFormTelImportSelectionList.setCell(i, 1, new IntegerListCell(blArray[i] ? 1 : 0));
            }
        }
    }
}

