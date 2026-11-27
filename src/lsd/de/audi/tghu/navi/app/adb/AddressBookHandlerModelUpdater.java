/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.adb;

import de.audi.tghu.addressbook.app.common.ADBUtils;
import de.audi.tghu.navi.app.NaviModelBank;
import de.audi.tghu.navi.app.adb.AddressBookHandler;
import org.dsi.ifc.addressbook.ADBEntry;

public class AddressBookHandlerModelUpdater {
    private NaviModelBank modelBank;
    private AddressBookHandler adbHandler;

    public AddressBookHandlerModelUpdater(NaviModelBank naviModelBank, AddressBookHandler addressBookHandler) {
        this.modelBank = naviModelBank;
        this.adbHandler = addressBookHandler;
    }

    public void updateEntryModels(ADBEntry aDBEntry) {
        this.modelBank.navDestTopNameLabel.setText(aDBEntry.generalDescription);
        this.modelBank.navMemAdrFormNameTextfield.setText1(aDBEntry.personalData.lastName);
        this.modelBank.navMemAdrFormForenameTextfield.setText1(aDBEntry.personalData.firstName);
        this.modelBank.navMemAdrFormValidEntryChoice.setValue(ADBUtils.isEmpty(aDBEntry.personalData.lastName) ? 0 : 1);
        this.modelBank.navMemAdrFormEntryIsLocalChoice.setValue(aDBEntry.entryType == 0L ? 1 : 0);
        this.modelBank.navMemAdrFormCategorieChoice.setValue(0);
        this.modelBank.navMemAdrFormVIDChoice.setValue(0);
        boolean bl = !ADBUtils.isEmptyLocation(aDBEntry.navigationData[0].naviLocation) && !ADBUtils.isEmptyLocation(aDBEntry.navigationData[1].naviLocation);
        this.modelBank.navMemAdrLoadEntryAmbiguousChoice.setValue(bl ? 1 : 0);
        this.modelBank.navDestinationTopxChoice.setValue(bl ? 1 : 0);
        if (!(bl || this.adbHandler.getMode() != 1 && this.adbHandler.getMode() != 3)) {
            int n = ADBUtils.isEmptyLocation(aDBEntry.navigationData[0].naviLocation) ? 1 : 0;
            this.adbHandler.setLocation(aDBEntry.navigationData[n].naviLocation, aDBEntry.getGeneralDescription());
        } else if (bl && this.adbHandler.getMode() == 3 && this.adbHandler.getSelectedNavDest() != -1) {
            int n = this.adbHandler.getSelectedNavDest() == 2 ? 0 : 1;
            this.adbHandler.setLocation(aDBEntry.navigationData[n].naviLocation, aDBEntry.getGeneralDescription());
        } else if (bl && this.adbHandler.getMode() == 3) {
            int n = -1;
            if (!aDBEntry.navigationData[0].topDestination) {
                n = 1;
            } else if (!aDBEntry.navigationData[1].topDestination) {
                n = 0;
            }
            if (n != -1) {
                this.modelBank.navDestinationTopxChoice.setValue(0);
                this.adbHandler.setLocation(aDBEntry.navigationData[n].naviLocation, aDBEntry.getGeneralDescription());
            } else {
                this.modelBank.navDestinationTopxChoice.setValue(1);
                this.modelBank.navEditWaitSyncChoice.setStatus(1);
            }
        } else {
            this.modelBank.navEditWaitSyncChoice.setStatus(1);
        }
    }
}

