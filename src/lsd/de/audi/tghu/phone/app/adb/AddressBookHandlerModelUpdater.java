// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.phone.app.adb;

import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.IntegerListCell;
import org.dsi.ifc.addressbook.ADBPhoneData;
import de.audi.tghu.phone.app.ModelAccess;
import de.audi.tghu.addressbook.app.common.ADBUtils;
import org.dsi.ifc.addressbook.ADBEntry;
import de.audi.atip.log.LogChannel;
import de.audi.tghu.phone.app.PhoneModelBank;

class AddressBookHandlerModelUpdater
{
    private PhoneModelBank modelBank;
    private LogChannel log;
    
    public AddressBookHandlerModelUpdater(final PhoneModelBank modelBank, final LogChannel log) {
        this.modelBank = modelBank;
        this.log = log;
    }
    
    public void updateEntryModels(final ADBEntry adbEntry) {
        this.modelBank.telMemAdrNumSubtitleLabel.setText(adbEntry.generalDescription);
        this.modelBank.adrTypeChoice.setValue(ADBUtils.getEntryTypeChoiceModelValue((int)adbEntry.entryType));
        this.modelBank.adrNameLabel.setText(adbEntry.generalDescription);
        ADBUtils.fillTelNumberList(adbEntry, this.modelBank.telMemAdrNumTelNumberList);
        this.modelBank.telMemSaveAdrFormNameTextfield.setText1(adbEntry.personalData.lastName);
        this.modelBank.telMemSaveAdrFormFirstNameTextfield.setText1(adbEntry.personalData.firstName);
        this.modelBank.telMemSaveAdrFormTypeChoice.setValue(0);
        this.modelBank.telMemSaveAdrFormCategoryChoice.setValue(0);
        adbEntry.phoneData[AddressBookHandler.getInstance().getCurrentPhoneNumberIndex()].type = 10L;
        this.modelBank.telMemSaveAdrFormDefaultNumberChoice.setValue(0);
        this.modelBank.telMemSaveAdrFormNameEmptyChoice.setValue(ADBUtils.isEmpty(adbEntry.personalData.lastName) ? 1 : 0);
        this.modelBank.telMemSaveAdrEntryIsLocalChoice.setValue((adbEntry.entryType == 0L) ? 1 : 0);
        this.modelBank.telMemSaveAdrPhoneNumberFreeChoice.setValue(ADBUtils.isEmpty(adbEntry.phoneData[4].number) ? 1 : 0);
        if (AddressBookHandler.getInstance().getMode() == 3) {
            if (!ADBUtils.isEmpty(adbEntry.phoneData[0].number) && ADBUtils.isEmpty(adbEntry.phoneData[1].number)) {
                ModelAccess.getModels().mailboxNumberSpeller.setText(adbEntry.phoneData[0].number);
            }
        }
        else if (AddressBookHandler.getInstance().getMode() == 4 && !ADBUtils.isEmpty(adbEntry.phoneData[0].number) && ADBUtils.isEmpty(adbEntry.phoneData[1].number)) {
            ModelAccess.getModels().smsNumberSpeller.setText(adbEntry.phoneData[0].number);
        }
        if (AddressBookHandler.getInstance().getMode() == 5 && !ADBUtils.isEmpty(adbEntry.phoneData[0].number) && ADBUtils.isEmpty(adbEntry.phoneData[1].number)) {
            ModelAccess.getModels().smsServiceCenterSpeller.setText(adbEntry.phoneData[0].number);
        }
    }
    
    public void updateNumEditModels(final ADBPhoneData adbPhoneData, final boolean value) {
        this.modelBank.adrNumberTextfield.setText1(ADBUtils.woNull(adbPhoneData.number));
        this.modelBank.adrNumberTypeChoice.setValue(ADBUtils.getModelTypeFromEntryPhoneType((int)adbPhoneData.type));
        this.modelBank.adrCategoryChoice.setValue(ADBUtils.getModelCategoryFromEntryPhoneType((int)adbPhoneData.type));
        this.modelBank.adrStdNumberChoice.setValue(value ? 1 : 0);
    }
    
    public void updateCallListStatus(final boolean[] array) {
        if (array == null || array.length != 4) {
            this.log.log(10000, 198085, array);
            return;
        }
        final int length = this.modelBank.telMemAdrImportSelectionList.getLength();
        for (int i = 0; i < array.length; ++i) {
            if (i < length) {
                this.modelBank.telMemAdrImportSelectionList.setCell(i, 1, new IntegerListCell((int)(array[i] ? 1 : 0)));
            }
        }
    }
}
