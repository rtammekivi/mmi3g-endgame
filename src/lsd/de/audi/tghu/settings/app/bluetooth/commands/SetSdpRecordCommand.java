/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.settings.app.bluetooth.commands;

import de.audi.atip.log.LogChannel;
import de.audi.tghu.commandlist.CommandList;
import de.audi.tghu.settings.app.bluetooth.BluetoothApplication;
import de.audi.tghu.settings.app.bluetooth.commands.BluetoothCommand;

public class SetSdpRecordCommand
extends BluetoothCommand {
    private long allowedProfiles;

    private SetSdpRecordCommand(BluetoothApplication bluetoothApplication, LogChannel logChannel, long l) {
        super(bluetoothApplication, logChannel);
        this.allowedProfiles = l;
        this.logger.log(10000000, 721686);
    }

    public String toString() {
        return this.getClass().getName();
    }

    public void execute() {
        this.logger.log(10000000, 721687);
        if (!this.btApp.setSDPRecord(this.allowedProfiles)) {
            this.logger.log(10000000, 721688);
            this.commandList.commandFinished();
        }
    }

    public void responseSetCurrentSDPRecord(int n) {
        this.logger.log(10000000, 721689);
        this.commandList.commandFinished();
    }

    public static void createSetSdpRecordCmd(BluetoothApplication bluetoothApplication, LogChannel logChannel, long l) {
        SetSdpRecordCommand setSdpRecordCommand = new SetSdpRecordCommand(bluetoothApplication, logChannel, l);
        CommandList commandList = new CommandList(bluetoothApplication.getCmdListManager());
        commandList.add(setSdpRecordCommand);
        bluetoothApplication.getCmdListManager().setActiveCommandList(commandList);
    }
}

