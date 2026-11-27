/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.settings.app.bluetooth.commands;

import de.audi.atip.log.LogChannel;
import de.audi.tghu.commandlist.CommandList;
import de.audi.tghu.settings.app.ModelAccess;
import de.audi.tghu.settings.app.SettingsModelBank;
import de.audi.tghu.settings.app.bluetooth.BluetoothApplication;
import de.audi.tghu.settings.app.bluetooth.BluetoothDefaultListener;
import de.audi.tghu.settings.app.bluetooth.BluetoothHelper;
import de.audi.tghu.settings.app.bluetooth.commands.BluetoothCommand;
import de.audi.tghu.settings.app.bluetooth.commands.ConnectAvrcpTargetCommand;
import org.dsi.ifc.bluetooth.PasskeyStateStruct;
import org.dsi.ifc.bluetooth.TranslateElement;

public class ConnectAudioSourceCommand
extends BluetoothCommand {
    private String btDeviceAddress;

    private ConnectAudioSourceCommand(BluetoothApplication bluetoothApplication, LogChannel logChannel, String string) {
        super(bluetoothApplication, logChannel);
        this.btDeviceAddress = string;
    }

    public String toString() {
        return this.getClass().getName();
    }

    public void execute() {
        this.logger.log(10000000, 721807, (Object)this.btDeviceAddress);
        this.btApp.connectBTService(this.btDeviceAddress, 1024);
    }

    public void updateTranslate(TranslateElement[] translateElementArray, int n) {
        ((BluetoothDefaultListener)this.defaultListener).updateTranslateWithoutCheckingAudio(translateElementArray, n);
    }

    public void responseAbortConnectService(int n) {
        this.logger.log(10000000, 721808, (long)n);
        this.commandList.commandFinished();
    }

    public void updatePasskeyState(PasskeyStateStruct passkeyStateStruct, int n) {
        if (n == 1) {
            this.logger.log(10000000, 721809, (Object)passkeyStateStruct.btDeviceName);
            SettingsModelBank settingsModelBank = ModelAccess.getModels();
            if (passkeyStateStruct.getBtPasskey().length() == 16) {
                this.logger.log(10000000, 721810, (Object)passkeyStateStruct.getBtPasskey());
                settingsModelBank.btPinSpeller.setMinLength(16);
                settingsModelBank.btPinSpeller.setMaxLength(16);
            } else {
                this.logger.log(10000000, 721811, (Object)passkeyStateStruct.getBtPasskey());
                settingsModelBank.btPinSpeller.setMinLength(4);
                settingsModelBank.btPinSpeller.setMaxLength(16);
            }
            if (passkeyStateStruct.getBtPasskeyState() == 2) {
                this.updatePasskeyStateDisplayPasskey(passkeyStateStruct);
            } else if (passkeyStateStruct.getBtPasskeyState() == 1) {
                this.updatePasskeyStateWaitingForPasskey(passkeyStateStruct);
            } else {
                this.logger.log(10000000, 721812, (long)passkeyStateStruct.getBtPasskeyState());
                this.btApp.getHmiApp().removePopup(110001);
            }
        } else {
            this.logger.log(100000, 721813, (long)n);
        }
    }

    public void responsePasskeyResponse(String string, String string2, int n) {
        this.logger.log(10000000, 721814, (Object)string, (Object)string2, (long)n);
    }

    public void responseConnectService(String string, String string2, int n, int n2) {
        this.logger.log(10000000, 721815, (Object)string, (Object)string2, (long)n2);
        this.btApp.setActiveLocalBondingProcess(false);
        switch (n2) {
            case 0: {
                ConnectAvrcpTargetCommand.createConnectAvrcpTargetCmd(this.btApp, this.logger, this.btDeviceAddress, this.commandList);
                break;
            }
            case 1: {
                this.logger.log(10000000, 721816);
                break;
            }
            case 2: {
                this.handleResultAborted();
                this.getCommandList().commandFinished();
                break;
            }
            case 3: {
                this.handleErrorGeneral();
                this.getCommandList().commandFinished();
                break;
            }
            case 4: {
                this.handleErrorPairingGeneral();
                this.getCommandList().commandFinished();
                break;
            }
            case 5: {
                this.handleErrorPairingTimeout();
                this.getCommandList().commandFinished();
                break;
            }
            case 6: {
                this.handleErrorWrongPasskey();
                this.getCommandList().commandFinished();
                break;
            }
            case 7: {
                this.handleErrorServiceNotSupported();
                this.getCommandList().commandFinished();
                break;
            }
            default: {
                this.logger.log(10000000, 721817);
                this.getCommandList().commandFinished();
            }
        }
    }

    private void updatePasskeyStateWaitingForPasskey(PasskeyStateStruct passkeyStateStruct) {
        this.logger.log(10000000, 721818, (Object)passkeyStateStruct.btDeviceName, (Object)passkeyStateStruct.btPasskey);
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        ModelAccess.setBtDeviceLabel(passkeyStateStruct.btDeviceName, passkeyStateStruct.btDeviceAddress);
        settingsModelBank.btConnectionCodeLabel.setText(BluetoothHelper.formatPin(passkeyStateStruct.getBtPasskey()));
        this.logger.log(10000000, 721819);
        settingsModelBank.btBondingCodeChoice.setValue(1);
        ModelAccess.setBtBondingStateChoiceToOk();
        ModelAccess.setBtConnectStateChoiceToError();
    }

    private void updatePasskeyStateDisplayPasskey(PasskeyStateStruct passkeyStateStruct) {
        this.logger.log(10000000, 721820, (Object)passkeyStateStruct.btDeviceName, (Object)passkeyStateStruct.btPasskey);
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        ModelAccess.setBtDeviceLabel(passkeyStateStruct.btDeviceName, passkeyStateStruct.btDeviceAddress);
        settingsModelBank.btConnectionCodeLabel.setText(BluetoothHelper.formatPin(passkeyStateStruct.getBtPasskey()));
        this.logger.log(10000000, 721821);
        settingsModelBank.btBondingCodeChoice.setValue(0);
        ModelAccess.setBtBondingStateChoiceToOk();
        ModelAccess.setBtConnectStateChoiceToError();
    }

    protected void handleResultAborted() {
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        this.logger.log(10000000, 721822);
        settingsModelBank.btConnectionErrorChoice.setValue(1);
        ModelAccess.setBtBondingStateChoiceToError();
    }

    protected void handleErrorGeneral() {
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        this.logger.log(10000000, 721823);
        settingsModelBank.btConnectionErrorChoice.setValue(1);
        ModelAccess.setBtBondingStateChoiceToError();
        ModelAccess.setBtConnectStateChoiceToError();
    }

    protected void handleErrorPairingGeneral() {
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        this.logger.log(10000000, 721824);
        settingsModelBank.btConnectionErrorChoice.setValue(1);
        ModelAccess.setBtBondingStateChoiceToError();
        ModelAccess.setBtConnectStateChoiceToError();
    }

    protected void handleErrorPairingTimeout() {
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        this.logger.log(10000000, 721825);
        settingsModelBank.btConnectionErrorChoice.setValue(2);
        ModelAccess.setBtBondingStateChoiceToError();
    }

    protected void handleErrorServiceNotSupported() {
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        this.logger.log(10000000, 721826);
        settingsModelBank.btConnectionErrorChoice.setValue(0);
        ModelAccess.setBtBondingStateChoiceToError();
    }

    protected void handleErrorWrongPasskey() {
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        this.logger.log(10000000, 721827);
        settingsModelBank.btConnectionErrorChoice.setValue(3);
        ModelAccess.setBtBondingStateChoiceToError();
    }

    public static void createConnectAudioSourceCmd(BluetoothApplication bluetoothApplication, LogChannel logChannel, String string) {
        logChannel.log(10000000, 721828);
        ConnectAudioSourceCommand connectAudioSourceCommand = new ConnectAudioSourceCommand(bluetoothApplication, logChannel, string);
        CommandList commandList = new CommandList(bluetoothApplication.getCmdListManager());
        commandList.add(connectAudioSourceCommand);
        bluetoothApplication.getCmdListManager().setActiveCommandList(commandList);
    }
}

