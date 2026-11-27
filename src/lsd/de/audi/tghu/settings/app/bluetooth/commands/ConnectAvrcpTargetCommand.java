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
import org.dsi.ifc.bluetooth.TranslateElement;

public class ConnectAvrcpTargetCommand
extends BluetoothCommand {
    private String btDeviceAddress;

    public ConnectAvrcpTargetCommand(BluetoothApplication bluetoothApplication, LogChannel logChannel, String string) {
        super(bluetoothApplication, logChannel);
        this.btDeviceAddress = string;
    }

    public String toString() {
        return this.getClass().getName();
    }

    public void execute() {
        this.logger.log(10000000, 721885, (Object)this.btDeviceAddress);
        this.btApp.connectBTService(this.btDeviceAddress, 262144);
    }

    public void updateTranslate(TranslateElement[] translateElementArray, int n) {
        ((BluetoothDefaultListener)this.defaultListener).updateTranslateWithoutCheckingAudio(translateElementArray, n);
    }

    public void responseConnectService(String string, String string2, int n, int n2) {
        this.logger.log(10000000, 721886, (Object)string, (Object)string2, (long)n2);
        this.btApp.setActiveLocalBondingProcess(false);
        switch (n2) {
            case 0: {
                SettingsModelBank settingsModelBank = ModelAccess.getModels();
                this.logger.log(10000000, 721887);
                settingsModelBank.btProfileNameLabel.setText(BluetoothHelper.getProfileNameFromHMIService(1024, this.btApp.getHmiApp()));
                this.handleResultOk(string, string2);
                this.getCommandList().commandFinished();
                break;
            }
            case 1: {
                this.logger.log(10000000, 721888);
                break;
            }
            case 2: {
                this.handleResultAborted();
                this.btApp.disconnectBTService(this.btDeviceAddress, 1024);
                this.getCommandList().commandFinished();
                break;
            }
            case 3: {
                this.handleErrorGeneral();
                this.btApp.disconnectBTService(this.btDeviceAddress, 1024);
                this.getCommandList().commandFinished();
                break;
            }
            case 4: {
                this.handleErrorPairingGeneral();
                this.btApp.disconnectBTService(this.btDeviceAddress, 1024);
                this.getCommandList().commandFinished();
                break;
            }
            case 5: {
                this.handleErrorPairingTimeout();
                this.btApp.disconnectBTService(this.btDeviceAddress, 1024);
                this.getCommandList().commandFinished();
                break;
            }
            case 6: {
                this.handleErrorWrongPasskey();
                this.btApp.disconnectBTService(this.btDeviceAddress, 1024);
                this.getCommandList().commandFinished();
                break;
            }
            case 7: {
                this.handleErrorServiceNotSupported();
                this.btApp.disconnectBTService(this.btDeviceAddress, 1024);
                this.getCommandList().commandFinished();
                break;
            }
            default: {
                this.logger.log(10000000, 721889);
                this.btApp.disconnectBTService(this.btDeviceAddress, 1024);
                this.getCommandList().commandFinished();
            }
        }
    }

    private void handleResultOk(String string, String string2) {
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        this.setExitModel(262144);
        if (settingsModelBank.btSwitchEntyStateChoice.getValue() == 2) {
            this.logger.log(10000000, 721890);
            this.btApp.getAdbBtCommunicator().successfulBonding(string, string2);
        }
        this.logger.log(10000000, 721891);
        ModelAccess.setBtBondingStateChoiceToOk2();
        ModelAccess.setBtConnectStateChoiceToOk2();
    }

    private void handleResultAborted() {
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        this.logger.log(10000000, 721892);
        settingsModelBank.btConnectionErrorChoice.setValue(1);
        ModelAccess.setBtBondingStateChoiceToError();
    }

    private void handleErrorGeneral() {
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        this.logger.log(10000000, 721893);
        settingsModelBank.btConnectionErrorChoice.setValue(1);
        ModelAccess.setBtBondingStateChoiceToError();
        ModelAccess.setBtConnectStateChoiceToError();
    }

    private void handleErrorPairingGeneral() {
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        this.logger.log(10000000, 721894);
        settingsModelBank.btConnectionErrorChoice.setValue(1);
        ModelAccess.setBtBondingStateChoiceToError();
        ModelAccess.setBtConnectStateChoiceToError();
    }

    private void handleErrorPairingTimeout() {
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        this.logger.log(10000000, 721895);
        settingsModelBank.btConnectionErrorChoice.setValue(2);
        ModelAccess.setBtBondingStateChoiceToError();
    }

    private void handleErrorServiceNotSupported() {
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        this.logger.log(10000000, 721896);
        settingsModelBank.btConnectionErrorChoice.setValue(0);
        ModelAccess.setBtBondingStateChoiceToError();
    }

    private void handleErrorWrongPasskey() {
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        this.logger.log(10000000, 721897);
        settingsModelBank.btConnectionErrorChoice.setValue(3);
        ModelAccess.setBtBondingStateChoiceToError();
    }

    private void setExitModel(int n) {
        this.logger.log(10000000, 721898, (long)n);
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        if (n == 16 || n == 8 || n == 2 || n == 4) {
            this.logger.log(10000000, 721899);
            settingsModelBank.btExitToApplicationChoice.setValue(1);
        } else {
            this.logger.log(10000000, 721900);
            settingsModelBank.btExitToApplicationChoice.setValue(0);
        }
    }

    public static void createConnectAvrcpTargetCmd(BluetoothApplication bluetoothApplication, LogChannel logChannel, String string, CommandList commandList) {
        logChannel.log(10000000, 721901);
        ConnectAvrcpTargetCommand connectAvrcpTargetCommand = new ConnectAvrcpTargetCommand(bluetoothApplication, logChannel, string);
        CommandList commandList2 = new CommandList(bluetoothApplication.getCmdListManager());
        commandList2.add(connectAvrcpTargetCommand);
        commandList.commandFinishedWithPostSequence(commandList2);
    }
}

