/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.settings.app.bluetooth.commands;

import de.audi.atip.log.LogChannel;
import de.audi.tghu.commandlist.CommandList;
import de.audi.tghu.settings.app.ModelAccess;
import de.audi.tghu.settings.app.SettingsModelBank;
import de.audi.tghu.settings.app.bluetooth.BluetoothApplication;
import de.audi.tghu.settings.app.bluetooth.commands.BluetoothCommand;

public class DisconnectCommand
extends BluetoothCommand {
    private String deviceAddress;
    private int btService;

    private DisconnectCommand(BluetoothApplication bluetoothApplication, String string, int n, LogChannel logChannel) {
        super(bluetoothApplication, logChannel);
        this.deviceAddress = string;
        this.btService = n;
        this.logger.log(10000000, 721701);
    }

    public String toString() {
        return this.getClass().getName();
    }

    public void execute() {
        this.logger.log(10000000, 721702, (Object)this.deviceAddress, (long)this.btService);
        this.btApp.disconnectBTService(this.deviceAddress, this.btService);
    }

    public void responseDisconnectService(String string, int n, int n2) {
        this.logger.log(10000000, 721703, (Object)string, (long)n2);
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        switch (n2) {
            case 0: {
                this.logger.log(10000000, 721704);
                settingsModelBank.btDisconnectStateChoice.setValue(1);
                settingsModelBank.btDisconnectStateChoice.setStatus(1);
                break;
            }
            default: {
                this.logger.log(10000000, 721705);
                settingsModelBank.btDisconnectStateChoice.setValue(-1);
                settingsModelBank.btDisconnectStateChoice.setStatus(2);
            }
        }
        this.commandList.commandFinished();
    }

    public static void createDisconnectCmd(BluetoothApplication bluetoothApplication, String string, int n, LogChannel logChannel) {
        logChannel.log(10000000, 721706);
        DisconnectCommand disconnectCommand = new DisconnectCommand(bluetoothApplication, string, n, logChannel);
        CommandList commandList = new CommandList(bluetoothApplication.getCmdListManager());
        commandList.add(disconnectCommand);
        bluetoothApplication.getCmdListManager().setActiveCommandList(commandList);
    }
}

