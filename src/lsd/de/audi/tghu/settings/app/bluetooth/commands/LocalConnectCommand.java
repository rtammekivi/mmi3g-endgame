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

public class LocalConnectCommand
extends BluetoothCommand {
    private int btServiceType;
    private String btDeviceAddress;
    private int pairingResult = 0;

    private LocalConnectCommand(BluetoothApplication bluetoothApplication, LogChannel logChannel, int n, String string) {
        super(bluetoothApplication, logChannel);
        this.btServiceType = n;
        this.btDeviceAddress = string;
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        settingsModelBank.btPinSpeller.setStatus(1);
        settingsModelBank.btHandsFreeSimapChoice.setValue(0);
    }

    public void abort() {
        super.abort();
        this.logger.log(10000000, 721829);
        this.setSearchMediator();
        this.btApp.cancelConnect(this.btDeviceAddress);
        this.commandList.commandFinished();
    }

    public String toString() {
        return "LocalConnectCommand";
    }

    public void execute() {
        this.logger.log(10000000, 721830);
        this.btApp.connectBTService(this.btDeviceAddress, this.btServiceType);
    }

    public void responseAbortConnectService(int n) {
        this.logger.log(10000000, 721831, (long)n);
        this.setSearchMediator();
        this.commandList.commandFinished();
    }

    public void updatePasskeyState(PasskeyStateStruct passkeyStateStruct, int n) {
        if (n == 1) {
            this.logger.log(10000000, 721832, (Object)passkeyStateStruct.btDeviceName);
            SettingsModelBank settingsModelBank = ModelAccess.getModels();
            if (passkeyStateStruct.getBtPasskey().length() == 16) {
                this.logger.log(10000000, 721833, (Object)passkeyStateStruct.getBtPasskey());
                settingsModelBank.btPinSpeller.setMinLength(16);
                settingsModelBank.btPinSpeller.setMaxLength(16);
            } else {
                this.logger.log(10000000, 721834, (Object)passkeyStateStruct.getBtPasskey());
                settingsModelBank.btPinSpeller.setMinLength(4);
                settingsModelBank.btPinSpeller.setMaxLength(16);
            }
            if (passkeyStateStruct.getBtPasskeyState() == 2) {
                this.updatePasskeyStateDisplayPasskey(passkeyStateStruct);
            } else if (passkeyStateStruct.getBtPasskeyState() == 1) {
                this.updatePasskeyStateWaitingForPasskey(passkeyStateStruct);
            } else {
                this.logger.log(10000000, 721835, (long)passkeyStateStruct.getBtPasskeyState());
                this.btApp.getHmiApp().removePopup(110001);
            }
        } else {
            this.logger.log(100000, 721836, (long)n);
        }
    }

    public void responsePasskeyResponse(String string, String string2, int n) {
        this.logger.log(10000000, 721837, (Object)string, (Object)string2, (long)n);
        switch (n) {
            case 3: 
            case 4: 
            case 5: 
            case 6: {
                this.logger.log(10000000, 721838);
                this.pairingResult = n;
                break;
            }
            default:
        }
    }

    public void responseConnectService(String string, String string2, int n, int n2) {
        this.logger.log(10000000, 721839, (Object)string, (Object)string2, (long)n2);
        this.btApp.setActiveLocalBondingProcess(false);
        if (this.pairingResult != 0) {
            this.logger.log(10000000, 721840);
            n2 = this.pairingResult;
        }
        switch (n2) {
            case 0: {
                SettingsModelBank settingsModelBank = ModelAccess.getModels();
                this.logger.log(10000000, 721841, (Object)BluetoothHelper.getProfileName(n));
                settingsModelBank.btProfileNameLabel.setText(BluetoothHelper.getProfileNameFromHMIService(n, this.btApp.getHmiApp()));
                this.handleResultOk(string, string2);
                this.logger.log(10000000, 721842);
                this.btApp.continueReconnect();
                break;
            }
            case 1: {
                this.logger.log(10000000, 721843);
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
                this.logger.log(10000000, 721844);
            }
        }
        this.getCommandList().commandFinished();
    }

    private void updatePasskeyStateWaitingForPasskey(PasskeyStateStruct passkeyStateStruct) {
        this.logger.log(10000000, 721845, (Object)passkeyStateStruct.btDeviceName, (Object)passkeyStateStruct.btPasskey);
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        ModelAccess.setBtDeviceLabel(passkeyStateStruct.btDeviceName, passkeyStateStruct.btDeviceAddress);
        settingsModelBank.btConnectionCodeLabel.setText(BluetoothHelper.formatPin(passkeyStateStruct.getBtPasskey()));
        settingsModelBank.btPinSpeller.setText(passkeyStateStruct.getBtPasskey());
        this.logger.log(10000000, 721846);
        settingsModelBank.btBondingCodeChoice.setValue(1);
        ModelAccess.setBtBondingStateChoiceToOk();
        ModelAccess.setBtConnectStateChoiceToError();
    }

    private void updatePasskeyStateDisplayPasskey(PasskeyStateStruct passkeyStateStruct) {
        this.logger.log(10000000, 721743, (Object)passkeyStateStruct.btDeviceName, (Object)passkeyStateStruct.btPasskey);
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        ModelAccess.setBtDeviceLabel(passkeyStateStruct.btDeviceName, passkeyStateStruct.btDeviceAddress);
        settingsModelBank.btConnectionCodeLabel.setText(BluetoothHelper.formatPin(passkeyStateStruct.getBtPasskey()));
        settingsModelBank.btPinSpeller.setText(passkeyStateStruct.getBtPasskey());
        this.logger.log(10000000, 721847);
        settingsModelBank.btBondingCodeChoice.setValue(0);
        ModelAccess.setBtBondingStateChoiceToOk();
        ModelAccess.setBtConnectStateChoiceToError();
    }

    private void handleResultOk(String string, String string2) {
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        this.setExitModel(this.btServiceType);
        if (settingsModelBank.btSwitchEntyStateChoice.getValue() == 2) {
            this.logger.log(10000000, 721848);
            this.btApp.getAdbBtCommunicator().successfulBonding(string, string2);
        }
        this.logger.log(10000000, 721849);
        ModelAccess.setBtBondingStateChoiceToOk3();
        ModelAccess.setBtConnectStateChoiceToOk3();
    }

    private void handleResultAborted() {
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        this.logger.log(10000000, 721850);
        settingsModelBank.btConnectionErrorChoice.setValue(1);
        ModelAccess.setBtBondingStateChoiceToError();
        ModelAccess.setBtConnectStateChoiceToOk();
        this.setSearchMediator();
    }

    private void handleErrorGeneral() {
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        this.logger.log(10000000, 721851);
        settingsModelBank.btConnectionErrorChoice.setValue(1);
        ModelAccess.setBtBondingStateChoiceToError();
        ModelAccess.setBtConnectStateChoiceToOk();
        this.setSearchMediator();
    }

    private void handleErrorPairingGeneral() {
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        this.logger.log(10000000, 721852);
        settingsModelBank.btConnectionErrorChoice.setValue(1);
        ModelAccess.setBtBondingStateChoiceToError();
        ModelAccess.setBtConnectStateChoiceToOk();
        this.setSearchMediator();
    }

    private void handleErrorPairingTimeout() {
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        this.logger.log(10000000, 721853);
        settingsModelBank.btConnectionErrorChoice.setValue(2);
        ModelAccess.setBtBondingStateChoiceToError();
        ModelAccess.setBtConnectStateChoiceToOk();
        this.setSearchMediator();
    }

    private void handleErrorServiceNotSupported() {
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        this.logger.log(10000000, 721854);
        settingsModelBank.btConnectionErrorChoice.setValue(0);
        ModelAccess.setBtBondingStateChoiceToError();
        ModelAccess.setBtConnectStateChoiceToOk();
        this.setSearchMediator();
    }

    private void handleErrorWrongPasskey() {
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        this.logger.log(10000000, 721855);
        settingsModelBank.btConnectionErrorChoice.setValue(3);
        ModelAccess.setBtBondingStateChoiceToError();
        ModelAccess.setBtConnectStateChoiceToOk();
        this.setSearchMediator();
    }

    private void setExitModel(int n) {
        this.logger.log(10000000, 721856, (long)n);
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        if (n == 16 || n == 8 || n == 2 || n == 4) {
            this.logger.log(10000000, 721857);
            settingsModelBank.btExitToApplicationChoice.setValue(1);
        } else {
            this.logger.log(10000000, 721858);
            settingsModelBank.btExitToApplicationChoice.setValue(0);
        }
    }

    private void setSearchMediator() {
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        ModelAccess.setBtSearchStateChoiceToOk3();
    }

    public static void createLocalConnectCmd(BluetoothApplication bluetoothApplication, LogChannel logChannel, int n, String string) {
        LocalConnectCommand localConnectCommand = new LocalConnectCommand(bluetoothApplication, logChannel, n, string);
        CommandList commandList = new CommandList(bluetoothApplication.getCmdListManager());
        commandList.add(localConnectCommand);
        bluetoothApplication.getCmdListManager().setActiveCommandList(commandList);
    }
}

