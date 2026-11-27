/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.settings.app.bluetooth.commands;

import de.audi.atip.log.LogChannel;
import de.audi.tghu.commandlist.CommandList;
import de.audi.tghu.settings.app.ModelAccess;
import de.audi.tghu.settings.app.SettingsModelBank;
import de.audi.tghu.settings.app.bluetooth.BluetoothApplication;
import de.audi.tghu.settings.app.bluetooth.BluetoothHelper;
import de.audi.tghu.settings.app.bluetooth.commands.BluetoothCommand;
import org.dsi.ifc.bluetooth.PasskeyStateStruct;

public class ExternalUpgradeCommand
extends BluetoothCommand {
    private int btServiceType;
    private String btDeviceAddress;

    private ExternalUpgradeCommand(BluetoothApplication bluetoothApplication, LogChannel logChannel, int n, String string) {
        super(bluetoothApplication, logChannel);
        this.btServiceType = n;
        this.btDeviceAddress = string;
    }

    public void execute() {
        this.logger.log(10000000, 721730);
        this.btApp.connectBTService(this.btDeviceAddress, this.btServiceType);
    }

    public String toString() {
        return this.getClass().getName();
    }

    public void updatePasskeyState(PasskeyStateStruct passkeyStateStruct, int n) {
        if (n == 1) {
            this.logger.log(10000000, 721731, (Object)passkeyStateStruct.btDeviceName);
            SettingsModelBank settingsModelBank = ModelAccess.getModels();
            settingsModelBank.btPinSpeller.setStatus(1);
            if (passkeyStateStruct.getBtPasskey().length() == 16) {
                this.logger.log(10000000, 721732, (Object)passkeyStateStruct.getBtPasskey());
                settingsModelBank.btPinSpeller.setMinLength(16);
                settingsModelBank.btPinSpeller.setMaxLength(16);
            } else {
                this.logger.log(10000000, 721733, (Object)passkeyStateStruct.getBtPasskey());
                settingsModelBank.btPinSpeller.setMinLength(4);
                settingsModelBank.btPinSpeller.setMaxLength(16);
            }
            if (passkeyStateStruct.getBtPasskeyState() == 2) {
                this.updatePasskeyStateDisplayPasskey(passkeyStateStruct);
            } else if (passkeyStateStruct.getBtPasskeyState() == 1) {
                this.updatePasskeyStateWaitingForPasskey(passkeyStateStruct);
            } else {
                this.logger.log(10000000, 721734, (long)passkeyStateStruct.getBtPasskeyState());
                this.btApp.getHmiApp().removePopup(110001);
            }
        } else {
            this.logger.log(100000, 721735, (long)n);
        }
    }

    public void responsePasskeyResponse(String string, String string2, int n) {
        this.logger.log(10000000, 721736, (Object)string, (Object)string2, (long)n);
    }

    public void responseConnectService(String string, String string2, int n, int n2) {
        this.logger.log(10000000, 721737, (Object)string, (Object)string2, (long)n2);
        this.btApp.setActiveLocalBondingProcess(false);
        switch (n2) {
            case 0: {
                SettingsModelBank settingsModelBank = ModelAccess.getModels();
                this.logger.log(10000000, 721738, (Object)BluetoothHelper.getProfileName(n));
                settingsModelBank.btProfileNameLabel.setText(BluetoothHelper.getProfileNameFromHMIService(n, this.btApp.getHmiApp()));
                this.handleResultOk(string, string2);
                break;
            }
            case 1: {
                this.logger.log(10000000, 721739);
                break;
            }
            case 2: {
                this.handleResultAborted();
                break;
            }
            case 3: {
                this.handleErrorGeneral();
                break;
            }
            case 4: {
                this.handleErrorPairingGeneral();
                break;
            }
            case 5: {
                this.handleErrorPairingTimeout();
                break;
            }
            case 6: {
                this.handleErrorWrongPasskey();
                break;
            }
            case 7: {
                this.handleErrorServiceNotSupported();
                break;
            }
            default: {
                this.logger.log(10000000, 721740);
            }
        }
        this.getCommandList().commandFinished();
    }

    private void updatePasskeyStateWaitingForPasskey(PasskeyStateStruct passkeyStateStruct) {
        this.logger.log(10000000, 721741, (Object)passkeyStateStruct.btDeviceName, (Object)passkeyStateStruct.btPasskey);
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        ModelAccess.setBtDeviceLabel(passkeyStateStruct.btDeviceName, passkeyStateStruct.btDeviceAddress);
        settingsModelBank.btConnectionCodeLabel.setText(BluetoothHelper.formatPin(passkeyStateStruct.getBtPasskey()));
        this.logger.log(10000000, 721742);
        settingsModelBank.btBondingCodeChoice.setValue(1);
        ModelAccess.setBtExternalUpgradeChoiceToOk();
    }

    private void updatePasskeyStateDisplayPasskey(PasskeyStateStruct passkeyStateStruct) {
        this.logger.log(10000000, 721743, (Object)passkeyStateStruct.btDeviceName, (Object)passkeyStateStruct.btPasskey);
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        ModelAccess.setBtDeviceLabel(passkeyStateStruct.btDeviceName, passkeyStateStruct.btDeviceAddress);
        settingsModelBank.btConnectionCodeLabel.setText(BluetoothHelper.formatPin(passkeyStateStruct.getBtPasskey()));
        this.logger.log(10000000, 721744);
        settingsModelBank.btBondingCodeChoice.setValue(0);
        ModelAccess.setBtExternalUpgradeChoiceToOk();
    }

    private void handleResultOk(String string, String string2) {
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        this.setExitModel(this.btServiceType);
        if (settingsModelBank.btSwitchEntyStateChoice.getValue() == 2) {
            this.logger.log(10000000, 721745);
            this.btApp.getAdbBtCommunicator().successfulBonding(string, string2);
        }
        this.logger.log(10000000, 721746);
        ModelAccess.setBtExternalUpgradeStateChoiceToOk2();
    }

    private void handleResultAborted() {
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        this.logger.log(10000000, 721747);
        settingsModelBank.btConnectionErrorChoice.setValue(1);
        ModelAccess.setBtExternalUpgradeStateChoiceToError();
    }

    private void handleErrorGeneral() {
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        this.logger.log(10000000, 721747);
        settingsModelBank.btConnectionErrorChoice.setValue(1);
        ModelAccess.setBtExternalUpgradeStateChoiceToError();
    }

    private void handleErrorPairingGeneral() {
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        this.logger.log(10000000, 721747);
        settingsModelBank.btConnectionErrorChoice.setValue(1);
        ModelAccess.setBtExternalUpgradeStateChoiceToError();
    }

    private void handleErrorPairingTimeout() {
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        this.logger.log(10000000, 721748);
        settingsModelBank.btConnectionErrorChoice.setValue(2);
        ModelAccess.setBtExternalUpgradeStateChoiceToError();
    }

    private void handleErrorServiceNotSupported() {
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        this.logger.log(10000000, 721747);
        settingsModelBank.btConnectionErrorChoice.setValue(0);
        ModelAccess.setBtExternalUpgradeStateChoiceToError();
    }

    private void handleErrorWrongPasskey() {
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        this.logger.log(10000000, 721749);
        settingsModelBank.btConnectionErrorChoice.setValue(3);
        ModelAccess.setBtExternalUpgradeStateChoiceToError();
    }

    private void setExitModel(int n) {
        this.logger.log(10000000, 721750, (long)n);
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        if (n == 16 || n == 8 || n == 2 || n == 4) {
            this.logger.log(10000000, 721751);
            settingsModelBank.btExitToApplicationChoice.setValue(1);
        } else {
            this.logger.log(10000000, 721752);
            settingsModelBank.btExitToApplicationChoice.setValue(0);
        }
    }

    public static void createExternalUpgradeCmd(BluetoothApplication bluetoothApplication, LogChannel logChannel, int n, String string) {
        ExternalUpgradeCommand externalUpgradeCommand = new ExternalUpgradeCommand(bluetoothApplication, logChannel, n, string);
        CommandList commandList = new CommandList(bluetoothApplication.getCmdListManager());
        commandList.add(externalUpgradeCommand);
        bluetoothApplication.getCmdListManager().setActiveCommandList(commandList);
    }
}

