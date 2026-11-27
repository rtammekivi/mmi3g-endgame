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
import de.audi.tghu.settings.app.bluetooth.commands.BluetoothCommand;
import de.audi.tghu.settings.app.bluetooth.commands.DisconnectAvrcpTargetCommand;
import org.dsi.ifc.bluetooth.TranslateElement;

public class DisconnectAudioSourceCommand
extends BluetoothCommand {
    private String deviceAddress;

    private DisconnectAudioSourceCommand(BluetoothApplication bluetoothApplication, String string, LogChannel logChannel) {
        super(bluetoothApplication, logChannel);
        this.deviceAddress = string;
        this.logger.log(10000000, 721695);
    }

    public String toString() {
        return this.getClass().getName();
    }

    public void execute() {
        this.logger.log(10000000, 721696, (Object)this.deviceAddress);
        this.btApp.disconnectBTService(this.deviceAddress, 1024);
    }

    public void updateTranslate(TranslateElement[] translateElementArray, int n) {
        ((BluetoothDefaultListener)this.defaultListener).updateTranslateWithoutCheckingAudio(translateElementArray, n);
    }

    public void responseDisconnectService(String string, int n, int n2) {
        this.logger.log(10000000, 721697, (Object)string, (long)n2);
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        switch (n2) {
            case 0: {
                this.logger.log(10000000, 721698);
                DisconnectAvrcpTargetCommand.createDisconnectAvrcpTargetCmd(this.btApp, this.deviceAddress, this.logger);
                break;
            }
            default: {
                this.logger.log(10000000, 721699);
                settingsModelBank.btDisconnectStateChoice.setValue(-1);
                settingsModelBank.btDisconnectStateChoice.setStatus(2);
            }
        }
        this.commandList.commandFinished();
    }

    public static void createDisconnectAudioSourceCmd(BluetoothApplication bluetoothApplication, String string, LogChannel logChannel) {
        logChannel.log(10000000, 721700);
        DisconnectAudioSourceCommand disconnectAudioSourceCommand = new DisconnectAudioSourceCommand(bluetoothApplication, string, logChannel);
        CommandList commandList = new CommandList(bluetoothApplication.getCmdListManager());
        commandList.add(disconnectAudioSourceCommand);
        bluetoothApplication.getCmdListManager().setActiveCommandList(commandList);
    }
}

