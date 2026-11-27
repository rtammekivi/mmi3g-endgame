/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.settings.app.bluetooth;

import de.audi.atip.log.LogChannel;
import de.audi.tghu.settings.app.ModelAccess;
import de.audi.tghu.settings.app.SettingsModelBank;
import de.audi.tghu.settings.app.bluetooth.BluetoothApplication;
import de.audi.tghu.settings.app.bluetooth.BluetoothHelper;
import org.dsi.ifc.bluetooth.PasskeyStateStruct;

public class BluetoothPasskeyHelper {
    private BluetoothApplication btApp;
    private LogChannel logger;

    public BluetoothPasskeyHelper(BluetoothApplication bluetoothApplication, LogChannel logChannel) {
        this.btApp = bluetoothApplication;
        this.logger = logChannel;
    }

    public void updatePasskeyState(PasskeyStateStruct passkeyStateStruct) {
        this.logger.log(10000000, 721678, (Object)passkeyStateStruct.btDeviceName);
        this.limitPinSpellerLength(passkeyStateStruct);
        if (passkeyStateStruct.getBtPasskeyState() == 2) {
            this.updatePasskeyStateDisplayPasskey(passkeyStateStruct);
        } else if (passkeyStateStruct.getBtPasskeyState() == 1) {
            this.updatePasskeyStateWaitingForPasskey(passkeyStateStruct);
        } else {
            this.logger.log(10000000, 721679, (long)passkeyStateStruct.getBtPasskeyState());
            this.btApp.getHmiApp().removePopup(110001);
        }
    }

    public void limitPinSpellerLength(PasskeyStateStruct passkeyStateStruct) {
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        if (passkeyStateStruct.getBtPasskey().length() == 16) {
            this.logger.log(10000000, 721680, (Object)passkeyStateStruct.getBtPasskey());
            settingsModelBank.btPinSpeller.setMinLength(16);
            settingsModelBank.btPinSpeller.setMaxLength(16);
        } else {
            this.logger.log(10000000, 721681, (Object)passkeyStateStruct.getBtPasskey());
            settingsModelBank.btPinSpeller.setMinLength(4);
            settingsModelBank.btPinSpeller.setMaxLength(16);
        }
    }

    public void updatePasskeyStateWaitingForPasskey(PasskeyStateStruct passkeyStateStruct) {
        this.logger.log(10000000, 721682, (Object)passkeyStateStruct.btDeviceName, (Object)passkeyStateStruct.btPasskey);
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        ModelAccess.setBtDeviceLabel(passkeyStateStruct.btDeviceName, passkeyStateStruct.btDeviceAddress);
        settingsModelBank.btConnectionCodeLabel.setText(BluetoothHelper.formatPin(passkeyStateStruct.getBtPasskey()));
        settingsModelBank.btPinSpeller.setText(passkeyStateStruct.getBtPasskey());
        this.logger.log(10000000, 721683);
        this.btApp.setCurrentDeviceAddress(passkeyStateStruct.btDeviceAddress);
        settingsModelBank.btBondingCodeChoice.setValue(1);
        settingsModelBank.btPinSpeller.setStatus(1);
        this.btApp.getHmiApp().showPopup(110001);
    }

    public void updatePasskeyStateDisplayPasskey(PasskeyStateStruct passkeyStateStruct) {
        this.logger.log(10000000, 721684, (Object)passkeyStateStruct.btDeviceName, (Object)passkeyStateStruct.btPasskey);
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        ModelAccess.setBtDeviceLabel(passkeyStateStruct.btDeviceName, passkeyStateStruct.btDeviceAddress);
        settingsModelBank.btConnectionCodeLabel.setText(BluetoothHelper.formatPin(passkeyStateStruct.getBtPasskey()));
        settingsModelBank.btPinSpeller.setText(passkeyStateStruct.getBtPasskey());
        this.logger.log(10000000, 721685);
        settingsModelBank.btPinSpeller.setText(passkeyStateStruct.getBtPasskey());
        this.btApp.setCurrentDeviceAddress(passkeyStateStruct.btDeviceAddress);
        settingsModelBank.btBondingCodeChoice.setValue(0);
        settingsModelBank.btPinSpeller.setStatus(1);
        this.btApp.getHmiApp().showPopup(110001);
    }
}

