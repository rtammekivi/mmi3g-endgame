/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.addressbook.app;

import de.audi.atip.hmi.model.ButtonListener;
import de.audi.atip.hmi.model.ChoiceListener;
import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.ListListener;
import de.audi.atip.hmi.model.LongListCell;
import de.audi.atip.hmi.model.MatchSpellerListener;
import de.audi.atip.hmi.model.SpellerListener;
import de.audi.atip.hmi.model.SpellerListenerAsia;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.atip.hmi.modelaccess.ListModelApp;
import de.audi.atip.hmi.modelaccess.SpellerModelApp;
import de.audi.atip.hmi.modelaccess.SpellerModelAsiaApp;
import de.audi.atip.log.LogChannel;
import de.audi.atip.sysapp.SysConst;
import de.audi.tghu.addressbook.app.AddressBookApplication;
import de.audi.tghu.addressbook.app.AddressBookModelBank;
import de.audi.tghu.addressbook.app.AddressBookModelUpdater;
import de.audi.tghu.addressbook.app.PhoneGateway;
import de.audi.tghu.addressbook.app.common.ADBPhoneUtils;
import de.audi.tghu.addressbook.app.common.ADBUtils;
import de.audi.tghu.addressbook.app.common.AddressBookListRow;
import de.audi.tghu.addressbook.app.sds.AddressBookSDSHandler;
import de.audi.tghu.addressbook.app.sds.AddressBookSDSProxy;
import org.dsi.ifc.addressbook.ADBAddressData;
import org.dsi.ifc.addressbook.ADBDataSet;
import org.dsi.ifc.addressbook.ADBEntry;
import org.dsi.ifc.addressbook.ADBNavigationData;
import org.dsi.ifc.navigation.Location;

public class AddressBookViewListener
implements ButtonListener,
SpellerListener,
SpellerListenerAsia,
MatchSpellerListener,
ChoiceListener,
ListListener {
    public static final int EDIT_NAME = 1;
    public static final int EDIT_FIRST_NAME = 2;
    public static final int EDIT_EMAIL = 4;
    public static final int EDIT_WEBSITE = 5;
    public static final int EDIT_COMPANY = 6;
    public static final int EDIT_POSITION = 7;
    public static final int EDIT_COUNTRY = 8;
    public static final int EDIT_REGION = 9;
    public static final int EDIT_POSTCODE = 10;
    public static final int EDIT_CITY = 11;
    public static final int EDIT_STREET = 12;
    public static final int EDIT_NAME_PHONETIC = 13;
    public static final int EDIT_FIRST_NAME_PHONETIC = 14;
    private int currentEditField;
    private AddressBookApplication appAdr = AddressBookApplication.getInstance();
    private PhoneGateway phoneGateway = PhoneGateway.getInstance();
    private LogChannel log;
    private AddressBookModelBank modelBank;
    private int adrDetailMainTelNumberListFocus = -1;

    public AddressBookViewListener(LogChannel logChannel) {
        this.log = logChannel;
        this.modelBank = this.appAdr.getModelBank();
        this.modelBank.adrSKSECallButton.setButtonListener(this);
        this.modelBank.adrDetailSKSECallButton.setButtonListener(this);
        this.modelBank.adrSKSWNavigateButton.setButtonListener(this);
        this.modelBank.adrMainNewEntryButton.setButtonListener(this);
        this.modelBank.adrMainSearchEntryButton.setButtonListener(this);
        this.modelBank.adrSpellerMatchspeller.setSpellerListener(this);
        this.modelBank.adrSpellerMatchspeller.setMaxLength(64);
        this.modelBank.adrSpellerPreviewList.setListListener(this);
        this.modelBank.adrDetailMainCreateBusinessNavDestButton.setButtonListener(this);
        this.modelBank.adrDetailMainCreatePrivateNavDestButton.setButtonListener(this);
        this.modelBank.adrDetailMainEditDataButton.setButtonListener(this);
        this.modelBank.adrDetailDelDlgDeleteButton.setButtonListener(this);
        this.modelBank.adrDetailMainTelNumberList.setMaxColumns(2);
        this.modelBank.adrDetailMainTelNumberList.setListListener(this);
        this.modelBank.adrDetailMainPlaySpeechEntryButton.setButtonListener(this);
        this.modelBank.adrDetailMainDeleteSpeechEntryButton.setButtonListener(this);
        this.modelBank.adrNavCreateYesButton.setButtonListener(this);
        this.modelBank.adrTelMainList.setMaxColumns(2);
        this.modelBank.adrTelMainList.setListListener(this);
        this.modelBank.adrDetailMainCursorPosChoice.forceUpdate(true);
        this.modelBank.adrDetailEditNameSpeller.setSpellerListener(this);
        this.modelBank.adrDetailEditNameSpellerModelAsia.setSpellerListener(this);
        this.modelBank.adrEditFormNameTextfield.setButtonListener(this);
        this.modelBank.adrEditFormPhoneticNameTextfield.setButtonListener(this);
        this.modelBank.adrEditFormFirstnameTextfield.setButtonListener(this);
        this.modelBank.adrEditFormPhoneticVNameTextfield.setButtonListener(this);
        this.modelBank.adrEditFormEMailTextfield.setButtonListener(this);
        this.modelBank.adrEditFormWebsiteTextfield.setButtonListener(this);
        this.modelBank.adrEditFormCompanyTextfield.setButtonListener(this);
        this.modelBank.adrEditFormPositionTextfield.setButtonListener(this);
        this.modelBank.adrEditFormPostAdrBusinessButton.setButtonListener(this);
        this.modelBank.adrEditFormPostAdrPrivateButton.setButtonListener(this);
        this.modelBank.adrEditFormNavBusinessButton.setButtonListener(this);
        this.modelBank.adrEditFormNavPrivateButton.setButtonListener(this);
        this.modelBank.adrEditFormTelNumbersButton.setButtonListener(this);
        this.modelBank.adrEditFormTelMainTelNumberList.setMaxColumns(2);
        this.modelBank.adrEditFormTelMainTelNumberList.setListListener(this);
        this.modelBank.adrDetailEditTelSpeller.setSpellerListener(this);
        this.modelBank.adrDetailEditTelSpeller.setMinLength(0);
        this.modelBank.adrDetailEditTelSpeller.setMaxLength(40);
        this.modelBank.adrDetailEditTelSpellerModelAsia.setSpellerListener(this);
        this.modelBank.adrDetailEditTelSpellerModelAsia.setMinLength(0);
        this.modelBank.adrDetailEditTelSpellerModelAsia.setMaxLength(40);
        this.modelBank.adrEditFormTelMainNewNumberButton.setButtonListener(this);
        this.modelBank.adrEditFormTelDetailNumberTextfield.setButtonListener(this);
        this.modelBank.adrEditFormTelDetailDeleteButton.setButtonListener(this);
        this.modelBank.adrEditFormTelDetailNumberTypeChoice.setChoiceListener(this);
        this.modelBank.adrEditFormTelDetailNumberCategoryChoice.setChoiceListener(this);
        this.modelBank.adrEditFormTelDetailDefaultNumberChoice.setChoiceListener(this);
        this.modelBank.adrEditFormTelDeleteNum1DeleteYesButton.setButtonListener(this);
        this.modelBank.adrEditFormTelDeleteAll1DeleteYesButton.setButtonListener(this);
        this.modelBank.adrEditFormTelImportSelectionList.setMaxColumns(2);
        this.modelBank.adrEditFormTelImportSelectionList.setListListener(this);
        this.modelBank.adrEditFormTelImportSelectionList.addRow(new ListCell[]{new IntegerListCell(0), new IntegerListCell(1)});
        this.modelBank.adrEditFormTelImportSelectionList.addRow(new ListCell[]{new IntegerListCell(1), new IntegerListCell(1)});
        this.modelBank.adrEditFormTelImportSelectionList.addRow(new ListCell[]{new IntegerListCell(2), new IntegerListCell(1)});
        if (SysConst.getSysConst(28) == 1) {
            this.modelBank.adrEditFormTelImportSelectionList.addRow(new ListCell[]{new IntegerListCell(3), new IntegerListCell(1)});
        }
        this.modelBank.adrEditFormTelImportList.setMaxColumns(2);
        this.modelBank.adrEditFormTelImportList.setListListener(this);
        this.modelBank.adrEditFormPostMainCountryTextfield.setButtonListener(this);
        this.modelBank.adrEditFormPostMainRegionTextfield.setButtonListener(this);
        this.modelBank.adrEditFormPostMainPostCodeTextfield.setButtonListener(this);
        this.modelBank.adrEditFormPostMainCityTextfield.setButtonListener(this);
        this.modelBank.adrEditFormPostMainStreetTextfield.setButtonListener(this);
        this.modelBank.adrEditFormPostDelete1DeleteYesButton.setButtonListener(this);
        this.modelBank.adrNavMainBusinessButton.setButtonListener(this);
        this.modelBank.adrNavMainPrivateButton.setButtonListener(this);
        this.modelBank.adrEditNavMainAsTopDestinationChoice.setChoiceListener(this);
        this.modelBank.adrEditNavMainAddDestinationButton.setButtonListener(this);
        this.modelBank.adrEditNavMainChangeDestinationButton.setButtonListener(this);
        this.modelBank.adrEditNavDelete1DeleteYesButton.setButtonListener(this);
        this.modelBank.adrEditPostChangedStartTryBestMatchButton.setButtonListener(this);
    }

    public void keyPressed(int n) {
        switch (n) {
            case 70155:
            long l = this.appAdr.getLastEntryFocused();
            if (l != 0L) {
                this.appAdr.dialOnGetEntryResult();
                this.appAdr.triggerGetAddressEntry(this.appAdr.getLastEntryFocused());
                break;
            }
            this.log.log(10000, 458809);
            break;
            case 70197: {
                if (this.adrDetailMainTelNumberListFocus != -1) {
                    String string = ((TextListCell)this.modelBank.adrDetailMainTelNumberList.getCell(this.adrDetailMainTelNumberListFocus, 1)).getText();
                    this.phoneGateway.dialNumber(this.appAdr.getCurrentEntry().generalDescription, string, true);
                    this.appAdr.getModel(70197).fireEvent(0);
                    break;
                }
                if (this.modelBank.adrDetailMainTelNumberList.getLength() == 1) {
                    String string = ((TextListCell)this.modelBank.adrDetailMainTelNumberList.getCell(0, 1)).getText();
                    this.phoneGateway.dialNumber(this.appAdr.getCurrentEntry().generalDescription, string, true);
                    this.appAdr.getModel(70197).fireEvent(0);
                    break;
                }
                this.modelBank.adrDetailMainCursorPosChoice.setValue(0);
                break;
            }
            case 70156:
            long l2 = this.appAdr.getLastEntryFocused();
            if (this.appAdr.isAsiaVariant()) {
                if (l2 == 0L) {
                    this.log.log(10000, 458810);
                    return;
                }
                this.appAdr.setSkNavAsiaNavOnGetEntryResult();
                this.appAdr.triggerGetAddressEntry(this.appAdr.getLastEntryFocused());
                this.appAdr.getModel(n).fireEvent(0);
                break;
            }
            if (l2 == 0L) {
                this.modelBank.adrDetailMainNavDestBusinessAvailableChoice.setValue(0);
                this.modelBank.adrDetailMainNavDestPrivateAvailableChoice.setValue(0);
                this.appAdr.clearCurrentEntry();
            } else if (this.appAdr.getCurrentEntry() == null || l2 != this.appAdr.getCurrentEntry().entryID) {
                this.appAdr.triggerGetAddressEntry(this.appAdr.getLastEntryFocused());
            }
            this.appAdr.getModel(n).fireEvent(0);
            break;
            case 70133: {
                this.appAdr.triggerStartSpeller(0);
                this.appAdr.clearCurrentEntry();
                this.appAdr.getModel(n).fireEvent(0);
                break;
            }
            case 70131: {
                this.appAdr.createEntry();
                this.appAdr.getModel(n).fireEvent(0);
                break;
            }
            case 70025: {
                this.appAdr.setCurrentlyEditedNavTarget(0);
                if (this.modelBank.adrDetailMainNavDestBusinessAvailableChoice.getValue() == 0) {
                    if (this.appAdr.getCurrentEntry().entryType != 0L) {
                        this.appAdr.getCurrentEntry().entryID = 0L;
                    }
                    this.appAdr.getNaviGateway().registerHandler(this.appAdr, this.appAdr.getCurrentEntry(), (short)0);
                }
                this.appAdr.getModel(n).fireEvent(0);
                break;
            }
            case 70026: {
                this.appAdr.setCurrentlyEditedNavTarget(1);
                if (this.modelBank.adrDetailMainNavDestPrivateAvailableChoice.getValue() == 0) {
                    if (this.appAdr.getCurrentEntry().entryType != 0L) {
                        this.appAdr.getCurrentEntry().entryID = 0L;
                    }
                    this.appAdr.getNaviGateway().registerHandler(this.appAdr, this.appAdr.getCurrentEntry(), (short)1);
                }
                this.appAdr.getModel(n).fireEvent(0);
                break;
            }
            case 70192: {
                if (this.appAdr.getCurrentEntry().entryType != 0L) {
                    this.appAdr.getCurrentEntry().entryID = 0L;
                }
                this.appAdr.getNaviGateway().registerHandler(this.appAdr, this.appAdr.getCurrentEntry(), (short)this.appAdr.getCurrentlyEditedNavTarget());
                this.appAdr.getModel(n).fireEvent(0);
                break;
            }
            case 70029: {
                if (this.appAdr.getCurrentEntry().entryType != 0L) {
                    this.appAdr.getCurrentEntry().entryID = 0L;
                    this.appAdr.triggerCreateOrUpdateEntry(true);
                }
                this.appAdr.getModel(n).fireEvent(0);
                break;
            }
            case 70014: {
                this.appAdr.triggerDeleteEntry();
                this.appAdr.getModel(n).fireEvent(0);
                break;
            }
            case 70042: {
                AddressBookSDSProxy.getInstance().getSDSHandler().veReadout(this.appAdr.getCurrentEntry().voiceTagID, this.appAdr.getCurrentEntry().entryID);
                break;
            }
            case 70028: {
                AddressBookSDSProxy.getInstance().getSDSHandler().veDelete(this.appAdr.getCurrentEntry().voiceTagID);
                this.appAdr.getCurrentEntry().voiceTagID = -1;
                this.appAdr.triggerCreateOrUpdateEntry(this.appAdr.getCurrentEntry(), true);
                break;
            }
            case 70054: {
                this.modelBank.adrDetailEditNameSubtitleChoice.setValue(0);
                this.getEditNameSpellerModel().setMinLength(1);
                this.getEditNameSpellerModel().setMaxLength(40);
                if (SysConst.getSysConst(29) == 3) {
                    ((SpellerModelAsiaApp)this.getEditNameSpellerModel()).setText(this.appAdr.getCurrentEntry().getPersonalData().getLastName(), this.appAdr.getCurrentEntry().getPersonalData().getLastNameSnd());
                } else {
                    this.getEditNameSpellerModel().setText(this.appAdr.getCurrentEntry().getPersonalData().getLastName());
                }
                this.currentEditField = 1;
                this.appAdr.getModel(n).fireEvent(0);
                break;
            }
            case 70202: {
                this.modelBank.adrDetailEditNamePhoneticSubtitleChoice.setValue(0);
                this.getEditNameSpellerModel().setMinLength(0);
                this.getEditNameSpellerModel().setMaxLength(40);
                this.getEditNameSpellerModel().setText(this.appAdr.getCurrentEntry().getPersonalData().getLastNameSnd());
                this.currentEditField = 13;
                this.appAdr.getModel(n).fireEvent(0);
                break;
            }
            case 70053: {
                this.modelBank.adrDetailEditNameSubtitleChoice.setValue(1);
                this.getEditNameSpellerModel().setMinLength(0);
                this.getEditNameSpellerModel().setMaxLength(40);
                if (SysConst.getSysConst(29) == 3) {
                    ((SpellerModelAsiaApp)this.getEditNameSpellerModel()).setText(this.appAdr.getCurrentEntry().getPersonalData().getFirstName(), this.appAdr.getCurrentEntry().getPersonalData().getFirstNameSnd());
                } else {
                    this.getEditNameSpellerModel().setText(this.appAdr.getCurrentEntry().getPersonalData().getFirstName());
                }
                this.currentEditField = 2;
                this.appAdr.getModel(n).fireEvent(0);
                break;
            }
            case 70203: {
                this.modelBank.adrDetailEditNamePhoneticSubtitleChoice.setValue(1);
                this.getEditNameSpellerModel().setMinLength(0);
                this.getEditNameSpellerModel().setMaxLength(40);
                this.getEditNameSpellerModel().setText(this.appAdr.getCurrentEntry().getPersonalData().getFirstNameSnd());
                this.currentEditField = 14;
                this.appAdr.getModel(n).fireEvent(0);
                break;
            }
            case 70052: {
                this.modelBank.adrDetailEditNameSubtitleChoice.setValue(4);
                this.getEditNameSpellerModel().setMinLength(0);
                this.getEditNameSpellerModel().setMaxLength(64);
                this.getEditNameSpellerModel().setText(ADBUtils.woNull(this.appAdr.getCurrentEntry().messagingData[0].email));
                this.currentEditField = 4;
                this.appAdr.getModel(n).fireEvent(0);
                break;
            }
            case 70082: {
                this.modelBank.adrDetailEditNameSubtitleChoice.setValue(5);
                this.getEditNameSpellerModel().setMinLength(0);
                this.getEditNameSpellerModel().setMaxLength(64);
                this.getEditNameSpellerModel().setText(ADBUtils.woNull(this.appAdr.getCurrentEntry().messagingData[0].url));
                this.currentEditField = 5;
                this.appAdr.getModel(n).fireEvent(0);
                break;
            }
            case 70051: {
                this.modelBank.adrDetailEditNameSubtitleChoice.setValue(2);
                this.getEditNameSpellerModel().setMinLength(0);
                this.getEditNameSpellerModel().setMaxLength(30);
                this.getEditNameSpellerModel().setText(ADBUtils.woNull(this.appAdr.getCurrentEntry().personalData.organizationName));
                this.currentEditField = 6;
                this.appAdr.getModel(n).fireEvent(0);
                break;
            }
            case 70057: {
                this.modelBank.adrDetailEditNameSubtitleChoice.setValue(3);
                this.getEditNameSpellerModel().setMinLength(0);
                this.getEditNameSpellerModel().setMaxLength(40);
                this.getEditNameSpellerModel().setText(ADBUtils.woNull(this.appAdr.getCurrentEntry().personalData.position));
                this.currentEditField = 7;
                this.appAdr.getModel(n).fireEvent(0);
                break;
            }
            case 70058: {
                this.appAdr.setCurrentlyEditedAddress(0);
                AddressBookModelUpdater.getInstance().updateAdrEditFormPostModels();
                this.appAdr.getModel(n).fireEvent(0);
                break;
            }
            case 70059: {
                this.appAdr.setCurrentlyEditedAddress(1);
                AddressBookModelUpdater.getInstance().updateAdrEditFormPostModels();
                this.appAdr.getModel(n).fireEvent(0);
                break;
            }
            case 70055: {
                this.appAdr.setCurrentlyEditedNavTarget(0);
                AddressBookModelUpdater.getInstance().updateAdrEditFormNavModels();
                this.appAdr.getModel(n).fireEvent(0);
                break;
            }
            case 70056: {
                this.appAdr.setCurrentlyEditedNavTarget(1);
                AddressBookModelUpdater.getInstance().updateAdrEditFormNavModels();
                this.appAdr.getModel(n).fireEvent(0);
                break;
            }
            case 70196: {
                this.modelBank.adrEditFormTelMainTelNumberList.setSelected(-1);
                this.appAdr.getModel(n).fireEvent(0);
                break;
            }
            case 70080:
            int n2 = -1;
            for (int i = 0; i < 5; ++i) {
                if (ADBUtils.isEmpty(this.appAdr.getCurrentEntry().phoneData[i].number)) {
                    n2 = i;
                    break;
                }
            }
            if (n2 == -1) {
                this.log.log(10000, 458811);
                return;
            }
            this.appAdr.setCurrentlyEditedPhoneNumber(n2);
            AddressBookModelUpdater.getInstance().updateAdrEditFormTelDetailModels();
            this.modelBank.adrEditFormTelDetailNumberTypeChoice.setValue(0);
            this.modelBank.adrEditFormTelDetailNumberCategoryChoice.setValue(0);
            this.appAdr.getModel(n).fireEvent(0);
            break;
            case 70071: {
                this.appAdr.getModel(n).fireEvent(0);
                break;
            }
            case 70069: {
                this.appAdr.getCurrentlyEditedPhoneNumber().number = "";
                this.appAdr.getCurrentlyEditedPhoneNumber().type = 0L;
                if (this.appAdr.getCurrentEntry().preferedNumber == this.appAdr.getCurrentlyEditedPhoneNumberIndex()) {
                    this.appAdr.getCurrentEntry().preferedNumber = -1;
                }
                this.appAdr.triggerCreateOrUpdateEntry(false);
                this.appAdr.getModel(n).fireEvent(0);
                break;
            }
            case 70191: {
                this.modelBank.adrEditFormSubtitleLabel.setText(this.modelBank.adrEditFormTelDetailNumberTextfield.getText1());
                this.appAdr.getModel(n).fireEvent(0);
                break;
            }
            case 70068:
            ADBEntry aDBEntry = this.appAdr.getCurrentEntry();
            for (int i = 0; i < 5; ++i) {
                aDBEntry.phoneData[i].number = "";
                aDBEntry.phoneData[i].type = 0L;
            }
            aDBEntry.preferedNumber = -1;
            this.appAdr.triggerCreateOrUpdateEntry(false);
            this.appAdr.getModel(n).fireEvent(0);
            break;
            case 70062: {
                this.modelBank.adrDetailEditNameSubtitleChoice.setValue(6);
                this.getEditNameSpellerModel().setMinLength(0);
                this.getEditNameSpellerModel().setMaxLength(30);
                this.getEditNameSpellerModel().setText(this.appAdr.getCurrentlyEditedAddress().country);
                this.currentEditField = 8;
                this.appAdr.getModel(n).fireEvent(0);
                break;
            }
            case 70064: {
                this.modelBank.adrDetailEditNameSubtitleChoice.setValue(7);
                this.getEditNameSpellerModel().setMinLength(0);
                this.getEditNameSpellerModel().setMaxLength(30);
                this.getEditNameSpellerModel().setText(this.appAdr.getCurrentlyEditedAddress().region);
                this.currentEditField = 9;
                this.appAdr.getModel(n).fireEvent(0);
                break;
            }
            case 70063: {
                this.modelBank.adrDetailEditNameSubtitleChoice.setValue(8);
                this.getEditNameSpellerModel().setMinLength(0);
                this.getEditNameSpellerModel().setMaxLength(15);
                this.getEditNameSpellerModel().setText(this.appAdr.getCurrentlyEditedAddress().postalCode);
                this.currentEditField = 10;
                this.appAdr.getModel(n).fireEvent(0);
                break;
            }
            case 70061: {
                this.modelBank.adrDetailEditNameSubtitleChoice.setValue(9);
                this.getEditNameSpellerModel().setMinLength(0);
                this.getEditNameSpellerModel().setMaxLength(40);
                this.getEditNameSpellerModel().setText(this.appAdr.getCurrentlyEditedAddress().locality);
                this.currentEditField = 11;
                this.appAdr.getModel(n).fireEvent(0);
                break;
            }
            case 70065: {
                this.modelBank.adrDetailEditNameSubtitleChoice.setValue(10);
                this.getEditNameSpellerModel().setMinLength(0);
                this.getEditNameSpellerModel().setMaxLength(40);
                this.getEditNameSpellerModel().setText(this.appAdr.getCurrentlyEditedAddress().street);
                this.currentEditField = 12;
                this.appAdr.getModel(n).fireEvent(0);
                break;
            }
            case 70060:
            ADBAddressData aDBAddressData = this.appAdr.getCurrentlyEditedAddress();
            aDBAddressData.country = "";
            aDBAddressData.region = "";
            aDBAddressData.postalCode = "";
            aDBAddressData.locality = "";
            aDBAddressData.street = "";
            this.appAdr.triggerCreateOrUpdateEntry(false);
            this.appAdr.getModel(n).fireEvent(0);
            break;
            case 70137: {
                this.appAdr.getNaviGateway().navigateTo(this.appAdr.getCurrentEntry().navigationData[0].naviLocation, this.appAdr.getCurrentEntry().generalDescription);
                this.appAdr.getModel(n).fireEvent(0);
                break;
            }
            case 70138: {
                this.appAdr.getNaviGateway().navigateTo(this.appAdr.getCurrentEntry().navigationData[1].naviLocation, this.appAdr.getCurrentEntry().generalDescription);
                this.appAdr.getModel(n).fireEvent(0);
                break;
            }
            case 70086: {
                if (ADBUtils.isAddressSet(this.appAdr.getCurrentEntry().addressData[this.appAdr.getCurrentlyEditedNavTarget()])) {
                    this.appAdr.getNaviGateway().registerHandler(this.appAdr, this.appAdr.getCurrentEntry(), (short)this.appAdr.getCurrentlyEditedNavTarget());
                } else {
                    this.appAdr.getNaviGateway().registerHandler(this.appAdr, new Location());
                }
                this.appAdr.getModel(n).fireEvent(0);
                break;
            }
            case 70088: {
                this.appAdr.getNaviGateway().registerHandler(this.appAdr, this.appAdr.getCurrentEntry().navigationData[this.appAdr.getCurrentlyEditedNavTarget()].naviLocation);
                this.appAdr.getModel(n).fireEvent(0);
                break;
            }
            case 70084: {
                ADBNavigationData aDBNavigationData = this.appAdr.getCurrentEntry().navigationData[this.appAdr.getCurrentlyEditedNavTarget()];
                aDBNavigationData.geoPosition = "";
                aDBNavigationData.locality = "";
                aDBNavigationData.naviLocation = new Location();
                aDBNavigationData.street = "";
                aDBNavigationData.topDestination = false;
                this.appAdr.triggerCreateOrUpdateEntry(false);
                this.appAdr.getModel(n).fireEvent(0);
                break;
            }
            case 70090: {
                if (ADBUtils.isAddressSet(this.appAdr.getCurrentEntry().addressData[this.appAdr.getCurrentlyEditedAddressType()])) {
                    this.appAdr.getNaviGateway().registerHandler(this.appAdr, this.appAdr.getCurrentEntry(), (short)this.appAdr.getCurrentlyEditedAddressType());
                } else {
                    this.appAdr.getNaviGateway().registerHandler(this.appAdr, new Location());
                }
                this.appAdr.getModel(n).fireEvent(0);
                break;
            }
            default: {
                this.log.log(10000, 458812, (long)n);
            }
        }
    }

    public void keyReleased(int n) {
    }

    public void keyTyped(int n) {
        switch (n) {
            case 70015: 
            case 70208: {
                switch (this.currentEditField) {
                    case 1: {
                        this.appAdr.getCurrentEntry().getPersonalData().lastName = this.getEditNameSpellerModel().getText();
                        if (SysConst.getSysConst(29) == 3) {
                            this.appAdr.getCurrentEntry().getPersonalData().lastNameSnd = ((SpellerModelAsiaApp)this.getEditNameSpellerModel()).getPhonetic();
                        }
                        this.appAdr.triggerCreateOrUpdateEntry(true);
                        break;
                    }
                    case 13: {
                        this.appAdr.getCurrentEntry().getPersonalData().lastNameSnd = this.getEditNameSpellerModel().getText();
                        this.appAdr.triggerCreateOrUpdateEntry(true);
                        break;
                    }
                    case 2: {
                        this.appAdr.getCurrentEntry().getPersonalData().firstName = this.getEditNameSpellerModel().getText();
                        if (SysConst.getSysConst(29) == 3) {
                            this.appAdr.getCurrentEntry().getPersonalData().firstNameSnd = ((SpellerModelAsiaApp)this.getEditNameSpellerModel()).getPhonetic();
                        }
                        this.appAdr.triggerCreateOrUpdateEntry(true);
                        break;
                    }
                    case 14: {
                        this.appAdr.getCurrentEntry().getPersonalData().firstNameSnd = this.getEditNameSpellerModel().getText();
                        this.appAdr.triggerCreateOrUpdateEntry(true);
                        break;
                    }
                    case 4: {
                        this.appAdr.getCurrentEntry().messagingData[0].email = this.getEditNameSpellerModel().getText();
                        this.appAdr.triggerCreateOrUpdateEntry(false);
                        break;
                    }
                    case 5: {
                        this.appAdr.getCurrentEntry().messagingData[0].url = this.getEditNameSpellerModel().getText();
                        this.appAdr.triggerCreateOrUpdateEntry(false);
                        break;
                    }
                    case 6: {
                        this.appAdr.getCurrentEntry().personalData.organizationName = this.getEditNameSpellerModel().getText();
                        this.appAdr.triggerCreateOrUpdateEntry(false);
                        break;
                    }
                    case 7: {
                        this.appAdr.getCurrentEntry().personalData.position = this.getEditNameSpellerModel().getText();
                        this.appAdr.triggerCreateOrUpdateEntry(false);
                        break;
                    }
                    case 8: {
                        this.appAdr.getCurrentlyEditedAddress().country = this.getEditNameSpellerModel().getText();
                        this.appAdr.triggerCreateOrUpdateEntry(false);
                        break;
                    }
                    case 9: {
                        this.appAdr.getCurrentlyEditedAddress().region = this.getEditNameSpellerModel().getText();
                        this.appAdr.triggerCreateOrUpdateEntry(false);
                        break;
                    }
                    case 10: {
                        this.appAdr.getCurrentlyEditedAddress().postalCode = this.getEditNameSpellerModel().getText();
                        this.appAdr.triggerCreateOrUpdateEntry(false);
                        break;
                    }
                    case 11: {
                        this.appAdr.getCurrentlyEditedAddress().locality = this.getEditNameSpellerModel().getText();
                        this.appAdr.triggerCreateOrUpdateEntry(false);
                        break;
                    }
                    case 12: {
                        this.appAdr.getCurrentlyEditedAddress().street = this.getEditNameSpellerModel().getText();
                        this.appAdr.triggerCreateOrUpdateEntry(false);
                        break;
                    }
                    default: {
                        this.log.log(10000, 458813);
                    }
                }
                this.appAdr.getModel(n).fireEvent(0);
                break;
            }
            case 70017: 
            String string;
            case 70206: {
                string = ((SpellerModelApp)((Object)this.appAdr.getModel(n))).getText();
                if (string.length() == 0) {
                    this.modelBank.adrEditFormTelEditModeChoice.setValue(1);
                } else {
                    this.modelBank.adrEditFormTelDetailNumberTextfield.setText1(string);
                    this.modelBank.adrEditFormTelDetailSubtitleChoice.setValue(ADBUtils.isEmpty(string) ? 0 : 1);
                    this.appAdr.addUnsavedChange();
                    this.modelBank.adrEditFormTelEditModeChoice.setValue(0);
                }
                this.appAdr.getModel(n).fireEvent(0);
                break;
            }
            case 70183: {
                long l = ((LongListCell)this.modelBank.adrSpellerPreviewList.getCell(0, 2)).getValue();
                this.modelBank.getModel(n).setStatus(0);
                if (this.modelBank.adrSpellerMatchspeller.getMatchCount() == 1) {
                    this.appAdr.matchspellerWaitForDSIResponses(1);
                    this.appAdr.triggerGetAddressEntry(l);
                }
                AddressBookListRow addressBookListRow = new AddressBookListRow(new ADBDataSet(l, 0, 0L, "", 0, 0, 0, 0));
                AddressBookApplication.getInstance().getADBListHandler().itemFocused(0, addressBookListRow, 0, 0);
                this.appAdr.matchspellerWaitForDSIResponses(1);
                this.appAdr.triggerViewWindow(l, 3);
                this.appAdr.getModel(n).fireEvent(0);
                break;
            }
            case 70014: 
            case 70025: 
            case 70026: 
            case 70028: 
            case 70029: 
            case 70042: 
            case 70051: 
            case 70052: 
            case 70053: 
            case 70054: 
            case 70055: 
            case 70056: 
            case 70057: 
            case 70058: 
            case 70059: 
            case 70060: 
            case 70061: 
            case 70062: 
            case 70063: 
            case 70064: 
            case 70065: 
            case 70068: 
            case 70069: 
            case 70071: 
            case 70080: 
            case 70082: 
            case 70084: 
            case 70086: 
            case 70088: 
            case 70090: 
            case 70131: 
            case 70133: 
            case 70137: 
            case 70138: 
            case 70155: 
            case 70156: 
            case 70191: 
            case 70196: 
            case 70197: 
            case 70202: 
            case 70203: {
                break;
            }
            default: {
                this.log.log(10000, 458814, (long)n);
            }
        }
    }

    public void textChanged(int n, String string, char c) {
        switch (n) {
            case 70183: {
                if ("".equals(string)) {
                    this.appAdr.triggerStartSpeller(0);
                    break;
                }
                if (c == '\b') {
                    this.appAdr.triggerSpellerRemoveChar();
                    break;
                }
                this.appAdr.triggerSpellerAddChars(new String(new char[]{c}));
                break;
            }
            default: {
                this.log.log(10000, 458815, (long)n);
            }
        }
    }

    public void itemSelected(int n, int n2, int n3) {
        switch (n) {
            case 70184:
                long l = ((LongListCell)this.modelBank.adrSpellerPreviewList.getCell(n2, 2)).getValue();
                this.modelBank.adrSpellerMatchspeller.setStatus(0);
                this.appAdr.matchspellerWaitForDSIResponses(1);
                this.appAdr.triggerGetAddressEntry(l);
                AddressBookListRow addressBookListRow = new AddressBookListRow(new ADBDataSet(l, 0, 0L, "", 0, 0, 0, 0));
                AddressBookApplication.getInstance().getADBListHandler().itemFocused(0, addressBookListRow, 0, 0);
                this.appAdr.matchspellerWaitForDSIResponses(1);
                this.appAdr.triggerViewWindow(l, 3);
                this.modelBank.adrSpellerMatchspeller.setMatchCount(1, 0);
                this.modelBank.adrSpellerMatchspeller.fireEvent(0);
                break;
            case 70045: 
            case 70199: {
                this.itemSelectedADRTelMainList(n, n2, n3);
                break;
            }
            case 70081: {
                this.appAdr.setCurrentlyEditedPhoneNumber(n2);
                AddressBookModelUpdater.getInstance().updateAdrEditFormTelDetailModels();
                this.appAdr.getModel(n).fireEvent(0);
                break;
            }
            case 70073: {
                this.modelBank.adrEditFormTelDetailNumberTypeChoice.setValue(n2);
                this.appAdr.addUnsavedChange();
                break;
            }
            case 70072: {
                this.modelBank.adrEditFormTelDetailNumberCategoryChoice.setValue(n2);
                this.appAdr.addUnsavedChange();
                break;
            }
            case 70070: {
                this.modelBank.adrEditFormTelDetailDefaultNumberChoice.setValue(n2);
                this.appAdr.addUnsavedChange();
                break;
            }
            case 70078: {
                if (((IntegerListCell)this.modelBank.adrEditFormTelImportSelectionList.getCell(n2, 1)).getValue() == 1) {
                    switch (n2) {
                        case 0: {
                            ADBPhoneUtils.fillCallStackList(this.modelBank.adrEditFormTelImportList, this.phoneGateway.getCallListEntries(0), true);
                            this.modelBank.adrEditFormTelImportSubtitleChoice.setValue(0);
                            break;
                        }
                        case 1: {
                            ADBPhoneUtils.fillCallStackList(this.modelBank.adrEditFormTelImportList, this.phoneGateway.getCallListEntries(2), true);
                            this.modelBank.adrEditFormTelImportSubtitleChoice.setValue(1);
                            break;
                        }
                        case 2: {
                            ADBPhoneUtils.fillCallStackList(this.modelBank.adrEditFormTelImportList, this.phoneGateway.getCallListEntries(1), true);
                            this.modelBank.adrEditFormTelImportSubtitleChoice.setValue(2);
                            break;
                        }
                        case 3: {
                            ADBPhoneUtils.fillCallStackList(this.modelBank.adrEditFormTelImportList, this.phoneGateway.getCallListEntries(-1), true);
                            this.modelBank.adrEditFormTelImportSubtitleChoice.setValue(3);
                            break;
                        }
                        default: {
                            this.log.log(10000, 458816, (long)n2, (long)n);
                        }
                    }
                    this.appAdr.getModel(n).fireEvent(0);
                }
                break;
            }
            case 70076: {
                String string = ADBPhoneUtils.getNumber(this.modelBank.adrEditFormTelImportList, n2);
                this.modelBank.adrEditFormTelDetailNumberTextfield.setText1(string);
                this.modelBank.adrDetailEditTelSpeller.setText(ADBUtils.woNull(string));
                this.modelBank.adrDetailEditTelSpellerModelAsia.setText(ADBUtils.woNull(string));
                this.modelBank.adrEditFormTelDetailSubtitleChoice.setValue(ADBUtils.isEmpty(string) ? 0 : 1);
                this.appAdr.addUnsavedChange();
                this.appAdr.getModel(n).fireEvent(0);
                break;
            }
            case 70087: {
                this.modelBank.adrEditNavMainAsTopDestinationChoice.setValue(n2);
                this.appAdr.addUnsavedChange();
                break;
            }
            default: {
                this.log.log(10000, 458817, (long)n);
            }
        }
    }

    private void itemSelectedADRTelMainList(int n, int n2, int n3) {
        this.log.log(10000000, 458818, (long)n2);
        AddressBookSDSHandler addressBookSDSHandler = AddressBookSDSProxy.getInstance().getSDSHandler();
        boolean bl = addressBookSDSHandler.isSDSListLineSetActive();
        if (addressBookSDSHandler.isSDSActive() && !bl) {
            this.log.log(10000000, 458819);
            addressBookSDSHandler.itemSelected(n, n2, n3);
        } else {
            if (bl) {
                this.log.log(10000000, 458820);
            } else {
                this.log.log(10000000, 458821);
            }
            String string = ADBUtils.getTelNumberFromTelNumberList((ListModelApp)((Object)this.modelBank.getModel(n)), n2);
            if (!ADBUtils.isEmpty(string) && this.phoneGateway.phoneReady()) {
                this.phoneGateway.dialNumber(this.appAdr.getCurrentEntry().generalDescription, string, bl);
                this.appAdr.getModel(n).fireEvent(0);
            } else {
                this.log.log(100000, 458822);
            }
        }
    }

    public void itemFocused(int n, int n2, int n3) {
        switch (n) {
            case 70045: {
                this.adrDetailMainTelNumberListFocus = n2;
                this.log.log(10000000, 458823, (long)n2);
                break;
            }
            default:
        }
    }

    public void itemReleased(int n, int n2, int n3) {
    }

    public void textChanged(int n, String string) {
    }

    public void textChanged(int n, String string, String string2) {
    }

    public void textChanged(int n, String string, String string2, char c) {
    }

    public void commandPressed(int n, int n2) {
    }

    private SpellerModelApp getEditNameSpellerModel() {
        return this.appAdr.isAsiaVariant() ? this.modelBank.adrDetailEditNameSpellerModelAsia : this.modelBank.adrDetailEditNameSpeller;
    }
}

