/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.settings.app.bluetooth;

import de.audi.atip.interapp.ADBHMIAppService;
import de.audi.atip.interapp.BTHMIAppService;
import de.audi.atip.log.LogChannel;
import de.audi.tghu.settings.app.ModelAccess;
import de.audi.tghu.settings.app.SettingsModelBank;
import de.audi.tghu.settings.app.bluetooth.BluetoothApplication;

public class AdbBtCommunicator
implements BTHMIAppService {
    private BluetoothApplication btApp;
    private LogChannel logger;
    private ADBHMIAppService adb;

    public AdbBtCommunicator(LogChannel logChannel, BluetoothApplication bluetoothApplication) {
        this.btApp = bluetoothApplication;
        this.logger = logChannel;
    }

    public void connectDeviceForADBExport() {
        this.logger.log(10000000, 721496);
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        settingsModelBank.btSwitchEntyStateChoice.setValue(2);
        settingsModelBank.settingsColorSchemeChoice.setValue(1);
        this.btApp.getInquiryManager().createSearchCmcdList(0);
    }

    public void setAddressBook(ADBHMIAppService aDBHMIAppService) {
        this.adb = aDBHMIAppService;
    }

    public void successfulBonding(String string, String string2) {
        if (this.adb != null) {
            this.logger.log(10000000, 721497, (Object)string, (Object)string2);
            this.adb.btDeviceConnected(string, string2);
        } else {
            this.logger.log(10000000, 721498);
        }
    }
}

